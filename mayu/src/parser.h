#ifndef MAYU_PARSER_H
#define MAYU_PARSER_H

#include "lexer.h"
#include "ast.h"

typedef struct {
    Lexer* lexer;
    Token token;
} Parser;

void parser_init(Parser *parser, Lexer *lexer);

AstNode *parser_parse(Parser *parser);

#endif