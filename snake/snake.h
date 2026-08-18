#pragma once

#include<string>
#include<list>

#include "render.h"
#include "candy.h"
#include "logic.h"

#include "game_index.h"
#include "my_event.h"
#include "my_surface.h"
#include "my_window.h"

class renderer;
class candy;
class logic;

enum class snakeMoveDir
{
    UP,
    DOWN,
    LEFT,
    RIGHT
};

struct snakeNode
{
    int x;//第几行
    int y;//第几列
    snakeMoveDir dir;//该节点方向
};

class snake
{
private:
    std::list<snakeNode> node_list;

public:
    snake(int init_x,int init_y,int init_len,snakeMoveDir init_dir);//根据初始位置、方向创建蛇实体

public://getter
    int len() const;
    snakeNode head() const;
    snakeNode tail() const;
public:
    void setDir(snakeMoveDir dir);//设定移动方向
    snakeMoveDir head_dir();//头部运动方向
    void move();//按照头部方向移动
    void append();//在尾部加长一节

public:
    friend class renderer_snake;
    friend bool snake_eat_self(snake& s);
    friend class collision_handler;
};

class snakeDirUpdater//用于更新蛇状态的函数类
{
public:
    snake& snake_object;
    renderer& ren;
    my::window& targetWin;
    my::event& e;
    Uint64& lastUpdate;
    my::surface& blank_canvas;
public:
    snakeDirUpdater(snake& Snake_object,renderer& Ren,my::window& TargetWin,my::event& E,Uint64& LastUpdate,my::surface& Blank);
public:
    void operator()();
};

bool snake_eat_self(snake& s);