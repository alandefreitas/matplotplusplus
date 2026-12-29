# Creates an OpenGL window as the backend
add_executable(example_opengl main.cpp)
target_link_libraries(example_opengl PRIVATE matplot_opengl)
