cmake_minimum_required(VERSION 3.21)
project(Lesson33QObjectPractice LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

qt_add_executable(Lesson33QObjectPractice
    main.cpp
)

target_link_libraries(Lesson33QObjectPractice PRIVATE Qt6::Widgets)
