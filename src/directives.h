/**
 * @file directives.h
 * @brief Holds directive checking definitions
 */

#ifndef CHASM_DIRECTIVES_H
#define CHASM_DIRECTIVES_H

#include "vector.h"

TokenVector checkUndefinedHash(TokenVector* tv, const char* filename);

#endif