/**
 * @file parser.h
 * @brief Contains parsing definitions, such as the Parser struct
 */

#ifndef CHASM_PARSER_H
#define CHASM_PARSER_H

#include "vector.h"
#include "ast.h"

typedef struct {
    TokenVector* tv;
    size_t pos;
    const char* file;
    unsigned int errorCount;
} Parser;

ASTExpressionNode* parseFile(Parser* p);

Parser createParser(TokenVector* tv, const char* file);

ASTExpressionNode* parseExpression(Parser* p, unsigned int minPrecedence);

#endif