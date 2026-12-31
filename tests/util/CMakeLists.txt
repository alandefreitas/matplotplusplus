add_executable(matplot_images_test images.cpp)
target_link_libraries(matplot_images_test PRIVATE matplot)
maybe_target_pedantic_warnings(matplot_images_test)
add_test(NAME images COMMAND matplot_images_test)

# CImg needs the PNG library to read and write PNG files
get_property(cimg_packages GLOBAL PROPERTY MATPLOT_CIMG_PACKAGES)
if ("PNG" IN_LIST cimg_packages)
    target_compile_definitions(matplot_images_test PRIVATE MATPLOT_TEST_PNG)
endif ()
