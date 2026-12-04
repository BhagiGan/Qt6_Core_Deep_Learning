cmake_minimum_required(VERSION 3.21)
project(lesson61_thread_affinity_scanner LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core)
qt_standard_project_setup()

qt_add_executable(lesson61_thread_affinity_scanner
    main.cpp
    FileScanner.h
    FileScanner.cpp
)

target_link_libraries(lesson61_thread_affinity_scanner
    PRIVATE Qt6::Core
)
