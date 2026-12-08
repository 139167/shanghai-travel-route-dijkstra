cmake_minimum_required(VERSION 3.16)
project(ShanghaiRouteDijkstra CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Dijkstra 最短路径求解器（控制台交互）
add_executable(dijkstra src/main.cpp)

# 随机图生成器，用来对拍 / 压测
add_executable(graph_gen src/graph_gen.cpp)

if (MSVC)
    target_compile_options(dijkstra PRIVATE /W4)
    target_compile_options(graph_gen PRIVATE /W4)
else()
    target_compile_options(dijkstra PRIVATE -Wall -Wextra)
    target_compile_options(graph_gen PRIVATE -Wall -Wextra)
endif()
