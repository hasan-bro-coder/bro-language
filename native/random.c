#include "natives.h"
#include <stdlib.h>
#include <time.h>

static Value native_rand(int argc, Value *argv)
{
    (void)argc;
    (void)argv;
    return value_number((double)rand() / RAND_MAX);
}

static Value native_randint(int argc, Value *argv)
{
    if (argc != 2)
        return value_null();
    int min = (int)argv[0].as.number;
    int max = (int)argv[1].as.number;
    return value_number(min + rand() % (max - min + 1));
}

// static Value native_choice(int argc, Value *argv)
// {
//     if (argc != 1 || argv[0].type != VAL_ARRAY)
//         return value_null();
//     Array *a = &argv[0].as.array;
//     if (a->value_count == 0)
//         return value_null();
//     int idx = rand() % a->value_count;
//     return value_copy(&a->values[idx]);
// }

void register_random_natives(Env *env)
{
    srand((unsigned)time(NULL));
    env_set(env, "rand", value_native(native_rand));
    env_set(env, "randint", value_native(native_randint));
    // env_set(env, "choice", value_native(native_choice));
}
