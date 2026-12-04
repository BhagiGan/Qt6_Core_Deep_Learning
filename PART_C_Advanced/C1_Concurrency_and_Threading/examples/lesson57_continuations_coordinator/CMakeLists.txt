cmake_minimum_required(VERSION 3.21)
project(lesson57_continuations_coordinator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Concurrent)
qt_standard_project_setup()

qt_add_executable(lesson57_continuations_coordinator
    main.cpp
)

target_link_libraries(lesson57_continuations_coordinator
    PRIVATE
    Qt6::Core
    Qt6::Concurrent
)
