cmake_minimum_required(VERSION 3.16)

project(rtengine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options(-Wall -Wextra -Wpedantic)

include_directories(include)

set(SOURCES
    src/main.cpp 
    src/worker.cpp
)

add_executable(rtengine ${SOURCES})
