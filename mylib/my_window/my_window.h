#pragma once

#include<iostream>

#include<SDL2/SDL.h>

#include "my_surface.h"

namespace my
{
class surface;

class window
{
private:
    std::string title;
    SDL_Window* win_ptr;//SDL窗口指针
    SDL_WindowFlags flag;//窗口属性

public:
    window(const std::string& Title,int X,int Y,int Width,int Height);//默认flag为SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE
    window(const std::string& Title,int X,int Y,int Width,int Height,SDL_WindowFlags Flag);
    window(const std::string& Title,int Width,int Height);//默认flag为SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE；默认x = y = SDL_WINDOWPOS_CENTERED
    ~window();

public://getter
    // SDL_PixelFormat* format();//获取当前window的surface格式
    SDL_Window* sdl_window();
    SDL_Surface* getSurface();//获取当前surface，失败则返回NULL
    int width();
    int height();
    int x();
    int y();

public://功能
    void updateSurface(const my::surface& sur,SDL_Rect* win_rect,SDL_Rect* sur_rect);//把window的surface的win_rect部分更新为指定surface的sur_rect部分    
    void updateSurface(const my::surface& sur);//把window的surface更新为指定surface
    // void setWidth(int Width);//重设窗口宽度
    // void updateSurface();//刷新表面
};
}

