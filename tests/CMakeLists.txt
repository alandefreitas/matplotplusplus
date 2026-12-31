add_subdirectory(axes_objects)
add_subdirectory(core)
add_subdirectory(layouts)
add_subdirectory(uninstall)
add_subdirectory(util)
# docs/mrdocs.yml leaves them out of the API reference
if (NOT MATPLOTPP_SKIP_DOCUMENTATION_TESTS)
    add_subdirectory(documentation)
endif ()
