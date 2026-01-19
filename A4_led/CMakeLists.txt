cmake_minimum_required(VERSION 4.0)
project(A4_led C)

set(CMAKE_C_STANDARD 11)

add_executable(A4_led main.c
        bcm2835.h)
