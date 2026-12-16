cmake_minimum_required(VERSION 3.16)
project(RateLimit LANGUAGES CXX)
add_executable(RateLimit main.cpp)
set_target_properties(RateLimit PROPERTIES CXX_STANDARD 17
    CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
