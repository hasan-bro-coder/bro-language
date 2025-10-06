#ifndef LEXER_H
#define LEXER_H

typedef struct
{
    int cap;
    int len;
    char *data;
} str;

str *cstr(int initial_cap);

void rstr(str *s);

void ach(str *s, char c);

void astr(str *s, const char *src);

typedef enum
{
    Expr,
    Logic,
    Cond,
    Int,
    Str,
    Bool,
    Null,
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

#define TOKENTYPE_COUNT 20
extern char *type_names[TOKENTYPE_COUNT];

#endif // LEXER_H
