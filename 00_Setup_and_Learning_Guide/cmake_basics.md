# CMake: the build recipe

## Why it exists
A C++ project can contain many source files and depend on libraries. The compiler needs to know which files to compile, which language standard to use, and which libraries to link. CMake describes that build in a portable way.

## Small Qt Core project
```cmake
cmake_minimum_required(VERSION 3.21)
project(QtCoreStarter LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core)

add_executable(QtCoreStarter main.cpp)
target_link_libraries(QtCoreStarter PRIVATE Qt6::Core)
```

## Build
```bash
cmake -S . -B build
cmake --build build
```

Use the generator/toolchain appropriate to the Qt kit installed on your machine. Do not mix a Qt build made for one compiler toolchain with an incompatible compiler.

See also: [Lesson 30 — Build Systems, CMake, and How Qt Projects Are Built](../PART_A_Beginners/A5_Casting_Exceptions_Templates/reading.md#lesson-30-build-systems-cmake-and-how-qt-projects-are-built).
