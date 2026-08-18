#include<iostream>
#include<iterator>
#include<list>

#include<SDL2/SDL.h>
#include<SDL2/SDL_image.h>

#include "snake.h"
#include "render.h"
#include "my_surface.h"
#include "game_index.h"

renderer_snake::renderer_snake(const snake& Obj,my::surface& Target,Uint32 Color)
    :renderer(Target),obj(Obj),color(Color)
{
}

void renderer_snake::render()
{
    for(auto it = obj.node_list.begin(); it != obj.node_list.end(); ++it)
    {
        renderer_snakeNode r_node((*it),target,color);
        r_node.render();
    }
}
