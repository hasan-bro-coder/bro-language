#include "parser.h"
#include "lexer.h" // for Token / TokenType
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Global parser state
static Parser parser;

void fatal(const char *msg)
{
    fprintf(stderr, "Parser error: %s\n", msg);
    exit(EXIT_FAILURE);
}

bool eof()
{
    return parser.cursor >= parser.len ||
           !parser.tokens[parser.cursor] ||
           parser.tokens[parser.cursor]->type == Eof;
}

// Look at current token without consuming
Token *peek()
{
    if (eof())
        return NULL;
    return parser.tokens[parser.cursor];
}

// Advance cursor and return current token
Token *advance()
{
    if (eof())
        return NULL;
    return parser.tokens[parser.cursor++];
}

// Ensure the next token matches type and consume it
Token *expect(TokenType type)
{
    if (eof())
        fatal("unexpected end of input");

    Token *tok = peek();
    if (tok->type != type)
    {
        fprintf(stderr, "Expected %s, got %s (%s)\n",
                type_names[type],
                type_names[tok->type],
                tok->data ? tok->data : "null");
        exit(EXIT_FAILURE);
    }
    return advance();
}

// Check if current token matches type and data
bool match(TokenType type, const char *data)
{
    Token *tok = peek();
    if (!tok || tok->type != type)
        return false;
    if (data && (!tok->data || strcmp(tok->data, data) != 0))
        return false;
    return true;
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
    node.data.condition.data.logic.op = strdup(op);
    if (!node.data.condition.data.logic.op)
        fatal("out of memory");

    node.data.condition.data.logic.left = malloc(sizeof(ASTNode));
    node.data.condition.data.logic.right = malloc(sizeof(ASTNode));
    if (!node.data.condition.data.logic.left || !node.data.condition.data.logic.right)
        fatal("out of memory");

    *node.data.condition.data.logic.left = left;
    *node.data.condition.data.logic.right = right;
    return node;
}

/* === Forward declarations === */
ASTNode parse_primary();
ASTNode parse_stmt();
ASTNode parse_condition_expr();
ASTNode parse_call();
ASTNode parse_inner_call();
ASTNode parse_array();

/* --- Expression parsing --- */
ASTNode parse_primary()
{
    if (eof())
        fatal("unexpected end in primary");

    Token *tok = peek();
    TokenType tt = tok->type;
    ASTNode ast = {0};

    if (tt == Ident)
    {
        tok = advance();
        if (peek()->type == LBracket)
        {
            advance();
            ASTNode index = parse_primary();
            expect(RBracket);
            ast.type = ARRAYINDEX;
            ast.data.arrayIndex.ident = strdup(tok->data ? tok->data : "");
            ast.data.arrayIndex.index = &index;
            return ast;
        }

        ast.type = IDENT;
        ast.data.ident = strdup(tok->data ? tok->data : "");
        if (!ast.data.ident)
            fatal("out of memory");
        return ast;
    }
    if (tt == Int)
    {
        tok = advance();
        ast.type = LITERAL;
        ast.data.number = strtod(tok->data, NULL);
        return ast;
    }
    if (tt == Str)
    {
        tok = advance();
        ast.type = LITERAL;
        ast.data.string = strdup(tok->data ? tok->data : "");
        if (!ast.data.string)
            fatal("out of memory");
        return ast;
    }
    if (tt == Bool)
    {
        tok = advance();
        ast.type = CONDITION;
        ast.data.condition.data.bl = strcmp(tok->data, "true") == 0 ? true : false;
        return ast;
    }
    if (tt == LParen)
    {
        advance(); // consume '('
        ast = parse_condition_expr();
        expect(RParen);
        return ast;
    }
    if (tt == LBracket)
    {
        advance(); // consume '['
        ast = parse_inner_call();
        expect(RBracket);
        return ast;
    }
    if (tt == LBrace)
    {
        advance(); // consume '{'
        ast = parse_array();
        expect(RBrace);
        return ast;
    }
    if (tt == Line)
    { /* blank line -> NIL */
        advance();
        ast.type = NIL;
        ast.data.null = true;
        return ast;
    }

    fprintf(stderr, "Unexpected token in primary: %s\n",
            tt >= 0 && tt < TOKENTYPE_COUNT ? type_names[tt] : "unknown");
    exit(EXIT_FAILURE);
}

