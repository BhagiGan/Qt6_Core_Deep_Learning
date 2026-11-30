cmake_minimum_required(VERSION 3.21)
project(Lesson33QObjectModel LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

qt_add_executable(Lesson33QObjectModel
    main.cpp
)

target_link_libraries(Lesson33QObjectModel PRIVATE Qt6::Widgets)
