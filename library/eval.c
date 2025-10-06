/* eval.c - Complete interpreter with scoping, arrays, and all AST nodes */

#include "eval.h"
#include "parser.h"
#include "hashmap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

/* ===================== Error Handling ===================== */

static void runtime_error(const char *msg)
{
    fprintf(stderr, "Runtime error: %s\n", msg);
}

/* ===================== Hashmap Utilities ===================== */

static uint64_t str_hash(const void *item, uint64_t s0, uint64_t s1)
{
    const char *key = *(char *const *)item;
    return hashmap_sip(key, strlen(key), s0, s1);
}

static int str_cmp(const void *a, const void *b, void *udata)
{
    (void)udata;
    const char *ka = *(char *const *)a;
    const char *kb = *(char *const *)b;
    return strcmp(ka, kb);
}

/* ===================== Environment Implementation ===================== */

Env *env_new(Env *parent)
{
    Env *env = calloc(1, sizeof(Env));
    if (!env)
    {
        runtime_error("out of memory allocating environment");
        exit(EXIT_FAILURE);
    }

    env->parent = parent;
    env->vars = hashmap_new(
        sizeof(struct { char *key; Value val; }),
        0, 0, 0,
        str_hash,
        str_cmp,
        NULL,
        NULL);

    if (!env->vars)
    {
        free(env);
        runtime_error("out of memory allocating hashmap");
        exit(EXIT_FAILURE);
    }

    return env;
}

void env_free(Env *env)
{
    if (!env)
        return;

    /* Free all entries in the hashmap */
    size_t iter = 0;
    void *item;
    while (hashmap_iter(env->vars, &iter, &item))
    {
        typedef struct
        {
            char *key;
            Value val;
        } Entry;
        Entry *entry = (Entry *)item;
        free(entry->key);
        value_free(&entry->val);
    }

    hashmap_free(env->vars);
    free(env);
}

void env_set(Env *env, const char *name, Value val)
{
    if (!env || !name)
        return;

    typedef struct
    {
        char *key;
        Value val;
    } Entry;

    Entry lookup;
    lookup.key = (char *)name;

    /* Check if variable already exists in THIS scope */
    void *existing = hashmap_get(env->vars, &lookup);
    if (existing)
    {
        /* Free old value and update */
        value_free(&((Entry *)existing)->val);
        ((Entry *)existing)->val = val;
    }
    else
    {
        /* Create new entry */
        Entry entry;
        entry.key = strdup(name);
        if (!entry.key)
        {
            runtime_error("out of memory duplicating variable name");
            value_free(&val);
            return;
        }
        entry.val = val;
        hashmap_set(env->vars, &entry);
    }
}

bool env_get(Env *env, const char *name, Value *out)
{
    if (!env || !name || !out)
        return false;

    typedef struct
    {
        char *key;
        Value val;
    } Entry;

    Entry lookup;
    lookup.key = (char *)name;

    const void *found = hashmap_get(env->vars, &lookup);
    if (found)
    {
        *out = value_copy(&((Entry *)found)->val);
        return true;
    }

    /* Search parent scope */
    if (env->parent)
        return env_get(env->parent, name, out);

    return false;
}

bool env_update(Env *env, const char *name, Value val)
{
    if (!env || !name)
        return false;

    typedef struct
    {
        char *key;
        Value val;
    } Entry;

    Entry lookup;
    lookup.key = (char *)name;

    /* Check current scope */
    void *found = hashmap_get(env->vars, &lookup);
    if (found)
    {
        value_free(&((Entry *)found)->val);
        ((Entry *)found)->val = val;
        return true;
    }

    /* Search parent scope */
    if (env->parent)
        return env_update(env->parent, name, val);

    return false;
}

/* ===================== Value Implementation ===================== */

Value value_number(double n)
{
    Value v = {0};
    v.type = VAL_NUMBER;
    v.as.number = n;
    return v;
}

