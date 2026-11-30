#include <assert.h>
#include <stdio.h>

#include "ast.h"

static void test_ast_new_integer(void)
{
    AstNode* node = ast_new_integer(67);

    assert(node != NULL);
    assert(node->type == AST_INTEGER);
    assert(node->data.value == 67);

    ast_free(node);
}

static void test_ast_new_binary(void)
{
    AstNode* left = ast_new_integer(1);
    AstNode* right = ast_new_integer(2);

    assert(left != NULL);
    assert(right != NULL);

    AstNode* root = ast_new_binary(AST_OP_ADD, left, right);

    assert(root != NULL);
    assert(root->type == AST_BINARY);
    assert(root->data.binary.op == AST_OP_ADD);

    assert(root->data.binary.left == left);
    assert(root->data.binary.right == right);

    assert(root->data.binary.left->data.value == 1);
    assert(root->data.binary.right->data.value == 2);

    ast_free(root);
}

static void test_ast_free(void)
{
    AstNode* one = ast_new_integer(1);
    AstNode* two = ast_new_integer(2);
    AstNode* three = ast_new_integer(3);

    assert(one != NULL);
    assert(two != NULL);
    assert(three != NULL);

    AstNode* sum = ast_new_binary(AST_OP_ADD, one, two);
    assert(sum != NULL);

    AstNode* root = ast_new_binary(AST_OP_MULTIPLY, sum, three);
    assert(root != NULL);

    ast_free(root);
    ast_free(NULL);
}

static void test_ast_new_unary(void)
{
    AstNode* operand = ast_new_integer(42);

    assert(operand != NULL);

    AstNode* node = ast_new_unary(AST_UNARY_OP_NEGATE, operand);

    assert(node != NULL);
    assert(node->type == AST_UNARY);
    assert(node->data.unary.op == AST_UNARY_OP_NEGATE);
    assert(node->data.unary.operand == operand);
    assert(node->data.unary.operand->data.value == 42);

    ast_free(node);
}

static void test_ast_nested_unary(void)
{
    AstNode* left = ast_new_integer(1);
    AstNode* right = ast_new_integer(2);

    assert(left != NULL);
    assert(right != NULL);

    AstNode* binary = ast_new_binary(AST_OP_ADD, left, right);

    assert(binary != NULL);

    AstNode* unary = ast_new_unary(AST_UNARY_OP_NEGATE, binary);

    assert(unary != NULL);
    assert(unary->type == AST_UNARY);
    assert(unary->data.unary.op == AST_UNARY_OP_NEGATE);

    AstNode* operand = unary->data.unary.operand;

    assert(operand->type == AST_BINARY);
    assert(operand->data.binary.op == AST_OP_ADD);

    ast_free(unary);
}

void ast_tests_run(void)
{
    test_ast_new_integer();
    test_ast_new_binary();
    test_ast_free();
    test_ast_new_unary();
    test_ast_nested_unary();
}