/* left-associative operators */
ASTNode parse_mul()
{
    ASTNode left = parse_primary();
    while (!eof() && peek()->type == Expr &&
           peek()->data &&
           (!strcmp(peek()->data, "*") || !strcmp(peek()->data, "/") || !strcmp(peek()->data, "%")))
    {
        Token *op_tok = advance();
        ASTNode right = parse_primary();
        left = make_binary(op_tok->data, left, right);
    }
    return left;
}

ASTNode parse_add()
{
    ASTNode left = parse_mul();
    while (!eof() && peek()->type == Expr &&
           peek()->data &&
           (!strcmp(peek()->data, "+") || !strcmp(peek()->data, "-")))
    {
        Token *op_tok = advance();
        ASTNode right = parse_mul();
        left = make_binary(op_tok->data, left, right);
    }
    return left;
}

ASTNode parse_logic()
{
    ASTNode left = parse_add();
    while (!eof() && peek()->type == Logic)
    {
        Token *op_tok = advance();
        ASTNode right = parse_add();
        left = make_condition(op_tok->data, left, right);
    }
    return left;
}

ASTNode parse_condition_expr()
{
    ASTNode left = parse_logic();
    while (!eof() && peek()->type == Cond)
    {
        Token *op_tok = advance();
        ASTNode right = parse_logic();
        left = make_condition(op_tok->data, left, right);
    }
    return left;
}

ASTNode parse_array()
{
    int cap = 8, count = 0;
    ASTNode **value = malloc(sizeof(ASTNode *) * cap);
    if (!value)
        fatal("out of memory");

    while (!eof() && peek()->type != RBrace)
    {
        if (count >= cap)
        {
            cap *= 2;
            ASTNode **tmp = realloc(value, sizeof(ASTNode *) * cap);
            if (!tmp)
                fatal("out of memory");
            value = tmp;
        }
        ASTNode *a = malloc(sizeof(ASTNode));
        if (!a)
            fatal("out of memory");
        *a = parse_condition_expr();
        value[count++] = a;

        if (!eof() && peek()->type != RBrace)
        {
            expect(Comma);
        }
    }

    ASTNode node = {0};
    node.type = ARRAY;
    node.data.array.values = value;
    node.data.array.value_count = count;
    return node;
}

/* --- Statements --- */

ASTNode parse_call()
{
    Token *nameTok = expect(Ident);
    char *name = strdup(nameTok->data);
    if (!name)
        fatal("out of memory");

    int cap = 8, count = 0;
    ASTNode **args = malloc(sizeof(ASTNode *) * cap);
    if (!args)
        fatal("out of memory");

    while (!eof() && peek()->type != Line)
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
        *a = parse_condition_expr();
        args[count++] = a;

        if (!eof() && peek()->type != Line)
        {
            expect(Comma);
        }
    }
    expect(Line);

    ASTNode node = {0};
    node.type = CALL;
    node.data.call.name = name;
    node.data.call.args = args;
    node.data.call.arg_count = count;
    return node;
}

ASTNode parse_inner_call()
{
    Token *nameTok = expect(Ident);
    char *name = strdup(nameTok->data);
    if (!name)
        fatal("out of memory");

    int cap = 8, count = 0;
    ASTNode **args = malloc(sizeof(ASTNode *) * cap);
    if (!args)
        fatal("out of memory");

    while (!eof() && peek()->type != RBracket)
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
        *a = parse_condition_expr();
        args[count++] = a;

        if (!eof() && peek()->type != RBracket)
        {
            expect(Comma);
        }
    }

    ASTNode node = {0};
    node.type = CALL;
    node.data.call.name = name;
    node.data.call.args = args;
    node.data.call.arg_count = count;
    return node;
}

