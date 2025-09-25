#ifndef LEXER_H
#define LEXER_H

#include "help.h" // for str type and Token definition
typedef enum
{
    Expr,
    Logic,
    Cond,
    Int,
    Str,
    Bool,
    Ident,
    KeyWord,
    Comma,
    Equal,
    Colon,
    LParen,
    RParen,
    LBracket,
    RBracket,
    LBrace,
    RBrace,
    Line, // NEW
    Eof
} TokenType;

typedef struct
{
    TokenType type;
    char *data; // owned
} Token;

Token **Lexer(str *data, int *tknlen);
void parr(Token **arr, int n);
void print_token(TokenType tk);

#define TOKENTYPE_COUNT 19
static const char *type_names[TOKENTYPE_COUNT] = {
    "Expr",
    "Logic",
    "Cond",
    "Int",
    "Str",
    "Bool",
    "Ident",
    "KeyWord",
    "Comma",
    "Equal",
    "Colon",
    "LParen",
    "RParen",
    "LBracket",
    "RBracket",
    "LBrace",
    "RBrace",
    "Line",
    "Eof"};

#endif // LEXER_H
