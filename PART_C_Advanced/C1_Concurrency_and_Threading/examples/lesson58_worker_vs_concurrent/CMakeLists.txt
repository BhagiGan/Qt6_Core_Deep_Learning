cmake_minimum_required(VERSION 3.21)
project(lesson58_worker_vs_concurrent LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Concurrent)
qt_standard_project_setup()

qt_add_executable(lesson58_worker_vs_concurrent
    main.cpp
)

target_link_libraries(lesson58_worker_vs_concurrent
    PRIVATE
    Qt6::Core
    Qt6::Concurrent
)
