# The files of the manifest go away. The files of others stay, even in the
# directories of Matplot++.
set(manifest "${PREFIX}/install_manifest.txt")
set(installed
        "${PREFIX}/lib/libmatplot.a"
        "${PREFIX}/lib/cmake/Matplot++/Matplot++Config.cmake"
        "${PREFIX}/lib/cmake/matplot/matplot-config.cmake"
        "${PREFIX}/include/matplot/matplot.h"
        "${PREFIX}/include/matplot/core/axes type.h"
        "${PREFIX}/include/matplot/util/common.h")
set(others
        "${PREFIX}/lib/libother.a"
        "${PREFIX}/include/other.h"
        "${PREFIX}/include/matplot/util/.other")

foreach (file ${installed} ${others})
    file(WRITE "${file}" "content")
endforeach ()
string(REPLACE ";" "\n" lines "${installed}")
file(WRITE "${manifest}" "${lines}")

function(uninstall expected)
    execute_process(COMMAND ${CMAKE_COMMAND} -DMANIFEST=${manifest} -P ${SCRIPT}
            RESULT_VARIABLE result
            OUTPUT_VARIABLE output
            ERROR_VARIABLE output)
    if (NOT output MATCHES "${expected}")
        message(SEND_ERROR "No \"${expected}\" in the output (${result}):\n${output}")
    endif ()
endfunction()

uninstall("Removed: ")
foreach (path ${installed}
        "${PREFIX}/lib/cmake/Matplot++"
        "${PREFIX}/lib/cmake/matplot"
        "${PREFIX}/include/matplot/core")
    if (EXISTS "${path}")
        message(SEND_ERROR "${path} is still there")
    endif ()
endforeach ()
foreach (path ${others} "${PREFIX}/lib/cmake")
    if (NOT EXISTS "${path}")
        message(SEND_ERROR "${path} is gone")
    endif ()
endforeach ()

uninstall("Already removed: ")
file(REMOVE "${manifest}")
uninstall("was not installed")
