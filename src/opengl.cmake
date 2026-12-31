#######################################################
### Experimental OpenGL backend                     ###
#######################################################
# Library for the OpenGL example
# This is an example of what an OpenGL backend *could* look like.
#     The opengl backend is currently incomplete.
# There are two backends for OpenGL:
#     - opengl_embed: you can put that inside your existing OpenGL
#       application. You can then call draw() in your render loop
#       to draw the plots on top of your application.
#     - opengl: this backend will create it's own window and make
#       plots there.
# Qt: If you're using Qt, opengl_embed allows you to create plots in your
#     application. See https://doc.qt.io/qt-5/qtgui-index.html
# Web: If you're creating plots for the web, you can use emscripten to
#     create efficient plots. See:
#     https://emscripten.org/docs/porting/multimedia_and_graphics/OpenGL-support.html
# We are continuously making plot categories compatible with these backends.
# For each category, we need to adapt the axes objects to feed this backend
#     with polygons and colors instead of commands.
# Feeding these commands is not a problem at all. The data is all prepared
#     in the axes objects. Unlike an gnuplot backend, we don't have to convert
#     this data to strings and do not have to worry about an external syntax.
# The biggest challenge is to actually create backends that can
#     draw these polygons we feed them.
# We discuss some of these difficulties in the documentation
#     and the backend_interface.h.
# The biggest pro of the OpenGL backend is that it is very efficient.
#     Everything is happening on the GPU.
# The biggest con of the OpenGL backend is that it cannot open a window
#     in another thread. All it can do is get in the middle of the render
#     loop and draw the plot.

#-------------------------------------------------
# Dependencies
#-------------------------------------------------
find_package(OpenGL)

# https://github.com/Dav1dde/glad
find_package(glad CONFIG)
if (NOT glad_FOUND)
    find_package(GLAD QUIET)
endif ()
if (NOT glad_FOUND AND NOT GLAD_FOUND)
    # Download it only if not found, to avoid ODR violations
    FetchContent_Declare(glad GIT_REPOSITORY https://github.com/Dav1dde/glad.git GIT_TAG v0.1.36)
    # CMake 4 rejects the version that this release of glad asks for
    set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
    FetchContent_MakeAvailable(glad)
    unset(CMAKE_POLICY_VERSION_MINIMUM)
endif ()
if (TARGET glad AND NOT TARGET glad::glad)
    add_library(glad::glad ALIAS glad)
    if (MATPLOTPP_BUILD_INSTALLER)
        install(TARGETS glad EXPORT Matplot++Targets
                RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
                LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
                ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
    endif ()
endif ()
if (NOT TARGET glad::glad)
    # FindGLAD does not create a target, so we create it from its variables
    add_library(glad::glad INTERFACE IMPORTED)
    target_include_directories(glad::glad INTERFACE ${GLAD_INCLUDE_PATH})
    target_link_libraries(glad::glad INTERFACE ${GLAD_LIBRARIES})
endif ()

# https://github.com/glfw/glfw
find_package(glfw3 QUIET)
if ((NOT glfw3_FOUND AND NOT GLFW3_FOUND) OR NOT TARGET glfw)
    # Download it only if not found, to avoid ODR violations
    FetchContent_Declare(glfw3 GIT_REPOSITORY https://github.com/glfw/glfw.git GIT_TAG 3.3.8)
    FetchContent_MakeAvailable(glfw3)
endif ()

#-------------------------------------------------
# Library
#-------------------------------------------------
file(GLOB MATPLOT_OPENGL_SOURCES CONFIGURE_DEPENDS
        ${PROJECT_SOURCE_DIR}/include/matplot/backend/opengl*.h
        ${CMAKE_CURRENT_SOURCE_DIR}/matplot/backend/opengl*.cpp)
add_library(matplot_opengl ${MATPLOT_LIBRARY_TYPE} ${MATPLOT_OPENGL_SOURCES})
target_link_libraries(matplot_opengl PUBLIC matplot glad::glad glfw ${CMAKE_DL_LIBS})

if (MATPLOTPP_BUILD_INSTALLER)
    install(TARGETS matplot_opengl EXPORT Matplot++Targets
            RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
            LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
            ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})
endif ()
