# `tools/`

`tools/` holds the files for users of the library: the CMake package config and the modules that find the libraries CImg uses. The build never adds it with `add_subdirectory`.

## Content That Belongs Elsewhere

| Content | Place |
| --- | --- |
| A module or a function of our own build | [`utils/`](utils.md), in `utils/cmake/` |
| A project that shows how to use the library | [`tests/`](tests.md), in `tests/integration/` |
| A script that a contributor runs | [`utils/`](utils.md) |

## Contents

| File in `tools/cmake/` | Content |
| --- | --- |
| `matplot-config.cmake` | The same package as `Matplot++` under the name `matplot`, which makes `matplot_ROOT` valid in every shell |
| `FindFFTW.cmake` | The FFTW that CImg uses |
| `FindOpenCV.cmake` | The OpenCV that CImg uses |

## Build Integration

`tools/` has no `CMakeLists.txt`, and nothing is built from it. The root build adds the directory to `CMAKE_MODULE_PATH`, and the installer copies the files:

* `matplot-config.cmake` and a version file go to `lib/cmake/matplot`, and the package itself, with `Matplot++Config.cmake`, to `lib/cmake/Matplot++`. A project reaches the library with `find_package(matplot)` or with `find_package(Matplot++)`.
* `FindFFTW.cmake` and `FindOpenCV.cmake` install only for a static build of this repository as the top-level project, and only for a package that CImg found. Our own build and the installed `Matplot++Config.cmake` both call them: the config calls `find_dependency` for each package CImg was built with, because the code of CImg is then part of the program of the user, and that program finds those libraries on its own machine.
* The install runs when `MATPLOTPP_BUILD_INSTALLER` is on, which it is when this repository is the top-level project.

!!! guard "Guard"

    No tool checks the content of `tools/`. Jobs `build` and `bootstrap` find the installed package in a project of `tests/integration/`, so a broken `matplot-config.cmake` fails there.
