#include "natives.h"
#include <time.h>
#include <unistd.h>

static Value native_time(int argc, Value *argv)
{
    (void)argc;
    (void)argv;
    return value_number((double)time(NULL));
}

static Value native_sleep(int argc, Value *argv)
{
    if (argc != 1)
        return value_null();
    int sec = (int)argv[0].as.number;
    struct timespec ts;
    ts.tv_sec = sec;
    ts.tv_nsec = ((sec * 100) % 1000) * 1000000;
    nanosleep(&ts, NULL);
    return value_null();
}

void register_time_natives(Env *env)
{
    env_set(env, "time", value_native(native_time));
    env_set(env, "sleep", value_native(native_sleep));
}
