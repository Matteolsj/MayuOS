#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <inttypes.h>

#include "parser.h"

static void expect_current_token(
    Parser* parser,
    TokenType expected_type,
    size_t expected_start,
    size_t expected_length,
    size_t expected_line,
    size_t expected_column
)
{
    assert(parser->token.type == expected_type);
    assert(parser->token.start == expected_start);
    assert(parser->token.length == expected_length);
    assert(parser->token.line == expected_line);
    assert(parser->token.column == expected_column);
}

static AstNode* parse_source(const char* source)
{
    Lexer lexer;
    lexer_init(&lexer, source, strlen(source));

    Parser parser;
    parser_init(&parser, &lexer);

    return parser_parse(&parser);
}

static void expect_integer(const AstNode* node, uintmax_t expected_value)
{
    assert(node != NULL);
    assert(node->type == AST_INTEGER);
    assert(node->data.value == expected_value);
}

static void expect_binary(const AstNode* node, AstOperator expected_op)
{
    assert(node != NULL);
    assert(node->type == AST_BINARY);
    assert(node->data.binary.op == expected_op);
    assert(node->data.binary.left != NULL);
    assert(node->data.binary.right != NULL);
}

static void expect_unary(const AstNode* node, AstUnaryOperator expected_op)
{
    assert(node != NULL);
    assert(node->type == AST_UNARY);
    assert(node->data.unary.op == expected_op);
    assert(node->data.unary.operand != NULL);
}

static void expect_parse_error(const char* source)
{
    fflush(stderr);

    int saved_stderr = dup(STDERR_FILENO);
    assert(saved_stderr != -1);

    int null_fd = open("/dev/null", O_WRONLY);
    assert(null_fd != -1);

    int result = dup2(null_fd, STDERR_FILENO);
    assert(result != -1);

    close(null_fd);

    AstNode* node = parse_source(source);
    assert(node == NULL);

    fflush(stderr);

    result = dup2(saved_stderr, STDERR_FILENO);
    assert(result != -1);

    close(saved_stderr);
}

static void expect_source_location(
    const AstNode* node,
    size_t expected_line,
    size_t expected_column
)
{
    assert(node != NULL);
    assert(node->location.line == expected_line);
    assert(node->location.column == expected_column);
}

static void test_parser_init_integer(void)
{
    const char source[] = "69";

    Lexer lexer;
    lexer_init(&lexer, source, sizeof(source) - 1);

    Parser parser;
    parser_init(&parser, &lexer);

    assert(parser.lexer == &lexer);

    expect_current_token(&parser, TOKEN_INTEGER, 0, 2, 1, 1);
}

static void test_parser_init_expression(void)
{
    const char source[] = "(1 + 2)";

    Lexer lexer;
    lexer_init(&lexer, source, sizeof(source) - 1);

    Parser parser;
    parser_init(&parser, &lexer);

    assert(parser.lexer == &lexer);

    expect_current_token(&parser, TOKEN_LEFT_PAREN, 0, 1, 1, 1);
}

static void test_parser_init_empty(void)
{
    const char source[] = "";

    Lexer lexer;
    lexer_init(&lexer, source, sizeof(source) - 1);

    Parser parser;
    parser_init(&parser, &lexer);

    assert(parser.lexer == &lexer);

    expect_current_token(&parser, TOKEN_EOF, 0, 0, 1, 1);
}

static void test_parse_integer(void)
{
    AstNode* root = parse_source("89");

    expect_integer(root, 89);

    ast_free(root);
}

static void test_parse_parenthesized_integer(void)
{
    AstNode* root = parse_source("(89)");

    expect_integer(root, 89);

    ast_free(root);
}

static void test_parse_nested_parentheses(void)
{
    AstNode* root = parse_source("((89))");

    expect_integer(root, 89);

    ast_free(root);
}

static void test_parse_addition(void)
{
    AstNode* root = parse_source("1 + 2");

    expect_binary(root, AST_OP_ADD);

    expect_integer(root->data.binary.left, 1);
    expect_integer(root->data.binary.right, 2);

    ast_free(root);
}

