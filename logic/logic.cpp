#include<iostream>
#include<iterator>

#include "game_index.h"

#include "snake.h"
#include "candy.h"

#include "logic.h"

collision_handler::collision_handler(snake& Snake_obj,candy& Candy_obj)
    :snake_obj(Snake_obj),candy_obj(Candy_obj),gameOver(false)
{

}

static bool snake_eat(snake& s,candy& c)
{
    if(s.head().x == c.x && s.head().y == c.y) return true;
    else return false;
}

static bool snake_hit_wall(snake& s)
{
    if(s.head().x < 0 || s.head().x >= game_index::grid_row
    || s.head().y < 0 || s.head().y >= game_index::grid_col
    )
        return true;
    else return false;
}

bool collision_handler::candy_pos_legal()
{
    for(auto it = snake_obj.node_list.begin();
        it != snake_obj.node_list.end();
        it++)
    {
        if(candy_obj.x == it->x && candy_obj.y == it->y) return false;
    }
    return true;
}

void collision_handler::operator()()
{
    if(snake_eat(snake_obj,candy_obj))
    {
        snake_obj.append();
        candy_obj.eaten = true;
    }
    if(snake_eat_self(snake_obj)) gameOver = true;
    if(snake_hit_wall(snake_obj)) gameOver = true;
}