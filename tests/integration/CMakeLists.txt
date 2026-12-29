# A project that uses the installed library. The installation page shows it.

# --8<-- [start:project]
cmake_minimum_required(VERSION 3.15)
project(myproject VERSION 1.0.1)
set(CMAKE_CXX_STANDARD 17)

# Uncomment and adjust the next line if Matplot++ was not installed in a default directory
# list(APPEND CMAKE_PREFIX_PATH put/your/installation/directory/here)

find_package(Matplot++ REQUIRED)

add_executable(myprogram main.cpp)
target_link_libraries(myprogram PRIVATE Matplot++::matplot)
# --8<-- [end:project]
