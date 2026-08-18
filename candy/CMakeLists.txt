cmake_minimum_required(VERSION 3.10)

set(LIB_NAME "candy_lib")

add_library(${LIB_NAME} STATIC candy.cpp)

target_include_directories(${LIB_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(${LIB_NAME} PUBLIC ${CMAKE_SOURCE_DIR})

target_link_libraries(${LIB_NAME} PUBLIC "my_window_lib" "my_func_lib" "my_surface_lib" "my_event_lib")

target_link_libraries(${LIB_NAME} PUBLIC "render_lib")