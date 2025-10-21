#ifndef NATIVES_H
#define NATIVES_H

#include "../language/eval.h"

void register_core_natives(Env *env);
void register_math_natives(Env *env);
void register_time_natives(Env *env);
void register_random_natives(Env *env);
void register_datatype_natives(Env *env);
void register_raylib_natives(Env *env);

/* Register everything at once */
static inline void register_all_natives(Env *env)
{
    register_raylib_natives(env);
    register_core_natives(env);
    register_math_natives(env);
    register_time_natives(env);
    register_random_natives(env);
    register_datatype_natives(env);
}

#endif