static void test_parse_subtraction(void)
{
    AstNode* root = parse_source("5 - 3");

    expect_binary(root, AST_OP_SUBTRACT);

    expect_integer(root->data.binary.left, 5);
    expect_integer(root->data.binary.right, 3);

    ast_free(root);
}

static void test_parse_multiplication(void)
{
    AstNode* root = parse_source("2 * 3");

    expect_binary(root, AST_OP_MULTIPLY);

    expect_integer(root->data.binary.left, 2);
    expect_integer(root->data.binary.right, 3);

    ast_free(root);
}

static void test_parse_division(void)
{
    AstNode* root = parse_source("8 / 2");

    expect_binary(root, AST_OP_DIVIDE);

    expect_integer(root->data.binary.left, 8);
    expect_integer(root->data.binary.right, 2);

    ast_free(root);
}

static void test_parse_unary_negation(void)
{
    AstNode* root = parse_source("-42");

    expect_unary(root, AST_UNARY_OP_NEGATE);
    expect_integer(root->data.unary.operand, 42);

    ast_free(root);
}

static void test_parse_unary_plus(void)
{
    AstNode* root = parse_source("+42");

    expect_unary(root, AST_UNARY_OP_PLUS);
    expect_integer(root->data.unary.operand, 42);

    ast_free(root);
}

static void test_parse_double_negation(void)
{
    AstNode* root = parse_source("--42");

    expect_unary(root, AST_UNARY_OP_NEGATE);

    AstNode* operand = root->data.unary.operand;

    expect_unary(operand, AST_UNARY_OP_NEGATE);
    expect_integer(operand->data.unary.operand, 42);

    ast_free(root);
}

static void test_parse_mixed_unary_operators(void)
{
    AstNode* root = parse_source("+-42");

    expect_unary(root, AST_UNARY_OP_PLUS);

    AstNode* operand = root->data.unary.operand;

    expect_unary(operand, AST_UNARY_OP_NEGATE);
    expect_integer(operand->data.unary.operand, 42);

    ast_free(root);
}

static void test_parse_parenthesized_unary(void)
{
    AstNode* root = parse_source("-(-5)");

    expect_unary(root, AST_UNARY_OP_NEGATE);

    AstNode* operand = root->data.unary.operand;

    expect_unary(operand, AST_UNARY_OP_NEGATE);
    expect_integer(operand->data.unary.operand, 5);

    ast_free(root);
}

static void test_parse_triple_negation(void)
{
    AstNode* root = parse_source("-(-(-5))");

    expect_unary(root, AST_UNARY_OP_NEGATE);

    AstNode* second = root->data.unary.operand;
    expect_unary(second, AST_UNARY_OP_NEGATE);

    AstNode* third = second->data.unary.operand;
    expect_unary(third, AST_UNARY_OP_NEGATE);

    expect_integer(third->data.unary.operand, 5);

    ast_free(root);
}

static void test_parse_unary_right_operand(void)
{
    AstNode* root = parse_source("2 * -3");

    expect_binary(root, AST_OP_MULTIPLY);

    expect_integer(root->data.binary.left, 2);

    AstNode* right = root->data.binary.right;

    expect_unary(right, AST_UNARY_OP_NEGATE);
    expect_integer(right->data.unary.operand, 3);

    ast_free(root);
}

static void test_parse_unary_left_operand(void)
{
    AstNode* root = parse_source("-2 * 3");

    expect_binary(root, AST_OP_MULTIPLY);

    AstNode* left = root->data.binary.left;

    expect_unary(left, AST_UNARY_OP_NEGATE);
    expect_integer(left->data.unary.operand, 2);

    expect_integer(root->data.binary.right, 3);

    ast_free(root);
}

static void test_parse_unary_with_addition(void)
{
    AstNode* root = parse_source("1 + -2");

    expect_binary(root, AST_OP_ADD);

    expect_integer(root->data.binary.left, 1);

    AstNode* right = root->data.binary.right;

    expect_unary(right, AST_UNARY_OP_NEGATE);
    expect_integer(right->data.unary.operand, 2);

    ast_free(root);
}

