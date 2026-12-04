cmake_minimum_required(VERSION 3.21)
project(lesson60_producer_consumer_queue LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core)
qt_standard_project_setup()

qt_add_executable(lesson60_producer_consumer_queue
    main.cpp
    WorkQueue.h
    WorkQueue.cpp
)

target_link_libraries(lesson60_producer_consumer_queue
    PRIVATE Qt6::Core
)
