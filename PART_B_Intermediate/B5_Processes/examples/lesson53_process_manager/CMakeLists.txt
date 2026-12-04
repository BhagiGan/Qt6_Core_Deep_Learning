cmake_minimum_required(VERSION 3.21)
project(lesson53_process_manager LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core)
qt_standard_project_setup()

qt_add_executable(lesson53_process_manager
    main.cpp
    ProcessManager.h
    ProcessManager.cpp
)

target_link_libraries(lesson53_process_manager PRIVATE Qt6::Core)
