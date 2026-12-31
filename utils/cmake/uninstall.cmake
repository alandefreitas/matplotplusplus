# Remove the files that "cmake --install" copied, and the directories of
# Matplot++ that become empty. The target "uninstall" runs this script:
#
#   cmake -DMANIFEST=<build>/install_manifest.txt -P uninstall.cmake
#
# The list only has paths, so a file that another version or another package
# replaced is also removed. CMake has no such target by default for this reason:
# https://gitlab.kitware.com/cmake/community/-/wikis/FAQ#can-i-do-make-uninstall-with-cmake

if (NOT EXISTS "${MANIFEST}")
    message(FATAL_ERROR
            "There is no ${MANIFEST}, so Matplot++ was not installed from this build directory")
endif ()

file(STRINGS "${MANIFEST}" files ENCODING UTF-8)
set(directories)
foreach (file ${files})
    set(path "$ENV{DESTDIR}${file}")
    # EXISTS is false for a link to a file that is gone
    if (EXISTS "${path}" OR IS_SYMLINK "${path}")
        file(REMOVE "${path}")
        if (EXISTS "${path}" OR IS_SYMLINK "${path}")
            message(FATAL_ERROR
                    "Cannot remove ${path}. Run the command with the permissions of the installation")
        endif ()
        message(STATUS "Removed: ${path}")
    else ()
        message(STATUS "Already removed: ${path}")
    endif ()

    # The directories of this file that belong to Matplot++, and not others
    # such as include and lib
    get_filename_component(directory "${path}" DIRECTORY)
    while (directory MATCHES "/(include/matplot|cmake/matplot|cmake/Matplot\\+\\+)(/|$)")
        list(APPEND directories "${directory}")
        get_filename_component(directory "${directory}" DIRECTORY)
    endwhile ()
endforeach ()

# A directory comes after its subdirectories
if (directories)
    list(REMOVE_DUPLICATES directories)
    list(SORT directories)
    list(REVERSE directories)
endif ()
foreach (directory ${directories})
    file(GLOB content LIST_DIRECTORIES true "${directory}/*")
    if (IS_DIRECTORY "${directory}" AND NOT content)
        file(REMOVE_RECURSE "${directory}")
        message(STATUS "Removed: ${directory}")
    endif ()
endforeach ()
