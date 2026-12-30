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

## What Works Today

| Technology | State in Matplot++ | Good at | Drawbacks |
| --- | --- | --- | --- |
| Gnuplot | The default. Install Gnuplot 5.2.6+ on the machine that runs your program | All plot types, windows, and many file formats | Pipes are comparatively slow and unidirectional |
| OpenGL | Experimental | Many frames per second | Blocks the main thread on some operating systems |

The experimental OpenGL backend is not the default, and CI does not build it. To use it:

1. Set the CMake option `MATPLOTPP_BUILD_EXPERIMENTAL_OPENGL_BACKEND` to build the extra target `matplot_opengl`. See [the dependencies it needs](getting-started/installation.md#optional-dependencies).
2. Link your program to that target.
3. Create the figure with `figure<backend::opengl>(true)`.

What it does:

* It draws the background, the axes box, the tick marks, and the lines of line plots, in their colors.
* It draws no text, markers, legend, or grid, so a scatter plot comes out as a line.
* It cannot save figures: `save` returns `false`.

## What Does Not Work

There is **no stable interface for backends**. The library started with Gnuplot commands, which follow another model than backends that draw vertices. The interface for them cannot change without breaking the rest of the library's interface.

In practice, of the plot types, only line plots, and the types built on them, send drawing calls to a backend. Every other plot type only knows how to write Gnuplot commands.

## What People Ask For

| You want | What to do today |
| --- | --- |
| A plot inside your window (Qt, MFC, wxWidgets, a game engine) | There is no backend for that. Save to a file and load it once it is written, or use the plotting library of your GUI toolkit |
| Live plots | Use [quiet mode][glossary] and [call `draw` less often](figures/when-a-figure-is-drawn.md#limit-how-often-the-figure-is-drawn). Gnuplot is not made for many frames per second, so the window can flicker |
| A plot inside your own OpenGL window | Try the [`opengl_embed`](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/backends/opengl_embed/main.cpp) example, with the limits of the OpenGL backend |
| Plots without Gnuplot | There is no way today: the only other backend, OpenGL, is experimental and cannot save |

=== "Live Plot"

    ```cpp
    --8<-- "tests/documentation/backends.cpp:live"
    ```

=== "Plot Inside Your Application"

    ```cpp
    --8<-- "tests/documentation/backends.cpp:file"
    ```

    `save` returns before Gnuplot writes the file. When the figure ends, it waits for Gnuplot. Figures from `figure()` are kept until your program ends, so this one is created on its own.

To keep the objects of a plot and only change their data, see [Change the Data of a Plot](data-and-plots/change-a-plot.md#change-the-data-of-a-plot).

## Limits of Gnuplot

The default backend sends its commands to Gnuplot through a pipe. Since a pipe is by definition unidirectional, this constrains some features we could have in interactive plots:

* **Moving and resizing the window.** Parameters come from the `figure` object and not from the interactive window. This means plots are not as responsive as they could be when moving and resizing windows. It is best to set the window size on the figure object, with [`size`][matplot::figure_type::size], rather than changing it by hand, especially when you intend to save the image programmatically. The size applies to the window and to formats such as PNG, JPEG, GIF and SVG, but not to PDF, EPS, LaTeX or text files.
* **Word clouds.** There is no straightforward way to query the exact word positions, so the algorithm that generates the cloud has to estimate where the words are. This makes word clouds very sensitive to the backend. When saving a word cloud, it is best to [save it from the window](figures/save-a-figure.md#saving-manually).
* **Rotating subplots.** When a figure has more than one axes object, Matplot++ turns off the Gnuplot mouse, so you cannot rotate a three-dimensional plot with it. Set the angles with [`view`][matplot::axes_type::view], or plot it in a figure of its own.

## Write a Backend

The repository has a complete Gnuplot backend, in [`src/matplot/backend`](https://github.com/alandefreitas/matplotplusplus/blob/master/src/matplot/backend), and OpenGL backends that show how to integrate other technologies, with the examples [`opengl`](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/backends/opengl/main.cpp) and [`opengl_embed`](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/backends/opengl_embed/main.cpp).

To write a new backend, see the [backend interface](https://github.com/alandefreitas/matplotplusplus/blob/master/include/matplot/backend/backend_interface.h) and [why it is separate from the objects](../reference/design-rationale/backend-interface.md). It is not a stable API, so it can change in any release. There are two kinds:

| Kind | What it receives |
| --- | --- |
| Command backend: `consumes_gnuplot_commands` returns `true` | Every plot type, as the text of Gnuplot commands |
| Drawing backend | Drawing calls for the background, box, and ticks of the axes, and for line plots |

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
