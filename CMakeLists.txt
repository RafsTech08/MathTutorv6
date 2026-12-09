cmake_minimum_required(VERSION 4.4)
project(MathTutorv6)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(MathTutorv6
        main.cpp
        main.h
        math_tutor.h
        cmake-build-debug/math_tutor.cpp)
