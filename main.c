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
    BLOCK,
    IF,
    LOOP,
    WHILE,
    FUNC,
    CALL,
    RETURN,
    CONDITION,
    BINARY,
    LITERAL,
    IDENT,
    NIL
} ASTNodeType;

typedef struct ASTNode ASTNode;

/* === AST Node Payloads === */
typedef struct
{
    char *name;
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
    char *op;
    ASTNode *left;
    ASTNode *right;
} Condition;
typedef struct
{
    double value;
} Number;
typedef struct
{
    char *value;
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
    ASTNode *else_branch;
} IfStmt;
typedef struct
{
    ASTNode *condition;
    ASTNode *loop_block;
} LoopStmt;
typedef struct
{
    char *name;
    char **params;
    int param_count;
    ASTNode *body;
} FunDecl;

/* AST Node */
struct ASTNode
{
    ASTNodeType type;
    union
    {
        VarDecl var_decl;
        Assign assign;
        Binary binary;
        Condition condition;
        double number;
        char *string;
        char *ident;
        Call call;
        IfStmt if_stmt;
        LoopStmt loop_stmt;
        FunDecl fun_decl;
        Block block;
        bool null;
    } data;
};

/* === Utility === */
void fatal(const char *msg)
{
    fprintf(stderr, "Parser error: %s\n", msg);
    exit(EXIT_FAILURE);
}

bool eof(Token **tokens, int *len)
{
    return !tokens || !len || *len <= 0 || !tokens[0] || tokens[0]->type == Eof;
}

/* Remove first token and return it */
Token *eat(Token **tokens, int *len)
{
    if (eof(tokens, len))
        return NULL;
    Token *removed = tokens[0];
    for (int i = 0; i < *len - 1; i++)
        tokens[i] = tokens[i + 1];
    tokens[*len - 1] = NULL;
    (*len)--;
    return removed;
}

/* Ensure the next token matches type and consume it */
Token *expect(Token **tokens, int *len, TokenType type)
{
    if (eof(tokens, len))
        fatal("unexpected end of input");
    if (tokens[0]->type != type)
    {
        fprintf(stderr, "Expected %s, got %s (%s)\n",
                type_names[type],
                type_names[tokens[0]->type],
                tokens[0]->data ? tokens[0]->data : "null");
        exit(EXIT_FAILURE);
    }
    return eat(tokens, len);
}

/* Allocate a binary node */
ASTNode make_binary(const char *op, ASTNode left, ASTNode right)
{
    ASTNode node = {0};
    node.type = BINARY;
    node.data.binary.op = strdup(op);
    if (!node.data.binary.op)
        fatal("out of memory");
    node.data.binary.left = malloc(sizeof(ASTNode));
    node.data.binary.right = malloc(sizeof(ASTNode));
    if (!node.data.binary.left || !node.data.binary.right)
        fatal("out of memory");
    *node.data.binary.left = left;
    *node.data.binary.right = right;
    return node;
}

/* Allocate a condition node */
ASTNode make_condition(const char *op, ASTNode left, ASTNode right)
{
    ASTNode node = {0};
    node.type = CONDITION;
    node.data.condition.op = strdup(op);
    if (!node.data.condition.op)
        fatal("out of memory");
    node.data.condition.left = malloc(sizeof(ASTNode));
    node.data.condition.right = malloc(sizeof(ASTNode));
    if (!node.data.condition.left || !node.data.condition.right)
        fatal("out of memory");
    *node.data.condition.left = left;
    *node.data.condition.right = right;
    return node;
}

/* === Forward declarations === */
ASTNode parse_primary(Token **t, int *n);
ASTNode parse_stmt(Token **t, int *n);
ASTNode parse_condition_expr(Token **t, int *n);

