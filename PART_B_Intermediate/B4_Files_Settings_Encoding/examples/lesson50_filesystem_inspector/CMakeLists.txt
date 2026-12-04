cmake_minimum_required(VERSION 3.21)
project(lesson50_filesystem_inspector LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core)
qt_standard_project_setup()

qt_add_executable(lesson50_filesystem_inspector
    main.cpp
)

target_link_libraries(lesson50_filesystem_inspector PRIVATE Qt6::Core)
