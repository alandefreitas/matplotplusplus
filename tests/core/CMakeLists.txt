add_executable(matplot_reactive_test reactive.cpp)
target_link_libraries(matplot_reactive_test PRIVATE matplot)
maybe_target_pedantic_warnings(matplot_reactive_test)
add_test(NAME reactive COMMAND matplot_reactive_test)
set_tests_properties(reactive PROPERTIES ENVIRONMENT "GNUTERM=dumb")

# The test replaces create_default_backend(), which a program can do with a
# static library, or with a shared library on Linux
if (NOT MATPLOTPP_BUILD_SHARED_LIBS OR CMAKE_SYSTEM_NAME STREQUAL "Linux")
    add_executable(matplot_default_backend_test default_backend.cpp)
    target_link_libraries(matplot_default_backend_test PRIVATE matplot)
    maybe_target_pedantic_warnings(matplot_default_backend_test)
    add_test(NAME default_backend COMMAND matplot_default_backend_test)
endif ()

add_executable(matplot_range_templates_test range_templates.cpp)
target_link_libraries(matplot_range_templates_test PRIVATE matplot)
maybe_target_pedantic_warnings(matplot_range_templates_test)
add_test(NAME range_templates COMMAND matplot_range_templates_test)
set_tests_properties(range_templates PROPERTIES ENVIRONMENT "GNUTERM=dumb")

add_executable(matplot_greedy_tsp_test greedy_tsp.cpp)
target_link_libraries(matplot_greedy_tsp_test PRIVATE matplot)
maybe_target_pedantic_warnings(matplot_greedy_tsp_test)
add_test(NAME greedy_tsp COMMAND matplot_greedy_tsp_test)
set_tests_properties(greedy_tsp PROPERTIES ENVIRONMENT "GNUTERM=dumb")

# A string is not a list of edge weights, so these calls must not compile
foreach (CALL RANGE 1 4)
    set(TARGET_NAME matplot_string_weights_${CALL})
    add_executable(${TARGET_NAME} EXCLUDE_FROM_ALL string_weights.cpp)
    target_link_libraries(${TARGET_NAME} PRIVATE matplot)
    target_compile_definitions(${TARGET_NAME} PRIVATE CALL=${CALL})
    add_test(NAME string_weights_${CALL} COMMAND ${CMAKE_COMMAND}
            --build ${CMAKE_BINARY_DIR} --target ${TARGET_NAME}
            --config $<CONFIG>)
    set_tests_properties(string_weights_${CALL} PROPERTIES
            PASS_REGULAR_EXPRESSION "an edge weight cannot be a string"
            # each one builds in the same directory
            RESOURCE_LOCK build_directory)
endforeach ()
