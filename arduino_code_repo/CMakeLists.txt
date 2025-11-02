cmake_minimum_required(VERSION 3.30)
project(arduino_programme C)

set(CMAKE_C_STANDARD 11)

add_executable(arduino_programme main.c)
add_executable(jasmine jasmine.c)
