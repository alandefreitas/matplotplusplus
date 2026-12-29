# Creates plots inside an existing OpenGL application
add_executable(example_opengl_embed main.cpp)
target_link_libraries(example_opengl_embed PRIVATE matplot_opengl)
