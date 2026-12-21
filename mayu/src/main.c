#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "lexer.h"
#include "parser.h"
#include "ast.h"
#include "semantic.h"
#include <inttypes.h>

static char* read_source_file(const char* path, size_t* source_length) {
    FILE* file = fopen(path, "rb");

    if (file == NULL) {
        perror(path);
        return NULL;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        perror(path);
        fclose(file);
        return NULL;
    }

    long file_size = ftell(file);

    if (file_size < 0) {
        perror(path);
        fclose(file);
        return NULL;
    }

    if (fseek(file, 0, SEEK_SET) != 0) {
        perror(path);
        fclose(file);
        return NULL;
    }

    if ((uintmax_t)file_size > (uintmax_t)SIZE_MAX - 1) {
        fprintf(stderr, "Error: source file is too large.\n");
        fclose(file);
        return NULL;
    }

    size_t length = (size_t)file_size;
    char* source = malloc(length + 1);

    if (source == NULL) {
        fprintf(stderr, "Error: memory allocation failed.\n");
        fclose(file);
        return NULL;
    }

    size_t bytes_read = fread(source, 1, length, file);

    if (bytes_read != length) {
        if (ferror(file)) {
            perror(path);
        } else {
            fprintf(stderr, "Error: unexpected end of file.\n");
        }

        free(source);
        fclose(file);
        return NULL;
    }

    
    source[length] = '\0';

    if (fclose(file) != 0) {
        perror(path);
        free(source);
        return NULL;
    }

    *source_length = length;

    return source;
}

static const char* semantic_error_message(SemanticStatus status) {
    switch (status) {
        case SEMANTIC_ERROR_INTEGER_OUT_OF_RANGE:
            return "Integer literal is outside the int32 range.";

        case SEMANTIC_ERROR_ARITHMETIC_OVERFLOW:
            return "Arithmetic overflow.";

        case SEMANTIC_ERROR_DIVISION_BY_ZERO:
            return "Division by zero.";

        case SEMANTIC_ERROR_INVALID_AST:
            return "Invalid AST.";

        default:
            return "Unknown semantic error.";
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: mayuc <source-file>\n");
        return EXIT_FAILURE;
    }

    size_t source_length = 0;

    char* source = read_source_file(argv[1], &source_length);

    if (source == NULL) {
        return EXIT_FAILURE;
    }

    printf("Successfully read %zu bytes.\n", source_length);

    Lexer lexer;
    lexer_init(&lexer, source, source_length);

    Parser parser;
    parser_init(&parser, &lexer);

    AstNode* root = parser_parse(&parser);

    if (root == NULL) {
        free(source);
        return EXIT_FAILURE;
    }

    printf("Parsing successful!\n");

    SemanticResult result = semantic_analyze(root);

    if (result.status != SEMANTIC_SUCCESS) {
        fprintf(
            stderr,
            "Semantic error at line %zu, column %zu: %s\n",
            result.location.line,
            result.location.column,
            semantic_error_message(result.status)
        );

        ast_free(root);
        free(source);

        return EXIT_FAILURE;
    }

    printf("Semantic analysis successful!\n");
    printf("Result: %" PRId32 "\n", result.value);

    ast_free(root);
    free(source);

    return EXIT_SUCCESS;
}