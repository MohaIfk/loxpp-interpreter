cmake_minimum_required(VERSION 3.31)
project(ltwi)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(USE_INT64_NUMBER "Use int64_t+double variant for Number" OFF)

if (USE_INT64_NUMBER)
    target_compile_definitions(ltwi NUMBER_USE_INT64_VARIANT=1)
endif()

add_executable(ltwi main.cpp
        Scanner.cpp
        Token.cpp
        Parser.cpp
        Interpreter.cpp
        Utils.cpp
        Environment.cpp
        Resolver.cpp)

add_executable(GenerateAst
        tools/GenerateAst.cpp)