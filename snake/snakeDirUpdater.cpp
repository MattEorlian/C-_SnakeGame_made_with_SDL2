#include<string>
#include<list>

#include "render.h"

#include "game_index.h"
#include "my_event.h"
#include "my_surface.h"
#include "my_window.h"

#include "snake.h"


snakeDirUpdater::snakeDirUpdater(snake& Snake_object,renderer& Ren,my::window& TargetWin,my::event& E,Uint64& LastUpdate,my::surface& Blank)
    :snake_object(Snake_object),
    ren(Ren),
    targetWin(TargetWin),
    e(E),
    lastUpdate(LastUpdate),
    blank_canvas(Blank) {}

static bool key_legal(my::event& e)
{
    if(e.whichKey() == game_index::key_for_up
    ||e.whichKey() == game_index::key_for_down
    ||e.whichKey() == game_index::key_for_left
    ||e.whichKey() == game_index::key_for_right)
        return true;
    else return false;
}

static snakeMoveDir key_to_dir(my::event& e)
{
    if(e.whichKey() == game_index::key_for_up) return snakeMoveDir::UP;
    else if(e.whichKey() == game_index::key_for_down) return snakeMoveDir::DOWN;
    else if(e.whichKey() == game_index::key_for_left) return snakeMoveDir::LEFT;
    else if(e.whichKey() == game_index::key_for_right) return snakeMoveDir::RIGHT;
    else throw std::invalid_argument("e.whichKey() can not be interpreted as snakeMoveDir.");
}

static snakeMoveDir getOppositeDir(snakeMoveDir dir)
{
    switch (dir)
    {
    case snakeMoveDir::UP: return snakeMoveDir::DOWN;
    case snakeMoveDir::DOWN: return snakeMoveDir::UP;
    case snakeMoveDir::LEFT: return snakeMoveDir::RIGHT;
    case snakeMoveDir::RIGHT: return snakeMoveDir::LEFT;
    default: throw std::invalid_argument("Undefined snakeMoveDir.");
    }
}

void snakeDirUpdater::operator()()
{
    if(!key_legal(e)) return;
    snakeMoveDir input_dir = key_to_dir(e);
    if(input_dir == getOppositeDir(snake_object.head_dir())) return;//禁止反向
    if(input_dir == snake_object.head_dir()) return;
    snake_object.setDir(input_dir);
    snake_object.move(); 
    ren.target.copy(blank_canvas);
    ren.render();
    targetWin.updateSurface(ren.target);
    lastUpdate = SDL_GetTicks64();
}