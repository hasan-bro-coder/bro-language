#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "./library/help.h"
#include "./library/hashmap.h"
#include "./library/lexer.h"
#include "./library/parser.h"

/* ===================== Types ===================== */

typedef enum
{
    VAL_NUMBER,
    VAL_STRING,
    VAL_BOOL,
    VAL_NULL,
    VAL_FUNCTION, // user defined
    VAL_NATIVE    // C native
} ValueType;

typedef struct Env Env;
typedef struct Value Value;

struct Value
{
    ValueType type;
    union
    {
        double number;
        char *string;
        int boolean;
        bool null;
        struct
        {
            char **params;
            int param_count;
            ASTNode *body;
            Env *closure;
        } func;
        struct
        {
            Value (*fn)(int argc, Value *argv);
        } native;
    } val;
};

struct Env
{
    Env *parent;
    struct hashmap *vars;
};

/* ===================== Return Handling ===================== */

typedef struct
{
    Value value;
    bool did_return;
} EvalResult;

static EvalResult eval_node(ASTNode *node, Env *env); // forward

/* ===================== Utilities ===================== */

static uint64_t str_hash(const void *item, uint64_t s0, uint64_t s1)
{
    const char *key = *(char *const *)item;
    return hashmap_sip(key, strlen(key), s0, s1);
}
static int str_cmp(const void *a, const void *b, void *_udata)
{
    const char *ka = *(char *const *)a;
    const char *kb = *(char *const *)b;
    return strcmp(ka, kb);
}
static void str_free(void *item)
{
    free(*(char **)item);
}

static Env *env_new(Env *parent)
{
    Env *e = calloc(1, sizeof(Env));
    e->parent = parent;
    e->vars = hashmap_new(sizeof(struct {char *key; Value val; }), 0,
                          0, 0,
                          str_hash,
                          str_cmp,
                          str_free,
                          NULL);
    return e;
}

static void env_set(Env *e, const char *name, Value v)
{
    struct
    {
        char *key;
        Value val;
    } entry;
    entry.key = strdup(name);
    entry.val = v;
    hashmap_set(e->vars, &entry);
}

static bool env_get(Env *e, const char *name, Value *out)
{
    struct
    {
        char *key;
        Value as;
    } lookup;
    lookup.key = (char *)name;
    const void *found = hashmap_get(e->vars, &lookup);
    if (found)
    {
        *out = ((typeof(lookup) *)found)->as;
        return true;
    }
    if (e->parent)
        return env_get(e->parent, name, out);
    return false;
}

/* value constructors */
static Value make_number(double n)
{
    Value v;
    v.type = VAL_NUMBER;
    v.val.number = n;
    return v;
}
static Value make_string(const char *s)
{
    Value v;
    v.type = VAL_STRING;
    v.val.string = strdup(s);
    return v;
}
static Value make_bool(int b)
{
    Value v;
    v.type = VAL_BOOL;
    v.val.boolean = b;
    return v;
}
static Value make_null()
{
    Value v;
    v.type = VAL_NULL;
    v.val.null = true;
    return v;
}
static Value make_function(char **params, int pc, ASTNode *body, Env *closure)
{
    Value v;
    v.type = VAL_FUNCTION;
    v.val.func.params = params;
    v.val.func.param_count = pc;
    v.val.func.body = body;
    v.val.func.closure = closure;
    return v;
}

/* ===================== Evaluation Helpers ===================== */

static EvalResult wrap(Value v) { return (EvalResult){v, false}; }
static EvalResult wrap_return(Value v) { return (EvalResult){v, true}; }

static EvalResult eval_binary(ASTNode *node, Env *env)
{
    EvalResult l = eval_node(node->data.binary.left, env);
    EvalResult r = eval_node(node->data.binary.right, env);
    if (l.value.type != VAL_NUMBER || r.value.type != VAL_NUMBER)
    {
        fprintf(stderr, "Runtime error: binary op on non-number\n");
        return wrap(make_null());
    }
    double a = l.value.val.number, b = r.value.val.number;
    if (strcmp(node->data.binary.op, "+") == 0)
        return wrap(make_number(a + b));
    if (strcmp(node->data.binary.op, "-") == 0)
        return wrap(make_number(a - b));
    if (strcmp(node->data.binary.op, "*") == 0)
        return wrap(make_number(a * b));
    if (strcmp(node->data.binary.op, "/") == 0)
        return wrap(make_number(a / b));
    fprintf(stderr, "Unknown operator %s\n", node->data.binary.op);
    return wrap(make_null());
}

