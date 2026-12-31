# Runs the script of the target "uninstall" on a small installation
add_test(NAME uninstall
        COMMAND ${CMAKE_COMMAND}
        -DSCRIPT=${PROJECT_SOURCE_DIR}/utils/cmake/uninstall.cmake
        -DPREFIX=${CMAKE_CURRENT_BINARY_DIR}/prefix
        -P ${CMAKE_CURRENT_SOURCE_DIR}/uninstall_test.cmake)
