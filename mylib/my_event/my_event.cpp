#include<string>
#include<SDL2/SDL.h>

#include "my_event.h"

int my::event::poll()
{
   return SDL_PollEvent(&evt);
}

SDL_Event* my::event::operator->()
{
    return &evt;
}

SDL_Keycode my::event::whichKey()
{
    if(evt.type != SDL_KEYDOWN)
    {
        return SDL_KeyCode::SDLK_UNKNOWN;
    }
    else return evt.key.keysym.sym;
}