#pragma once

#include<iostream>

#include<SDL2/SDL.h>
#include<SDL2/SDL_image.h>

#include "my_surface.h"

#include "snake.h"
#include "candy.h"

class snake;

class snakeNode;

class renderer
{
public:
    my::surface& target;
public:
    renderer(my::surface& Target);
public:
    virtual void render() = 0;
};

class renderer_snakeNode : public renderer
{
public:
    const snakeNode& obj;
    Uint32 color;
public:
    renderer_snakeNode(const snakeNode& Obj,my::surface& Target,Uint32 Color);
    void render() override;
};

class renderer_snake : public renderer
{
public:
    const snake& obj;
    Uint32 color;
public:
    renderer_snake(const snake& Obj,my::surface& Target,Uint32 Color);
    void render() override;
};

class renderer_candy : public renderer
{
public:
    const candy& obj;
    Uint32 color;
public:
    renderer_candy(const candy& Obj,my::surface& Target,Uint32 Color);
    void render() override;
};