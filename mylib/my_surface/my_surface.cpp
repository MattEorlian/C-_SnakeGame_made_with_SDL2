#include<iostream>

#include<SDL2/SDL.h>

#include "my_surface.h"

my::surface::surface():sur_ptr(nullptr){}

my::surface::surface(SDL_Surface* Surface_ptr):sur_ptr(Surface_ptr){}

my::surface::surface(const char* filepath):sur_ptr(nullptr),ofWindow(false)
{
    loadImg(filepath);
}


my::surface::surface(const char* filepath,SDL_PixelFormat* format):sur_ptr(nullptr),ofWindow(false)//从指定路径加载bmp文件，并转换为指定格式
{
    loadImg(filepath,format);
}

my::surface::surface(int width,int height,SDL_PixelFormatEnum format)//按照指定格式创建surface
{
    sur_ptr = create_surface_with_format(width,height,format);
}


my::surface::surface(my::window& win):sur_ptr(win.getSurface()),ofWindow(true)//获取并包装SDL_Window的SDL_Surface
{}

my::surface::surface(const surface& other):sur_ptr(nullptr),ofWindow(false)//拷贝构造函数
{
    if(!other.pointer()) return;
    copy(other);
}

my::surface::surface(surface&& other):sur_ptr(other.sur_ptr),ofWindow(false)//移动构造函数
{
    other.sur_ptr = nullptr;
}

my::surface::~surface()
{
    if(sur_ptr && !ofWindow) SDL_FreeSurface(sur_ptr);
}

void my::surface::destroy()
{
    if(!sur_ptr) return;
    if(!ofWindow) SDL_FreeSurface(sur_ptr);
    sur_ptr = nullptr;
}

SDL_PixelFormat* my::surface::format() const
{
    return pointer()->format;
}

void my::surface::fillrect(SDL_Rect* zone,Uint8 r,Uint8 g,Uint8 b,const SDL_PixelFormat* format)
{
    SDL_FillRect(sur_ptr,zone,SDL_MapRGB(format,r,g,b));
}

void my::surface::fillrect(SDL_Rect* zone,Uint32 color)//把zone区域按照color填充
{
    SDL_FillRect(sur_ptr,zone,color);
}

void my::surface::copy(const surface& other)//复制other的数据，若other为null则什么也不做
{
    if(this == &other) return;//自拷贝，do nothing
    if(!other.pointer())
    {
        throw std::invalid_argument("Other is a nullptr");
        return;
    }
    int width = other.pointer()->w;
    int height = other.pointer()->h;
    SDL_Surface* new_sur = create_surface_with_format(width,height,
        (SDL_PixelFormatEnum)other.pointer()->format->format);//按照other的大小、格式创建空表面
    
    SDL_Rect R = getRect(width,height,0,0);
    int ret = SDL_BlitSurface((SDL_Surface*)other.pointer(),&R,new_sur,&R);//复制表面
    if(ret < 0)
    {
        std::string msg("Copying Failed. Error: ");
        msg.append(SDL_GetError());
        throw std::runtime_error(std::move(msg));
    }
    else//复制成功
    {
        destroy();
        sur_ptr = new_sur;
    }
}

const SDL_Surface* const my::surface::pointer() const
{
    return sur_ptr;
}

void my::surface::loadBmp(const char* filepath)//从指定路径加载bmp文件
{   
    SDL_Surface* new_sur_ptr = SDL_LoadBMP(filepath);
    if(!new_sur_ptr)
    {
        throw std::runtime_error(std::string("Loading Bmp failed. Error:") + SDL_GetError());
    }
    else
    {
        destroy();
        sur_ptr = new_sur_ptr;
    }
}

void my::surface::loadBmp(const char* filepath,SDL_PixelFormat* format)//从指定路径加载bmp文件
{
    SDL_Surface* new_sur_ptr = SDL_LoadBMP(filepath);
    if(!new_sur_ptr)
    {
        throw std::runtime_error(std::string("Loading Bmp failed. Error:") + SDL_GetError());
    }
    else
    {
        destroy();
        sur_ptr = new_sur_ptr;
        convert(format);
    }
}

