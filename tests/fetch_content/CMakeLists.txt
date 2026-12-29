# A project that adds the library with FetchContent, from this checkout and
# without a download. The documentation does not offer this way to use the
# library, but CI keeps it working.
cmake_minimum_required(VERSION 3.15)
project(matplot_fetch_content LANGUAGES CXX)

include(FetchContent)
FetchContent_Declare(matplotplusplus SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../..)
FetchContent_MakeAvailable(matplotplusplus)

add_executable(myprogram ../integration/main.cpp)
target_link_libraries(myprogram PRIVATE matplot)
