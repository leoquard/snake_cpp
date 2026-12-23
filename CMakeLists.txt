cmake_minimum_required(VERSION 3.16)
project(snake_cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(-Wall -Wextra -Wpedantic)

add_library(snake_core STATIC
  src/core/game.cpp
  src/core/snake.cpp
)
target_include_directories(snake_core PUBLIC include)

add_executable(snake_client
  src/client_main.cpp
  src/ui/terminal.cpp
  src/ui/input.cpp
  src/ui/draw.cpp
)
target_link_libraries(snake_client PRIVATE snake_core)
