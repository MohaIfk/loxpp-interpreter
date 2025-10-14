cmake_minimum_required(VERSION 3.31)
project(ltwi)

set(CMAKE_CXX_STANDARD 20)

add_executable(ltwi main.cpp
        Scanner.cpp
        Token.cpp
        Utils.cpp)
