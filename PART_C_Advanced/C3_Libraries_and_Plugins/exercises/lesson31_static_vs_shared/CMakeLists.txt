cmake_minimum_required(VERSION 3.21)
project(StaticVsSharedExercise LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Experiment:
# Build A: Configure & build with STATIC, then inspect the generated .lib/.a and executable.
# Build B: Switch STATIC -> SHARED (and handle symbol exports on Windows/MSVC), rebuild,
#          and compare generated artifacts and runtime DLL requirements.
add_library(MathLibrary STATIC
    MathLibrary.cpp
)

target_include_directories(MathLibrary
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
)

add_executable(MathApp
    main.cpp
)

target_link_libraries(MathApp
    PRIVATE MathLibrary
)
