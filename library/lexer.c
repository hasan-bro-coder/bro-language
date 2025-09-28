#include "lexer.h"
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>
#include <ctype.h>
#include <string.h>

char *type_names[TOKENTYPE_COUNT] = {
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

/* keep both "func" and "fun" so either works */
const char *KeyWords[] = {"if", "else", "elif", "loop", "func", "var", "set", "end", "return", "break"};
const int KeyWordsCount = sizeof(KeyWords) / sizeof(KeyWords[0]);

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
/* push_token: grows the Token** array */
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

Token **Lexer(str *data, int *tknlen)
{
    int capacity = 32;
    Token **tkn = (Token **)malloc(capacity * sizeof(Token *));
    if (!tkn)
    {
        fprintf(stderr, "Out of memory allocating token array\n");
        exit(EXIT_FAILURE);
    }
    *tknlen = 0;

    int code_on_line = 0; // Track if line has any real tokens

    for (int i = 0; i < data->len; i++)
    {
        char c = data->data[i];

        /* newline handling */
        if (c == '\n')
        {
            if (code_on_line)
            {
                push_token(&tkn, tknlen, &capacity, make_token(Line, "\n"));
                code_on_line = 0;
            }
            continue;
        }

        /* skip other whitespace */
        if (c == ' ' || c == '\t' || c == '\r')
            continue;

        /* real code starts here */
        code_on_line = 1;

        switch (c)
        {
        case '+':
            push_token(&tkn, tknlen, &capacity, make_token(Expr, "+"));
            break;
        case '-':
            push_token(&tkn, tknlen, &capacity, make_token(Expr, "-"));
            break;
        case '*':
            push_token(&tkn, tknlen, &capacity, make_token(Expr, "*"));
            break;
        case '/':
            push_token(&tkn, tknlen, &capacity, make_token(Expr, "/"));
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
            /* comment until newline or EOF */
            while (i < data->len && data->data[i] != '\n')
                i++;
            break;
        case '>':
            if (i + 1 < data->len && data->data[i + 1] == '=')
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
            if (i + 1 < data->len && data->data[i + 1] == '=')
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
            if (i + 1 < data->len && data->data[i + 1] == '=')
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
            if (i + 1 < data->len && data->data[i + 1] == '=')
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
            while (i + 1 < data->len && data->data[i + 1] != '"')
            {
                i++;
                ach(string, data->data[i]);
            }
            if (i + 1 < data->len && data->data[i + 1] == '"')
                i++; /* skip closing quote */
            push_token(&tkn, tknlen, &capacity, make_token(Str, string->data));
            rstr(string);
            break;
        }
        default:
            if (isdigit((unsigned char)c))
            {
                str *num = cstr(16);
                ach(num, c);
                while (i + 1 < data->len && isdigit((unsigned char)data->data[i + 1]))
                {
                    i++;
                    ach(num, data->data[i]);
                }
                push_token(&tkn, tknlen, &capacity, make_token(Int, num->data));
                rstr(num);
                break;
            }
            else if (isalpha((unsigned char)c) || c == '_')
            {
                str *ident = cstr(16);
                ach(ident, c);
                while (i + 1 < data->len &&
                       (isalnum((unsigned char)data->data[i + 1]) || data->data[i + 1] == '_'))
                {
                    i++;
                    ach(ident, data->data[i]);
                }
                if (strcmp(ident->data, "true") == 0)
                    push_token(&tkn, tknlen, &capacity, make_token(Bool, "true"));
                else if (strcmp(ident->data, "false") == 0)
                    push_token(&tkn, tknlen, &capacity, make_token(Bool, "false"));
                else if (is_keyword(ident->data))
                    push_token(&tkn, tknlen, &capacity, make_token(KeyWord, ident->data));
                else
                    push_token(&tkn, tknlen, &capacity, make_token(Ident, ident->data));
                rstr(ident);
                break;
            }
            else
            {
                fprintf(stderr, "LEXER: Unknown character '%c' at %d\n", data->data[i], i);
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
