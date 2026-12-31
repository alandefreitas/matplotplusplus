# A project that uses the installed library. The installation page shows it.

# --8<-- [start:project]
cmake_minimum_required(VERSION 3.15)
project(myproject VERSION 1.0.1)
set(CMAKE_CXX_STANDARD 17)

find_package(matplot REQUIRED)

add_executable(myprogram main.cpp)
target_link_libraries(myprogram PRIVATE Matplot++::matplot)
# --8<-- [end:project]

# The CI job of bootstrap.py writes and reads image files. A copy of this file
# with main.cpp alone works without them
if (EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/images.cpp)
    enable_testing()
    add_executable(images images.cpp)
    target_link_libraries(images PRIVATE Matplot++::matplot)
    add_test(NAME images COMMAND images)
endif ()
