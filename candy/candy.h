#pragma once

#include<iostream>

#include "game_index.h"


struct candy
{
public:
    int x;//所在行
    int y;//所在列
    bool eaten;
};

candy randomCandy(int min_x,int max_x,int min_y,int max_y);