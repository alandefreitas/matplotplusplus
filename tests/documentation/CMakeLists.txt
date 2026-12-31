# The C++ that the pages of the documentation include: each file is a test
file(GLOB_RECURSE sources CONFIGURE_DEPENDS *.cpp)
foreach (source ${sources})
    get_filename_component(name ${source} NAME_WE)
    add_executable(matplot_documentation_${name}_test ${source})
    target_link_libraries(matplot_documentation_${name}_test PRIVATE matplot)
    maybe_target_pedantic_warnings(matplot_documentation_${name}_test)
    add_test(NAME documentation_${name} COMMAND matplot_documentation_${name}_test)
endforeach ()

# The linter of the page on new linters
find_package(Python3 COMPONENTS Interpreter QUIET)
if (Python3_Interpreter_FOUND)
    add_test(NAME documentation_check_synergy
            COMMAND ${Python3_EXECUTABLE} -I ${CMAKE_CURRENT_SOURCE_DIR}/test_check_synergy.py)
endif ()
