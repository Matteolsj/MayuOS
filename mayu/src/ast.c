#include <stdlib.h>
#include "ast.h"

AstNode* ast_new_integer(uintmax_t value, SourceLocation location) {
    AstNode* node = malloc(sizeof(AstNode));
    
    if (node == NULL) {
        return NULL;
    }

    node->type = AST_INTEGER;
    node->location = location;
    node->data.value = value;

    return node;
}

AstNode* ast_new_binary(AstOperator op, AstNode* left, AstNode* right, SourceLocation location) {
    AstNode* node = malloc(sizeof(AstNode));

    if (node == NULL) {
        return NULL;
    }

    node->type = AST_BINARY;
    node->location = location;
    node->data.binary.op = op;
    node->data.binary.left = left;
    node->data.binary.right = right;

    return node;
}

AstNode* ast_new_unary(AstUnaryOperator op, AstNode* operand, SourceLocation location) {
    AstNode* node = malloc(sizeof(AstNode));

    if (node == NULL) {
        return NULL;
    }

    node->type = AST_UNARY;
    node->location = location;
    node->data.unary.op = op;
    node->data.unary.operand = operand;

    return node;
}

void ast_free(AstNode* node) {
    if (node == NULL) {
        return;
    }

    if (node->type == AST_BINARY) {
        ast_free(node->data.binary.left);
        ast_free(node->data.binary.right);
    } else if (node->type == AST_UNARY) {
        ast_free(node->data.unary.operand);
    }

    free(node);
}