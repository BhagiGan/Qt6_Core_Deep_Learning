cmake_minimum_required(VERSION 3.21)
project(Lesson38QVariantPractice LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core)
qt_standard_project_setup()

qt_add_executable(Lesson38QVariantPractice
    main.cpp
)

target_link_libraries(Lesson38QVariantPractice PRIVATE Qt6::Core)
