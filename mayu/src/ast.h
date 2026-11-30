#ifndef AST_H
#define AST_H

#include <stdint.h>

typedef enum {
    AST_INTEGER,
    AST_BINARY,
    AST_UNARY
} AstNodeType;

typedef enum {
    AST_OP_ADD,
    AST_OP_SUBTRACT,
    AST_OP_MULTIPLY,
    AST_OP_DIVIDE
} AstOperator;

typedef enum {
    AST_UNARY_OP_PLUS,
    AST_UNARY_OP_NEGATE
} AstUnaryOperator;

typedef struct AstNode AstNode;

struct AstNode {
    AstNodeType type;

    union {
        uintmax_t value;

        struct {
            AstOperator op;
            AstNode* left;
            AstNode* right;
        } binary;

        struct {
            AstUnaryOperator op;
            AstNode* operand;
        } unary;

    } data;
};

AstNode* ast_new_integer(uintmax_t value);

AstNode* ast_new_binary(AstOperator op, AstNode* left, AstNode* right);

AstNode* ast_new_unary(AstUnaryOperator op, AstNode* operand);

void ast_free(AstNode* node);

#endif