init_window 800,600,"Demo"
set_target_fps 60
var ball_x = 0
var ball_y = 0
loop [window_should_close] == false
    begin_drawing
    clear_bg

    draw_circle ball_x,ball_y,50
    set ball_y = ball_y + 1
    set ball_x = ball_x + 1

    end_drawing
end

close_window
