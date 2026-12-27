if (MATPLOTPP_BUILD_TESTS)
    # show() waits for ENTER, and CTest hands its own stdin to the tests, so the
    # tests run the examples with an empty stdin
    set(MATPLOTPP_RUN_EXAMPLE_SCRIPT ${CMAKE_CURRENT_SOURCE_DIR}/run_example.cmake)
    set(MATPLOTPP_EXAMPLE_INPUT ${CMAKE_CURRENT_BINARY_DIR}/empty_input.txt)
    file(WRITE ${MATPLOTPP_EXAMPLE_INPUT} "")
endif()

macro(add_matplot_example TARGET_NAME)
    add_executable(${TARGET_NAME} ${ARGN})
    target_link_libraries(${TARGET_NAME} PRIVATE matplot)
    maybe_target_pedantic_warnings(${TARGET_NAME})
    if (MATPLOTPP_BUILD_TESTS)
        add_test(NAME ${TARGET_NAME} COMMAND ${CMAKE_COMMAND}
                -D EXAMPLE=$<TARGET_FILE:${TARGET_NAME}>
                -D INPUT=${MATPLOTPP_EXAMPLE_INPUT}
                -P ${MATPLOTPP_RUN_EXAMPLE_SCRIPT})
        set_tests_properties(${TARGET_NAME} PROPERTIES ENVIRONMENT "GNUTERM=dumb")
    endif()
endmacro()

add_subdirectory(line_plot)
add_subdirectory(data_distribution)
add_subdirectory(discrete_data)
add_subdirectory(geography)
add_subdirectory(polar_plots)
add_subdirectory(contour_plots)
add_subdirectory(vector_fields)
add_subdirectory(surfaces)
add_subdirectory(graphs)
add_subdirectory(images)
add_subdirectory(annotations)
add_subdirectory(appearance)
add_subdirectory(exporting)
