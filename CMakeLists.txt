cmake_minimum_required(VERSION 4.4)
project(MathTutorv6)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(MathTutorv6
        main.cpp
        math_tutor.h
        math_tutor.cpp)
