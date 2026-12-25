# Host tests: these build with your PC's own gcc and run on your PC, not on the board.
cmake_minimum_required(VERSION 3.20)
project(mini_bms_tests C)
set(CMAKE_C_STANDARD 11)
enable_testing()

add_executable(test_ring_buffer
    test_ring_buffer.c
    ../src/ring_buffer.c
    ../external/Unity/src/unity.c
)
target_include_directories(test_ring_buffer PRIVATE ../include ../external/Unity/src)
target_compile_options(test_ring_buffer PRIVATE -Wall -Wextra -g)
add_test(NAME ring_buffer COMMAND test_ring_buffer)
