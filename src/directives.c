/**
 * @file directives.c
 * @brief Function bodies for functions defined in directives.h
 */

#include <string.h>

#include "directives.h"
#include "lexer.h"
#include "errors.h"

#define HASH_DEF_IDENTIFIER_LENGTH 21

TokenVector checkUndefinedHash(TokenVector* tv, const char* filename) {
    TokenVector ntv = createTokenVector(INITIAL_TOKEN_CAP);
    unsigned short hashFlag = 0;

    Token current;
    for (size_t i = 0; i < tv->size; i++) {
        current = tv->data[i];
        if (!hashFlag && current.kind == PUNCTUATION && current.typeValue.pc == PC_HASHDIRECTIVE) {
            handleExit(UNDEFINED_HASH_ERROR, filename, current.row, current.col, 0, EMPTY_STR);
        } else if (hashFlag && current.kind == PUNCTUATION && current.typeValue.pc == PC_HASHDIRECTIVE) {
            current.typeValue.pc = PC_DIRECTIVE;
            pushTokenVector(&ntv, current);
        } else if (current.kind == PUNCTUATION && current.typeValue.pc == PC_DIRECTIVE) {
            if (tv->size > i + 3) {
                if (tv->data[i + 1].kind == PUNCTUATION &&
                    tv->data[i + 2].kind == IDENTIFIER &&
                    tv->data[i + 3].kind == PUNCTUATION) {
                    
                    if (tv->data[i + 1].typeValue.pc == PC_LPAREN &&
                        tv->data[i + 2].length == HASH_DEF_IDENTIFIER_LENGTH &&
                        memcmp(tv->data[i + 2].text, "hashForDoubleCaretDef", HASH_DEF_IDENTIFIER_LENGTH) == 0 &&
                        tv->data[i + 3].typeValue.pc == PC_RPAREN) {
                        
                        hashFlag = 1;
                    }
                }
            }

            pushTokenVector(&ntv, current);
        } else {
            pushTokenVector(&ntv, current);
        }
    }

    return ntv;
}