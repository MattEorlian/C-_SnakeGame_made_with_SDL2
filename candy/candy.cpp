#include<iostream>
#include <random>

#include "candy.h"

static int randomInt(int min, int max) {
    static std::random_device rd;                    // 真随机数种子（硬件熵）
    static std::mt19937 gen(rd());                   // 梅森旋转生成器
    std::uniform_int_distribution<int> dist(min, max);
    return dist(gen);
}

candy randomCandy(int min_x,int max_x,int min_y,int max_y)
{
    return candy{randomInt(min_x,max_x),randomInt(min_y,max_y),false};
}