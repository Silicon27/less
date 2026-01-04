cmake_minimum_required(VERSION 3.31)
project(less)

set(CMAKE_CXX_STANDARD 20)

include_directories(SYSTEM
        less/includes
        less
)

add_executable(less main.cpp)
