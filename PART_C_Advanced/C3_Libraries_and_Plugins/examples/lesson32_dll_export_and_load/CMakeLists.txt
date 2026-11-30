cmake_minimum_required(VERSION 3.21)
project(Lesson32DllExample LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(MathLibrary SHARED MathLibrary.cpp)
target_compile_definitions(MathLibrary PRIVATE MATHLIBRARY_BUILD)
target_include_directories(MathLibrary PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(RuntimeLoader main_runtime_load.cpp)
