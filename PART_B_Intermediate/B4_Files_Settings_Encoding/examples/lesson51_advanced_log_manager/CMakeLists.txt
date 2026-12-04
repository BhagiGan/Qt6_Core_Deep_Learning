cmake_minimum_required(VERSION 3.21)
project(lesson51_advanced_log_manager LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core)
qt_standard_project_setup()

qt_add_executable(lesson51_advanced_log_manager
    main.cpp
)

target_link_libraries(lesson51_advanced_log_manager PRIVATE Qt6::Core)