ASTNode parse_var()
{
    advance(); /* var */
    Token *nameTok = expect(Ident);
    char *name = strdup(nameTok->data);
    if (!name)
        fatal("out of memory");

    expect(Equal);

    ASTNode *value = malloc(sizeof(ASTNode));
    if (!value)
        fatal("out of memory");
    *value = parse_condition_expr();

    ASTNode node = {0};
    node.type = VAR_DECL;
    node.data.var_decl.name = name;
    node.data.var_decl.value = value;
    return node;
}

ASTNode parse_set()
{
    advance(); /* set */
    Token *nameTok = expect(Ident);
    char *name = strdup(nameTok->data);
    if (!name)
        fatal("out of memory");

    expect(Equal);

    ASTNode *value = malloc(sizeof(ASTNode));
    if (!value)
        fatal("out of memory");
    *value = parse_condition_expr();

    ASTNode node = {0};
    node.type = ASSIGN;
    node.data.assign.name = name;
    node.data.assign.value = value;
    return node;
}

ASTNode parse_block()
{
    int cap = 8, count = 0;
    ASTNode **stmts = malloc(sizeof(ASTNode *) * cap);
    if (!stmts)
        fatal("out of memory");

    while (!eof() && !match(KeyWord, "end"))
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
        *s = parse_stmt();
        if (s->type != NIL)
        {
            stmts[count++] = s;
        }
        else
        {
            free(s); // free NIL nodes
        }
    }
    expect(KeyWord); /* end */
    expect(Line);

    ASTNode node = {0};
    node.type = BLOCK;
    node.data.block.statements = stmts;
    node.data.block.stmt_count = count;
    return node;
}

ASTNode parse_if()
{
    advance(); /* if */
    ASTNode *cond = malloc(sizeof(ASTNode));
    if (!cond)
        fatal("out of memory");
    *cond = parse_condition_expr();

    expect(Line);

    ASTNode *thenb = malloc(sizeof(ASTNode));
    if (!thenb)
        fatal("out of memory");
    *thenb = parse_block();

    ASTNode *elseb = NULL;
    if (!eof() && match(KeyWord, "else"))
    {
        advance();
        elseb = malloc(sizeof(ASTNode));
        if (!elseb)
            fatal("out of memory");
        *elseb = parse_block();
    }

    ASTNode node = {0};
    node.type = IF;
    node.data.if_stmt.condition = cond;
    node.data.if_stmt.then_branch = thenb;
    node.data.if_stmt.else_branch = elseb;
    return node;
}

ASTNode parse_loop()
{
    advance(); /* loop */
    ASTNode *cond = malloc(sizeof(ASTNode));
    if (!cond)
        fatal("out of memory");
    *cond = parse_condition_expr();

    expect(Line);

    ASTNode *body = malloc(sizeof(ASTNode));
    if (!body)
        fatal("out of memory");
    *body = parse_block();

    ASTNode node = {0};
    node.type = LOOP;
    node.data.loop_stmt.condition = cond;
    node.data.loop_stmt.loop_block = body;
    return node;
}

char **parse_args(int *arg_count)
{
    int cap = 8, count = 0;
    char **args = malloc(sizeof(char *) * cap);
    if (!args)
        fatal("out of memory");

    while (!eof() && peek()->type != Line)
    {
        if (count >= cap)
        {
            cap *= 2;
            char **tmp = realloc(args, sizeof(char *) * cap);
            if (!tmp)
                fatal("out of memory");
            args = tmp;
        }

        Token *arg_token = expect(Ident);
        args[count] = strdup(arg_token->data);
        if (!args[count])
            fatal("out of memory");
        count++;

        if (!eof() && peek()->type != Line)
        {
            expect(Comma);
        }
    }
    expect(Line);

    *arg_count = count;
    return args;
}

