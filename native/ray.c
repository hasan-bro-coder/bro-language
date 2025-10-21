#include "natives.h"
#include "C:/raylib/raylib/src/raylib.h"

// --- New Native Bindings ---
Value native_init_window(int argc, Value *argv)
{
    int w = argv[0].as.number;
    int h = argv[1].as.number;
    const char *title = argv[2].as.string;
    InitWindow(w, h, title);
    return value_null();
}

Value native_begin_drawing(int argc, Value *argv)
{
    BeginDrawing();
    return value_null();
}

Value native_end_drawing(int argc, Value *argv)
{
    EndDrawing();
    return value_null();
}

Value native_clear_bg(int argc, Value *argv)
{
    Color color = RAYWHITE;
    ClearBackground(color);
    return value_null();
}

Value native_draw_circle(int argc, Value *argv)
{
    int x = argv[0].as.number;
    int y = argv[1].as.number;
    float r = argv[2].as.number;
    DrawCircle(x, y, r, RED);
    return value_null();
}

Value native_window_should_close(int argc, Value *argv)
{
    return value_bool(WindowShouldClose());
}

Value native_close_window(int argc, Value *argv)
{
    CloseWindow();
    return value_null();
}

Value native_draw_rectangle(int argc, Value *argv)
{
    int x = argv[0].as.number;
    int y = argv[1].as.number;
    int w = argv[2].as.number;
    int h = argv[3].as.number;
    DrawRectangle(x, y, w, h, BLUE);
    return value_null();
}

Value native_draw_line(int argc, Value *argv)
{
    int x1 = argv[0].as.number;
    int y1 = argv[1].as.number;
    int x2 = argv[2].as.number;
    int y2 = argv[3].as.number;
    DrawLine(x1, y1, x2, y2, GREEN);
    return value_null();
}

Value native_draw_text(int argc, Value *argv)
{
    const char *text = argv[0].as.string;
    int x = argv[1].as.number;
    int y = argv[2].as.number;
    int size = argv[3].as.number;
    DrawText(text, x, y, size, DARKGRAY);
    return value_null();
}

Value native_get_fps(int argc, Value *argv)
{
    return value_number(GetFPS());
}

Value native_set_target_fps(int argc, Value *argv)
{
    int fps = argv[0].as.number;
    SetTargetFPS(fps);
    return value_null();
}

Value native_get_time(int argc, Value *argv)
{
    return value_number(GetTime());
}

Value native_is_key_down(int argc, Value *argv)
{
    int key = argv[0].as.number;
    return value_bool(IsKeyDown(key));
}

Value native_is_key_pressed(int argc, Value *argv)
{
    int key = argv[0].as.number;
    return value_bool(IsKeyPressed(key));
}

Value native_get_mouse_x(int argc, Value *argv)
{
    return value_number(GetMouseX());
}

Value native_get_mouse_y(int argc, Value *argv)
{
    return value_number(GetMouseY());
}

// --- Register new functions ---
void register_raylib_natives(Env *env)
{
    // previous ones
    env_set(env, "init_window", value_native(native_init_window));
    env_set(env, "begin_drawing", value_native(native_begin_drawing));
    env_set(env, "end_drawing", value_native(native_end_drawing));
    env_set(env, "clear_bg", value_native(native_clear_bg));
    env_set(env, "draw_circle", value_native(native_draw_circle));
    env_set(env, "window_should_close", value_native(native_window_should_close));
    env_set(env, "close_window", value_native(native_close_window));

    // new 10 functions
    env_set(env, "draw_rectangle", value_native(native_draw_rectangle));
    env_set(env, "draw_line", value_native(native_draw_line));
    env_set(env, "draw_text", value_native(native_draw_text));
    env_set(env, "get_fps", value_native(native_get_fps));
    env_set(env, "set_target_fps", value_native(native_set_target_fps));
    env_set(env, "get_time", value_native(native_get_time));
    env_set(env, "is_key_down", value_native(native_is_key_down));
    env_set(env, "is_key_pressed", value_native(native_is_key_pressed));
    env_set(env, "get_mouse_x", value_native(native_get_mouse_x));
    env_set(env, "get_mouse_y", value_native(native_get_mouse_y));
}
