#include "lexer.h"
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <ctype.h>
#include <string.h>

str *cstr(int initial_cap)
{
    str *s = (str *)malloc(sizeof(str));
    s->cap = initial_cap;
    s->len = 0;
    s->data = (char *)malloc(initial_cap * sizeof(char));
    s->data[0] = '\0';
    return s;
}

void rstr(str *s)
{
    if (s)
    {
        free(s->data);
        free(s);
    }
}

void ach(str *s, char c)
{
    if (s->len + 1 >= s->cap)
    {
        s->cap *= 2;
        s->data = (char *)realloc(s->data, s->cap * sizeof(char));
    }
    s->data[s->len] = c;
    s->len++;
    s->data[s->len] = '\0';
}

void astr(str *s, const char *src)
{
    int src_len = strlen(src);
    while (s->len + src_len + 1 > s->cap)
    {
        s->cap *= 2;
        s->data = (char *)realloc(s->data, s->cap * sizeof(char));
    }
    strcpy(s->data + s->len, src);
    s->len += src_len;
}

char *type_names[TOKENTYPE_COUNT] = {
    "Expr",
    "Logic",
    "Cond",
    "Int",
    "Str",
    "Bool",
    "Null",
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

const char *KeyWords[] = {"if", "else", "elif", "loop", "func", "var", "set", "end", "return", "break"};
const int KeyWordsCount = sizeof(KeyWords) / sizeof(KeyWords[0]);

Token *make_token(TokenType type, const char *data)
{
    Token *s = (Token *)malloc(sizeof(Token));
    if (!s)
    {
        fprintf(stderr, "Out of memory allocating Token\n");
        exit(EXIT_FAILURE);
    }
    s->type = type;
    s->data = strdup(data ? data : "");
    if (!s->data)
    {
        fprintf(stderr, "Out of memory duplicating token data\n");
        exit(EXIT_FAILURE);
    }
    return s;
}

void parr(Token **arr, int n)
{
    printf("\n");
    for (int i = 0; i < n; ++i)
    {
        if (arr[i] && arr[i]->data)
        {
            printf("%-10s %s\n", type_names[arr[i]->type], arr[i]->data);
        }
    }
}

int is_keyword(const char *word)
{
    for (int i = 0; i < KeyWordsCount; i++)
    {
        if (strcmp(KeyWords[i], word) == 0)
        {
            return 1;
        }
    }
    return 0;
}

void free_lexer(Token **tokens, int len)
{
    for (int i = 0; i < len; i++)
    {
        if (tokens[i])
        {
            free(tokens[i]->data);
            free(tokens[i]);
        }
    }
    free(tokens);
}
static void push_token(Token ***arr_ptr, int *len_ptr, int *cap_ptr, Token *tk)
{
    if (*len_ptr >= *cap_ptr)
    {
        int newcap = (*cap_ptr) * 2;
        Token **tmp = (Token **)realloc(*arr_ptr, newcap * sizeof(Token *));
        if (!tmp)
        {
            fprintf(stderr, "Out of memory reallocating token array\n");
            exit(EXIT_FAILURE);
        }
        *arr_ptr = tmp;
        *cap_ptr = newcap;
    }
    (*arr_ptr)[(*len_ptr)++] = tk;
}

void print_token(TokenType tk)
{
    printf("%s\n", type_names[tk]);
}

Token **Lexer(char *data, int len, int *tknlen)
{
    int capacity = 32;
    Token **tkn = (Token **)malloc(capacity * sizeof(Token *));
    if (!tkn)
    {
        fprintf(stderr, "Out of memory allocating token array\n");
        exit(EXIT_FAILURE);
    }
    *tknlen = 0;
    int code_on_line = 0;
    for (int i = 0; i < len; i++)
    {
        char c = data[i];
        if (c == '\n')
        {
            if (code_on_line)
            {
                push_token(&tkn, tknlen, &capacity, make_token(Line, "\n"));
                code_on_line = 0;
            }
            continue;
        }
        if (c == ' ' || c == '\t' || c == '\r')
            continue;
        code_on_line = 1;

        switch (c)
        {
        case '+':
            push_token(&tkn, tknlen, &capacity, make_token(Expr, "+"));
            break;
        case '-':
            if (i + 1 < len && isdigit((unsigned char)data[i + 1]))
            {
                str *num = cstr(16);
                ach(num, c);
                int has_decimal = 0;
                while (i + 1 < len && (isdigit((unsigned char)data[i + 1]) || (!has_decimal && data[i + 1] == '.')))
                {
                    i++;
                    if (data[i] == '.')
                        has_decimal = 1;
                    ach(num, data[i]);
                }
                push_token(&tkn, tknlen, &capacity, make_token(Int, num->data));
                rstr(num);
                break;
            }
            else
            {
                push_token(&tkn, tknlen, &capacity, make_token(Expr, "-"));
            }
            break;
        case '*':
            push_token(&tkn, tknlen, &capacity, make_token(Expr, "*"));
            break;
        case '/':
            push_token(&tkn, tknlen, &capacity, make_token(Expr, "/"));
            break;
        case '%':
            push_token(&tkn, tknlen, &capacity, make_token(Expr, "%"));
            break;
        case ',':
            push_token(&tkn, tknlen, &capacity, make_token(Comma, ","));
            break;
        case ':':
            push_token(&tkn, tknlen, &capacity, make_token(Colon, ":"));
            break;
        case '(':
            push_token(&tkn, tknlen, &capacity, make_token(LParen, "("));
            break;
        case ')':
            push_token(&tkn, tknlen, &capacity, make_token(RParen, ")"));
            break;
        case '[':
            push_token(&tkn, tknlen, &capacity, make_token(LBracket, "["));
            break;
        case ']':
            push_token(&tkn, tknlen, &capacity, make_token(RBracket, "]"));
            break;
        case '{':
            push_token(&tkn, tknlen, &capacity, make_token(LBrace, "{"));
            break;
        case '}':
            push_token(&tkn, tknlen, &capacity, make_token(RBrace, "}"));
            break;
        case '&':
            push_token(&tkn, tknlen, &capacity, make_token(Cond, "&"));
            break;
        case '|':
            push_token(&tkn, tknlen, &capacity, make_token(Cond, "|"));
            break;
        case '#':
            while (i < len && data[i] != '\n')
                i++;
            code_on_line = 0;
            break;
        case '>':
            if (i + 1 < len && data[i + 1] == '=')
            {
                push_token(&tkn, tknlen, &capacity, make_token(Logic, ">="));
                i++;
            }
            else
            {
                push_token(&tkn, tknlen, &capacity, make_token(Logic, ">"));
            }
            break;
        case '<':
            if (i + 1 < len && data[i + 1] == '=')
            {
                push_token(&tkn, tknlen, &capacity, make_token(Logic, "<="));
                i++;
            }
            else
            {
                push_token(&tkn, tknlen, &capacity, make_token(Logic, "<"));
            }
            break;
        case '!':
            if (i + 1 < len && data[i + 1] == '=')
            {
                push_token(&tkn, tknlen, &capacity, make_token(Logic, "!="));
                i++;
            }
            else
            {
                push_token(&tkn, tknlen, &capacity, make_token(Logic, "!"));
            }
            break;

        case '=':
            if (i + 1 < len && data[i + 1] == '=')
            {
                push_token(&tkn, tknlen, &capacity, make_token(Logic, "=="));
                i++;
            }
            else
            {
                push_token(&tkn, tknlen, &capacity, make_token(Equal, "="));
            }
            break;
        case '"':
        {
            str *string = cstr(16);
            while (i + 1 < len && data[i + 1] != '"')
            {
                i++;
                ach(string, data[i]);
            }
            if (i + 1 < len && data[i + 1] == '"')
                i++;
            push_token(&tkn, tknlen, &capacity, make_token(Str, string->data));
            rstr(string);
            break;
        }
        default:
            if (isdigit((unsigned char)c))
            {
                str *num = cstr(16);
                ach(num, c);
                int has_decimal = 0;
                while (i + 1 < len && (isdigit((unsigned char)data[i + 1]) || (!has_decimal && data[i + 1] == '.')))
                {
                    i++;
                    if (data[i] == '.')
                        has_decimal = 1;
                    ach(num, data[i]);
                }
                push_token(&tkn, tknlen, &capacity, make_token(Int, num->data));
                rstr(num);
                break;
            }
            else if (isalpha((unsigned char)c) || c == '_')
            {
                str *ident = cstr(16);
                ach(ident, c);
                while (i + 1 < len &&
                       (isalnum((unsigned char)data[i + 1]) || data[i + 1] == '_'))
                {
                    i++;
                    ach(ident, data[i]);
                }
                if (strcmp(ident->data, "true") == 0)
                    push_token(&tkn, tknlen, &capacity, make_token(Bool, "true"));
                else if (strcmp(ident->data, "false") == 0)
                    push_token(&tkn, tknlen, &capacity, make_token(Bool, "false"));
                else if (strcmp(ident->data, "null") == 0)
                    push_token(&tkn, tknlen, &capacity, make_token(Null, "null"));
                else if (is_keyword(ident->data))
                    push_token(&tkn, tknlen, &capacity, make_token(KeyWord, ident->data));
                else
                    push_token(&tkn, tknlen, &capacity, make_token(Ident, ident->data));
                rstr(ident);
                break;
            }
            else
            {
                fprintf(stderr, "LEXER: Unknown character '%c' at %d\n", data[i], i);
                exit(EXIT_FAILURE);
            }
            break;
        }
    }
    if (tkn[*tknlen - 1]->type != Line)
    {
        push_token(&tkn, tknlen, &capacity, make_token(Line, "\n"));
    }

    push_token(&tkn, tknlen, &capacity, make_token(Eof, "\n"));
    return tkn;
}
