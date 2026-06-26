cmake_minimum_required(VERSION 3.16)
project(Simulator C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Find system Raylib
find_package(raylib CONFIG REQUIRED)

# Add our executable
add_executable(simulator main.c)

# Link Raylib and standard math library (m)
target_link_libraries(simulator PRIVATE raylib m)
