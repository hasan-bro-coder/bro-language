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

void free_lexer(Token **tokens, int len);
Token **Lexer(char *data, int len, int *tknlen);
void parr(Token **arr, int n);
void print_token(TokenType tk);

#define TOKENTYPE_COUNT 19
extern char *type_names[TOKENTYPE_COUNT];

#endif // LEXER_H
