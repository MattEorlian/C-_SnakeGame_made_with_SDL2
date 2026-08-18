cmake_minimum_required(VERSION 3.10)

set(LIB_NAME "my_window_lib")

add_library(${LIB_NAME} STATIC my_window.cpp)

target_include_directories(${LIB_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(${LIB_NAME} PRIVATE SDL2 SDL2_image)

target_link_libraries(${LIB_NAME} PUBLIC "my_surface_lib")