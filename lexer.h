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
    Ident,
    KeyWord,
    Comma,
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

const char *type_names[17] = {
    "Expr",
    "Logic",
    "Cond",
    "Int",
    "Str",
    "Ident",
    "KeyWord",
    "Comma",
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
