cmake_minimum_required(VERSION 3.10)
project(LAB5 C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_BUILD_RPATH_USE_ORIGIN TRUE)
set(CMAKE_BUILD_RPATH "$ORIGIN")

add_library(impl1 SHARED src/lib1/main.c)
add_library(impl2 SHARED src/lib2/main.c)
target_link_libraries(impl1 m)
target_link_libraries(impl2 m)

add_executable(program1 src/program1/main.c)
target_link_libraries(program1 impl1 m)

add_executable(program2 src/program2/main.c)
target_link_libraries(program2 dl m)
