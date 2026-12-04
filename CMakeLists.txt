cmake_minimum_required(VERSION 3.28)

project(AdventOfCode2026 CXX)


set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_EXTENSIONS ON)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_GENERATOR "Ninja")

add_executable(aoc1 aoc1.cpp)
add_executable(aoc2 aoc2.cpp)
add_executable(aoc3 aoc3.cpp)
add_executable(aoc3pt2 aoc3pt2.cpp)
add_executable(aoc4 aoc4.cpp)
add_executable(aoc4pt2 aoc4pt2.cpp)