cmake_minimum_required(VERSION 4.0)
project(RayTracingInAWeekend)

set(CMAKE_CXX_STANDARD 26)

add_executable(RayTracingInAWeekend main.cpp)
target_include_directories(RayTracingInAWeekend PRIVATE include)
