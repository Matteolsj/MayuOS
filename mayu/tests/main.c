#include <stdio.h>

void token_tests_run(void);
void lexer_tests_run(void);
void ast_tests_run(void);
void parser_tests_run(void);
void semantic_tests_run(void);

int main(void)
{
    printf("\nRunning token tests...\n");
    token_tests_run();

    printf("\nRunning lexer tests...\n");
    lexer_tests_run();

    printf("\nRunning AST tests...\n");
    ast_tests_run();

    printf("\nRunning parser tests...\n");
    parser_tests_run();

    printf("\nRunning semantic tests...\n");
    semantic_tests_run();

    printf("\nAll Mayu tests passed!\n");

    return 0;
}