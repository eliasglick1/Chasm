/**
 * @file ast.c
 * @brief AST function bodies and logic
 */

#include <stdio.h>
#include <stdlib.h>

#include "ast.h"
#include "errors.h"

static const char* EXPR_ENUM_CONVERSION_TABLE[3] = {
    [AST_OPERATOR] = "Operator",
    [AST_LITERAL] = "Literal",
    [AST_IDENTIFIER] = "Identifier"
};

ASTExpressionNode* newOperatorASTExpressionNode(
	PunctuationKind opType,
	ASTExpressionNode* lc,
	ASTExpressionNode* rc,
	size_t row,
	size_t col
) {
    ASTExpressionNode* expr = malloc(sizeof(ASTExpressionNode));

	if (!expr) handleExit(MEM_ERROR, EMPTY_STR, row, col, 0, EMPTY_STR);

    expr->kind = AST_OPERATOR;
    expr->value.op.opType = opType;
    expr->value.op.leftChild = lc;
    expr->value.op.rightChild = rc;
    expr->row = row;
    expr->col = col;

	return expr;
}

ASTExpressionNode* newLiteralASTExpressionNode(
	const char* text,
	size_t len,
	size_t row,
	size_t col
) {
	ASTExpressionNode* expr = malloc(sizeof(ASTExpressionNode));

	if (!expr) handleExit(MEM_ERROR, EMPTY_STR, row, col, 0, EMPTY_STR);

    expr->kind = AST_LITERAL;
    expr->value.lexeme.text = text;
    expr->value.lexeme.textLength = len;
    expr->row = row;
    expr->col = col;

	return expr;
}

ASTExpressionNode* newIdentifierASTExpressionNode(
	const char* text,
	size_t len,
	size_t row,
	size_t col
) {
	ASTExpressionNode* expr = malloc(sizeof(ASTExpressionNode));

	if (!expr) handleExit(MEM_ERROR, EMPTY_STR, row, col, 0, EMPTY_STR);

    expr->kind = AST_IDENTIFIER;
    expr->value.lexeme.text = text;
    expr->value.lexeme.textLength = len;
    expr->row = row;
    expr->col = col;

	return expr;
}

void freeASTExpressionNodeTree(ASTExpressionNode** head) {
	if (*head == NULL) return;

	if ((*head)->kind == AST_OPERATOR) {
		freeASTExpressionNodeTree(&(*head)->value.op.leftChild);
		freeASTExpressionNodeTree(&(*head)->value.op.rightChild);
	}

	free(*head);
	*head = NULL;

	return;
}

static inline Punctuation findPunctuation(PunctuationKind pc) {
    return PUNCTUATION_LIST[pc];
}

static inline const char* findASTNodeKindString(ExpressionNodeType type) {
	return EXPR_ENUM_CONVERSION_TABLE[type];
}

static inline void printASTNode(ASTExpressionNode* node, int tabs) {
	for (int i = 0; i < tabs; i++) {
		printf("\t");
	}

	if (node->kind == AST_LITERAL || node->kind == AST_IDENTIFIER) {
		printf("%s: %.*s\n", findASTNodeKindString(node->kind), (int)(node->value.lexeme.textLength), node->value.lexeme.text);
	} else {
		Punctuation pc = findPunctuation(node->value.op.opType);
		printf("%s: %.*s\n", findASTNodeKindString(node->kind), (int)(pc.length), pc.text);
	}

	return;
}

void printAST(ASTExpressionNode* head, int currentDepth) {
	printASTNode(head, currentDepth);
	if (head->kind == AST_OPERATOR) {
		printAST(head->value.op.leftChild, currentDepth + 1);
		printAST(head->value.op.rightChild, currentDepth + 1);
	}

	return;
}