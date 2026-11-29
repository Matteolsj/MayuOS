#ifndef AST_H
#define AST_H

typedef enum {
    AST_INTEGER,
    AST_BINARY
} AstNodeType;

typedef enum {
    AST_OP_ADD,
    AST_OP_SUBTRACT,
    AST_OP_MULTIPLY,
    AST_OP_DIVIDE
} AstOperator;

typedef struct AstNode AstNode;

struct AstNode {
    AstNodeType type;

    union {
        int value;

        struct {
            AstOperator op;
            AstNode* left;
            AstNode* right;
        } binary;

    } data;
};

AstNode *ast_new_integer(int value);

AstNode *ast_new_binary(AstOperator op, AstNode* left, AstNode* right);

void ast_free(AstNode *node);

#endif