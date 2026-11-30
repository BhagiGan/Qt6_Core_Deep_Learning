cmake_minimum_required(VERSION 3.21)
project(MathProject LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(MathLibrary STATIC
    MathLibrary.cpp
)

target_include_directories(MathLibrary
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)

add_executable(MathApp
    main.cpp
)

target_link_libraries(MathApp
    PRIVATE MathLibrary
)
