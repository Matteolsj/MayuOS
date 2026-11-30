#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "semantic.h"
#include "parser.h"

static SemanticResult analyze_source(const char* source)
{
    Lexer lexer;
    lexer_init(&lexer, source, strlen(source));

    Parser parser;
    parser_init(&parser, &lexer);

    AstNode* root = parser_parse(&parser);
    assert(root != NULL);

    SemanticResult result = semantic_analyze(root);
    ast_free(root);
    return result;
}

static void expect_success(const char* source, int32_t expected_value)
{
    SemanticResult result = analyze_source(source);
    assert(result.status == SEMANTIC_SUCCESS);
    assert(result.value == expected_value);
}

static void expect_error(const char* source, SemanticStatus expected_status)
{
    SemanticResult result = analyze_source(source);
    assert(result.status == expected_status);
}

static void test_valid_values_and_arithmetic(void)
{
    expect_success("0", 0);
    expect_success("2147483647", INT32_MAX);
    expect_success("-2147483648", INT32_MIN);
    expect_success("+42", 42);
    expect_success("1 + 2 * 3", 7);
    expect_success("(1 + 2) * 3", 9);
    expect_success("-7 / 2", -3);
}

static void test_literal_range(void)
{
    expect_error("2147483648", SEMANTIC_ERROR_INTEGER_OUT_OF_RANGE);
    expect_error("-2147483649", SEMANTIC_ERROR_INTEGER_OUT_OF_RANGE);
}

static void test_checked_arithmetic(void)
{
    expect_error("2147483647 + 1", SEMANTIC_ERROR_ARITHMETIC_OVERFLOW);
    expect_error("-2147483648 - 1", SEMANTIC_ERROR_ARITHMETIC_OVERFLOW);
    expect_error("1073741824 * 2", SEMANTIC_ERROR_ARITHMETIC_OVERFLOW);
    expect_error("-(-2147483648)", SEMANTIC_ERROR_ARITHMETIC_OVERFLOW);
    expect_error("1 / 0", SEMANTIC_ERROR_DIVISION_BY_ZERO);
    expect_error("-2147483648 / -1", SEMANTIC_ERROR_ARITHMETIC_OVERFLOW);
}

static void test_error_location(void)
{
    SemanticResult result = analyze_source("1 +\n  2147483647");

    assert(result.status == SEMANTIC_ERROR_ARITHMETIC_OVERFLOW);
    assert(result.location.line == 1);
    assert(result.location.column == 3);
}

static void test_literal_error_location(void)
{
    SemanticResult result = analyze_source("\n  2147483648");

    assert(result.status == SEMANTIC_ERROR_INTEGER_OUT_OF_RANGE);
    assert(result.location.line == 2);
    assert(result.location.column == 3);
}

static void test_invalid_null_ast(void)
{
    SemanticResult result = semantic_analyze(NULL);
    assert(result.status == SEMANTIC_ERROR_INVALID_AST);
}

void semantic_tests_run(void)
{
    test_valid_values_and_arithmetic();
    test_literal_range();
    test_checked_arithmetic();
    test_error_location();
    test_literal_error_location();
    test_invalid_null_ast();
}