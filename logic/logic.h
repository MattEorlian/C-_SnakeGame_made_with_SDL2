#pragma once

#include<iostream>

#include "game_index.h"

#include "snake.h"
#include "candy.h"

class snake;
class candy;

class collision_handler
{
private:
    snake& snake_obj;
    candy& candy_obj;
public:
    bool gameOver;
public:
    collision_handler(snake& Snake_obj,candy& Candy_obj);
    void operator()();
    bool candy_pos_legal();
};