Value value_string(const char *s)
{
    Value v = {0};
    v.type = VAL_STRING;
    v.as.string = s ? strdup(s) : strdup("");
    if (!v.as.string)
    {
        runtime_error("out of memory allocating string");
        return value_null();
    }
    return v;
}

Value value_bool(bool b)
{
    Value v = {0};
    v.type = VAL_BOOL;
    v.as.boolean = b;
    return v;
}

Value value_null(void)
{
    Value v = {0};
    v.type = VAL_NULL;
    return v;
}

Value value_array(void)
{
    Value v = {0};
    v.type = VAL_ARRAY;
    v.as.array.capacity = 8;
    v.as.array.count = 0;
    v.as.array.elements = calloc(v.as.array.capacity, sizeof(Value));
    if (!v.as.array.elements)
    {
        runtime_error("out of memory allocating array");
        return value_null();
    }
    return v;
}

Value value_function(char **params, int param_count, ASTNode *body, Env *closure)
{
    Value v = {0};
    v.type = VAL_FUNCTION;
    v.as.func.params = params;
    v.as.func.param_count = param_count;
    v.as.func.body = body;
    v.as.func.closure = closure;
    return v;
}

Value value_native(NativeFn fn)
{
    Value v = {0};
    v.type = VAL_NATIVE;
    v.as.native.fn = fn;
    return v;
}

void value_array_push(Value *array, Value element)
{
    if (!array || array->type != VAL_ARRAY)
        return;

    if (array->as.array.count >= array->as.array.capacity)
    {
        int new_cap = array->as.array.capacity * 2;
        Value *new_elements = realloc(array->as.array.elements, new_cap * sizeof(Value));
        if (!new_elements)
        {
            runtime_error("out of memory growing array");
            value_free(&element);
            return;
        }
        array->as.array.elements = new_elements;
        array->as.array.capacity = new_cap;
    }

    array->as.array.elements[array->as.array.count++] = element;
}

Value value_array_get(Value *array, int index)
{
    if (!array || array->type != VAL_ARRAY)
        return value_null();

    if (index < 0 || index >= array->as.array.count)
    {
        runtime_error("array index out of bounds");
        return value_null();
    }

    return value_copy(&array->as.array.elements[index]);
}

void value_array_set(Value *array, int index, Value element)
{
    if (!array || array->type != VAL_ARRAY)
    {
        value_free(&element);
        return;
    }

    if (index < 0 || index >= array->as.array.count)
    {
        runtime_error("array index out of bounds");
        value_free(&element);
        return;
    }

    value_free(&array->as.array.elements[index]);
    array->as.array.elements[index] = element;
}

void value_free(Value *v)
{
    if (!v)
        return;

    switch (v->type)
    {
    case VAL_STRING:
        free(v->as.string);
        v->as.string = NULL;
        break;

    case VAL_ARRAY:
        for (int i = 0; i < v->as.array.count; i++)
            value_free(&v->as.array.elements[i]);
        free(v->as.array.elements);
        v->as.array.elements = NULL;
        v->as.array.count = 0;
        v->as.array.capacity = 0;
        break;

    case VAL_FUNCTION:
        /* params, body, and closure are managed by AST/environment */
        break;

    default:
        break;
    }
}

Value value_copy(const Value *v)
{
    if (!v)
        return value_null();

    Value copy = *v;

    switch (v->type)
    {
    case VAL_STRING:
        if (v->as.string)
        {
            copy.as.string = strdup(v->as.string);
            if (!copy.as.string)
            {
                runtime_error("out of memory copying string");
                return value_null();
            }
        }
        break;

    case VAL_ARRAY:
    {
        copy.as.array.elements = calloc(v->as.array.capacity, sizeof(Value));
        if (!copy.as.array.elements)
        {
            runtime_error("out of memory copying array");
            return value_null();
        }
        copy.as.array.capacity = v->as.array.capacity;
        copy.as.array.count = v->as.array.count;

        for (int i = 0; i < v->as.array.count; i++)
            copy.as.array.elements[i] = value_copy(&v->as.array.elements[i]);
        break;
    }

    default:
        break;
    }

    return copy;
}