ASTNode parse_func()
{
    advance(); /* func */
    Token *name_tok = expect(Ident);
    char *name = strdup(name_tok->data);
    if (!name)
        fatal("out of memory");

    int arg_count = 0;
    char **args = parse_args(&arg_count);

    ASTNode *body = malloc(sizeof(ASTNode));
    if (!body)
        fatal("out of memory");
    *body = parse_block();

    ASTNode node = {0};
    node.type = FUNC;
    node.data.fun_decl.name = name;
    node.data.fun_decl.body = body;
    node.data.fun_decl.params = args;
    node.data.fun_decl.param_count = arg_count;
    return node;
}

ASTNode parse_stmt()
{
    if (eof())
    {
        ASTNode nil = {0};
        nil.type = NIL;
        return nil;
    }

    if (match(Ident, NULL))
    {
        return parse_call();
    }
    if (match(KeyWord, "var"))
    {
        return parse_var();
    }
    if (match(KeyWord, "set"))
    {
        return parse_set();
    }
    if (match(KeyWord, "if"))
    {
        return parse_if();
    }
    if (match(KeyWord, "loop"))
    {
        return parse_loop();
    }
    if (match(KeyWord, "func"))
    {
        return parse_func();
    }

    return parse_condition_expr();
}

/* Parse entire program as a block */
ASTNode parse_program(Token **tokens, int len)
{
    // Initialize parser state
    parser.tokens = tokens;
    parser.len = len;
    parser.cursor = 0;

    int cap = 8, count = 0;
    ASTNode **stmts = malloc(sizeof(ASTNode *) * cap);
    if (!stmts)
        fatal("out of memory");

    while (!eof())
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
        *s = parse_stmt();
        if (s->type != NIL)
        {
            stmts[count++] = s;
        }
        else
        {
            free(s); // free NIL nodes
        }
    }

    ASTNode node = {0};
    node.type = PROGRAM;
    node.data.block.statements = stmts;
    node.data.block.stmt_count = count;
    return node;
}

