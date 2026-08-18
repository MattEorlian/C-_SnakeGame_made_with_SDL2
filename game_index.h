#pragma once

#include<SDL2/SDL.h>

namespace game_index{
    extern const int grid_width;//一格宽度
    extern const int grid_height;//一格高度
    extern int grid_row;//每行格子数
    extern int grid_col;//每列格子数
    extern int update_time;//更新蛇的位置的时间
    extern int init_snake_len;//蛇的初始长度
    extern const SDL_KeyCode key_for_up;//用于操控上的键
    extern const SDL_KeyCode key_for_down;//用于操控下的键
    extern const SDL_KeyCode key_for_left;//用于操控左的键
    extern const SDL_KeyCode key_for_right;//用于操控右的键
}