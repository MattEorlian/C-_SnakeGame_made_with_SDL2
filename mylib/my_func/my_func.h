#pragma once

#include<SDL2/SDL.h>


namespace my{

class sdl_subsys_guard
{
public:
    sdl_subsys_guard(Uint32 flags);
    ~sdl_subsys_guard();

    sdl_subsys_guard(const sdl_subsys_guard&) = delete;
    sdl_subsys_guard& operator=(const sdl_subsys_guard&) = delete;
    sdl_subsys_guard(sdl_subsys_guard&&) = delete;
    sdl_subsys_guard& operator=(sdl_subsys_guard&&) = delete;
};

class sdl_img_guard
{
public:
    sdl_img_guard(int flags);
    ~sdl_img_guard();

    sdl_img_guard(const sdl_img_guard&) = delete;
    sdl_img_guard& operator=(const sdl_img_guard&) = delete;
    sdl_img_guard(sdl_img_guard&&) = delete;
    sdl_img_guard& operator=(sdl_img_guard&&) = delete;
};

class sdl_init_guard
{
private:
    sdl_subsys_guard subsys;
    sdl_img_guard img;
public:
    sdl_init_guard();
    sdl_init_guard(Uint32 flags_for_subsystem,int flags_for_img);
    sdl_init_guard(const sdl_init_guard&) = delete;
    sdl_init_guard& operator=(const sdl_init_guard&) = delete;
    sdl_init_guard(sdl_init_guard&&) = delete;
    sdl_init_guard& operator=(sdl_init_guard&&) = delete;
};
}