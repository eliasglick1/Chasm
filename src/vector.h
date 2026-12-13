/**
 * @file vector.h
 * @brief Header file containing vector definitions
 */

#ifndef CHASM_VECTOR_H
#define CHASM_VECTOR_H

#include "lexer.h"

typedef struct {
    Token* data;
    size_t size;
    size_t capacity;
} TokenVector;

TokenVector createTokenVector(size_t initialCap);
void pushTokenVector(TokenVector* tv, Token t);
void freeTokenVector(TokenVector* tv);

#endif