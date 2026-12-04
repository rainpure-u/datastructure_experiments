cmake_minimum_required(VERSION 3.16)


project(Exp1_Linked_list LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


add_executable(Exp1_Linked_list
  main.cpp
  service.cpp
  Node.hpp
  LinkList.hpp
  Student.hpp
  service.hpp
)
