
cmake_minimum_required(VERSION 3.20)

project(AutoECU
    VERSION 1.0.0
    DESCRIPTION "Automotive Embedded Control and Diagnostics Simulator"
    LANGUAGES C
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_executable(autoecu
    src/main.c
)

target_compile_options(autoecu PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Werror
)
