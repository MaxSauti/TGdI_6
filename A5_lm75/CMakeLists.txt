cmake_minimum_required(VERSION 4.0)
project(A5_lm75 C)

set(CMAKE_C_STANDARD 11)

add_executable(A5_lm75 main.c
        bcm2835.h)
