#include<iostream>

#include<SDL2/SDL.h>
#include<SDL2/SDL_image.h>

#include "my_func.h"

my::sdl_subsys_guard::sdl_subsys_guard(Uint32 flags)
{
    int ret = SDL_Init(flags);
    if(ret < 0)
    {
        throw std::runtime_error(std::string("Initialiazing Subsystem failed.") + SDL_GetError());
    }
}

my::sdl_subsys_guard::~sdl_subsys_guard()
{
    SDL_Quit();
}

my::sdl_img_guard::sdl_img_guard(int flags)
{
    if(!(IMG_Init(flags) & flags))
    {
        throw std::runtime_error(std::string("Initializing Img failed. Error:") + SDL_GetError());
    }
}

my::sdl_img_guard::~sdl_img_guard()
{
    IMG_Quit();
}

my::sdl_init_guard::sdl_init_guard(Uint32 flags_for_subsystem,int flags_for_img)
    : subsys(flags_for_subsystem),img(flags_for_img)
{

}

my::sdl_init_guard::sdl_init_guard()
    : subsys(SDL_INIT_EVERYTHING),img(IMG_INIT_JPG | IMG_INIT_PNG)
{
    
}