static Value call_function(Value func, int argc, ASTNode **args, Env *env)
{
    Value argv[argc];
    for (int i = 0; i < argc; i++)
        argv[i] = eval_node(args[i], env).value;

    if (func.type == VAL_NATIVE)
        return func.val.native.fn(argc, argv);

    if (func.type == VAL_FUNCTION)
    {
        Env *call_env = env_new(func.val.func.closure);
        for (int i = 0; i < func.val.func.param_count; i++)
        {
            if (i < argc)
                env_set(call_env, func.val.func.params[i], argv[i]);
            else
                env_set(call_env, func.val.func.params[i], make_null());
        }
        EvalResult res = eval_node(func.val.func.body, call_env);
        hashmap_free(call_env->vars);
        free(call_env);
        return res.value;
    }

    fprintf(stderr, "Attempt to call non-function\n");
    return make_null();
}
static bool is_truthy(Value v)
{
    switch (v.type)
    {
    case VAL_NULL:
        return false;
    case VAL_BOOL:
        return v.val.boolean != 0;
    case VAL_NUMBER:
        return v.val.number != 0.0;
    case VAL_STRING:
        return v.val.string && v.val.string[0] != '\0';
    case VAL_FUNCTION:
    case VAL_NATIVE:
        return true;
    default:
        return false;
    }
}

EvalResult eval_condition(ASTNode *node, Env *env)
{
    /* boolean literal (no operator) */
    // if (node->data.condition)
    // {
    // return wrap(make_bool(node->data.bol));
    // }

    LogicalExpr op = node->data.condition.op;

    /* Short-circuit logic first */
    if (op == AND)
    {
        EvalResult L = eval_node(node->data.condition.left, env);
        if (L.did_return)
            return L;
        if (!is_truthy(L.value))
            return wrap(make_bool(false));
        EvalResult R = eval_node(node->data.condition.right, env);
        if (R.did_return)
            return R;
        return wrap(make_bool(is_truthy(R.value)));
    }
    if (op == OR)
    {
        EvalResult L = eval_node(node->data.condition.left, env);
        if (L.did_return)
            return L;
        if (is_truthy(L.value))
            return wrap(make_bool(true));
        EvalResult R = eval_node(node->data.condition.right, env);
        if (R.did_return)
            return R;
        return wrap(make_bool(is_truthy(R.value)));
    }

    /* Evaluate operands once for comparisons */
    EvalResult L = eval_node(node->data.condition.left, env);
    if (L.did_return)
        return L;
    EvalResult R = eval_node(node->data.condition.right, env);
    if (R.did_return)
        return R;

    bool res = false;

    /* If both numbers, handle all comparisons directly */
    if (L.value.type == VAL_NUMBER && R.value.type == VAL_NUMBER)
    {
        double a = L.value.val.number;
        double b = R.value.val.number;
        switch (op)
        {
        case EQ:
            res = (a == b);
            break;
        case NE:
            res = (a != b);
            break;
        case GT:
            res = (a > b);
            break;
        case LT:
            res = (a < b);
            break;
        case GE:
            res = (a >= b);
            break;
        case LE:
            res = (a <= b);
            break;
        default:
            res = false;
            break;
        }
        return wrap(make_bool(res));
    }

    /* String equality/inequality */
    if (L.value.type == VAL_STRING && R.value.type == VAL_STRING)
    {
        if (op == EQ)
            return wrap(make_bool(strcmp(L.value.val.string,
                                         R.value.val.string) == 0));
        if (op == NE)
            return wrap(make_bool(strcmp(L.value.val.string,
                                         R.value.val.string) != 0));
        fprintf(stderr, "Unsupported string operator in condition\n");
        return wrap(make_null());
    }

    /* Boolean equality/inequality */
    if (L.value.type == VAL_BOOL && R.value.type == VAL_BOOL)
    {
        if (op == EQ)
            return wrap(make_bool(L.value.val.boolean ==
                                  R.value.val.boolean));
        if (op == NE)
            return wrap(make_bool(L.value.val.boolean !=
                                  R.value.val.boolean));
        fprintf(stderr, "Unsupported bool operator in condition\n");
        return wrap(make_null());
    }

    /* Fallback: compare truthiness for == / != only */
    if (op == EQ)
        return wrap(make_bool(is_truthy(L.value) == is_truthy(R.value)));
    if (op == NE)
        return wrap(make_bool(is_truthy(L.value) != is_truthy(R.value)));

    fprintf(stderr, "Runtime error: incompatible types for comparison\n");
    return wrap(make_null());
}

/* ===================== Core Evaluation ===================== */

