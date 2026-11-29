cmake_minimum_required(VERSION 4.3)
project(SLEN64 C)

set(CMAKE_C_STANDARD 23)

include_directories(src/hardware)

add_executable(SLEN64
        src/hardware/vr4300.c
        src/main.c)
