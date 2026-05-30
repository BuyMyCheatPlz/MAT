cmake_minimum_required(VERSION 3.10)
project(MatrixInverse VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(matrix_inverse
    main.cpp
    matrix3.cpp
    matrix3.h
)