/* --- Expression parsing --- */
ASTNode parse_primary(Token **t, int *n)
{
    if (eof(t, n))
        fatal("unexpected end in primary");
    TokenType tt = t[0]->type;
    ASTNode ast = {0};

    if (tt == Ident)
    {
        Token *tok = eat(t, n);
        ast.type = IDENT;
        ast.data.ident = strdup(tok->data ? tok->data : "");
        free(tok->data);
        free(tok);
        return ast;
    }
    if (tt == Int)
    {
        Token *tok = eat(t, n);
        ast.type = LITERAL;
        ast.data.number = strtod(tok->data, NULL);
        free(tok->data);
        free(tok);
        return ast;
    }
    if (tt == Str)
    {
        Token *tok = eat(t, n);
        ast.type = LITERAL;
        ast.data.string = strdup(tok->data ? tok->data : "");
        free(tok->data);
        free(tok);
        return ast;
    }
    if (tt == Line)
    { /* blank line -> NIL */
        Token *tok = eat(t, n);
        if (tok)
        {
            free(tok->data);
            free(tok);
        }
        ast.type = NIL;
        ast.data.null = true;
        return ast;
    }

    fprintf(stderr, "Unexpected token in primary: %s\n",
            tt >= 0 && tt < TOKENTYPE_COUNT ? type_names[tt] : "unknown");
    exit(EXIT_FAILURE);
}

/* left-associative operators */
ASTNode parse_mul(Token **t, int *n)
{
    ASTNode left = parse_primary(t, n);
    while (!eof(t, n) && t[0]->type == Expr &&
           (!strcmp(t[0]->data, "*") || !strcmp(t[0]->data, "/") || !strcmp(t[0]->data, "%")))
    {
        Token *op = eat(t, n);
        ASTNode right = parse_primary(t, n);
        left = make_binary(op->data, left, right);
        free(op->data);
        free(op);
    }
    return left;
}

ASTNode parse_add(Token **t, int *n)
{
    ASTNode left = parse_mul(t, n);
    while (!eof(t, n) && t[0]->type == Expr &&
           (!strcmp(t[0]->data, "+") || !strcmp(t[0]->data, "-")))
    {
        Token *op = eat(t, n);
        ASTNode right = parse_mul(t, n);
        left = make_binary(op->data, left, right);
        free(op->data);
        free(op);
    }
    return left;
}

ASTNode parse_logic(Token **t, int *n)
{
    ASTNode left = parse_add(t, n);
    while (!eof(t, n) && t[0]->type == Logic)
    {
        Token *op = eat(t, n);
        ASTNode right = parse_add(t, n);
        left = make_condition(op->data, left, right);
        free(op->data);
        free(op);
    }
    return left;
}

ASTNode parse_condition_expr(Token **t, int *n)
{
    ASTNode left = parse_logic(t, n);
    while (!eof(t, n) && t[0]->type == Cond)
    {
        Token *op = eat(t, n);
        ASTNode right = parse_logic(t, n);
        left = make_condition(op->data, left, right);
        free(op->data);
        free(op);
    }
    return left;
}

/* --- Statements --- */
ASTNode parse_call(Token **t, int *n)
{
    Token *nameTok = eat(t, n);
    if (!nameTok)
        fatal("missing call name");
    char *name = nameTok->data;

    int cap = 8, count = 0;
    ASTNode **args = malloc(sizeof(ASTNode *) * cap);
    if (!args)
        fatal("out of memory");

    while (!eof(t, n) && t[0]->type != Line)
    {
        if (count >= cap)
        {
            cap *= 2;
            ASTNode **tmp = realloc(args, sizeof(ASTNode *) * cap);
            if (!tmp)
                fatal("out of memory");
            args = tmp;
        }
        ASTNode *a = malloc(sizeof(ASTNode));
        if (!a)
            fatal("out of memory");
        *a = parse_condition_expr(t, n);
        args[count++] = a;
        if (!eof(t, n) && t[0]->type != Line)
            expect(t, n, Comma);
    }
    expect(t, n, Line);

    ASTNode node = {0};
    node.type = CALL;
    node.data.call.name = name;
    node.data.call.args = args;
    node.data.call.arg_count = count;
    free(nameTok); /* we keep name string */
    return node;
}

ASTNode parse_var(Token **t, int *n)
{
    eat(t, n); /* var */
    Token *nameTok = eat(t, n);
    if (!nameTok)
        fatal("missing variable name");
    char *name = nameTok->data;
    expect(t, n, Equal);

    ASTNode *value = malloc(sizeof(ASTNode));
    if (!value)
        fatal("out of memory");
    *value = parse_condition_expr(t, n);

    ASTNode node = {0};
    node.type = VAR_DECL;
    node.data.var_decl.name = name;
    node.data.var_decl.value = value;
    free(nameTok);
    return node;
}

