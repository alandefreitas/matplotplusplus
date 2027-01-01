# Backends

A [backend][glossary] is the part of Matplot++ that draws the figures. The default backend, and the one you get in practice, is [Gnuplot](https://github.com/alandefreitas/matplotplusplus/blob/master/include/matplot/backend/gnuplot.h). This is transparent to the user: you call `plot`, then `show` or `save`, and Gnuplot does the drawing.

```mermaid
flowchart TD
    code[Your code] --> figure[Figure and axes]
    figure -- Gnuplot commands --> gnuplot[Gnuplot]
    gnuplot --> window[Window]
    gnuplot --> file[File]
    figure -. drawing calls: axes and lines .-> opengl[OpenGL, experimental]
```

## Current State

| Technology | State in Matplot++ | Good at | Drawbacks |
| --- | --- | --- | --- |
| Gnuplot | The default. Install Gnuplot 5.2.6+ on the machine that runs your program | All plot types, windows, and many file formats | Pipes are comparatively slow and unidirectional |
| Headless Gnuplot | Gnuplot without windows. The default in a CI job | Tests and examples that draw every plot | It needs Gnuplot |
| No-op | Draws nothing | Tests without Gnuplot | No windows and no files |
| OpenGL | Experimental | Many frames per second | Blocks the main thread on some operating systems |

The experimental OpenGL backend is not the default, and CI does not build it. To use it:

1. Set the CMake option `MATPLOTPP_BUILD_EXPERIMENTAL_OPENGL_BACKEND` to build the extra target `matplot_opengl`. See [the dependencies it needs](getting-started/installation.md#dependencies).
2. Link your program to that target.
3. Create the figure with `figure<backend::opengl>(true)`.

The OpenGL backend:

* It draws the background, the axes box, the tick marks, and the lines of line plots, in their colors.
* It draws no text, markers, legend, or grid, so a scatter plot comes out as a line.
* It cannot save figures: `save` returns `false`.

## Current Limits

There is **no stable interface for backends**. The library started with Gnuplot commands, which follow another model than backends that draw vertices. The interface for them cannot change without breaking the rest of the library's interface.

In practice, of the plot types, only line plots, and the types built on them, send drawing calls to a backend. Every other plot type only knows how to write Gnuplot commands.

## Common Requests { #what-people-ask-for }

| You want | Options |
| --- | --- |
| A plot inside your window (Qt, MFC, wxWidgets, a game engine) | There is no backend for that. Save to a file and load it once it is written, or use the plotting library of your GUI toolkit |
| Live plots | Use [quiet mode][glossary] and [call `draw` less often](figures/drawing-modes.md#drawing-rate-limit). Gnuplot is not made for many frames per second, so the window can flicker |
| A plot inside your own OpenGL window | Try the [`opengl_embed`](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/backends/opengl_embed/main.cpp) example, with the limits of the OpenGL backend |
| Plots without Gnuplot | There is no way today to get a picture: the OpenGL backend is experimental and cannot save. For tests, see [Tests without Gnuplot](#tests-without-gnuplot) |

=== "Live Plot"

    ```cpp
    --8<-- "tests/documentation/backends.cpp:live"
    ```

=== "Plot Inside Your Application"

    ```cpp
    --8<-- "tests/documentation/backends.cpp:file"
    ```

    `save` returns before Gnuplot writes the file. The figure waits for Gnuplot when it is destroyed. Figures from `figure()` are kept until your program ends or you [close them](figures/figure-window.md#closed-figures), so this example creates its own figure.

To keep the objects of a plot and only change their data, see [Data of an Existing Plot](data/plot-updates.md#data-of-an-existing-plot).

## Programs Without Windows

A program opens a window for each figure, and `show` waits for a key. This is a problem for a program that runs with nobody in front of it, such as a test, a CI job or a script that only makes pictures. An environment variable changes the backend of the program, with no change in its code or its build.

### Pictures

With the headless backend, the plots that would go to a window go to a file. This command runs a program that calls `plot` and `show`, and leaves its plot in `chart.png`:

```bash
MATPLOT_BACKEND=headless_gnuplot MATPLOT_HEADLESS_OUTPUT=chart.png ./my_program
```

* **Format**: the extension of the file is the format, with the same ones as [`save`](figures/figure-files.md): `chart.svg`, `chart.pdf`.
* **More figures**: the second figure of the program goes to `chart_2.png`, and the third one to `chart_3.png`.
* **No file**: without `MATPLOT_HEADLESS_OUTPUT`, Gnuplot still draws the plots, and the pictures are discarded.

### Tests Without Gnuplot

With the no-op backend, a program draws nothing and does not need Gnuplot. Your tests can call the functions that make plots on a machine without Gnuplot:

```bash
MATPLOT_BACKEND=noop ./my_tests
```

For one figure, name the backend in the code:

```cpp
--8<-- "tests/documentation/backends.cpp:noop"
```

### All Backends

| `MATPLOT_BACKEND` | Window | `save` | `show` | Gnuplot |
| --- | --- | --- | --- | --- |
| `gnuplot` | Yes | Writes the file | Waits for a key | Needed |
| `headless_gnuplot` | No, a file instead | Writes the file | Does not wait | Needed |
| `noop` | No | Writes no file and returns `true` | Does not wait | Not needed |

Without this variable, the backend is `gnuplot` on your computer and `headless_gnuplot` in a CI job, which most services mark with the variable `CI`. If you set `GNUTERM`, the backend is `gnuplot` with that terminal, also in CI.

## Path of Gnuplot

Matplot++ runs the `gnuplot` of your `PATH`. On Linux and macOS, when it is not there, Matplot++ looks in the directories of Homebrew and MacPorts. A macOS application needs this, because an application opened from the Finder does not get the `PATH` of your terminal.

If Gnuplot is in another directory, set its path with [`executable`][matplot::backend::gnuplot::executable] before you create a figure:

```cpp
--8<-- "tests/documentation/backends.cpp:executable"
```

## Limits of Gnuplot

The default backend sends its commands to Gnuplot through a pipe. Since a pipe is by definition unidirectional, this constrains some features we could have in interactive plots:

* **Moving and resizing the window.** Parameters come from the `figure` object and not from the interactive window, so plots are not as responsive as they could be.
    * Set the window size on the figure object, with [`size`][matplot::figure_type::size], rather than changing it by hand, especially when you intend to save the image programmatically.
    * The size applies to the window and to formats such as PNG, JPEG, GIF, SVG, PDF and EPS, but not to LaTeX or text files.
* **The `qt` terminal on Windows.** With it, Gnuplot stops reading the pipe, so `save` can leave an empty file and the program does not end. Matplot++ uses the `wxt` terminal there. If you set the environment variable `GNUTERM`, use `wxt` or `windows`.
* **Large images.** Gnuplot reads each value of a matrix as text, so a large image takes long to appear: a matrix of 4000 by 4000 can take minutes. Draw a smaller one, close to the size of the figure. For instance, one value in every 8 gives 500 by 500, which takes about 2 seconds.
* **Word clouds.** There is no straightforward way to query the exact word positions, so the algorithm that generates the cloud has to estimate where the words are. This makes word clouds very sensitive to the backend. For a word cloud, it is best to [save it from the window](figures/figure-files.md#manual-saving).
* **Rotating subplots.** If a figure has more than one subplot, Matplot++ turns off the Gnuplot mouse, so you cannot rotate a three-dimensional plot with it. Set the angles with [`view`][matplot::axes_type::view], or plot it in a figure of its own.

## Your Own Backend

The repository has a complete Gnuplot backend, in [`src/matplot/backend`](https://github.com/alandefreitas/matplotplusplus/blob/master/src/matplot/backend), and OpenGL backends that show how to integrate other technologies, with the examples [`opengl`](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/backends/opengl/main.cpp) and [`opengl_embed`](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/backends/opengl_embed/main.cpp).

The [New Backend](../contributor/how-to/new-backend.md) page of the Contributor Guide writes a small backend from the [backend interface](https://github.com/alandefreitas/matplotplusplus/blob/master/include/matplot/backend/backend_interface.h). It is not a stable API, so it can change in any release.

## Technologies We Looked At

There is no backend for these:

* **Qt.** The same trade-off as OpenGL: many frames per second, but it blocks the main thread on some operating systems.<sup>[1](https://doc.qt.io/qt-5/qtgui-index.html#opengl-and-opengl-es-integration), [2](https://doc.qt.io/qt-5/qtopengl-index.html)</sup>
* **AGG.** Good at vector graphics, but unmaintained, 2D only, and not interactive by itself.<sup>[1](https://github.com/ghaerr/agg-2.6#roadmap), [2](https://github.com/mapnik/mapnik/wiki/MapnikRenderers)</sup>

## The Plan

The interface for backends has to be designed again:

* Gnuplot was a poor starting point. The library tried to generalize it later, and never got a good interface for backends.
* A backend should only need a few drawing functions, such as one for a line, as in Matplotlib. The library should do the rest, because it is the same for every backend. Then it is easier to write your own.
* A backend should accept the types your application uses for points and colors.

A new interface would break the API, so it belongs to the next major version, not to this one. There is no date for it. To help design or write it, join the [discussion about backends](https://github.com/alandefreitas/matplotplusplus/discussions/445).

??? design "Design rationale: a separate backend interface"

    --8<-- "docs/src/reference/design-rationale/backend-interface.md:users"

    [The full design rationale](../reference/design-rationale/backend-interface.md)

??? design "Design rationale: Gnuplot by default"

    --8<-- "docs/src/reference/design-rationale/gnuplot-by-default.md:users"

    [The full design rationale](../reference/design-rationale/gnuplot-by-default.md)

??? design "Design rationale: a native C++ library"

    --8<-- "docs/src/reference/design-rationale/native-cpp-library.md:users"

    [The full design rationale](../reference/design-rationale/native-cpp-library.md)
