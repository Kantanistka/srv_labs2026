cmake_minimum_required(VERSION 3.15)
project(Lab1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#первая программа
add_executable(task1 task1/task1.cpp)

#вторая программа
add_executable(task2 task2/task2.cpp)

#третья программа
add_executable(task3 task3/task3.cpp)