bool value_is_truthy(const Value *v)
{
    if (!v)
        return false;

    switch (v->type)
    {
    case VAL_NULL:
        return false;
    case VAL_BOOL:
        return v->as.boolean;
    case VAL_NUMBER:
        return v->as.number != 0.0;
    case VAL_STRING:
        return v->as.string && v->as.string[0] != '\0';
    case VAL_ARRAY:
        return v->as.array.count > 0;
    case VAL_FUNCTION:
    case VAL_NATIVE:
        return true;
    default:
        return false;
    }
}

void value_print(const Value *v)
{
    if (!v)
    {
        printf("null");
        return;
    }

    switch (v->type)
    {
    case VAL_NUMBER:
        printf("%g", v->as.number);
        break;
    case VAL_STRING:
        printf("\"%s\"", v->as.string ? v->as.string : "");
        break;
    case VAL_BOOL:
        printf("%s", v->as.boolean ? "true" : "false");
        break;
    case VAL_NULL:
        printf("null");
        break;
    case VAL_ARRAY:
        printf("[");
        for (int i = 0; i < v->as.array.count; i++)
        {
            value_print(&v->as.array.elements[i]);
            if (i < v->as.array.count - 1)
                printf(", ");
        }
        printf("]");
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

/* ===================== Evaluation Helpers ===================== */

static inline EvalResult result_value(Value v)
{
    return (EvalResult){v, false};
}

static inline EvalResult result_return(Value v)
{
    return (EvalResult){v, true};
}

/* ===================== Binary Operations ===================== */

static EvalResult eval_binary(ASTNode *node, Env *env)
{
    if (!node || !env)
        return result_value(value_null());

    EvalResult left_result = eval(node->data.binary.left, env);
    if (left_result.did_return)
        return left_result;

    EvalResult right_result = eval(node->data.binary.right, env);
    if (right_result.did_return)
    {
        value_free(&left_result.value);
        return right_result;
    }

    Value result = value_null();

    /* Both operands must be numbers */
    if (left_result.value.type == VAL_NUMBER && right_result.value.type == VAL_NUMBER)
    {
        double a = left_result.value.as.number;
        double b = right_result.value.as.number;
        const char *op = node->data.binary.op;

        if (strcmp(op, "+") == 0)
            result = value_number(a + b);
        else if (strcmp(op, "-") == 0)
            result = value_number(a - b);
        else if (strcmp(op, "*") == 0)
            result = value_number(a * b);
        else if (strcmp(op, "/") == 0)
        {
            if (b == 0.0)
            {
                runtime_error("division by zero");
                result = value_null();
            }
            else
                result = value_number(a / b);
        }
        else if (strcmp(op, "%") == 0)
        {
            if (b == 0.0)
            {
                runtime_error("modulo by zero");
                result = value_null();
            }
            else
                result = value_number((long)a % (long)b);
        }
        else
        {
            runtime_error("unknown binary operator");
        }
    }
    else
    {
        runtime_error("binary operation requires numeric operands");
    }

    value_free(&left_result.value);
    value_free(&right_result.value);

    return result_value(result);
}

/* ===================== Comparison Operations ===================== */

static EvalResult eval_condition(ASTNode *node, Env *env)
{
    if (!node || !env)
        return result_value(value_null());

    LogicalExpr op = node->data.condition.op;

    /* Short-circuit evaluation for AND/OR */
    if (op == AND)
    {
        EvalResult left = eval(node->data.condition.left, env);
        if (left.did_return)
            return left;

        if (!value_is_truthy(&left.value))
        {
            value_free(&left.value);
            return result_value(value_bool(false));
        }

        value_free(&left.value);
        EvalResult right = eval(node->data.condition.right, env);
        if (right.did_return)
            return right;

        bool result = value_is_truthy(&right.value);
        value_free(&right.value);
        return result_value(value_bool(result));
    }

    if (op == OR)
    {
        EvalResult left = eval(node->data.condition.left, env);
        if (left.did_return)
            return left;

        if (value_is_truthy(&left.value))
        {
            value_free(&left.value);
            return result_value(value_bool(true));
        }

        value_free(&left.value);
        EvalResult right = eval(node->data.condition.right, env);
        if (right.did_return)
            return right;

        bool result = value_is_truthy(&right.value);
        value_free(&right.value);
        return result_value(value_bool(result));
    }

    /* Evaluate both operands for comparison operators */
    EvalResult left = eval(node->data.condition.left, env);
    if (left.did_return)
        return left;

    EvalResult right = eval(node->data.condition.right, env);
    if (right.did_return)
    {
        value_free(&left.value);
        return right;
    }

    bool result = false;

    /* Number comparison */
    if (left.value.type == VAL_NUMBER && right.value.type == VAL_NUMBER)
    {
        double a = left.value.as.number;
        double b = right.value.as.number;

        switch (op)
        {
        case EQ:
            result = (a == b);
            break;
        case NE:
            result = (a != b);
            break;
        case GT:
            result = (a > b);
            break;
        case LT:
            result = (a < b);
            break;
        case GE:
            result = (a >= b);
            break;
        case LE:
            result = (a <= b);
            break;
        default:
            result = false;
            break;
        }
    }
    /* String comparison */
    else if (left.value.type == VAL_STRING && right.value.type == VAL_STRING)
    {
        int cmp = strcmp(left.value.as.string, right.value.as.string);

        switch (op)
        {
        case EQ:
            result = (cmp == 0);
            break;
        case NE:
            result = (cmp != 0);
            break;
        case GT:
            result = (cmp > 0);
            break;
        case LT:
            result = (cmp < 0);
            break;
        case GE:
            result = (cmp >= 0);
            break;
        case LE:
            result = (cmp <= 0);
            break;
        default:
            runtime_error("unsupported string comparison operator");
            break;
        }
    }
    /* Boolean comparison */
    else if (left.value.type == VAL_BOOL && right.value.type == VAL_BOOL)
    {
        switch (op)
        {
        case EQ:
            result = (left.value.as.boolean == right.value.as.boolean);
            break;
        case NE:
            result = (left.value.as.boolean != right.value.as.boolean);
            break;
        default:
            runtime_error("unsupported boolean comparison operator");
            break;
        }
    }
    /* Fallback: compare truthiness for EQ/NE */
    else
    {
        bool a_truthy = value_is_truthy(&left.value);
        bool b_truthy = value_is_truthy(&right.value);

        switch (op)
        {
        case EQ:
            result = (a_truthy == b_truthy);
            break;
        case NE:
            result = (a_truthy != b_truthy);
            break;
        default:
            runtime_error("incompatible types for comparison");
            break;
        }
    }

    value_free(&left.value);
    value_free(&right.value);

    return result_value(value_bool(result));
}

/* ===================== Array Operations ===================== */

static EvalResult eval_array(ASTNode *node, Env *env)
{
    if (!node || !env)
        return result_value(value_null());

    Value arr = value_array();

    for (int i = 0; i < node->data.array.value_count; i++)
    {
        EvalResult elem_result = eval(node->data.array.values[i], env);
        if (elem_result.did_return)
        {
            value_free(&arr);
            return elem_result;
        }
        value_array_push(&arr, elem_result.value);
    }

    return result_value(arr);
}

static EvalResult eval_array_index(ASTNode *node, Env *env)
{
    if (!node || !env)
        return result_value(value_null());

    /* Evaluate the array expression */
    EvalResult arr_result = eval(node->data.arrayIndex.ident, env);
    if (arr_result.did_return)
        return arr_result;

    /* Evaluate the index expression */
    EvalResult idx_result = eval(node->data.arrayIndex.index, env);
    if (idx_result.did_return)
    {
        value_free(&arr_result.value);
        return idx_result;
    }

    /* Index must be a number */
    if (idx_result.value.type != VAL_NUMBER)
    {
        runtime_error("array index must be a number");
        value_free(&arr_result.value);
        value_free(&idx_result.value);
        return result_value(value_null());
    }

    int index = (int)idx_result.value.as.number;

    /* Array must be an array */
    if (arr_result.value.type != VAL_ARRAY)
    {
        runtime_error("cannot index non-array value");
        value_free(&arr_result.value);
        value_free(&idx_result.value);
        return result_value(value_null());
    }

    Value element = value_array_get(&arr_result.value, index);

    value_free(&arr_result.value);
    value_free(&idx_result.value);

    return result_value(element);
}

/* ===================== Function Calls ===================== */

static Value call_function(Value func, int argc, ASTNode **args, Env *env)
{
    if (!args && argc > 0)
        return value_null();

    /* Evaluate arguments */
    Value *argv = NULL;
    if (argc > 0)
    {
        argv = calloc(argc, sizeof(Value));
        if (!argv)
        {
            runtime_error("out of memory allocating arguments");
            return value_null();
        }

        for (int i = 0; i < argc; i++)
        {
            EvalResult arg_result = eval(args[i], env);
            if (arg_result.did_return)
            {
                /* Early return - clean up already evaluated args */
                for (int j = 0; j < i; j++)
                    value_free(&argv[j]);
                free(argv);
                return arg_result.value;
            }
            argv[i] = arg_result.value;
        }
    }

    Value result = value_null();

    /* Call native function */
    if (func.type == VAL_NATIVE)
    {
        result = func.as.native.fn(argc, argv);
    }
    /* Call user-defined function */
    else if (func.type == VAL_FUNCTION)
    {
        /* Create new environment for function scope */
        Env *call_env = env_new(func.as.func.closure);

        /* Bind parameters */
        for (int i = 0; i < func.as.func.param_count; i++)
        {
            Value param_val = (i < argc) ? value_copy(&argv[i]) : value_null();
            env_set(call_env, func.as.func.params[i], param_val);
        }

        /* Execute function body */
        EvalResult body_result = eval(func.as.func.body, call_env);
        result = body_result.value;

        /* Free function scope */
        env_free(call_env);
    }
    else
    {
        runtime_error("attempt to call non-function value");
    }

    /* Clean up arguments */
    if (argv)
    {
        for (int i = 0; i < argc; i++)
            value_free(&argv[i]);
        free(argv);
    }

    return result;
}

/* ===================== Core Evaluation ===================== */

EvalResult eval(ASTNode *node, Env *env)
{
    if (!node || !env)
        return result_value(value_null());

    switch (node->type)
    {
    case PROGRAM:
    {
        /* Program uses the global environment - no new scope */
        Value last = value_null();
        for (int i = 0; i < node->data.block.stmt_count; i++)
        {
            value_free(&last);
            EvalResult stmt_result = eval(node->data.block.statements[i], env);
            if (stmt_result.did_return)
                return stmt_result;
            last = stmt_result.value;
        }
        return result_value(last);
    }

    case BLOCK:
    {
        /* Create new scope for block */
        Env *block_env = env_new(env);

        Value last = value_null();
        for (int i = 0; i < node->data.block.stmt_count; i++)
        {
            value_free(&last);
            EvalResult stmt_result = eval(node->data.block.statements[i], block_env);
            if (stmt_result.did_return)
            {
                env_free(block_env);
                return stmt_result;
            }
            last = stmt_result.value;
        }

        /* Free block scope */
        env_free(block_env);
        return result_value(last);
    }

    case NUMBER:
        return result_value(value_number(node->data.number));

    case STRING:
        return result_value(value_string(node->data.string));

    case BOOLEAN:
        return result_value(value_bool(node->data.boolean));

    case ARRAY:
        return eval_array(node, env);

    case ARRAYINDEX:
        return eval_array_index(node, env);

    case IDENT:
    {
        Value v;
        if (!env_get(env, node->data.ident, &v))
        {
            fprintf(stderr, "Runtime error: undefined variable '%s'\n", node->data.ident);
            return result_value(value_null());
        }
        return result_value(v);
    }

    case VAR_DECL:
    {
        EvalResult val_result = eval(node->data.var_decl.value, env);
        if (val_result.did_return)
            return val_result;

        /* Declare in current scope */
        env_set(env, node->data.var_decl.name, val_result.value);
        return result_value(value_copy(&val_result.value));
    }

    case ASSIGN:
    {
        if (node->data.assign.arrayIndex)
        {
            /* Evaluate the array variable */
            Value array;
            if (!env_get(env, node->data.assign.name, &array))
            {
                fprintf(stderr, "Runtime error: undefined variable '%s'\n", node->data.assign.name);
                return result_value(value_null());
            }

            /* Ensure the variable is an array */
            if (array.type != VAL_ARRAY)
            {
                runtime_error("cannot index non-array value");
                value_free(&array);
                return result_value(value_null());
            }

            /* Evaluate the index */
            EvalResult index_result = eval(node->data.assign.index, env);
            if (index_result.did_return)
            {
                value_free(&array);
                return index_result;
            }

            /* Ensure the index is a number */
            if (index_result.value.type != VAL_NUMBER)
            {
                runtime_error("array index must be a number");
                value_free(&array);
                value_free(&index_result.value);
                return result_value(value_null());
            }

            int index = (int)index_result.value.as.number;

            /* Evaluate the value to assign */
            EvalResult val_result = eval(node->data.assign.value, env);
            if (val_result.did_return)
            {
                value_free(&array);
                value_free(&index_result.value);
                return val_result;
            }

            /* Perform the assignment */
            value_array_set(&array, index - 1, val_result.value);

            /* Update the array in the environment */
            env_update(env, node->data.assign.name, array);

            value_free(&index_result.value);
            return result_value(value_copy(&val_result.value));
        }
        else
        {
            EvalResult val_result = eval(node->data.assign.value, env);
            if (val_result.did_return)
                return val_result;

            /* Update existing variable (searches up scope chain) */
            if (!env_update(env, node->data.assign.name, value_copy(&val_result.value)))
            {
                /* If not found, create in current scope */
                fprintf(stderr, "Runtime error: undefined variable '%s'\n", node->data.assign.name);
                value_free(&val_result.value);
                return result_value(value_null());
            }
            return result_value(val_result.value);
        }
    }

    case BINARY:
        return eval_binary(node, env);

    case CONDITION:
        return eval_condition(node, env);

    case IF:
    {
        EvalResult cond_result = eval(node->data.if_stmt.condition, env);
        if (cond_result.did_return)
            return cond_result;

        bool truthy = value_is_truthy(&cond_result.value);
        value_free(&cond_result.value);

        if (truthy)
            return eval(node->data.if_stmt.then_branch, env);
        else if (node->data.if_stmt.else_branch)
            return eval(node->data.if_stmt.else_branch, env);

        return result_value(value_null());
    }

    case LOOP:
    {
        Value last = value_null();

        while (true)
        {
            EvalResult cond_result = eval(node->data.loop_stmt.condition, env);
            if (cond_result.did_return)
            {
                value_free(&last);
                return cond_result;
            }

            bool truthy = value_is_truthy(&cond_result.value);
            value_free(&cond_result.value);

            if (!truthy)
                break;

            value_free(&last);
            EvalResult body_result = eval(node->data.loop_stmt.loop_block, env);
            if (body_result.did_return)
                return body_result;

            last = body_result.value;
        }

        return result_value(last);
    }

    case FUNC:
    {
        Value fn = value_function(
            node->data.fun_decl.params,
            node->data.fun_decl.param_count,
            node->data.fun_decl.body,
            env);
        env_set(env, node->data.fun_decl.name, fn);
        return result_value(value_copy(&fn));
    }

    case CALL:
    {
        Value fn;
        if (!env_get(env, node->data.call.name, &fn))
        {
            fprintf(stderr, "Runtime error: undefined function '%s'\n",
                    node->data.call.name);
            return result_value(value_null());
        }

        Value result = call_function(fn, node->data.call.arg_count,
                                     node->data.call.args, env);
        value_free(&fn);
        return result_value(result);
    }

    case RETURN:
    {
        if (node->data.ret.value)
        {
            EvalResult val_result = eval(node->data.ret.value, env);
            return result_return(val_result.value);
        }
        return result_return(value_null());
    }

    case NIL:
        return result_value(value_null());

    default:
        fprintf(stderr, "Runtime error: unhandled AST node type %d\n", node->type);
        return result_value(value_null());
    }
}

/* ===================== Native Functions ===================== */

static Value native_print(int argc, Value *argv)
{
    for (int i = 0; i < argc; i++)
    {
        value_print(&argv[i]);
        if (i < argc - 1)
            printf(" ");
    }
    printf("\n");
    return value_null();
}

static Value native_len(int argc, Value *argv)
{
    if (argc != 1)
    {
        runtime_error("len() takes exactly 1 argument");
        return value_null();
    }

    if (argv[0].type == VAL_ARRAY)
        return value_number(argv[0].as.array.count);
    else if (argv[0].type == VAL_STRING)
        return value_number(strlen(argv[0].as.string));
    else
    {
        runtime_error("len() requires array or string");
        return value_null();
    }
}

static Value native_push(int argc, Value *argv)
{
    if (argc != 2)
    {
        runtime_error("push() takes exactly 2 arguments");
        return value_null();
    }

    if (argv[0].type != VAL_ARRAY)
    {
        runtime_error("push() requires array as first argument");
        return value_null();
    }

    value_array_push(&argv[0], value_copy(&argv[1]));
    return value_null();
}

static Value native_type(int argc, Value *argv)
{
    if (argc != 1)
    {
        runtime_error("type() takes exactly 1 argument");
        return value_null();
    }

    switch (argv[0].type)
    {
    case VAL_NUMBER:
        return value_string("number");
    case VAL_STRING:
        return value_string("string");
    case VAL_BOOL:
        return value_string("bool");
    case VAL_NULL:
        return value_string("null");
    case VAL_ARRAY:
        return value_string("array");
    case VAL_FUNCTION:
        return value_string("function");
    case VAL_NATIVE:
        return value_string("native");
    default:
        return value_string("unknown");
    }
}

static void register_natives(Env *env)
{
    env_set(env, "print", value_native(native_print));
    env_set(env, "len", value_native(native_len));
    env_set(env, "push", value_native(native_push));
    env_set(env, "type", value_native(native_type));
}

/* ===================== Interpreter Entry Point ===================== */

void interpret(ASTNode *root)
{
    if (!root)
    {
        fprintf(stderr, "Error: null AST root\n");
        return;
    }

    /* Create global environment with native functions */
    Env *global = env_new(NULL);
    register_natives(global);

    /* Evaluate the program */
    EvalResult result = eval(root, global);

    /* Print final result if not from return statement */
    // if (!result.did_return && result.value.type != VAL_NULL)
    // {
    //     value_print(&result.value);
    //     printf("\n");
    // }

    /* Cleanup */
    value_free(&result.value);
    env_free(global);
}