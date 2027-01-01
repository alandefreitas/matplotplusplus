add_executable(matplot_graph_layouts_test graph_layouts.cpp)
target_link_libraries(matplot_graph_layouts_test PRIVATE matplot)
target_include_directories(matplot_graph_layouts_test
                           PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../core)
maybe_target_pedantic_warnings(matplot_graph_layouts_test)
add_test(NAME graph_layouts COMMAND matplot_graph_layouts_test)
set_tests_properties(graph_layouts PROPERTIES ENVIRONMENT "MATPLOT_BACKEND=noop")
