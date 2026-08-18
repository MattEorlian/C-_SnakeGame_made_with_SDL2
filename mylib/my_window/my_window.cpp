#include<iostream>

#include<SDL2/SDL.h>

#include "my_window.h"

my::window::window(const std::string& Title,int X,int Y,int Width,int Height)
    :
    title(Title),
    flag((SDL_WindowFlags)(SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE))
{
    if(Width <= 0 || Height <= 0) throw std::invalid_argument("Window width and height must be positive integers.");
    win_ptr = SDL_CreateWindow(title.c_str(),X,Y,Width,Height,flag);
    if(!win_ptr)
    {
        std::string msg("Failed creating window. Error:");
        msg += SDL_GetError();
        throw std::runtime_error(std::move(msg));
    }
}

my::window::window(const std::string& Title,int Width,int Height)
    :
    title(Title),
    flag((SDL_WindowFlags)(SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE))
{
    if(Width <= 0 || Height <= 0) throw std::invalid_argument("Window width and height must be positive integers.");
    win_ptr = SDL_CreateWindow(title.c_str(),
    SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,
    Width,Height,flag);
    if(!win_ptr)
    {
        std::string msg("Failed creating window. Error:");
        msg += SDL_GetError();
        throw std::runtime_error(std::move(msg));
    }
}

my::window::window(const std::string& Title,int X,int Y,int Width,int Height,SDL_WindowFlags Flag)
:
    title(Title),
    flag(Flag)
{
    if(Width <= 0 || Height <= 0) throw std::invalid_argument("Window width and height must be positive integers.");
    win_ptr = SDL_CreateWindow(title.c_str(),X,Y,Width,Height,Flag);
    if(!win_ptr)
    {
        std::string msg("Failed creating window. Error:");
        msg += SDL_GetError();
        throw std::runtime_error(std::move(msg));
    }
}

my::window::~window()
{
    if(win_ptr) SDL_DestroyWindow(win_ptr);
}

// SDL_PixelFormat* my::window::format()
// {
//     SDL_Surface* surptr = SDL_GetWindowSurface(win_ptr);
//     if(!surptr)
//     {
//         return NULL;
//     }
//     else return surptr->format;
// }

SDL_Window* my::window::sdl_window()
{
    return win_ptr;
}

SDL_Surface* my::window::getSurface()
{
    if(!win_ptr) return NULL;
    SDL_Surface* sur = SDL_GetWindowSurface(win_ptr);
    if(!sur)
    {
        std::string msg("SDL_GetSurface failed. Error:");
        msg += SDL_GetError();
        throw std::runtime_error(msg);
    }
    return sur;
}

int my::window::width()
{
    int w,h;
    SDL_GetWindowSize(win_ptr,&w,&h);
    return w;
}

int my::window::height()
{
    int w,h;
    SDL_GetWindowSize(win_ptr,&w,&h);
    return h;
}

int my::window::x()
{
    int X,Y;
    SDL_GetWindowPosition(win_ptr,&X,&Y);
    return X;
}

int my::window::y()
{
    int X,Y;
    SDL_GetWindowPosition(win_ptr,&X,&Y);
    return Y;
}

void my::window::updateSurface(const my::surface& sur,SDL_Rect* win_rect,SDL_Rect* sur_rect)//把window的surface的win_rect部分更新为指定surface的sur_rect部分
{
    SDL_Surface* win_sur = getSurface();
    int ret = SDL_BlitSurface((SDL_Surface*)sur.pointer(),sur_rect,win_sur,win_rect);
    if(ret < 0)
    {
        std::string msg("Blitting Surface failed. Error:");
        msg += SDL_GetError();
        throw std::runtime_error(std::move(msg));
    }
    ret = SDL_UpdateWindowSurface(win_ptr);
    if(ret < 0)
    {
        std::string msg("Updating Surface failed. Error:");
        msg += SDL_GetError();
        throw std::runtime_error(std::move(msg));
    }
}

void my::window::updateSurface(const my::surface& sur)//把window的surface更新为指定surface
{
    updateSurface(sur,NULL,NULL);
}

