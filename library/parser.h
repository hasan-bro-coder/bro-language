#ifndef PARSER_H
#define PARSER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "lexer.h" // for Token / TokenType

// ===== AST Types =====
typedef enum
{
    PROGRAM,
    VAR_DECL,
    ASSIGN,
    BLOCK,
    IF,
    LOOP,
    FUNC,
    CALL,
    RETURN,
    CONDITION,
    BINARY,
    LITERAL,
    ARRAY,
    ARRAYINDEX,
    IDENT,
    NIL
} ASTNodeType;

typedef struct ASTNode ASTNode;

// --- Node Payload Structures ---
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
    ASTNode **values;
    int value_count;
} Array;

typedef struct
{
    char *ident;
    ASTNode *index;
} ArrayIndex;

typedef struct
{
    union
    {
        struct
        {
            char *op;
            ASTNode *left;
            ASTNode *right;
        } logic;
        bool bl;
    } data;
} Condition;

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

// ===== AST Node =====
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
        Array array;
        ArrayIndex arrayIndex;
        Call call;
        IfStmt if_stmt;
        LoopStmt loop_stmt;
        FunDecl fun_decl;
        Block block;
        bool null;
    } data;
};

// ===== Parser Context =====
typedef struct
{
    Token **tokens;
    int len;
    int cursor;
} Parser;

// ===== Public API =====
// Parse a full program (tokens are NOT consumed/mutated)
ASTNode parse_program(Token **tokens, int len);

// Pretty-print the AST for debugging
void print_ast(const ASTNode *node, int indent);

// Free an AST tree - call this once after parsing
void free_ast(ASTNode *node);

#endif // PARSER_H