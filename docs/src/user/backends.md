# Backends

A [backend][glossary] is the part of Matplot++ that draws the figures. The default backend, and the one you get in practice, is [Gnuplot](https://github.com/alandefreitas/matplotplusplus/blob/master/include/matplot/backend/gnuplot.h). This is transparent to the user.

Here is a summary of the backends we have and the backends we have been considering or are working on:

* Gnuplot
    * Pros: It seems to be working for everyone.
    * Cons: Pipes are comparatively slow and unidirectional
* OpenGL
    * Pros: Efficient for many FPS.
    * Cons: Blocks the main thread on some operating systems
    * *The experimental OpenGL backend draws the axes and line plots, but no text or markers yet, and it cannot save figures.*
* Qt
    * Same as OpenGL <sup>see [1](https://doc.qt.io/qt-5/qtgui-index.html#opengl-and-opengl-es-integration), [2](https://doc.qt.io/qt-5/qtopengl-index.html) </sup>
* AGG
    * Pros: Great for vector graphics
    * Cons: Unmaintained, 2D only, and non-interactive by itself <sup>see [1](https://github.com/ghaerr/agg-2.6#roadmap), [2](https://github.com/mapnik/mapnik/wiki/MapnikRenderers), [3](http://www.antigrain.com/) </sup>

## Limits of Gnuplot

The default backend sends its commands to Gnuplot through a pipe. Since a pipe is by definition unidirectional, this constrains some features we could have in interactive plots:

* **Moving and resizing the window.** Parameters come from the `figure` object and not from the interactive window. This means plots are not as responsive as they could be when moving and resizing windows. It is best to set the window size on the figure object, with [`size`][matplot::figure_type::size], rather than changing it by hand, especially when you intend to save the image programmatically. The size applies to the window and to formats such as PNG, JPEG, GIF and SVG, but not to PDF, EPS, LaTeX or text files.
* **Word clouds.** There is no straightforward way to query the exact word positions, so the algorithm that generates the cloud has to estimate where the words are. This makes word clouds very sensitive to the backend. When saving a word cloud, it is best to [save it from the window](figures/save-a-figure.md#saving-manually).
* **Rotating subplots.** When a figure has more than one axes object, Matplot++ turns off the Gnuplot mouse, so you cannot rotate a three-dimensional plot with it. Set the angles with [`view`][matplot::axes_type::view], or plot it in a figure of its own.

## Write a Backend

Coming up with new backends is a continuous process. The repository has a complete Gnuplot backend, in [`src/matplot/backend`](https://github.com/alandefreitas/matplotplusplus/blob/master/src/matplot/backend), and OpenGL backends that show how to integrate other technologies, with the examples [`opengl`](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/backends/opengl/main.cpp) and [`opengl_embed`](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/backends/opengl_embed/main.cpp). To write a new backend, see the [backend interface](https://github.com/alandefreitas/matplotplusplus/blob/master/include/matplot/backend/backend_interface.h) and [why it is separate from the objects](../reference/design-rationale/backend-interface.md).

??? design "Design rationale: a separate backend interface"

    --8<-- "docs/src/reference/design-rationale/backend-interface.md:users"

    [The full design rationale](../reference/design-rationale/backend-interface.md)

??? design "Design rationale: Gnuplot by default"

    --8<-- "docs/src/reference/design-rationale/gnuplot-by-default.md:users"

    [The full design rationale](../reference/design-rationale/gnuplot-by-default.md)

??? design "Design rationale: a native C++ library"

    --8<-- "docs/src/reference/design-rationale/native-cpp-library.md:users"

    [The full design rationale](../reference/design-rationale/native-cpp-library.md)
