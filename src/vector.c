#include <stdio.h>
#include <stdlib.h>

#include "vector.h"
#include "errors.h"

TokenVector createTokenVector(size_t initialCap) {
    TokenVector tv;
    tv.data = malloc(initialCap * sizeof(Token));

    if (!tv.data) handleExit(MEM_ERROR, EMPTY_STR, NO_ROWCOL_GIVEN, 0, EMPTY_STR);

    tv.size = 0;
    tv.capacity = initialCap;
    return tv;
}

void pushTokenVector(TokenVector* tv, Token t) {
    if (tv->size >= tv->capacity) {
        tv->capacity = (tv->capacity == 0) ? 2 : tv->capacity * 2;
        tv->data = realloc(tv->data, tv->capacity * sizeof(Token));
        if (!tv->data) handleExit(MEM_ERROR, EMPTY_STR, NO_ROWCOL_GIVEN, 0, EMPTY_STR);
    }

    tv->data[tv->size++] = t;
    return;
}

void freeTokenVector(TokenVector* tv) {
    free(tv->data);
    tv->data = NULL;
    tv->size = 0;
    tv->capacity = 0;
    return;
}