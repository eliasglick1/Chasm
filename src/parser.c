/**
 * @file parser.c
 * @brief Contains the main parser functions for syntactic analysis
 */

#include "parser.h"

#include "errors.h"
#include "lexer.h"

static void handleReport(Parser* p, const char* expected, const Token* t) {
    if (t->kind == NON_SOURCE)
        fprintf(S_E, "Error.%04d: Expected %s, found `%s` at %s:%zu:%zu\n", SYNTAX_ERROR, expected, "EOF", p->file, t->row, t->col);
    else 
        fprintf(S_E, "Error.%04d: Expected %s, found `%.*s` at %s:%zu:%zu\n", SYNTAX_ERROR, expected, (int)(t->length), t->text, p->file, t->row, t->col);
    p->errorCount++;
    return;
}

static const Token* advance(Parser* p) {
    while (p->tv->data[p->pos].kind == NEWLINE) p->pos++;
    if (p->pos < p->tv->size - 1) {
        const Token* t = &p->tv->data[p->pos];
        p->pos++;
        return t;
    } else {
        return &p->tv->data[p->pos];
    }
}

static const Token* peek(Parser* p) {
    size_t i = 0;
    while (p->tv->data[p->pos + i].kind == NEWLINE) i++;
    return &p->tv->data[p->pos + i];
}

static unsigned int precedenceEvaluator(const Token* t) {
    /**
     * PRECEDENCE TABLE
     * 10: *  (PC_TIMES)     /  (PC_DIVIDE)     % (PC_MOD)
     *  9: +  (PC_PLUS)      -  (PC_MINUS)
     *  8: << (PC_SHIFTLEFT) >> (PC_SHIFTRIGHT)
     *  7: <  (PC_LT)        <= (PC_LTEQUAL)    > (PC_GT)  >= (PC_GTEQUAL)
     *  6: == (PC_EQUAL)     != (PC_NEQUAL)
     *  5: &  (PC_BITAND)
     *  4: ^  (PC_BITXOR)
     *  3: |  (PC_BITOR)
     *  2: && (PC_AND)
     *  1: || (PC_OR)
     *  0: Anything else
     */

    if (t->kind == PUNCTUATION) {
        switch (t->typeValue.pc) {
            case PC_TIMES:
            case PC_DIVIDE:
            case PC_MOD:
                return 10;
            case PC_PLUS:
            case PC_MINUS:
                return 9;
            case PC_SHIFTLEFT:
            case PC_SHIFTRIGHT:
                return 8;
            case PC_LT:
            case PC_LTEQUAL:
            case PC_GT:
            case PC_GTEQUAL:
                return 7;
            case PC_EQUAL:
            case PC_NEQUAL:
                return 6;
            case PC_BITAND:
                return 5;
            case PC_BITXOR:
                return 4;
            case PC_BITOR:
                return 3;
            case PC_AND:
                return 2;
            case PC_OR:
                return 1;
            default:
                return 0;
        }
    } else {
        return 0;
    }
}

Parser createParser(TokenVector* tv, const char* file) {
    Parser p = { tv, 0, file, 0 };
    return p;
}

ASTExpressionNode* parseExpression(Parser* p, unsigned int minPrecedence) {
    const Token* t = advance(p);
    ASTExpressionNode* firstOperand;
    if (t->kind == NUM_LITERAL) {
        firstOperand = newLiteralASTExpressionNode(t->text, t->length, t->row, t->col);
    } else if (t->kind == IDENTIFIER) {
        firstOperand = newIdentifierASTExpressionNode(t->text, t->length, t->row, t->col);
    } else {
        handleReport(p, "an operand", t);
        return NULL;
    }

    const Token* nt = peek(p);
    unsigned int precNt = precedenceEvaluator(nt);
    while (precNt > minPrecedence) {
        t = advance(p);
        ASTExpressionNode* secondOperand = parseExpression(p, precedenceEvaluator(t));
        if (!secondOperand) {
            freeASTExpressionNodeTree(&firstOperand);
            return NULL;
        }
        firstOperand = newOperatorASTExpressionNode(nt->typeValue.pc, firstOperand, secondOperand, nt->row, nt->col);
        nt = peek(p);
        precNt = precedenceEvaluator(nt);
    }

    return firstOperand;
}

ASTExpressionNode* parseFile(Parser* p) {
    ASTExpressionNode* head = parseExpression(p, 0);
    const Token* t = peek(p);
    if (t->kind != NON_SOURCE) handleReport(p, "end of expression", t);
    return head;
}
