#include "natives.h"

static Value native_isnum(int argc, Value *argv)
{
    return value_bool(argc == 1 && argv[0].type == VAL_NUMBER);
}
static Value native_isstr(int argc, Value *argv)
{
    return value_bool(argc == 1 && argv[0].type == VAL_STRING);
}
static Value native_isarr(int argc, Value *argv)
{
    return value_bool(argc == 1 && argv[0].type == VAL_ARRAY);
}
static Value native_isnull(int argc, Value *argv)
{
    return value_bool(argc == 1 && argv[0].type == VAL_NULL);
}

void register_datatype_natives(Env *env)
{
    env_set(env, "isnum", value_native(native_isnum));
    env_set(env, "isstr", value_native(native_isstr));
    env_set(env, "isarr", value_native(native_isarr));
    env_set(env, "isnull", value_native(native_isnull));
}
