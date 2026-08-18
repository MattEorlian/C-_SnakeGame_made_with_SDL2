cmake_minimum_required(VERSION 3.10)
project("snake")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}\\app)

find_package(SDL2 REQUIRED)
find_package(SDL2_image REQUIRED)
find_package(Threads REQUIRED)

add_subdirectory("mylib\\my_window")
add_subdirectory("mylib\\my_func")
add_subdirectory("mylib\\my_surface")
add_subdirectory("mylib\\my_event")

add_subdirectory("snake")
add_subdirectory("render")
add_subdirectory("candy")
add_subdirectory("logic")

add_executable(${PROJECT_NAME} main.cpp)

target_link_libraries(${PROJECT_NAME} PRIVATE SDL2 SDL2_image)

target_link_libraries(${PROJECT_NAME} PRIVATE "my_window_lib" "my_func_lib" "my_surface_lib" "my_event_lib")

target_link_libraries(${PROJECT_NAME} PRIVATE "snake_lib" "render_lib" "logic_lib")