ASTNode parse_block(Token **t, int *n)
{
    int cap = 8, count = 0;
    ASTNode **stmts = malloc(sizeof(ASTNode *) * cap);
    if (!stmts)
        fatal("out of memory");

    while (!eof(t, n) && !(t[0]->type == KeyWord && strcmp(t[0]->data, "end") == 0))
    {
        if (count >= cap)
        {
            cap *= 2;
            ASTNode **tmp = realloc(stmts, sizeof(ASTNode *) * cap);
            if (!tmp)
                fatal("out of memory");
            stmts = tmp;
        }
        ASTNode *s = malloc(sizeof(ASTNode));
        if (!s)
            fatal("out of memory");
        *s = parse_stmt(t, n);
        if (s->type != NIL)
            stmts[count++] = s;
    }
    expect(t, n, KeyWord); /* end */
    expect(t, n, Line);

    ASTNode node = {0};
    node.type = BLOCK;
    node.data.block.statements = stmts;
    node.data.block.stmt_count = count;
    return node;
}

ASTNode parse_if(Token **t, int *n)
{
    eat(t, n); /* if */
    ASTNode *cond = malloc(sizeof(ASTNode));
    *cond = parse_condition_expr(t, n);
    expect(t, n, Line);
    ASTNode *thenb = malloc(sizeof(ASTNode));
    *thenb = parse_block(t, n);

    ASTNode *elseb = NULL;
    if (!eof(t, n) && t[0]->type == KeyWord && strcmp(t[0]->data, "else") == 0)
    {
        eat(t, n);
        elseb = malloc(sizeof(ASTNode));
        *elseb = parse_block(t, n);
    }

    ASTNode node = {0};
    node.type = IF;
    node.data.if_stmt.condition = cond;
    node.data.if_stmt.then_branch = thenb;
    node.data.if_stmt.else_branch = elseb;
    return node;
}

ASTNode parse_loop(Token **t, int *n)
{
    eat(t, n); /* loop */
    ASTNode *cond = malloc(sizeof(ASTNode));
    *cond = parse_condition_expr(t, n);
    expect(t, n, Line);
    ASTNode *body = malloc(sizeof(ASTNode));
    *body = parse_block(t, n);

    ASTNode node = {0};
    node.type = LOOP;
    node.data.loop_stmt.condition = cond;
    node.data.loop_stmt.loop_block = body;
    return node;
}

char **parse_args(Token **t, int *n, int *arg_count)
{
    int cap = 8, count = 0;
    char **args = malloc(sizeof(char *) * cap);
    if (!args)
        fatal("out of memory");

    while (!eof(t, n) && t[0]->type != Line)
    {
        if (count >= cap)
        {
            cap *= 2;
            char **tmp = realloc(args, sizeof(char *) * cap);
            if (!tmp)
                fatal("out of memory");
            args = tmp;
        }

        Token *arg_token = expect(t, n, Ident);
        args[count++] = strdup(arg_token->data);
        free(arg_token->data);
        free(arg_token);

        if (!eof(t, n) && t[0]->type != Line)
            expect(t, n, Comma);
    }
    expect(t, n, Line);

    *arg_count = count;
    return args;
}

ASTNode parse_func(Token **t, int *n)
{
    eat(t, n); /* func */
    char *name = expect(t, n, Ident)->data;
    int arg_count = 0;
    char **args = parse_args(t, n, &arg_count);
    ASTNode *body = malloc(sizeof(ASTNode));
    *body = parse_block(t, n);

    ASTNode node = {0};
    node.type = FUNC;
    node.data.fun_decl.name = name;
    node.data.fun_decl.body = body;
    node.data.fun_decl.params = args;
    node.data.fun_decl.param_count = arg_count;
    return node;
}

ASTNode parse_stmt(Token **t, int *n)
{
    if (eof(t, n))
    {
        ASTNode nil = {0};
        nil.type = NIL;
        return nil;
    }

    if (t[0]->type == Ident)
        return parse_call(t, n);
    if (t[0]->type == KeyWord)
    {
        if (!strcmp(t[0]->data, "var"))
            return parse_var(t, n);
        if (!strcmp(t[0]->data, "if"))
            return parse_if(t, n);
        if (!strcmp(t[0]->data, "loop"))
            return parse_loop(t, n);
        if (!strcmp(t[0]->data, "func"))
            return parse_func(t, n);
    }
    return parse_condition_expr(t, n);
}

