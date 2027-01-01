add_executable(matplot_images_test images.cpp)
target_link_libraries(matplot_images_test PRIVATE matplot)
maybe_target_pedantic_warnings(matplot_images_test)
add_test(NAME images COMMAND matplot_images_test)

# CImg needs the PNG library to read and write PNG files
get_property(cimg_packages GLOBAL PROPERTY MATPLOT_CIMG_PACKAGES)
if ("PNG" IN_LIST cimg_packages)
    target_compile_definitions(matplot_images_test PRIVATE MATPLOT_TEST_PNG)
endif ()

add_executable(matplot_iota_test iota.cpp)
target_link_libraries(matplot_iota_test PRIVATE matplot)
maybe_target_pedantic_warnings(matplot_iota_test)
add_test(NAME iota COMMAND matplot_iota_test)
set_tests_properties(iota PROPERTIES ENVIRONMENT "MATPLOT_BACKEND=noop")

add_executable(matplot_uneven_rows_test uneven_rows.cpp)
target_link_libraries(matplot_uneven_rows_test PRIVATE matplot)
maybe_target_pedantic_warnings(matplot_uneven_rows_test)
add_test(NAME uneven_rows COMMAND matplot_uneven_rows_test)

add_executable(matplot_command_output_test command_output.cpp)
target_link_libraries(matplot_command_output_test PRIVATE matplot)
maybe_target_pedantic_warnings(matplot_command_output_test)
add_test(NAME command_output
         COMMAND matplot_command_output_test ${CMAKE_COMMAND})
