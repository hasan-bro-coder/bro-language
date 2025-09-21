#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include "help.h"
#include "lexer.h"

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

    fptr = fopen("code.ec", "r");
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
