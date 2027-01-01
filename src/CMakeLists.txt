#-------------------------------------------------
# Glob sources
#-------------------------------------------------
file(GLOB_RECURSE MATPLOT_SOURCES CONFIGURE_DEPENDS
        # Public
        ${PROJECT_SOURCE_DIR}/include/matplot/*.h
        # Private
        ${CMAKE_CURRENT_SOURCE_DIR}/matplot/*.cpp)
# The OpenGL backend is a library of its own, in opengl.cmake
list(FILTER MATPLOT_SOURCES EXCLUDE REGEX "/backend/opengl[^/]*$")

#-------------------------------------------------
# Public headers interface target
#-------------------------------------------------
# What every target that includes the public headers needs.
add_library(matplot_headers INTERFACE)
add_library(Matplot++::matplot_headers ALIAS matplot_headers)
target_include_directories(matplot_headers INTERFACE
        "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>"
        # matplot/detail/exports.h, generated below
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>"
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>")
target_compile_features(matplot_headers INTERFACE cxx_std_17)
# These definitions have no generator expressions, which the CPS file below does
# not accept.
# Windows.h defines min and max as macros without this.
if (WIN32)
    target_compile_definitions(matplot_headers INTERFACE NOMINMAX)
endif ()
# Figures ignore wait() and save their files when they are destroyed.
if (MATPLOTPP_BUILD_FOR_DOCUMENTATION_IMAGES)
    target_compile_definitions(matplot_headers INTERFACE
            MATPLOT_BUILD_FOR_DOCUMENTATION_IMAGES)
endif ()
# The binary includes the high resolution maps for geoplots.
if (MATPLOTPP_BUILD_HIGH_RESOLUTION_WORLD_MAP)
    target_compile_definitions(matplot_headers INTERFACE
            MATPLOT_BUILD_HIGH_RESOLUTION_WORLD_MAP)
endif ()
# The gnuplot backend, which is partly in a header, prints its commands.
if (MATPLOT_TRACE_GNUPLOT_COMMANDS)
    target_compile_definitions(matplot_headers INTERFACE
            MATPLOT_TRACE_GNUPLOT_COMMANDS)
endif ()
if (MATPLOT_TRACE_GNUPLOT_COMMANDS AND MATPLOTPP_BUILD_FOR_DOCUMENTATION_IMAGES)
    message(FATAL_ERROR "MATPLOT_TRACE_GNUPLOT_COMMANDS is not compatible with MATPLOTPP_BUILD_FOR_DOCUMENTATION_IMAGES")
endif ()

#-------------------------------------------------
# Library
#-------------------------------------------------
if (MATPLOTPP_BUILD_SHARED_LIBS)
    set(MATPLOT_LIBRARY_TYPE SHARED)
else ()
    set(MATPLOT_LIBRARY_TYPE STATIC)
endif ()
add_library(matplot ${MATPLOT_LIBRARY_TYPE} ${MATPLOT_SOURCES})
add_library(Matplot++::matplot ALIAS matplot)
add_library(Matplot++::matplot++ ALIAS matplot)
set_target_properties(matplot PROPERTIES
        VERSION ${PROJECT_VERSION}
        SOVERSION ${PROJECT_VERSION_MAJOR})
target_link_libraries(matplot PUBLIC matplot_headers)
target_link_libraries_system(matplot PRIVATE cimg nodesoup)

# The macro that exports the symbols of a shared library
include(GenerateExportHeader)
generate_export_header(matplot
        BASE_NAME matplot
        EXPORT_MACRO_NAME MATPLOT_EXPORTS
        EXPORT_FILE_NAME matplot/detail/exports.h
        STATIC_DEFINE SHARED_EXPORTS_BUILT_AS_STATIC)

# The size of the pipe buffer, without relying on the internals of FILE*
# https://github.com/alandefreitas/matplotplusplus/issues/4
include(CheckSymbolExists)
check_symbol_exists(__fbufsize "stdio_ext.h" HAVE_FBUFSIZE)
target_compile_definitions(matplot PRIVATE
        $<$<BOOL:${HAVE_FBUFSIZE}>:MATPLOT_HAS_FBUFSIZE>)

# These options test the MSVC variable, rather than the compiler id, because
# clang-cl needs them too.
# The world maps need object files with many sections.
target_compile_options(matplot PRIVATE
        $<$<BOOL:${MSVC}>:/bigobj>)
# The exception model.
target_compile_options(matplot PRIVATE
        $<$<AND:$<BOOL:${MSVC}>,$<BOOL:${MATPLOTPP_BUILD_WITH_EXCEPTIONS}>>:/EHsc>)
# The sources are in UTF-8.
target_compile_options(matplot PRIVATE
        $<$<AND:$<BOOL:${MSVC}>,$<BOOL:${MATPLOTPP_BUILD_WITH_UTF8}>>:/utf-8>)
maybe_target_pedantic_warnings(matplot)

#-------------------------------------------------
# Experimental OpenGL backend
#-------------------------------------------------
if (MATPLOTPP_BUILD_EXPERIMENTAL_OPENGL_BACKEND)
    include(opengl.cmake)
endif ()

#-------------------------------------------------
# Install
#-------------------------------------------------
if (MATPLOTPP_BUILD_INSTALLER)
    install(TARGETS matplot matplot_headers
            EXPORT Matplot++Targets
            RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
            LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
            ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR})

    # Public headers (source tree + generated)
    install(DIRECTORY ${PROJECT_SOURCE_DIR}/include/matplot
            DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
            FILES_MATCHING PATTERN "*.h")
    install(FILES ${CMAKE_CURRENT_BINARY_DIR}/matplot/detail/exports.h
            DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/matplot/detail)

    install(EXPORT Matplot++Targets
            FILE Matplot++Targets.cmake
            NAMESPACE Matplot++::
            DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Matplot++)

    # The same targets for other build systems, in the Common Package
    # Specification (https://cps-org.github.io/cps). A static library needs the
    # packages that Matplot++Config.cmake looks for, and the OpenGL backend needs
    # glad and glfw, which this file cannot describe.
    if (CMAKE_VERSION VERSION_GREATER_EQUAL 4.3
            AND MATPLOTPP_BUILD_SHARED_LIBS
            AND NOT MATPLOTPP_BUILD_EXPERIMENTAL_OPENGL_BACKEND)
        install(PACKAGE_INFO Matplot++
                EXPORT Matplot++Targets
                VERSION ${PROJECT_VERSION}
                COMPAT_VERSION ${PROJECT_VERSION_MAJOR}.0.0
                LICENSE MIT
                DEFAULT_TARGETS matplot)
    endif ()
endif ()
