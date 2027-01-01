# `src/`

`src/` holds the implementation of the library, under `src/matplot/`. The build compiles it into the `matplot` target. The sources and the private headers are not installed, and no header here is part of the API.

## Content That Belongs Elsewhere

| Content | Place |
| --- | --- |
| A header that a program includes | [`include/`](include.md), in the directory of the same name |
| A test of the code | [`tests/`](tests.md), in the directory of the same subject |
| A CMake function or a find module | [`utils/`](utils.md), in `utils/cmake/` |

## Contents

| Directory in `src/matplot/` | Content |
| --- | --- |
| `core/` | The figure and its registry, the axes, which are one subplot, the axis, the legend and the line spec |
| `axes_objects/` | One file for each object a plot draws, and `internal.h` for what they share |
| `backend/` | The interface of a backend, the default backend that chooses one, the gnuplot, headless and no-op backends, and the two OpenGL backends |
| `freestanding/` | The free functions, such as the ones of the current axes |
| `util/` | Colors, the common helpers, the contour algorithm, the process pipe and the world data |

## Build Integration

A source is named `src/matplot/<dir>/<name>.cpp`, and its header is `include/matplot/<dir>/<name>.h`. A header whose code is all templates or inline functions has no source, such as `util/concepts.h` or `util/type_traits.h`. A source with no header of its name declares what it has in another header of the directory, as `util/world_cities.cpp` does in `util/geodata.h`.

* `src/CMakeLists.txt` collects every `.cpp` under `src/matplot/` and every `.h` under `include/matplot/` with `GLOB_RECURSE CONFIGURE_DEPENDS`. A new file needs no edit of the build.
* A private header stays beside the sources that use it, such as `src/matplot/axes_objects/internal.h`.
* The build installs the `matplot` and `matplot_headers` targets and the public headers, never a source. `matplot` is static, or shared when `MATPLOTPP_BUILD_SHARED_LIBS` is on.
* With CMake 4.3+, a shared library is also installed with a [CPS](https://cps-org.github.io/cps/) file, `lib/cps/Matplot++/Matplot++.cps`, which describes the targets for other build systems.
* The filter `/backend/opengl[^/]*$` removes the OpenGL backend sources and headers from that glob. `src/opengl.cmake` builds them into the `matplot_opengl` target, when `MATPLOTPP_BUILD_EXPERIMENTAL_OPENGL_BACKEND` is on.

!!! guard "Guard"

    `utils/lint/check_layout.py` fails on a `README.md` at `src/matplot/`. No tool checks the pairing of a source with its header.
