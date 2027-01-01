# `tests/`

`tests/` holds the tests of the library. A program that draws a figure for a reader belongs in `examples/`, even when a test runs it too.

## Content That Belongs Elsewhere

| Content | Place |
| --- | --- |
| A program a reader runs | [`examples/`](examples.md) |
| A script that checks the repository | [`utils/`](utils.md). The example of the page on new linters is the exception, in `documentation/check_synergy.py` |

## Contents

| Directory in `tests/` | Content |
| --- | --- |
| `core/` | The figure, the drawing modes, the ranges and the backends, with `recorder.h` for what they share |
| `axes_objects/` | The commands and the vertices of each object a plot draws |
| `layouts/` | The layouts of the graphs |
| `util/` | Utility functions, such as the image functions and `iota` |
| `uninstall/` | A test of the script that removes the installed files |
| `documentation/` | The C++ that the pages include, one file for each page, with the sections between `// --8<-- [start:name]` and `// --8<-- [end:name]` marks |
| `integration/` | A project that finds the installed library, as a user does |
| `fetch_content/` | A project that adds the library with `FetchContent` |

## Build Integration

`tests/CMakeLists.txt` adds the first five directories, and `documentation/` unless `MATPLOTPP_SKIP_DOCUMENTATION_TESTS` is on.

* A C++ test of one of these directories is a file that its `CMakeLists.txt` names in four lines: `add_executable`, `target_link_libraries`, `maybe_target_pedantic_warnings` and `add_test`. The target is `matplot_<name>_test` and the test is `<name>`.
* A test with a figure adds a fifth line, `set_tests_properties(<name> PROPERTIES ENVIRONMENT "MATPLOT_BACKEND=noop")`, so no window opens and gnuplot does not run. A test of the files that gnuplot writes has `headless_gnuplot` instead of `noop`. A test outside `core/` that includes `core/recorder.h` adds `target_include_directories(<target> PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../core)`.
* A test under `documentation/` needs no line: the `GLOB_RECURSE` of `documentation/CMakeLists.txt` takes every `.cpp` there, and each one becomes the executable `matplot_documentation_<name>_test` and the test `documentation_<name>`. The directory is flat, so two files of two pages cannot share a name.
* A page includes the file between marks, and the file has to run in the build on its own: it opens no window, it needs no gnuplot, and code that shows, saves or resizes a figure goes in a function that `main` does not call. See [C++ From Tested Files](../project-invariants/documentation.md#code-in-the-pages). The linter example, `check_synergy.py`, is the exception: it has its own `add_test` line.
* No `add_subdirectory` reaches `integration/` or `fetch_content/`, and neither is part of the `ctest` of the build at the top. Each one is a project of its own. In each entry except the sanitized ones, job `build` builds `integration/` against the library that the same entry installed, in the step CMake Integration. Job `bootstrap` builds it against what `bootstrap.py` installed, where `ctest` also runs its `images` test.
* `fetch_content/` adds this checkout with `FetchContent` instead of an installed library. Only the main GCC and MSVC entries of job `build` build it.

!!! guard "Guard"

    The GCC coverage entry of job `build` compiles and runs the tests, `documentation_*` included. `utils/lint/check_layout.py` fails on a `README.md` at the top of `tests/`.
