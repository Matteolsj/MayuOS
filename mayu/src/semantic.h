#ifndef SEMANTIC_H
#define SEMANTIC_H

#include <stdint.h>
#include "ast.h"

typedef enum {
    SEMANTIC_SUCCESS,
    SEMANTIC_ERROR_INTEGER_OUT_OF_RANGE,
    SEMANTIC_ERROR_ARITHMETIC_OVERFLOW,
    SEMANTIC_ERROR_DIVISION_BY_ZERO,
    SEMANTIC_ERROR_INVALID_AST
} SemanticStatus;

typedef struct {
    SemanticStatus status;
    int32_t value;
    SourceLocation location;
} SemanticResult;

SemanticResult semantic_analyze(const AstNode* root);

#endif