static void test_parse_unary_with_binary_operand(void)
{
    AstNode* root = parse_source("-(1 + 2)");

    expect_unary(root, AST_UNARY_OP_NEGATE);

    AstNode* operand = root->data.unary.operand;

    expect_binary(operand, AST_OP_ADD);

    expect_integer(operand->data.binary.left, 1);
    expect_integer(operand->data.binary.right, 2);

    ast_free(root);
}

static void test_parse_operator_precedence(void)
{
    AstNode* root = parse_source("1 + 2 * 3");

    expect_binary(root, AST_OP_ADD);

    expect_integer(root->data.binary.left, 1);

    AstNode* right = root->data.binary.right;

    expect_binary(right, AST_OP_MULTIPLY);

    expect_integer(right->data.binary.left, 2);
    expect_integer(right->data.binary.right, 3);

    ast_free(root);
}

static void test_parse_parentheses_override_precedence(void)
{
    AstNode* root = parse_source("(1 + 2) * 3");

    expect_binary(root, AST_OP_MULTIPLY);

    AstNode* left = root->data.binary.left;

    expect_binary(left, AST_OP_ADD);

    expect_integer(left->data.binary.left, 1);
    expect_integer(left->data.binary.right, 2);

    expect_integer(root->data.binary.right, 3);

    ast_free(root);
}

static void test_parse_nested_expression(void)
{
    AstNode* root = parse_source("(1 + (2 * 3))");

    expect_binary(root, AST_OP_ADD);

    expect_integer(root->data.binary.left, 1);

    AstNode* right = root->data.binary.right;

    expect_binary(right, AST_OP_MULTIPLY);

    expect_integer(right->data.binary.left, 2);
    expect_integer(right->data.binary.right, 3);

    ast_free(root);
}

static void test_parse_left_associative_subtraction(void)
{
    AstNode* root = parse_source("10 - 3 - 2");

    expect_binary(root, AST_OP_SUBTRACT);

    AstNode* left = root->data.binary.left;

    expect_binary(left, AST_OP_SUBTRACT);

    expect_integer(left->data.binary.left, 10);
    expect_integer(left->data.binary.right, 3);

    expect_integer(root->data.binary.right, 2);

    ast_free(root);
}

static void test_parse_left_associative_division(void)
{
    AstNode* root = parse_source("20 / 5 / 2");

    expect_binary(root, AST_OP_DIVIDE);

    AstNode* left = root->data.binary.left;

    expect_binary(left, AST_OP_DIVIDE);

    expect_integer(left->data.binary.left, 20);
    expect_integer(left->data.binary.right, 5);

    expect_integer(root->data.binary.right, 2);

    ast_free(root);
}

static void test_parse_int_max(void)
{
    char source[64];

    snprintf(source, sizeof(source), "%d", INT_MAX);

    AstNode* root = parse_source(source);

    expect_integer(root, INT_MAX);

    ast_free(root);
}

static void test_parse_above_int_max(void)
{
    uintmax_t value = (uintmax_t)INT_MAX + 1;

    char source[64];

    snprintf(source, sizeof(source), "%" PRIuMAX, value);

    AstNode* root = parse_source(source);

    expect_integer(root, value);

    ast_free(root);
}

static void test_parse_int_min(void)
{
    uintmax_t magnitude = (uintmax_t)(-(INT_MIN + 1)) + 1;

    char source[64];

    snprintf(source, sizeof(source), "-%" PRIuMAX, magnitude);

    AstNode* root = parse_source(source);

    assert(root != NULL);
    assert(root->type == AST_UNARY);
    assert(root->data.unary.op == AST_UNARY_OP_NEGATE);

    expect_integer(root->data.unary.operand, magnitude);

    ast_free(root);
}

static void test_parse_uintmax_max(void)
{
    char source[sizeof(uintmax_t) * CHAR_BIT + 1];

    snprintf(source, sizeof(source), "%" PRIuMAX, UINTMAX_MAX);

    AstNode* root = parse_source(source);

    expect_integer(root, UINTMAX_MAX);

    ast_free(root);
}

static void test_parse_uintmax_overflow(void)
{
    char source[sizeof(uintmax_t) * CHAR_BIT + 2];

    snprintf(source, sizeof(source), "%" PRIuMAX "0", UINTMAX_MAX);

    expect_parse_error(source);
}