/* Parse entire program as a block */
ASTNode parse_program(Token **t, int *n)
{
    int cap = 8, count = 0;
    ASTNode **stmts = malloc(sizeof(ASTNode *) * cap);
    if (!stmts)
        fatal("out of memory");

    while (!eof(t, n))
    {
        if (count >= cap)
        {
            cap *= 2;
            ASTNode **tmp = realloc(stmts, sizeof(ASTNode *) * cap);
            if (!tmp)
                fatal("out of memory");
            stmts = tmp;
        }
        ASTNode *s = malloc(sizeof(ASTNode));
        if (!s)
            fatal("out of memory");
        *s = parse_stmt(t, n);
        if (s->type != NIL)
            stmts[count++] = s;
    }

    ASTNode node = {0};
    node.type = PROGRAM;
    node.data.block.statements = stmts;
    node.data.block.stmt_count = count;
    return node;
}

/* Pretty print AST */
void print_ast(const ASTNode *node, int indent)
{
    if (!node)
        return;
    for (int i = 0; i < indent; i++)
        printf("  ");
    switch (node->type)
    {
    case PROGRAM:
        printf("Program\n");
        for (int i = 0; i < node->data.block.stmt_count; i++)
            print_ast(node->data.block.statements[i], indent + 1);
        break;
    case VAR_DECL:
        printf("Var %s\n", node->data.var_decl.name);
        print_ast(node->data.var_decl.value, indent + 1);
        break;
    case CALL:
        printf("Call %s\n", node->data.call.name);
        for (int i = 0; i < node->data.call.arg_count; i++)
            print_ast(node->data.call.args[i], indent + 1);
        break;
    case BINARY:
        printf("Binary %s\n", node->data.binary.op);
        print_ast(node->data.binary.left, indent + 1);
        print_ast(node->data.binary.right, indent + 1);
        break;
    case CONDITION:
        printf("Condition %s\n", node->data.condition.op);
        print_ast(node->data.condition.left, indent + 1);
        print_ast(node->data.condition.right, indent + 1);
        break;
    case LITERAL:
        if (node->data.string)
            printf("String \"%s\"\n", node->data.string);
        else
            printf("Number %.2f\n", node->data.number);
        break;
    case IDENT:
        printf("Ident %s\n", node->data.ident);
        break;
    case BLOCK:
        printf("Block\n");
        for (int i = 0; i < node->data.block.stmt_count; i++)
            print_ast(node->data.block.statements[i], indent + 1);
        break;
    case IF:
        printf("If\n");
        print_ast(node->data.if_stmt.condition, indent + 1);
        print_ast(node->data.if_stmt.then_branch, indent + 1);
        if (node->data.if_stmt.else_branch)
        {
            for (int i = 0; i < indent; i++)
                printf("  ");
            printf("Else\n");
            print_ast(node->data.if_stmt.else_branch, indent + 1);
        }
        break;
    case LOOP:
        printf("Loop\n");
        print_ast(node->data.loop_stmt.condition, indent + 1);
        print_ast(node->data.loop_stmt.loop_block, indent + 1);
        break;
    case FUNC:
        printf("Func\n");
        for (int i = 0; i < indent; i++)
            printf("  ");
        printf("\"%s\" ", node->data.fun_decl.name);
        printf("args count:%d\n", node->data.fun_decl.param_count);
        for (int i = 0; i < indent; i++)
            printf("  ");
        for (int i = 0; i < node->data.fun_decl.param_count; i++)
            printf("%s,", node->data.fun_decl.params[i]);
        printf("\n");
        print_ast(node->data.fun_decl.body, indent + 1);
        break;
    default:
        printf("Unknown\n");
        break;
    }
}

int main()
{
    FILE *f = fopen("code.ec", "r");
    if (!f)
        fatal("cannot open code.ec");

    char buf[512];
    str *data = cstr(1024);
    if (!data)
        fatal("buffer alloc failed");
    while (fgets(buf, sizeof(buf), f))
        astr(data, buf);
    fclose(f);

    int len = 0;
    Token **tokens = Lexer(data, &len);
    if (!tokens)
        fatal("lexer failed");

    printf("Tokens:\n");
    parr(tokens, len);

    printf("\nAST:\n");
    ASTNode prog = parse_program(tokens, &len);
    print_ast(&prog, 0);

    /* free tokens (strings already moved where needed) */
    for (int i = 0; i < len; i++)
    {
        if (tokens[i])
        {
            free(tokens[i]->data);
            free(tokens[i]);
        }
    }
    free(tokens);
    rstr(data);
    return 0;
}
