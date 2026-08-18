#include<string>

#include<SDL2/SDL.h>

#include "my_surface.h"

SDL_Surface* my::create_surface_with_format(int width,int height,SDL_PixelFormatEnum format)
{
    SDL_Surface* sur_ptr = SDL_CreateRGBSurfaceWithFormat(0,width,height,0,format);
    if(!sur_ptr)
    {
        std::string msg = std::string("Creating Surface Failed. Error:") + SDL_GetError();
        throw std::runtime_error(std::move(msg));
    }
    else return sur_ptr;
}

SDL_Rect my::getRect(int w,int h,int x,int y)
{
    SDL_Rect r = {x,y,w,h};
    return r;
}