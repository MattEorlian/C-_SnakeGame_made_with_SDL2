#include<iostream>

#include<SDL2/SDL.h>
#include<SDL2/SDL_image.h>

#include "snake.h"
#include "render.h"
#include "game_index.h"

renderer_snakeNode::renderer_snakeNode(const snakeNode& Obj,my::surface& Target,Uint32 Color)
    :renderer(Target),obj(Obj),color(Color)
{

}

void renderer_snakeNode::render()
{
    SDL_Rect zone;
    zone.x = obj.y * game_index::grid_height;
    zone.y = obj.x * game_index::grid_width;
    zone.w = game_index::grid_width;
    zone.h = game_index::grid_height;
    target.fillrect(&zone,color);
}

