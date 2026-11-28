#include <stdlib.h>
#include "ast.h"

AstNode* ast_new_integer(int value) {
    AstNode* node = malloc(sizeof(AstNode));
    
    if (node == NULL) {
        return NULL;
    }

    node->type = AST_INTEGER;
    node->data.value = value;

    return node;
}

AstNode *ast_new_binary(AstOperator op, AstNode* left, AstNode* right){
    AstNode* node = malloc(sizeof(AstNode));

    if (node == NULL) {
        return NULL;
    }

    node->type = AST_BINARY;
    node->data.binary.op = op;
    node->data.binary.left = left;
    node->data.binary.right = right;

    return node;
}

void ast_free(AstNode* node){
    if (node == NULL) {
        return;
    }

    if (node->type == AST_BINARY) {
        ast_free(node->data.binary.left);
        ast_free(node->data.binary.right);
    }

    free(node);
}