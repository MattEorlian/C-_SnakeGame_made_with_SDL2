#pragma once

#include<iostream>

#include<SDL2/SDL.h>
#include<SDL2/SDL_image.h>

#include "my_window.h"


namespace my
{
class window;

class surface
{
private:
    SDL_Surface* sur_ptr;
    bool ofWindow;//是否属于某个窗口
private:
    surface(SDL_Surface* sur_ptr);//直接窃取另一个surface的指针，小心二次释放
public:
    surface();//nullptr
    surface(const char* filepath);//从指定路径加载图片文件；需自行保证IMG_Init已调用
    surface(int width,int height,SDL_PixelFormatEnum format);//按照指定格式创建surface，第三个参数应传入SDL_Surface* xxx->format->format（需强转）
    surface(const char* filepath,SDL_PixelFormat* format);//从指定路径加载图片文件，并转换为指定格式；需自行保证IMG_Init已调用
    surface(my::window& win);//获取并包装SDL_Window的SDL_Surface
    surface(const surface& other);//拷贝构造函数
    surface(surface&& other);//移动构造函数
    ~surface();

private://工具
    void destroy();
public://getter
    const SDL_Surface* const pointer() const;
    SDL_PixelFormat* format() const;

public:
    void fillrect(SDL_Rect* zone,Uint8 r,Uint8 g,Uint8 b,const SDL_PixelFormat* format);//把zone区域按照rgb混色和format填充
    void fillrect(SDL_Rect* zone,Uint32 color);//把zone区域按照color填充
    void copy(const surface& other);//复制other的数据
    void loadBmp(const char* filepath);//从指定路径加载bmp文件
    void loadBmp(const char* filepath,SDL_PixelFormat* format);//从指定路径加载bmp文件，并转换为指定格式
    void loadImg(const char* filepath);//从指定路径加载图片（.bmp除外），需要自行保证IMG_Init已经初始化过相关格式
    void loadImg(const char* filepath,SDL_PixelFormat* format);//从指定路径加载图片（.bmp除外），并转换为指定格式；需要自行保证IMG_Init已经初始化过相关格式
    void convert(SDL_PixelFormat* format);//把surface转换为指定格式
    void blit_from(const surface& other,SDL_Rect* source_rect,SDL_Rect* this_rect);//从另一surface中截取source_rect，无所放拷贝到this_rect的位置
    void blit_from(const surface& other);//从另一surface无缩放中拷贝到(0,0)位置
    void blit_scaled_from(const surface& other,SDL_Rect* source_rect,SDL_Rect* this_rect);//从另一surface中截取source_rect缩放填充拷贝到this_rect位置
    void blit_scaled_from(const surface& other);//从other拉伸填充并复制
    void scale_to(int width,int height);//缩放到目标大小，这会修改sur_ptr的指向
public://重载
    void operator=(const surface& other);//复制赋值
    void operator=(surface&& other);//移动赋值
};

SDL_Surface* create_surface_with_format(int width,int height,SDL_PixelFormatEnum format);
SDL_Rect getRect(int w,int h,int x,int y);
}