static void test_parse_empty_source(void)
{
    expect_parse_error("");
}

static void test_parse_empty_parentheses(void)
{
    expect_parse_error("(())");
}

static void test_parse_missing_right_parenthesis(void)
{
    expect_parse_error("(1 + 2");
}

static void test_parse_unexpected_extra_integer(void)
{
    expect_parse_error("1 2");
}

static void test_parse_unexpected_operator(void)
{
    expect_parse_error("1 + * 2");
}

static void test_parse_missing_operand(void)
{
    expect_parse_error("1 +");
}

static void test_parse_missing_unary_minus_operand(void)
{
    expect_parse_error("-");
}

static void test_parse_missing_unary_plus_operand(void)
{
    expect_parse_error("+");
}

static void test_parse_missing_unary_operand_after_multiplication(void)
{
    expect_parse_error("1 * -");
}

static void test_parse_missing_unary_operand_after_division(void)
{
    expect_parse_error("1 / +");
}

static void test_parse_source_locations(void)
{
    AstNode* root = parse_source("10 * 20 / 5 + 3 - 1");

    expect_binary(root, AST_OP_SUBTRACT);
    expect_source_location(root, 1, 17);

    AstNode* addition = root->data.binary.left;

    expect_binary(addition, AST_OP_ADD);
    expect_source_location(addition, 1, 13);

    AstNode* division = addition->data.binary.left;

    expect_binary(division, AST_OP_DIVIDE);
    expect_source_location(division, 1, 9);

    AstNode* multiplication = division->data.binary.left;

    expect_binary(multiplication, AST_OP_MULTIPLY);
    expect_source_location(multiplication, 1, 4);

    expect_integer(multiplication->data.binary.left, 10);
    expect_source_location(multiplication->data.binary.left, 1, 1);

    expect_integer(multiplication->data.binary.right, 20);
    expect_source_location(multiplication->data.binary.right, 1, 6);

    expect_integer(division->data.binary.right, 5);
    expect_source_location(division->data.binary.right, 1, 11);

    expect_integer(addition->data.binary.right, 3);
    expect_source_location(addition->data.binary.right, 1, 15);

    expect_integer(root->data.binary.right, 1);
    expect_source_location(root->data.binary.right, 1, 19);

    ast_free(root);
}

static void test_parse_unary_source_location(void)
{
    AstNode* root = parse_source("\n  -42");

    expect_unary(root, AST_UNARY_OP_NEGATE);
    expect_source_location(root, 2, 3);

    AstNode* operand = root->data.unary.operand;

    expect_integer(operand, 42);
    expect_source_location(operand, 2, 4);

    ast_free(root);
}

void parser_tests_run(void)
{
    test_parser_init_integer();
    test_parser_init_expression();
    test_parser_init_empty();
    test_parse_integer();
    test_parse_parenthesized_integer();
    test_parse_nested_parentheses();
    test_parse_addition();
    test_parse_subtraction();
    test_parse_multiplication();
    test_parse_division();
    test_parse_unary_negation();
    test_parse_unary_plus();
    test_parse_double_negation();
    test_parse_mixed_unary_operators();
    test_parse_parenthesized_unary();
    test_parse_triple_negation();
    test_parse_unary_right_operand();
    test_parse_unary_left_operand();
    test_parse_unary_with_addition();
    test_parse_unary_with_binary_operand();
    test_parse_operator_precedence();
    test_parse_parentheses_override_precedence();
    test_parse_nested_expression();
    test_parse_left_associative_subtraction();
    test_parse_left_associative_division();
    test_parse_int_max();
    test_parse_above_int_max();
    test_parse_int_min();
    test_parse_uintmax_max();
    test_parse_uintmax_overflow();
    test_parse_empty_source();
    test_parse_empty_parentheses();
    test_parse_missing_right_parenthesis();
    test_parse_unexpected_extra_integer();
    test_parse_unexpected_operator();
    test_parse_missing_operand();
    test_parse_missing_unary_minus_operand();
    test_parse_missing_unary_plus_operand();
    test_parse_missing_unary_operand_after_multiplication();
    test_parse_missing_unary_operand_after_division();
    test_parse_source_locations();
    test_parse_unary_source_location();
}