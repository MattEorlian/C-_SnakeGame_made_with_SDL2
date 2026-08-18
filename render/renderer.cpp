#include<iostream>

#include<SDL2/SDL.h>
#include<SDL2/SDL_image.h>

#include "my_surface.h"
#include "render.h"

renderer::renderer(my::surface& Target)
    :target(Target)
{
    
}