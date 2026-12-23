
cmake_minimum_required(VERSION 3.20)

project(AutoECU
    VERSION 1.0.0
    DESCRIPTION "Automotive Embedded Control and Diagnostics Simulator"
    LANGUAGES C
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Main AutoECU executable
add_executable(autoecu
    src/main.c
    src/sensor.c
    src/diagnostics.c
    src/ecu_controller.c
    src/can_bus.c
)

target_include_directories(autoecu PRIVATE include)

target_compile_options(autoecu PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Werror
)

# Unity Unit Testing executable
add_executable(autoecu_tests
    tests/test_main.c
    tests/unity.c
    src/sensor.c
    src/diagnostics.c
    src/ecu_controller.c
    src/can_bus.c
)

target_include_directories(autoecu_tests PRIVATE
    include
    tests
)

target_compile_options(autoecu_tests PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Werror
)

enable_testing()

add_test(
    NAME AutoECU_UnitTests
    COMMAND autoecu_tests
)