/* Free an AST tree - call once after parsing */
void free_ast(ASTNode *node)
{
    if (!node)
        return;

    switch (node->type)
    {
    case VAR_DECL:
        if (node->data.var_decl.name)
            free(node->data.var_decl.name);
        if (node->data.var_decl.value)
        {
            free_ast(node->data.var_decl.value);
            free(node->data.var_decl.value);
        }
        break;

    case ASSIGN:
        if (node->data.assign.name)
            free(node->data.assign.name);
        if (node->data.assign.value)
        {
            free_ast(node->data.assign.value);
            free(node->data.assign.value);
        }
        break;
    case ARRAY:
        for (int i = 0; i < node->data.array.value_count; i++)
        {
            if (node->data.array.values[i])
            {
                free_ast(node->data.array.values[i]);
                free(node->data.array.values[i]);
            }
        }
        if (node->data.array.values)
            free(node->data.array.values);
        break;
    case CALL:
        if (node->data.call.name)
            free(node->data.call.name);
        for (int i = 0; i < node->data.call.arg_count; i++)
        {
            if (node->data.call.args[i])
            {
                free_ast(node->data.call.args[i]);
                free(node->data.call.args[i]);
            }
        }
        if (node->data.call.args)
            free(node->data.call.args);
        break;

    case BINARY:
        if (node->data.binary.op)
            free(node->data.binary.op);
        if (node->data.binary.left)
        {
            free_ast(node->data.binary.left);
            free(node->data.binary.left);
        }
        if (node->data.binary.right)
        {
            free_ast(node->data.binary.right);
            free(node->data.binary.right);
        }
        break;

    case CONDITION:
        if (node->data.condition.data.logic.op)
        {
            free(node->data.condition.data.logic.op);
            if (node->data.condition.data.logic.left)
            {
                free_ast(node->data.condition.data.logic.left);
                free(node->data.condition.data.logic.left);
            }
            if (node->data.condition.data.logic.right)
            {
                free_ast(node->data.condition.data.logic.right);
                free(node->data.condition.data.logic.right);
            }
        }
        break;

    case LITERAL:
        if (node->data.string)
            free(node->data.string);
        break;

    case IDENT:
        if (node->data.ident)
            free(node->data.ident);
        break;

    case BLOCK:
    case PROGRAM:
        for (int i = 0; i < node->data.block.stmt_count; i++)
        {
            if (node->data.block.statements[i])
            {
                free_ast(node->data.block.statements[i]);
                free(node->data.block.statements[i]);
            }
        }
        if (node->data.block.statements)
            free(node->data.block.statements);
        break;

    case IF:
        if (node->data.if_stmt.condition)
        {
            free_ast(node->data.if_stmt.condition);
            free(node->data.if_stmt.condition);
        }
        if (node->data.if_stmt.then_branch)
        {
            free_ast(node->data.if_stmt.then_branch);
            free(node->data.if_stmt.then_branch);
        }
        if (node->data.if_stmt.else_branch)
        {
            free_ast(node->data.if_stmt.else_branch);
            free(node->data.if_stmt.else_branch);
        }
        break;

    case LOOP:
        if (node->data.loop_stmt.condition)
        {
            free_ast(node->data.loop_stmt.condition);
            free(node->data.loop_stmt.condition);
        }
        if (node->data.loop_stmt.loop_block)
        {
            free_ast(node->data.loop_stmt.loop_block);
            free(node->data.loop_stmt.loop_block);
        }
        break;

    case FUNC:
        if (node->data.fun_decl.name)
            free(node->data.fun_decl.name);
        for (int i = 0; i < node->data.fun_decl.param_count; i++)
        {
            if (node->data.fun_decl.params[i])
                free(node->data.fun_decl.params[i]);
        }
        if (node->data.fun_decl.params)
            free(node->data.fun_decl.params);
        if (node->data.fun_decl.body)
        {
            free_ast(node->data.fun_decl.body);
            free(node->data.fun_decl.body);
        }
        break;

    case NIL:
    case RETURN:
        break;
    }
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

    case ASSIGN:
        printf("Assign %s\n", node->data.assign.name);
        print_ast(node->data.assign.value, indent + 1);
        break;

    case ARRAY:
        printf("Array\n");
        for (int i = 0; i < indent; i++)
            printf("  ");
        printf("[\n");
        for (int i = 0; i < node->data.array.value_count; i++)
        {
            print_ast(node->data.array.values[i], indent + 1);
        }
        for (int i = 0; i < indent; i++)
            printf("  ");
        printf("]\n");
        break;
    case ARRAYINDEX:
        printf("ArrayIndex\n");
        for (int i = 0; i < indent + 1; i++)
            printf("  ");
        printf("Array: %s\n", node->data.arrayIndex.ident);
        for (int i = 0; i < indent + 1; i++)
            printf("  ");
        printf("Index: \n");
        print_ast(node->data.arrayIndex.index, indent + 2);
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
        if (node->data.condition.data.logic.op)
        {
            printf("Condition %s\n", node->data.condition.data.logic.op);
            print_ast(node->data.condition.data.logic.left, indent + 1);
            print_ast(node->data.condition.data.logic.right, indent + 1);
        }
        else
        {
            printf("Condition %s\n", node->data.condition.data.bl ? "true" : "false");
        }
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
        printf("Func \"%s\" args: [", node->data.fun_decl.name);
        for (int i = 0; i < node->data.fun_decl.param_count; i++)
        {
            printf("%s", node->data.fun_decl.params[i]);
            if (i < node->data.fun_decl.param_count - 1)
                printf(",");
        }
        printf("]\n");
        print_ast(node->data.fun_decl.body, indent + 1);
        break;

        // default:
        //     printf("Unknown node type: %d\n", node->type);
        //     break;
    }
}