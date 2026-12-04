cmake_minimum_required(VERSION 3.16)
project(Exp4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(Exp4
    Main.cpp
    Stack.hpp
    Btree.hpp
)