void my::surface::loadImg(const char* filepath)
{    
    SDL_Surface* new_sur_ptr = IMG_Load(filepath);
    if(!new_sur_ptr)
    {
        throw std::runtime_error(std::string("Loading Image failed. Error:") + SDL_GetError());
    }
    else
    {
        destroy();
        sur_ptr = new_sur_ptr;
    }
}

void my::surface::loadImg(const char* filepath,SDL_PixelFormat* format)
{    
    SDL_Surface* new_sur_ptr = IMG_Load(filepath);
    if(!new_sur_ptr)
    {
        throw std::runtime_error(std::string("Loading Image failed. Error:") + SDL_GetError());
    }
    else
    {
        destroy();
        sur_ptr = new_sur_ptr;
        convert(format);
    }
}

void my::surface::convert(SDL_PixelFormat* format)
{
    SDL_Surface* new_sur =  SDL_ConvertSurface(sur_ptr,format,0);
    if(!new_sur)
    {
        std::string msg = "Surface Convertion failed. Error:";
        msg.append(SDL_GetError());
        throw std::runtime_error(std::move(msg));
    }
    else
    {
        destroy();
        sur_ptr = new_sur;
    }
}

void my::surface::blit_from(const surface& other,SDL_Rect* source_rect,SDL_Rect* this_rect)//从另一surface中拷贝
{
    if(!other.pointer())
    {
        throw std::invalid_argument("Other is a nullptr");
    }
    int ret = SDL_BlitSurface(other.sur_ptr,source_rect,sur_ptr,this_rect);
    if(ret < 0)
    {
        std::string msg("Blitting Surface Failed.Error:");
        msg.append(SDL_GetError());
        throw std::runtime_error(std::move(msg));
    }
}

void my::surface::blit_from(const surface& other)
{
    blit_from(other,NULL,NULL);
}

void my::surface::blit_scaled_from(const surface& other,SDL_Rect* source_rect,SDL_Rect* this_rect)//从另一surface中截取source_rect缩放填充拷贝到this_rect位置
{
    if(!other.pointer())
    {
        throw std::invalid_argument("Other is a nullptr");
    }
    int ret = SDL_BlitScaled((SDL_Surface*)other.pointer(),source_rect,sur_ptr,this_rect);
    if(ret < 0)
    {
        std::string msg = std::string("blit_scaled failed.Error:") + SDL_GetError();
        throw std::runtime_error(msg);
    }
}

void my::surface::blit_scaled_from(const surface& other)//从另一surface中截取source_rect缩放填充拷贝到this_rect位置
{
    if(!other.pointer())
    {
        throw std::invalid_argument("Other is a nullptr");
    }
    SDL_Rect SRC = getRect(other.pointer()->w,other.pointer()->h,0,0);
    SDL_Rect THIS = getRect(pointer()->w,pointer()->h,0,0);
    int ret = SDL_BlitScaled((SDL_Surface*)other.pointer(),&SRC,sur_ptr,&THIS);
    if(ret < 0)
    {
        std::string msg = std::string("blit_scaled failed.Error:") + SDL_GetError();
        throw std::runtime_error(msg);
    }
}

void my::surface::scale_to(int width,int height)//缩放为指定大小
{
    // if(!dst_rect) return;
    if(!sur_ptr)
    {
        throw std::invalid_argument("This pointer is null.");
    }
    my::surface tmp(create_surface_with_format(width,height,
        (SDL_PixelFormatEnum)sur_ptr->format->format));
    tmp.blit_scaled_from((*this));
    destroy();

    //"窃取"tmp的表面
    sur_ptr = tmp.sur_ptr;
    tmp.sur_ptr = nullptr;
}

void my::surface::operator=(const surface& other)
{
    if(&other == this) return;
    copy(other);
}

void my::surface::operator=(surface&& other)
{
    if(&other == this) return;
    destroy();
    sur_ptr = other.sur_ptr;
    other.sur_ptr = nullptr;
}