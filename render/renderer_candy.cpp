#include<iostream>
#include<iterator>
#include<list>

#include<SDL2/SDL.h>
#include<SDL2/SDL_image.h>

#include "candy.h"
#include "render.h"
#include "game_index.h"
#include "my_surface.h"

renderer_candy::renderer_candy(const candy& Obj,my::surface& Target,Uint32 Color)
    : renderer(Target),obj(Obj),color(Color)
{

}

void renderer_candy::render()
{
    SDL_Rect zone;
    zone.x = obj.y * game_index::grid_width;
    zone.y = obj.x * game_index::grid_height;
    zone.h = game_index::grid_height;
    zone.w = game_index::grid_width;
    target.fillrect(&zone,color);
}