static EvalResult eval_node(ASTNode *node, Env *env)
{
    switch (node->type)
    {
    case PROGRAM:
    case BLOCK:
    {
        Value last = make_null();
        for (int i = 0; i < node->data.block.stmt_count; i++)
        {
            EvalResult r = eval_node(node->data.block.statements[i], env);
            if (r.did_return)
                return r;
            last = r.value;
        }
        return wrap(last);
    }
    case FUNC:
    {
        Value fn = make_function(node->data.fun_decl.params,
                                 node->data.fun_decl.param_count,
                                 node->data.fun_decl.body,
                                 env);
        env_set(env, node->data.fun_decl.name, fn);
        return wrap(fn);
    }
    case CALL:
    {
        Value fn;
        if (!env_get(env, node->data.call.name, &fn))
        {
            fprintf(stderr, "Undefined function '%s'\n", node->data.call.name);
            return wrap(make_null());
        }
        return wrap(call_function(fn,
                                  node->data.call.arg_count,
                                  node->data.call.args,
                                  env));
    }
    case LITERAL:
    {
        if (node->data.string)
        {
            return wrap(make_string(node->data.string));
        }
        return wrap(make_number(node->data.number));
    }
    case IDENT:
    {
        Value v;
        if (!env_get(env, node->data.ident, &v))
        {
            fprintf(stderr, "Undefined variable '%s'\n", node->data.ident);
            return wrap(make_null());
        }
        return wrap(v);
    }
    case VAR_DECL:
    case ASSIGN:
    {
        EvalResult r = eval_node(node->data.assign.value, env);
        env_set(env, node->data.assign.name, r.value);
        return wrap(r.value);
    }
    case BINARY:
        return eval_binary(node, env);
    case CONDITION:
    {
        return eval_condition(node, env);
    }
    case RETURN:
    {
        Value v = make_null();
        if (node->data.ret.value)
            v = eval_node(node->data.ret.value, env).value;
        return wrap_return(v);
    }

    /* ===== NEW: IF statement ===== */
    case IF:
    {
        EvalResult cond = eval_node(node->data.if_stmt.condition, env);
        bool truthy = false;
        if (cond.value.type == VAL_BOOL)
            truthy = cond.value.val.boolean;
        else if (cond.value.type == VAL_NUMBER)
            truthy = cond.value.val.number != 0;
        else if (cond.value.type == VAL_NULL)
            truthy = false;
        else
            truthy = true;
        if (truthy)
            return eval_node(node->data.if_stmt.then_branch, env);
        else if (node->data.if_stmt.else_branch)
            return eval_node(node->data.if_stmt.else_branch, env);
        return wrap(make_null());
    }

    /* ===== NEW: WHILE loop ===== */
    case LOOP:
    {
        Value last = make_null();
        for (;;)
        {
            EvalResult cond = eval_node(node->data.loop_stmt.condition, env);
            bool truthy = false;
            if (cond.value.type == VAL_BOOL)
                truthy = cond.value.val.boolean;
            else if (cond.value.type == VAL_NUMBER)
                truthy = cond.value.val.number != 0;
            else if (cond.value.type == VAL_NULL)
                truthy = false;
            else
                truthy = true;
            if (!truthy)
                break;

            EvalResult body = eval_node(node->data.loop_stmt.loop_block, env);
            if (body.did_return)
                return body;
            last = body.value;
        }
        return wrap(last);
    }

    default:
        fprintf(stderr, "Eval: unhandled AST node %d\n", node->type);
        return wrap(make_null());
    }
}

/* ===================== Native Functions ===================== */

static Value native_print(int argc, Value *argv)
{
    for (int i = 0; i < argc; i++)
    {
        if (argv[i].type == VAL_NUMBER)
            printf("%g ", argv[i].val.number);
        else if (argv[i].type == VAL_STRING)
            printf("%s ", argv[i].val.string);
        else if (argv[i].type == VAL_BOOL)
            printf(argv[i].val.boolean ? "true " : "false ");
        else if (argv[i].type == VAL_NULL)
            printf("null ");
    }
    printf("\n");
    return make_null();
}

static void register_natives(Env *env)
{
    Value v;
    v.type = VAL_NATIVE;
    v.val.native.fn = native_print;
    env_set(env, "print", v);
}

/* ===================== Entry ===================== */

void print_value(Value v)
{
    switch (v.type)
    {
    case VAL_NUMBER:
        printf("%g", v.val.number);
        break;
    case VAL_STRING:
        printf("\"%s\"", v.val.string ? v.val.string : "");
        break;
    case VAL_BOOL:
        printf(v.val.boolean ? "true" : "false");
        break;
    case VAL_NULL:
        printf("null");
        break;
    case VAL_FUNCTION:
        printf("<function>");
        break;
    case VAL_NATIVE:
        printf("<native fn>");
        break;
    default:
        printf("<unknown>");
        break;
    }
}

void interpret(ASTNode *root)
{
    Env *global = env_new(NULL);
    register_natives(global);
    EvalResult res = eval_node(root, global);
    print_value(res.value);
    hashmap_free(global->vars);
    free(global);
}

/* ---------------- I/O helpers ---------------- */

char *readfile(char *name)
{
    FILE *f = fopen(name, "r");
    if (!f)
    {
        fprintf(stderr, "cannot open %s\n", name);
        exit(1);
    }
    fseek(f, 0, SEEK_END);
    long length = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *data = malloc(length + 1);
    if (!data)
    {
        fprintf(stderr, "Memory allocation failed\n");
        fclose(f);
        exit(1);
    }

    fread(data, 1, length, f);
    data[length] = '\0';
    fclose(f);
    return data;
}

void run(char *code)
{
    int len = 0;
    printf("Tokens:\n");
    Token **tokens = Lexer(code, strlen(code), &len);
    if (!tokens)
    {
        fprintf(stderr, "Lexer failed");
        exit(1);
    }
    parr(tokens, len);
    printf("\nAST:\n");
    ASTNode ast = {0};
    ast = parse_program(tokens, len);
    print_ast(&ast, 0);
    // printf("\nEVAL:\n");
    // interpret(&ast);
    free_ast(&ast);
    free_lexer(tokens, len);
}

int main()
{
    run(readfile("code.ec"));
    return 0;
}
