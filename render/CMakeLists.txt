cmake_minimum_required(VERSION 3.10)

set(LIB_NAME "render_lib")

add_library(${LIB_NAME} STATIC 
    renderer.cpp
    renderer_snakeNode.cpp
    renderer_snake.cpp
    renderer_candy.cpp
    )

target_include_directories(${LIB_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(${LIB_NAME} PUBLIC ${CMAKE_SOURCE_DIR})

target_link_libraries(${LIB_NAME} PUBLIC "my_surface_lib")

target_link_libraries(${LIB_NAME} PUBLIC "snake_lib" "candy_lib")

target_link_libraries(${LIB_NAME} PUBLIC SDL2 SDL2_image)
