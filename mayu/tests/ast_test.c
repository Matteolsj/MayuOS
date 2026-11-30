
#include <assert.h>
#include <stddef.h>

#include "ast.h"

static SourceLocation make_source_location(size_t line, size_t column) {
    SourceLocation location;
    location.line = line;
    location.column = column;
    return location;
}

static void test_ast_new_integer(void) {
    SourceLocation location = make_source_location(1, 1);

    AstNode* node = ast_new_integer(67, location);

    assert(node != NULL);
    assert(node->type == AST_INTEGER);
    assert(node->data.value == 67);

    assert(node->location.line == 1);
    assert(node->location.column == 1);

    ast_free(node);
}

static void test_ast_new_binary(void) {
    SourceLocation left_location = make_source_location(1, 1);
    SourceLocation operator_location = make_source_location(1, 4);
    SourceLocation right_location = make_source_location(1, 6);

    AstNode* left = ast_new_integer(1, left_location);
    AstNode* right = ast_new_integer(2, right_location);

    assert(left != NULL);
    assert(right != NULL);

    AstNode* root = ast_new_binary(
        AST_OP_ADD,
        left,
        right,
        operator_location
    );

    assert(root != NULL);
    assert(root->type == AST_BINARY);
    assert(root->data.binary.op == AST_OP_ADD);

    assert(root->data.binary.left == left);
    assert(root->data.binary.right == right);

    assert(root->data.binary.left->data.value == 1);
    assert(root->data.binary.right->data.value == 2);

    assert(root->location.line == 1);
    assert(root->location.column == 4);

    assert(left->location.line == 1);
    assert(left->location.column == 1);

    assert(right->location.line == 1);
    assert(right->location.column == 6);

    ast_free(root);
}

static void test_ast_free(void) {
    SourceLocation one_location = make_source_location(1, 1);
    SourceLocation two_location = make_source_location(1, 5);
    SourceLocation sum_location = make_source_location(1, 3);
    SourceLocation three_location = make_source_location(1, 9);
    SourceLocation root_location = make_source_location(1, 7);

    AstNode* one = ast_new_integer(1, one_location);
    AstNode* two = ast_new_integer(2, two_location);
    AstNode* three = ast_new_integer(3, three_location);

    assert(one != NULL);
    assert(two != NULL);
    assert(three != NULL);

    AstNode* sum = ast_new_binary(
        AST_OP_ADD,
        one,
        two,
        sum_location
    );

    assert(sum != NULL);

    AstNode* root = ast_new_binary(
        AST_OP_MULTIPLY,
        sum,
        three,
        root_location
    );

    assert(root != NULL);

    ast_free(root);
    ast_free(NULL);
}

static void test_ast_new_unary(void) {
    SourceLocation operand_location = make_source_location(1, 2);
    SourceLocation operator_location = make_source_location(1, 1);

    AstNode* operand = ast_new_integer(42, operand_location);

    assert(operand != NULL);

    AstNode* node = ast_new_unary(
        AST_UNARY_OP_NEGATE,
        operand,
        operator_location
    );

    assert(node != NULL);
    assert(node->type == AST_UNARY);
    assert(node->data.unary.op == AST_UNARY_OP_NEGATE);
    assert(node->data.unary.operand == operand);
    assert(node->data.unary.operand->data.value == 42);

    assert(node->location.line == 1);
    assert(node->location.column == 1);

    assert(operand->location.line == 1);
    assert(operand->location.column == 2);

    ast_free(node);
}

static void test_ast_nested_unary(void) {
    SourceLocation left_location = make_source_location(1, 3);
    SourceLocation right_location = make_source_location(1, 7);
    SourceLocation binary_location = make_source_location(1, 5);
    SourceLocation unary_location = make_source_location(1, 1);

    AstNode* left = ast_new_integer(1, left_location);
    AstNode* right = ast_new_integer(2, right_location);

    assert(left != NULL);
    assert(right != NULL);

    AstNode* binary = ast_new_binary(
        AST_OP_ADD,
        left,
        right,
        binary_location
    );

    assert(binary != NULL);

    AstNode* unary = ast_new_unary(
        AST_UNARY_OP_NEGATE,
        binary,
        unary_location
    );

    assert(unary != NULL);
    assert(unary->type == AST_UNARY);
    assert(unary->data.unary.op == AST_UNARY_OP_NEGATE);

    assert(unary->location.line == 1);
    assert(unary->location.column == 1);

    AstNode* operand = unary->data.unary.operand;

    assert(operand->type == AST_BINARY);
    assert(operand->data.binary.op == AST_OP_ADD);

    assert(operand->location.line == 1);
    assert(operand->location.column == 5);

    ast_free(unary);
}

void ast_tests_run(void) {
    test_ast_new_integer();
    test_ast_new_binary();
    test_ast_free();
    test_ast_new_unary();
    test_ast_nested_unary();
}