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

# The same test with the spans and views of C++20
if ("cxx_std_20" IN_LIST CMAKE_CXX_COMPILE_FEATURES AND NOT CMAKE_CXX_STANDARD GREATER_EQUAL 20)
    add_executable(matplot_range_templates_20_test range_templates.cpp)
    target_link_libraries(matplot_range_templates_20_test PRIVATE matplot)
    set_target_properties(matplot_range_templates_20_test PROPERTIES CXX_STANDARD 20)
    add_test(NAME range_templates_20 COMMAND matplot_range_templates_20_test)
    set_tests_properties(range_templates_20 PROPERTIES ENVIRONMENT "GNUTERM=dumb")
endif ()

add_executable(matplot_greedy_tsp_test greedy_tsp.cpp)
target_link_libraries(matplot_greedy_tsp_test PRIVATE matplot)
maybe_target_pedantic_warnings(matplot_greedy_tsp_test)
add_test(NAME greedy_tsp COMMAND matplot_greedy_tsp_test)
set_tests_properties(greedy_tsp PROPERTIES ENVIRONMENT "GNUTERM=dumb")

add_executable(matplot_line_breaks_test line_breaks.cpp)
target_link_libraries(matplot_line_breaks_test PRIVATE matplot)
maybe_target_pedantic_warnings(matplot_line_breaks_test)
add_test(NAME line_breaks COMMAND matplot_line_breaks_test)

add_executable(matplot_replaced_plots_test replaced_plots.cpp)
target_link_libraries(matplot_replaced_plots_test PRIVATE matplot)
maybe_target_pedantic_warnings(matplot_replaced_plots_test)
add_test(NAME replaced_plots COMMAND matplot_replaced_plots_test)

add_executable(matplot_title_room_test title_room.cpp)
target_link_libraries(matplot_title_room_test PRIVATE matplot)
maybe_target_pedantic_warnings(matplot_title_room_test)
add_test(NAME title_room COMMAND matplot_title_room_test)

add_executable(matplot_filled_contours_test filled_contours.cpp)
target_link_libraries(matplot_filled_contours_test PRIVATE matplot)
maybe_target_pedantic_warnings(matplot_filled_contours_test)
add_test(NAME filled_contours COMMAND matplot_filled_contours_test)

add_executable(matplot_datablocks_test datablocks.cpp)
target_link_libraries(matplot_datablocks_test PRIVATE matplot)
maybe_target_pedantic_warnings(matplot_datablocks_test)
add_test(NAME datablocks COMMAND matplot_datablocks_test)

add_executable(matplot_figure_color_test figure_color.cpp)
target_link_libraries(matplot_figure_color_test PRIVATE matplot)
maybe_target_pedantic_warnings(matplot_figure_color_test)
add_test(NAME figure_color COMMAND matplot_figure_color_test)

add_executable(matplot_redraw_test redraw.cpp)
target_link_libraries(matplot_redraw_test PRIVATE matplot)
maybe_target_pedantic_warnings(matplot_redraw_test)
add_test(NAME redraw COMMAND matplot_redraw_test)

add_executable(matplot_empty_series_test empty_series.cpp)
target_link_libraries(matplot_empty_series_test PRIVATE matplot)
maybe_target_pedantic_warnings(matplot_empty_series_test)
add_test(NAME empty_series COMMAND matplot_empty_series_test)
set_tests_properties(empty_series PROPERTIES ENVIRONMENT "GNUTERM=dumb")

add_executable(matplot_tick_settings_test tick_settings.cpp)
target_link_libraries(matplot_tick_settings_test PRIVATE matplot)
maybe_target_pedantic_warnings(matplot_tick_settings_test)
add_test(NAME tick_settings COMMAND matplot_tick_settings_test)

add_executable(matplot_saving_test saving.cpp)
target_link_libraries(matplot_saving_test PRIVATE matplot)
maybe_target_pedantic_warnings(matplot_saving_test)
add_test(NAME saving COMMAND matplot_saving_test)
set_tests_properties(saving PROPERTIES ENVIRONMENT "GNUTERM=dumb")

add_executable(matplot_properties_test properties.cpp)
target_link_libraries(matplot_properties_test PRIVATE matplot)
maybe_target_pedantic_warnings(matplot_properties_test)
add_test(NAME properties COMMAND matplot_properties_test)

# On Windows, CreateProcess also looks for gnuplot out of the PATH
if (UNIX)
    add_executable(matplot_without_gnuplot_test without_gnuplot.cpp)
    target_link_libraries(matplot_without_gnuplot_test PRIVATE matplot)
    maybe_target_pedantic_warnings(matplot_without_gnuplot_test)
    add_test(NAME without_gnuplot COMMAND matplot_without_gnuplot_test)
    set_tests_properties(without_gnuplot PROPERTIES
            ENVIRONMENT "GNUTERM=dumb;PATH=/nonexistent")

    # gnuplot-warning/gnuplot prints a warning before the output of the real
    # gnuplot, as a shell does when the locale of the environment is not the
    # one it asks for
    find_program(GNUPLOT_REAL gnuplot)
    if (GNUPLOT_REAL)
        add_executable(matplot_gnuplot_warning_test gnuplot_warning.cpp)
        target_link_libraries(matplot_gnuplot_warning_test PRIVATE matplot)
        maybe_target_pedantic_warnings(matplot_gnuplot_warning_test)
        add_test(NAME gnuplot_warning COMMAND matplot_gnuplot_warning_test)
        set_tests_properties(gnuplot_warning PROPERTIES
                ENVIRONMENT "GNUTERM=dumb;GNUPLOT_REAL=${GNUPLOT_REAL};PATH=${CMAKE_CURRENT_SOURCE_DIR}/gnuplot-warning:$ENV{PATH}")

        add_executable(matplot_many_figures_test many_figures.cpp)
        target_link_libraries(matplot_many_figures_test PRIVATE matplot)
        maybe_target_pedantic_warnings(matplot_many_figures_test)
        add_test(NAME many_figures COMMAND matplot_many_figures_test)
        set_tests_properties(many_figures PROPERTIES ENVIRONMENT "GNUTERM=dumb")

        # The PATH has a shell without gnuplot
        add_executable(matplot_gnuplot_executable_test gnuplot_executable.cpp)
        target_link_libraries(matplot_gnuplot_executable_test PRIVATE matplot)
        maybe_target_pedantic_warnings(matplot_gnuplot_executable_test)
        add_test(NAME gnuplot_executable COMMAND matplot_gnuplot_executable_test)
        set_tests_properties(gnuplot_executable PROPERTIES
                ENVIRONMENT "GNUTERM=dumb;GNUPLOT_REAL=${GNUPLOT_REAL};PATH=/nonexistent")
    endif ()
endif ()
