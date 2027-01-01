add_executable(matplot_plot_commands_test plot_commands.cpp)
target_link_libraries(matplot_plot_commands_test PRIVATE matplot)
maybe_target_pedantic_warnings(matplot_plot_commands_test)
add_test(NAME plot_commands COMMAND matplot_plot_commands_test)
set_tests_properties(plot_commands PROPERTIES ENVIRONMENT "MATPLOT_BACKEND=noop")

add_executable(matplot_line_vertices_test line_vertices.cpp)
target_link_libraries(matplot_line_vertices_test PRIVATE matplot)
maybe_target_pedantic_warnings(matplot_line_vertices_test)
add_test(NAME line_vertices COMMAND matplot_line_vertices_test)
set_tests_properties(line_vertices PROPERTIES ENVIRONMENT "MATPLOT_BACKEND=noop")

add_executable(matplot_empty_data_test empty_data.cpp)
target_link_libraries(matplot_empty_data_test PRIVATE matplot)
target_include_directories(matplot_empty_data_test
                           PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../core)
maybe_target_pedantic_warnings(matplot_empty_data_test)
add_test(NAME empty_data COMMAND matplot_empty_data_test)
set_tests_properties(empty_data PROPERTIES ENVIRONMENT "MATPLOT_BACKEND=headless_gnuplot")

add_executable(matplot_constant_column_test constant_column.cpp)
target_link_libraries(matplot_constant_column_test PRIVATE matplot)
target_include_directories(matplot_constant_column_test
                           PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../core)
maybe_target_pedantic_warnings(matplot_constant_column_test)
add_test(NAME constant_column COMMAND matplot_constant_column_test)
set_tests_properties(constant_column PROPERTIES ENVIRONMENT "MATPLOT_BACKEND=noop"
                                                           TIMEOUT 60)

add_executable(matplot_contours_visible_test contours_visible.cpp)
target_link_libraries(matplot_contours_visible_test PRIVATE matplot)
target_include_directories(matplot_contours_visible_test
                           PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../core)
maybe_target_pedantic_warnings(matplot_contours_visible_test)
add_test(NAME contours_visible COMMAND matplot_contours_visible_test)
set_tests_properties(contours_visible PROPERTIES ENVIRONMENT "MATPLOT_BACKEND=noop")

add_executable(matplot_bar_values_test bar_values.cpp)
target_link_libraries(matplot_bar_values_test PRIVATE matplot)
target_include_directories(matplot_bar_values_test
                           PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../core)
maybe_target_pedantic_warnings(matplot_bar_values_test)
add_test(NAME bar_values COMMAND matplot_bar_values_test)
set_tests_properties(bar_values PROPERTIES ENVIRONMENT "MATPLOT_BACKEND=noop")

add_executable(matplot_heatmap_labels_test heatmap_labels.cpp)
target_link_libraries(matplot_heatmap_labels_test PRIVATE matplot)
target_include_directories(matplot_heatmap_labels_test
                           PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../core)
maybe_target_pedantic_warnings(matplot_heatmap_labels_test)
add_test(NAME heatmap_labels COMMAND matplot_heatmap_labels_test)
set_tests_properties(heatmap_labels PROPERTIES ENVIRONMENT "MATPLOT_BACKEND=noop")

add_executable(matplot_candle_prices_test candle_prices.cpp)
target_link_libraries(matplot_candle_prices_test PRIVATE matplot)
target_include_directories(matplot_candle_prices_test
                           PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../core)
maybe_target_pedantic_warnings(matplot_candle_prices_test)
add_test(NAME candle_prices COMMAND matplot_candle_prices_test)
set_tests_properties(candle_prices PROPERTIES ENVIRONMENT "MATPLOT_BACKEND=noop")
