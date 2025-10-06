#include "natives.h"
#include <math.h>

static Value native_sin(int argc, Value *argv)
{
    if (argc != 1)
        return value_null();
    return value_number(sin(argv[0].as.number));
}
static Value native_cos(int argc, Value *argv)
{
    if (argc != 1)
        return value_null();
    return value_number(cos(argv[0].as.number));
}
static Value native_tan(int argc, Value *argv)
{
    if (argc != 1)
        return value_null();
    return value_number(tan(argv[0].as.number));
}
static Value native_sqrt(int argc, Value *argv)
{
    if (argc != 1)
        return value_null();
    return value_number(sqrt(argv[0].as.number));
}
static Value native_pow(int argc, Value *argv)
{
    if (argc != 2)
        return value_null();
    return value_number(pow(argv[0].as.number, argv[1].as.number));
}
static Value native_abs(int argc, Value *argv)
{
    if (argc != 1)
        return value_null();
    return value_number(fabs(argv[0].as.number));
}

void register_math_natives(Env *env)
{
    env_set(env, "sin", value_native(native_sin));
    env_set(env, "cos", value_native(native_cos));
    env_set(env, "tan", value_native(native_tan));
    env_set(env, "sqrt", value_native(native_sqrt));
    env_set(env, "pow", value_native(native_pow));
    env_set(env, "abs", value_native(native_abs));
}
