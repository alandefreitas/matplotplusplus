#######################################################
### Matplot++                                       ###
#######################################################
# Project information
cmake_minimum_required(VERSION 3.15)
include(utils/cmake/functions/ensure_build_type.cmake)
project(Matplot++ VERSION 1.2.2)
set(MATPLOT_ROOT_DIR ${CMAKE_CURRENT_SOURCE_DIR})
set(MATPLOT_VERSION ${CMAKE_PROJECT_VERSION})

#######################################################
### CMake Functions                                 ###
#######################################################
# CMake dependencies for installer
include(CMakePackageConfigHelpers)
include(GNUInstallDirs)

# Append our directories with find_package scripts to the module paths
list(APPEND CMAKE_MODULE_PATH
    ${CMAKE_CURRENT_SOURCE_DIR}/tools/cmake
    ${CMAKE_CURRENT_SOURCE_DIR}/utils/cmake)

# Functions to find or download packages if we can't find_package
include(FetchContent)

# Our custom cmake functions
include(utils/cmake/functions.cmake)

#######################################################
### Declare options                                 ###
#######################################################
# Set variables with project properties
set_master_project_booleans() # detect if master project / dev mode
set_debug_booleans() # detect if debug
set_compiler_booleans() # detect compiler

# What to build
option(MATPLOTPP_BUILD_EXAMPLES "Build examples" OFF)
if (${MASTER_PROJECT} AND BUILD_TESTING)
    option(MATPLOTPP_BUILD_TESTS "Build tests" ON)
else()
    option(MATPLOTPP_BUILD_TESTS "Build tests" OFF)
endif()
option(MATPLOTPP_BUILD_INSTALLER "Build installer target" ${MASTER_PROJECT})
option(MATPLOTPP_BUILD_PACKAGE "Build package" ${MASTER_PROJECT})

# How to build
option(MATPLOTPP_BUILD_WITH_PEDANTIC_WARNINGS "Use pedantic warnings. This is useful for developers because many of these warnings will be in continuous integration anyway." ${DEBUG_MODE})
option(MATPLOTPP_BUILD_SHARED_LIBS "Build shared libraries" ${BUILD_SHARED_LIBS})
# The dependencies we find or download follow the same option
set(BUILD_SHARED_LIBS ${MATPLOTPP_BUILD_SHARED_LIBS})
option(MATPLOTPP_BUILD_WITH_SANITIZERS "Use address, leak and undefined behavior sanitizers." ${DEBUG_MODE})

# MSVC hacks
option(MATPLOTPP_BUILD_WITH_MSVC_HACKS "Accept utf-8 in MSVC by default." ON)
option(MATPLOTPP_BUILD_WITH_UTF8 "Accept utf-8 in MSVC by default." ON)
option(MATPLOTPP_BUILD_WITH_EXCEPTIONS "Add compiler flags to use exceptions." ON)

# Features
option(MATPLOTPP_BUILD_HIGH_RESOLUTION_WORLD_MAP "Compile the high resolution maps for geoplots" ON)
option(MATPLOTPP_BUILD_FOR_DOCUMENTATION_IMAGES "Bypass show() commands and save figures as .svg at destruction" OFF)
option(MATPLOTPP_BUILD_EXPERIMENTAL_OPENGL_BACKEND "Compile target with the experimental OpenGL backend" OFF)
option(MATPLOTPP_WITH_IMAGE_FILES "Read and write image files, which needs JPEG, TIFF, ZLIB and PNG" ON)
option(MATPLOT_TRACE_GNUPLOT_COMMANDS "Show gnuplot commands used for drawing" OFF)

# Where to find dependencies
option(MATPLOTPP_WITH_SYSTEM_CIMG "Use system-provided CImg.h instead of bundled" OFF)
option(MATPLOTPP_WITH_SYSTEM_NODESOUP "Use system-provided nodesoup instead of bundled" OFF)
set(MATPLOTPP_IMAGE_LIBRARIES_DIR "" CACHE PATH "Directory of the image libraries that bootstrap.py builds")

