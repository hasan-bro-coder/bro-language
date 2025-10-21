#ifndef EVAL_H
#define EVAL_H

#include <stdbool.h>
#include "parser.h"

/* ===================== Value Types ===================== */

typedef enum
{
    VAL_NUMBER,
    VAL_STRING,
    VAL_BOOL,
    VAL_NULL,
    VAL_ARRAY,
    VAL_FUNCTION,
    VAL_NATIVE
} ValueType;

typedef struct Env Env;
typedef struct Value Value;

typedef Value (*NativeFn)(int argc, Value *argv);

struct Value
{
    ValueType type;
    union
    {
        double number;
        char *string;
        bool boolean;
        struct
        {
            Value *elements;
            int count;
            int capacity;
        } array;
        struct
        {
            char **params;
            int param_count;
            ASTNode *body;
            Env *closure;
        } func;
        struct
        {
            NativeFn fn;
        } native;
    } as;
};

struct Env
{
    Env *parent;
    struct hashmap *vars;
};

Env *env_new(Env *parent);

void env_free(Env *env);

void env_set(Env *env, const char *name, Value val);

bool env_get(Env *env, const char *name, Value *out);

bool env_update(Env *env, const char *name, Value val);

Value value_number(double n);
Value value_string(const char *s);
Value value_bool(bool b);
Value value_null(void);
Value value_array(void);
Value value_function(char **params, int param_count, ASTNode *body, Env *closure);
Value value_native(NativeFn fn);

void value_array_push(Value *array, Value element);
Value value_array_get(Value *array, int index);
void value_array_set(Value *array, int index, Value element);

void value_free(Value *v);

Value value_copy(const Value *v);

void runtime_error(const char *msg);

typedef struct
{
    Value value;
    bool did_return;
} EvalResult;

EvalResult eval(ASTNode *node, Env *env);

bool value_is_truthy(const Value *v);

void value_print(const Value *v);

void interpret(ASTNode *root, Env *global);

#endif