// #include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include <stdbool.h>

typedef struct
{
    int cap;
    int len;
    char *data;
} str;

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

static char *type_names[17] = {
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
const char *KeyWords[] = {"if", "else", "elif", "loop", "func", "fun", "var"};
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
                push_token(&tkn, tknlen, &capacity, make_token(Logic, "="));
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
                if (is_keyword(ident->data))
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

    push_token(&tkn, tknlen, &capacity, make_token(Eof, "\n"));
    return tkn;
}

typedef enum
{
    PROGRAM,
    VAR_DECL,
    ASSIGN,
    PRINT,
    DRAW,
    IF,
    LOOP,
    WHILE,
    FUN,
    CALL,
    RETURN,
    BINARY,
    LITERAL,
    IDENT,
} ASTNodeType;

typedef struct ASTNode ASTNode;

typedef struct
{
    char *name; // variable or function name
    ASTNode *value;
} VarDecl;

typedef struct
{
    char *name;
    ASTNode *value;
} Assign;

typedef struct
{
    char *op;
    ASTNode *left;
    ASTNode *right;
} Binary;

typedef struct
{
    double value;
} Number;

typedef struct
{
    str value;
} String;

typedef struct
{
    char *name;
    ASTNode **args;
    int arg_count;
} Call;

typedef struct
{
    ASTNode **statements;
    int stmt_count;
} Block;

typedef struct
{
    ASTNode *condition;
    ASTNode *then_branch;
    ASTNode *else_branch; // optional
} IfStmt;

typedef struct
{
    char *name;
    ASTNode *start;
    ASTNode *end;
    Block *body;
} LoopStmt;

typedef struct
{
    char *name;
    char **params;
    int param_count;
    Block *body;
} FunDecl;

struct ASTNode
{
    ASTNodeType type;
    union
    {
        VarDecl var_decl;
        Assign assign;
        Binary binary;
        double number;
        char *string;
        char *ident;
        Call call;
        IfStmt if_stmt;
        LoopStmt loop_stmt;
        FunDecl fun_decl;
        Block block;
    } data;
};

bool eof(Token **tokens)
{
    return tokens[0]->type == Eof;
}

Token *eat(Token **tokens)
{
    Token *removed = tokens[0];
    for (int i = 0; tokens[i] != NULL; i++)
    {
        tokens[i] = tokens[i + 1];
    }
    return removed;
}

Token *expect(Token **tokens, TokenType type)
{
    Token *removed = tokens[0];
    if (removed->type == type)
    {
        for (int i = 0; tokens[i] != NULL; i++)
        {
            tokens[i] = tokens[i + 1];
        }
    }
    else
    {
        fprintf(stderr, "PARSER: expected token type %s", type_names[type]);
        exit(EXIT_FAILURE);
    }
    return removed;
}

ASTNode parse_primary_expr(Token **tokens)
{

    // Determine which token we are currently at and return literal value
    switch (tokens[0]->type)
    {
    // User defined values.
    case Ident:
    {
        ASTNode ast = {IDENT};
        ast.data.ident = tokens[0]->data;
        return ast;
    }
        //  {kind : "Identifier", symbol : this.eat().value} as Identifier;
    // case TokenType.Var | TokenType.Let:
    // Constants and Numeric Constants
    case Int:
    {
        ASTNode ast = {LITERAL};
        ast.data.number = strtod(tokens[0]->data, NULL);
        return ast;
    }
    case Str:
    {
        ASTNode ast = {LITERAL};
        ast.data.string = tokens[0]->data;
        return ast;
    }
    // Grouping Expressions
    // case LParen:
    // {
    //     this.eat(); // eat the opening paren
    //     const value = this.parse_expr();
    //     this.expect(
    //         TokenType.CloseParen,
    //         "Unexpected token found inside parenthesised expression. Expected closing parenthesis.",
    //     ); // closing paren
    //     return value;
    // }

    // case TokenType.OpenBrack:
    // {
    //     return this.parse_func_expr();
    // }
    // Unidentified Tokens and Invalid Code Reached
    default:
        fprintf(stderr, "PARSER: Unexpected token found during parsing: \"%s\"", type_names[tokens[0]->type]);
        exit(EXIT_FAILURE);
        break;
    }
}

ASTNode Parser(Token **tokens)
{
    ASTNode **statements;
    int stmt_count = 0;
    while (eof(tokens) != 1)
    {
        ASTNode *node = malloc(sizeof(ASTNode));
        *node = parse_primary_expr(tokens);
        statements[stmt_count++] = node;
    }
    Block block = {statements, stmt_count};
    ASTNode program = {PROGRAM};
    program.data.block = block;
    return program;
}

int main()
{
    FILE *fptr;
    char buffer[512];

    fptr = fopen("../code.ec", "r");
    if (fptr == NULL)
    {
        fprintf(stderr, "Error opening file!\n");
        return 1;
    }

    str *data = cstr(1024);
    while (fgets(buffer, sizeof(buffer), fptr) != NULL)
    {
        astr(data, buffer);
    }
    fclose(fptr);

    int tknlen = 0;
    printf("LEXER: ");
    Token **tkn = Lexer(data, &tknlen);
    parr(tkn, tknlen);

    printf("PARSER: ");
    ASTNode f = Parser(tkn);

    /* free tokens */
    for (int i = 0; i < tknlen; i++)
    {
        if (tkn[i])
        {
            free(tkn[i]->data);
            free(tkn[i]);
        }
    }
    free(tkn);
    rstr(data);

    return 0;
}
