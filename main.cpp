#define SDL_MAIN_HANDLED
#include<iostream>
#include<thread>
#include<mutex>

#include<SDL2/SDL.h>
#include<SDL2/SDL_image.h>

#include "my_window.h"
#include "my_surface.h"
#include "my_event.h"
#include "my_func.h"

#include "snake.h"
#include "candy.h"
#include "render.h"
#include "logic.h"

namespace game_index{
    const int grid_width = 40;//一格宽度
    const int grid_height = 40;//一格高度
    int grid_row = 10;//每行格子数
    int grid_col = 10;//每列格子数
    int update_time = 100;//更新蛇的位置的时间
    int init_snake_len = 3;//蛇的初始长度
    const SDL_KeyCode key_for_up = SDLK_UP;
    const SDL_KeyCode key_for_down = SDLK_DOWN;
    const SDL_KeyCode key_for_left = SDLK_LEFT;
    const SDL_KeyCode key_for_right = SDLK_RIGHT;
}

class renderer_scnene : public renderer//场景渲染器
{
private:
    renderer& ren_snake;
    renderer& ren_candy;
public:
    renderer_scnene(my::surface& Target,renderer& Ren_snake,renderer& Ren_candy)
        :renderer(Target),
        ren_snake(Ren_snake),ren_candy(Ren_candy)
    {

    }
    void render() override
    {
        ren_candy.render();
        ren_snake.render();
    }
};

int main()
{
    my::sdl_init_guard init;
    my::window win_main(
        "SnakeGame",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        game_index::grid_width * game_index::grid_col,
        game_index::grid_height * game_index::grid_row,
        SDL_WINDOW_SHOWN
    );

    my::surface white(
        win_main.width(),
        win_main.height(),
        (SDL_PixelFormatEnum)win_main.getSurface()->format->format
    );

    white.fillrect(
        nullptr,
        255,255,255,
        win_main.getSurface()->format
    );//填充为纯白

    my::surface game_over_pic("./game_over.png");//游戏结束图片
    
    my::surface background = white;//复制到背景

    snake s0(0,0,game_index::init_snake_len,snakeMoveDir::DOWN);
    renderer_snake render_s0(s0,background,SDL_MapRGB(win_main.getSurface()->format,255,0,0));    
    
    candy c0;
    c0.eaten = true;
    renderer_candy render_c0(c0,background,SDL_MapRGB(win_main.getSurface()->format,0,0,255));

    renderer_scnene render_scene(background,render_s0,render_c0);

    bool endFlag = false;
    bool gameOver = false;
    my::event e;

    win_main.updateSurface(background);
    Uint64 last_update = SDL_GetTicks64();

    snakeDirUpdater dir_update(s0,render_scene,win_main,e,last_update,white);
    collision_handler handle_collision(s0,c0);

    int score = s0.len();
    while(!endFlag)
    {
        SDL_Delay(20);
        if(score < s0.len())
        {
            std::cout << "Your Score : " << s0.len() - game_index::init_snake_len << std::endl;
            score = s0.len();
        }
        //处理用户输入
        while(e.poll())
        {
            if(e->type == SDL_QUIT)
            {
                endFlag = true;
            }
            else if(gameOver);
            else if(e->type ==SDL_KEYDOWN)
            {
                SDL_Delay(100);
                dir_update();
            }
        }

        if(gameOver)
        {
            continue;
        }
        //处理碰撞
        handle_collision();
        gameOver = handle_collision.gameOver;
        if(gameOver)
        {
            my::surface tmp = game_over_pic;
            tmp.scale_to(win_main.width(),win_main.height());
            win_main.updateSurface(tmp);
        }
        //放置糖果
        if(c0.eaten)
        {
            while(!handle_collision.candy_pos_legal())
            {
                c0 = randomCandy(0,game_index::grid_row - 1,0,game_index::grid_col - 1);
            }
        }

        //更新画面
        Uint64 cur_time = SDL_GetTicks64();
        if(cur_time - last_update >= game_index::update_time)
        {
            s0.move();
            background = white;

            render_scene.render();

            win_main.updateSurface(background);
            last_update = SDL_GetTicks64();
        }
    }

    return 0;
}