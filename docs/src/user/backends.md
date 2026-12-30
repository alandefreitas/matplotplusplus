# Backends

This library currently include a GnuPlot [backend][glossary] and an experimental OpenGL backend. Coming up with new backends is a continuous process. See the complete [article](white-paper.md) for a description of the [backend interface](https://github.com/alandefreitas/matplotplusplus/blob/master/include/matplot/backend/backend_interface.h), a description of the current default backend ([Gnuplot pipe](https://github.com/alandefreitas/matplotplusplus/blob/master/include/matplot/backend/gnuplot.h)), and what's involved in possible [new backends](white-paper.md#backends). See the directory [`src/matplot/backend`](https://github.com/alandefreitas/matplotplusplus/blob/master/src/matplot/backend) for some examples. Also, have a look at this example [`examples/backends/opengl/main.cpp`](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/backends/opengl/main.cpp).

If you're in a hurry, here is a summary of the backends we have and the backends we have been considering or are working on:

* Gnuplot
    * Pros: It seems to be working for everyone.
    * Cons: Pipes are comparatively slow and unidirectional
    * *In practice, this is default backend you'll get right now.*
* OpenGL
    * Pros: Efficient for many FPS.
    * Cons: Blocks the main thread on some operating systems
    * *The experimental OpenGL backend already works for some plot categories.* <sup>see [1](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/backends/opengl/main.cpp) </sup>
* Qt
    * Same as OpenGL <sup>see [1](https://doc.qt.io/qt-5/qtgui-index.html#opengl-and-opengl-es-integration), [2](https://doc.qt.io/qt-5/qtopengl-index.html) </sup>
* AGG
    * Pros: Great for vector graphics
    * Cons: Unmaintained, 2D only, and non-interactive by itself <sup>see [1](https://github.com/ghaerr/agg-2.6#roadmap), [2](https://github.com/mapnik/mapnik/wiki/MapnikRenderers), [3](http://www.antigrain.com/) </sup>

??? design "Design rationale: a native C++ library"

    --8<-- "docs/src/reference/design-rationale/native-cpp-library.md:users"

    [The full design rationale](../reference/design-rationale/native-cpp-library.md)
