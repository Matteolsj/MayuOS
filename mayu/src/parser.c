#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include "parser.h"

static SourceLocation source_location_from_token(Token token) {
    SourceLocation location;
    location.line = token.line;
    location.column = token.column;
    return location;
}

static void parser_advance(Parser* parser) {
    parser->token = lexer_next_token(parser->lexer);
}

void parser_init(Parser* parser, Lexer* lexer) {
    parser->lexer = lexer;
    parser_advance(parser);
}

static bool parser_match(Parser* parser, TokenType type) {
    if (parser->token.type == type) {
        parser_advance(parser);
        return true;
    } else {
        return false;
    }
}

static bool parser_consume(Parser* parser, TokenType type) {
    if (parser_match(parser, type)) {
        return true;
    }

    fprintf(stderr,
        "Syntax error at line %zu, column %zu: expected %s, got %s.\n",
        parser->token.line,
        parser->token.column,
        token_type_name(type),
        token_type_name(parser->token.type)
    );

    return false;
}

static AstNode* parse_expression(Parser* parser);

static AstNode* parse_primary(Parser* parser) {
    Token token = parser->token;

    SourceLocation location = source_location_from_token(token);

    if (token.type == TOKEN_INTEGER) {
        uintmax_t value = 0;

        for (size_t i = 0; i < token.length; i++) {
            char c = parser->lexer->source[token.start + i];

            uintmax_t digit = c - '0';

            if (value > (UINTMAX_MAX - digit) / 10) {
                fprintf(stderr,
                    "Integer literal exceeds maximum supported magnitude at line %zu, column %zu.\n",
                    token.line,
                    token.column + i
                );
                return NULL;
            }

            value = value * 10 + digit;
        }

        AstNode* node = ast_new_integer(value, location);

        if (node == NULL) {
            fprintf(stderr,
                "Memory allocation failed at line %zu, column %zu.\n",
                token.line,
                token.column
            );
            return NULL;
        }

        parser_advance(parser);

        return node;
    } else if (token.type == TOKEN_LEFT_PAREN) {
        parser_advance(parser);

        AstNode* expression = parse_expression(parser);

        if (expression == NULL) {
            return NULL;
        }

        if (!parser_consume(parser, TOKEN_RIGHT_PAREN)) {
            ast_free(expression);
            return NULL;
        }

        return expression;
    } else {
        fprintf(stderr,
        "Syntax error at line %zu, column %zu:\n Expected an expression (integer or '('), got %s.\n",
            token.line,
            token.column,
            token_type_name(token.type)
        );
        return NULL;
    }
}

static AstNode* parse_unary(Parser* parser) {
    Token token = parser->token;

    SourceLocation location = source_location_from_token(token);

    if ((token.type != TOKEN_PLUS) && (token.type != TOKEN_MINUS)) {
        return parse_primary(parser);
    }

    parser_advance(parser);

    AstNode* operand = parse_unary(parser);

    if (operand == NULL) {
        return NULL;
    }

    AstUnaryOperator op;

    if (token.type == TOKEN_PLUS) {
        op = AST_UNARY_OP_PLUS;
    } else {
        op = AST_UNARY_OP_NEGATE;
    }

    AstNode* node = ast_new_unary(op, operand, location);

    if (node == NULL) {
        fprintf(stderr,
            "Memory allocation failed at line %zu, column %zu.\n",
            token.line,
            token.column
        );
        ast_free(operand);
        return NULL;
    }

    return node;
}

static AstNode* parse_term(Parser* parser) {
    AstNode* left = parse_unary(parser);

    if (left == NULL) {
        return NULL;
    }

    while (parser->token.type == TOKEN_SLASH || parser->token.type == TOKEN_STAR) {
        Token operator_token = parser->token;
        TokenType type = operator_token.type;

        SourceLocation location = source_location_from_token(operator_token);

        parser_advance(parser);
        AstNode* right = parse_unary(parser);

        if (right == NULL) {
            ast_free(left);
            return NULL;
        }

        AstOperator op;

        if (type == TOKEN_STAR) {
            op = AST_OP_MULTIPLY;
        } else {
            op = AST_OP_DIVIDE;
        }

        AstNode* binary = ast_new_binary(op, left, right, location);

        if (binary == NULL) {
            ast_free(left);
            ast_free(right);
            
            fprintf(stderr,
                "Memory allocation failed at line %zu, column %zu.\n",
                operator_token.line,
                operator_token.column
            );

            return NULL;
        }

        left = binary;
    }

    return left;
}

static AstNode* parse_expression(Parser* parser) {
    AstNode* left = parse_term(parser);

    if (left == NULL) {
        return NULL;
    }

    while (parser->token.type == TOKEN_PLUS || parser->token.type == TOKEN_MINUS) {
        Token operator_token = parser->token;
        TokenType type = operator_token.type;

        SourceLocation location = source_location_from_token(parser->token);

        parser_advance(parser);
        AstNode* right = parse_term(parser);

        if (right == NULL) {
            ast_free(left);
            return NULL;
        }

        AstOperator op;

        if (type == TOKEN_PLUS) {
            op = AST_OP_ADD;
        } else {
            op = AST_OP_SUBTRACT;
        }

        AstNode* binary = ast_new_binary(op, left, right, location);

        if (binary == NULL) {
            ast_free(left);
            ast_free(right);
            
            fprintf(stderr,
                "Memory allocation failed at line %zu, column %zu.\n",
                operator_token.line,
                operator_token.column
            );

            return NULL;
        }

        left = binary;
    }

    return left;
}

AstNode* parser_parse(Parser* parser) {
    AstNode* root = parse_expression(parser);

    if (root == NULL) {
        return NULL;
    }

    if (parser->token.type != TOKEN_EOF) {
        fprintf(stderr,
            "Syntax error at line %zu, column %zu: unexpected token %s.\n",
            parser->token.line,
            parser->token.column,
            token_type_name(parser->token.type)
        );

        ast_free(root);
        return NULL;
    }

    return root;
}