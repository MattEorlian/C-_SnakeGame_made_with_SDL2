#pragma once

#include<string>

#include<SDL2/SDL.h>

namespace my
{
class event
{
protected:
    SDL_Event evt;
public:
    int poll();//0表示事件队列为空，1表示成功拉取事件
    SDL_Event* operator->();
    SDL_Keycode whichKey();
};
}