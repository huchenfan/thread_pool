cmake_minimum_required(VERSION 3.22.1)
project(thread_pool)

set(CMAKE_CXX_STANDARD 17)

add_executable(thread_pool 源文件/main.cpp 头文件/thread_pool.h 源文件/thread_pool.cpp)
