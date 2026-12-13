cmake_minimum_required(VERSION 3.20)

project(rnglet)

set(CMAKE_C_STANDARD 17)

add_executable(rnglet
    src/example.c
    src/rnglet.c
)

target_include_directories(rnglet PRIVATE
    src
)