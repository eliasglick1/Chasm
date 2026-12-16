/**
 * @file ast.h
 * @brief AST definitions
 */

#ifndef CHASM_AST_H
#define CHASM_AST_H

#include "lexer.h"

typedef enum {
	AST_OPERATOR,
	AST_LITERAL,
	AST_IDENTIFIER,
} ExpressionNodeType;

typedef struct ASTExpressionNode {
	ExpressionNodeType kind;
	union {
    	struct {
      		const char* text;
      		size_t textLength;
    	} lexeme;
    	struct {
      		PunctuationKind opType;
      		struct ASTExpressionNode* leftChild;
      		struct ASTExpressionNode* rightChild;
    	} op;
  	} value;
  	size_t row, col;
} ASTExpressionNode;

ASTExpressionNode* newOperatorASTExpressionNode(
	PunctuationKind opType,
	ASTExpressionNode* lc,
	ASTExpressionNode* rc,
	size_t row,
	size_t col
);

ASTExpressionNode* newLiteralASTExpressionNode(
	const char* text,
	size_t len,
	size_t row,
	size_t col
);

ASTExpressionNode* newIdentifierASTExpressionNode(
	const char* text,
	size_t len,
	size_t row,
	size_t col
);

void freeASTExpressionNodeTree(ASTExpressionNode** head);
void printAST(ASTExpressionNode* head, int currentDepth);

#endif