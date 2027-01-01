# `include/`

`include/` holds the public headers, under `include/matplot/`, and every one of them installs, so a program reaches it as `<matplot/...>`. An implementation file or a header of our own use never belongs here.

## Content That Belongs Elsewhere

| Content | Place |
| --- | --- |
| The implementation of a header | [`src/`](src.md), in the directory of the header |
| A header that only our sources include | [`src/`](src.md), beside the sources that use it |
| The export header of the library | The build tree: `generate_export_header` writes `matplot/detail/exports.h` there |
| A header of a dependency | [`external/`](external.md), or the tree `bootstrap.py` builds |
| The description of a symbol | The comment above its declaration, which the reference shows |

## Contents

| Directory in `include/matplot/` | Content |
| --- | --- |
| `core/` | The types a program keeps: the figure, the axes, the axis and the legend |
| `axes_objects/` | The class of each object a plot draws |
| `backend/` | The interface a backend implements, and the default, gnuplot, headless, no-op and OpenGL backends |
| `freestanding/` | The free functions that act on the current figure and the current axes |
| `util/` | The helpers of the templates, the colors, the concepts and the geodata |
| `detail/` | The configuration that is not part of the API |

A program includes `matplot.h` and nothing else. The two OpenGL backends are not in it: a program that uses one also includes `matplot/backend/opengl.h` or `matplot/backend/opengl_embed.h`.

## Build Integration

`include/` has no `CMakeLists.txt`. `src/CMakeLists.txt` covers it:

* Its `GLOB_RECURSE CONFIGURE_DEPENDS` pattern takes every `.h` under `include/matplot/`, so a new header needs no edit of the build.
* `install(DIRECTORY include/matplot ...)` copies every `.h` under it into `CMAKE_INSTALL_INCLUDEDIR`, and the generated `matplot/detail/exports.h` follows.
* A header that a program uses needs an `#include` line in `matplot.h`, or in a header that `matplot.h` includes. Without that line no program that includes `matplot.h` sees it.
* The reference reads the files the build compiles, not the directory: `docs/mrdocs.yml` sets its input to `../include` and turns the tests on, and the tests include `matplot.h`. A header that `matplot.h` reaches has a page after the next build of the website.

!!! guard "Guard"

    `utils/lint/check_layout.py` fails on a `README.md` at `include/matplot/`, and `utils/lint/check_reference.py`, before the website in job `docs`, fails on a public symbol whose comment is incomplete.