#######################################################
### Apply global options                            ###
#######################################################
# In development, we can set some options for all targets
if (MASTER_PROJECT)
    message("Setting global options")
    # Maybe add sanitizers to all targets
    if (MATPLOTPP_BUILD_WITH_SANITIZERS AND NOT EMSCRIPTEN)
        add_sanitizers()
    endif ()

    # Allow exceptions in MSVC
    if (MSVC AND MATPLOTPP_BUILD_WITH_EXCEPTIONS)
        add_compile_options(/EHsc)
    endif ()

    # Allow utf-8 in MSVC
    if (MATPLOTPP_BUILD_WITH_UTF8 AND MSVC)
        set(CMAKE_CXX_FLAGS "/utf-8")
    endif ()

    # MSVC hack to disable windows min/max
    # http://www.suodenjoki.dk/us/archive/2010/min-max.htm
    if (MSVC AND MATPLOTPP_BUILD_WITH_MSVC_HACKS)
        # Check for min in Windows.h
        # include(CheckSymbolExists)
        # check_symbol_exists(min "WinDef.h" HAVE_WINDOWS_MINMAX)
        # if (NOT HAVE_WINDOWS_MINMAX)
        #     check_symbol_exists(min "Windows.h" HAVE_WINDOWS_MINMAX)
        # endif ()
        # if (HAVE_WINDOWS_MINMAX)
        add_compile_definitions(NOMINMAX)
        # endif ()
    endif ()
endif()

#######################################################
### Libraries                                       ###
#######################################################
add_subdirectory(external)
add_subdirectory(src)

#######################################################
### Tests                                           ###
#######################################################
if (MATPLOTPP_BUILD_TESTS)
    include(CTest)
    enable_testing()
    add_subdirectory(tests)
    add_subdirectory(utils/generate_examples)
endif ()

#######################################################
### Examples                                        ###
#######################################################
if (MATPLOTPP_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif ()

#######################################################
### Installer                                       ###
#######################################################
if (MATPLOTPP_BUILD_INSTALLER)
    # https://cliutils.gitlab.io/modern-cmake/chapters/install/installing.html
    # Set variable where the cmake config is
    set(CONFIG_INSTALL_DIR ${CMAKE_INSTALL_LIBDIR}/cmake/Matplot++)
    message("CMAKE_INSTALL_PREFIX=${CMAKE_INSTALL_PREFIX}")
    message("CMAKE_INSTALL_LIBDIR=${CMAKE_INSTALL_LIBDIR}")

    # Create Matplot++ConfigVersion.cmake and install it
    write_basic_package_version_file(
            Matplot++ConfigVersion.cmake
            VERSION ${PROJECT_VERSION}
            COMPATIBILITY SameMajorVersion
    )
    install(FILES ${CMAKE_CURRENT_BINARY_DIR}/Matplot++ConfigVersion.cmake
            DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Matplot++)

    # Notices of the code of others that is part of the library or installed with it
    install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/external/licenses
            DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Matplot++)

    # Packages a static Matplot++ needs, and the modules to find them
    set(MATPLOT_CIMG_PACKAGES)
    if (NOT MATPLOTPP_BUILD_SHARED_LIBS)
        get_property(MATPLOT_CIMG_PACKAGES GLOBAL PROPERTY MATPLOT_CIMG_PACKAGES)
        foreach (package ${MATPLOT_CIMG_PACKAGES})
            if (EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/tools/cmake/Find${package}.cmake)
                install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/tools/cmake/Find${package}.cmake
                        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Matplot++)
            endif ()
        endforeach ()
    endif ()

    # The image libraries that bootstrap.py built go with a static Matplot++, so
    # that projects find them after the build directory is gone
    set(MATPLOT_BUILT_THIRD_PARTY OFF)
    if (NOT MATPLOTPP_BUILD_SHARED_LIBS AND MATPLOTPP_WITH_IMAGE_FILES
            AND EXISTS "${MATPLOTPP_IMAGE_LIBRARIES_DIR}/matplot-image-libraries.txt")
        install(DIRECTORY
                "${MATPLOTPP_IMAGE_LIBRARIES_DIR}/include"
                "${MATPLOTPP_IMAGE_LIBRARIES_DIR}/lib"
                DESTINATION ${CMAKE_INSTALL_LIBDIR}/Matplot++/third-party
                PATTERN "pkgconfig" EXCLUDE)
        set(MATPLOT_BUILT_THIRD_PARTY ON)
    endif ()

    # Create Matplot++Config.cmake from Matplot++Config.cmake.in
    set(INCLUDE_INSTALL_DIR include/)
    set(LIB_INSTALL_DIR lib/)
    configure_package_config_file(
            ${CMAKE_CURRENT_SOURCE_DIR}/Matplot++Config.cmake.in # input file
            ${CMAKE_CURRENT_BINARY_DIR}/Matplot++Config.cmake    # output file
            INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Matplot++
            PATH_VARS CMAKE_INSTALL_LIBDIR INCLUDE_INSTALL_DIR LIB_INSTALL_DIR
    )
    install(FILES ${CMAKE_CURRENT_BINARY_DIR}/Matplot++Config.cmake
            DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Matplot++)

    # The same package as `matplot`, for find_package(matplot) and matplot_ROOT
    install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/tools/cmake/matplot-config.cmake
            DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/matplot)
    install(FILES ${CMAKE_CURRENT_BINARY_DIR}/Matplot++ConfigVersion.cmake
            DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/matplot
            RENAME matplot-config-version.cmake)

    # CMake has no command to remove what it installed
    if (MASTER_PROJECT AND NOT TARGET uninstall)
        add_custom_target(uninstall
                COMMAND ${CMAKE_COMMAND}
                -DMANIFEST=${CMAKE_BINARY_DIR}/install_manifest.txt
                -P ${CMAKE_CURRENT_SOURCE_DIR}/utils/cmake/uninstall.cmake
                COMMENT "Removing the installed files"
                VERBATIM)
    endif ()
