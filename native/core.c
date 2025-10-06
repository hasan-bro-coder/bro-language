#include "natives.h"
#include <stdio.h>
#include <string.h>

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
    if (argv[0].type == VAL_STRING)
        return value_number(strlen(argv[0].as.string));

    runtime_error("len() requires array or string");
    return value_null();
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

void register_core_natives(Env *env)
{
    env_set(env, "print", value_native(native_print));
    env_set(env, "len", value_native(native_len));
    env_set(env, "push", value_native(native_push));
    env_set(env, "type", value_native(native_type));
}