#include<iostream>
#include<queue>

#include "game_index.h"
#include "logic.h"
#include "snake.h"

snake::snake(int init_x,int init_y,int init_len,snakeMoveDir init_dir)//根据初始位置、方向创建蛇实体
{
    if(init_len <= 0) throw std::invalid_argument("Cannot init with init_len less than or equal to zero.");
    snakeNode tmp;
    tmp.dir = init_dir;
    tmp.x = init_x;
    tmp.y = init_y;
    int i = 0;
    int dx,dy;
    switch (init_dir)
    {
    case snakeMoveDir::UP: 
        dx = 1;
        dy = 0;
        break;
    case snakeMoveDir::DOWN: 
        dx = -1;
        dy = 0;
        break;
    case snakeMoveDir::LEFT:
        dx = 0;
        dy = 1;
        break;
    case snakeMoveDir::RIGHT: 
        dx = 0;
        dy = -1;
        break;
    default:
        break;
    }

    while(i < init_len)
    {
        node_list.push_back(tmp);
        tmp.x += dx;
        tmp.y += dy;
        i++;
    }
}

snakeNode snake::head() const
{
    return node_list.front();
}

snakeNode snake::tail() const
{
    return node_list.back();
}

int snake::len() const
{
    return node_list.size();
}

void snake::setDir(snakeMoveDir dir)//设定移动方向
{
    node_list.front().dir = dir;
}

snakeMoveDir snake::head_dir()//头部运动方向
{
    return node_list.front().dir;
}

void snake::move()//按照头方向移动
{
    snakeNode new_node;
    new_node.dir = head().dir;
    switch (head().dir)
    {
    case snakeMoveDir::UP:
        new_node.x = head().x - 1;
        new_node.y = head().y;
        break;
    case snakeMoveDir::DOWN:
        new_node.x = head().x + 1;
        new_node.y = head().y;
        break;
    case snakeMoveDir::LEFT:
        new_node.x = head().x;
        new_node.y = head().y - 1;
        break;
    case snakeMoveDir::RIGHT:
        new_node.x = head().x;
        new_node.y = head().y + 1;
        break;
    default:
        break;
    }
    node_list.push_front(new_node);
    node_list.pop_back();
}


void snake::append()
{
    snakeNode new_node;
    new_node.dir = tail().dir;
    switch (tail().dir)
    {
    case snakeMoveDir::UP:
        new_node.x = tail().x + 1;
        new_node.y = tail().y;
        break;
    case snakeMoveDir::DOWN:
        new_node.x = tail().x - 1;
        new_node.y = tail().y;
        break;
    case snakeMoveDir::LEFT:
        new_node.x = tail().x;
        new_node.y = tail().y + 1;
        break;
    case snakeMoveDir::RIGHT:
        new_node.x = tail().x;
        new_node.y = tail().y - 1;
    default:
        break;
    }
    node_list.push_back(new_node);
}

bool snake_eat_self(snake& s)
{
    auto it = s.node_list.begin();
    int head_x = (*it).x;
    int head_y = (*it).y;
    it++;
    for(;it != s.node_list.end();it++)
    {
        if(head_x == it->x && head_y == it->y)
        {
            return true;
        }
    }
    return false;
}