endif ()

#######################################################
### Packages                                        ###
#######################################################
if (MATPLOTPP_BUILD_INSTALLER AND MATPLOTPP_BUILD_PACKAGE)
    # Set the cpack variables
    # https://cliutils.gitlab.io/modern-cmake/chapters/install/packaging.html

    # The most common cpack variables
    set(CPACK_PACKAGE_VENDOR "Matplot++")
    set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Matplot++: A C++ Graphics Library for Data Visualization")
    set(CPACK_PACKAGE_VERSION_MAJOR ${PROJECT_VERSION_MAJOR})
    set(CPACK_PACKAGE_VERSION_MINOR ${PROJECT_VERSION_MINOR})
    set(CPACK_PACKAGE_VERSION_PATCH ${PROJECT_VERSION_PATCH})
    set(CPACK_RESOURCE_FILE_LICENSE "${MATPLOT_ROOT_DIR}/LICENSE")
    set(CPACK_RESOURCE_FILE_README "${MATPLOT_ROOT_DIR}/README.md")

    # Files that are not in the source package. CPack reads each entry as a
    # regular expression on the whole path, so the lines of .gitignore do not
    # work here: `out` would leave out layout.cpp too. The root directory is
    # escaped, because its path can have characters such as the + of C++, and
    # CPack keeps the escapes only with CPACK_VERBATIM_VARIABLES.
    set(CPACK_VERBATIM_VARIABLES ON)
    string(REGEX REPLACE "([][+.*()^$?|\\])" "\\\\\\1" escaped_root "${MATPLOT_ROOT_DIR}")
    set(CPACK_SOURCE_IGNORE_FILES
            "^${escaped_root}/(build|cmake-build|out|install|local|temp|node_modules)[^/]*/"
            "^${escaped_root}/\\.(git|venv|vs|vscode|idea|claude|run|code|roadmap)(/|$)"
            "/__pycache__/"
            "/\\.DS_Store$")

    # Always include CPack at last
    include(CPack)
endif ()
