cmake_minimum_required(VERSION 3.21)
project(Lesson39ContainersPractice LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core)
qt_standard_project_setup()

qt_add_executable(Lesson39ContainersPractice
    main.cpp
)

target_link_libraries(Lesson39ContainersPractice PRIVATE Qt6::Core)
