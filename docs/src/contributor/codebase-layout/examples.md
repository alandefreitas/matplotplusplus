# `examples/`

`examples/` holds the programs a reader runs. Each one shows a way to use the library, so it never checks a result or exercises an error path.

## Content That Belongs Elsewhere

| Content | Place |
| --- | --- |
| A check of the library | [`tests/`](tests.md) |
| The C++ that a page of the guides shows | [`tests/`](tests.md), in `documentation/`, which the page includes |
| The picture that a page shows | `docs/src/user/examples/`, which `utils/generate_examples` writes |

## Contents

| Entry in `examples/` | Content |
| --- | --- |
| `gallery/` | One program for each page of the gallery, in a directory for each plot category |
| `scenarios/` | The programs of the scenarios of the User Guide |
| `utilities/` | The programs of the utility functions, such as the histogram counts |
| `backends/` | One program for each OpenGL backend: `opengl/` opens its own window, and `opengl_embed/` draws inside an OpenGL application of the user |
| `run_example.cmake` | The script that runs a program as a test |

## Build Integration

`examples/CMakeLists.txt` defines `add_matplot_example`, which builds the program, links `matplot`, applies the pedantic warnings when `MATPLOTPP_BUILD_WITH_PEDANTIC_WARNINGS` is on and, under `MATPLOTPP_BUILD_TESTS`, registers a test that runs the program with `MATPLOT_BACKEND=headless_gnuplot`, so Gnuplot draws every plot with no window, and with an empty standard input, because a program may wait for the ENTER of a reader.

* Every program has a line in the `CMakeLists.txt` of its directory: `add_matplot_example(<target> <file>.cpp)` in `gallery/`, `scenarios/` and `utilities/`, and `add_executable` with `target_link_libraries(<target> PRIVATE matplot_opengl)` in `backends/`. No glob picks a program up, so a new example needs its line.
* `examples/gallery/CMakeLists.txt` adds one directory for each plot category, and the `CMakeLists.txt` of a category one directory for each example. The target of `plot_1.cpp` under `line_plot/plot/` is `example_plot_1`.
* An example of `gallery/` also needs a page in `docs/src/gallery/`, and the page includes the file with `--8<--`. The scenarios of `scenarios/` need no page by a check, but each one is shown by a page of the User Guide.
* The pictures of the gallery come from `utils/generate_examples`. It reads the `add_matplot_example` lines of `examples/gallery`, runs each example that has no picture with the headless backend, which draws to `MATPLOT_HEADLESS_OUTPUT` instead of a window, and writes the picture and its thumbnail. A picture that exists is never changed. See [New Gallery Example](../how-to/new-gallery-example.md).
* The root build adds `examples/` when `MATPLOTPP_BUILD_EXAMPLES` is on, and `examples/backends/CMakeLists.txt` adds its two directories only when `MATPLOTPP_BUILD_EXPERIMENTAL_OPENGL_BACKEND` is on.

!!! guard "Guard"

    `utils/lint/check_gallery.py`, the `gallery` guard of `lint.py`, fails on a `.cpp` under `examples/gallery/` that no page of `docs/src/gallery/` includes. The GCC coverage entry of job `build` runs the examples of `gallery/`, `scenarios/` and `utilities/` as tests, because `add_matplot_example` registers them, and the other entries only build them, except the sanitized and 32-bit entries, which leave the examples out. No job builds `backends/`, because none turns the OpenGL backend on.
