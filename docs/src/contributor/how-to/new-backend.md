# New Backend

`telegram` is a backend that sends a figure as an old telegram: "LINE GOES UP STOP". Nobody asked for this feature. The files are real.

!!! warning "The interface for backends is not stable"

    Nothing in `matplot::backend` is a stable API. Its classes and functions can change or disappear in any release.

## Kinds of Backend

A [backend][glossary] inherits from `backend_interface`. Its function `consumes_gnuplot_commands` picks the input:

| Kind | `consumes_gnuplot_commands` | Input | Plot types |
| --- | --- | --- | --- |
| Command backend | `true` | Gnuplot commands as text, one command in each call. A command can have many lines, such as a block of data | All of them |
| Drawing backend | `false`, the default | Calls that draw paths, rectangles and the background | Lines |

The OpenGL backends of the repository are drawing backends. This kind does not need Gnuplot.

## Files

| Step | File | Change |
| --- | --- | --- |
| 1 | `include/matplot/backend/telegram.h` | The class, in `namespace matplot::backend` and with `MATPLOT_EXPORTS` |
| 2 | `src/matplot/backend/telegram.cpp` | The bodies. CMake finds the file by itself |
| 3 | `tests/core/telegram.cpp`, `tests/core/CMakeLists.txt` | A test and its target |

The default backend stays in `src/matplot/backend/backend_registry.cpp`, which needs no change.

## Code

A telegram is a drawing backend. The library calls `output` with the name of the file, `draw_path` for each line, and `render_data` at the end:

```cpp
--8<-- "tests/documentation/new_backend.cpp:backend"
```

The default `output`, `draw_path` and `draw_rectangle` throw, so a drawing backend overrides them. The functions that set `width` and `height` throw too: without them, a program cannot call `size` on the figure.

A program passes the class to [`figure`][matplot::figure] as a template argument:

```cpp
--8<-- "tests/documentation/new_backend.cpp:use"
```

## Result

```text
LINE GOES UP STOP END
```

The same program with `bar` gives this:

```text
NOTHING TO REPORT STOP END
```

The bars have no drawing calls:

* **Paths**: only `line` and the classes that inherit from it call `draw_path`, such as `stair` and `error_bar`. `bar`, `hist`, `boxplot`, `pie`, `heatmap` and `surf` leave the axes empty.
* **Details**: markers, the steps of `stairs`, the bars of `errorbar` and the fill of `area` exist only in the Gnuplot commands.
* **Text**: the library does not call `draw_text` yet, so titles and labels do not arrive.
* **Errors**: `save` does not read the result of `render_data` yet. It returns true even if the directory does not exist.

## Tests

* Save a figure to a file and read it.
* A file name the backend refuses, such as `figure.png` here.

## Pages to Update

* [Backends](../../user/backends.md), with the list of the backends of the repository.
* An example in `examples/backends`, outside the gallery. Its line in the `CMakeLists.txt` goes outside the condition for OpenGL.
