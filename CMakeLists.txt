cmake_minimum_required(VERSION 4.0)
project(game_of_life)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(glfw3 REQUIRED)
find_package(OpenGL REQUIRED)

add_executable(game_of_life main.cpp)

target_link_libraries(game_of_life PRIVATE glfw OpenGL::GL)

set_target_properties(game_of_life PROPERTIES OUTPUT_NAME "game-of-life")