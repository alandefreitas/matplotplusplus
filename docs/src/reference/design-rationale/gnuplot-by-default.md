# Gnuplot by Default

Matplot++ draws its figures with Gnuplot by default, through a pipe.

## Why Gnuplot

As usual in [many C++ plotting libraries](../research/plotting-alternatives.md#gnuplot-pipes), this library offers a complete backend that uses pipes to Gnuplot processes. Each Gnuplot output format represents a possible backend in **Matplot++**. That was also the approach in the [early versions of Octave](../research/plotting-libraries.md#prior-art).

* **Modes and formats.** The main advantage of a default Gnuplot backend is that it can work in interactive and non-interactive mode. Its various auxiliary terminals can be used as additional non-interactive backends to export plots to a variety of useful formats that would be impossible otherwise, such as the [SVG and LaTeX file formats](../../user/figures/figure-files.md).
* **Portability.** The second benefit of Gnuplot is that it allows us to abstract away technologies that are specific to each operating system. Without Gnuplot, these features would only be possible through a large number of other backends. For this reason, it is our default backend.

## Backends Only Draw Primitives

Although we use Gnuplot as a default backend, we attempt to limit the internal rendering functions to its most primitive methods, as in the subclasses of [`axes_object`][matplot::axes_object]. For instance, the library can independently calculate its contours, interpolations, automatic axis ticks, parallel axes, and histograms without resorting to the backend. On the usual axes, the Gnuplot backend still lets Gnuplot pick the automatic ticks.

This constraint on plotting primitives is intended to make it more straightforward to implement other backends we might need in the future. These new backends could be implemented in a Dear ImGui backend style, where the library is only responsible for creating plots for a rendering engine that has a render loop running on the main thread. The main difference in such an architecture is that Gnuplot expects commands rather than vertices. This is probably the case with other potential backends, such as non-interactive backends for exporting plots to image files.

## The Limits of Pipes

The main drawback of Gnuplot as a default backend is that it depends on process pipes. This constrains [some features we could have in interactive plots](../../user/backends.md#limits-of-gnuplot). Gnuplot pipes also impose [extra requirements on the backend interface](backend-interface.md#command-and-vertex-backends).

## Why Not OpenGL

The illustrative backends in our repository demonstrate that other backends could make it possible for plots to be more interactive in these regards. For instance, a backend based on OpenGL might offer much more control over interactive plots. However, these backends can have drawbacks that make them less appropriate as a default backend. For instance, in some operating systems, OpenGL can only run on the main thread.

## The Main Thread

One solution to this problem would be to defer plotting to another process. However, this would make the OpenGL backend very similar to the default Gnuplot pipe. The process of sending data to another process could be inefficient or depend on interprocess communication strategies for the operating system that could be more complex than the backend.

A second alternative to this problem is to create a backend that would always work on a secondary thread. OpenGL would block the main thread with its render loop and **Matplot++** would create plots for this main application. In this sense, **Matplot++** would work like backends for Dear ImGui. Although such a backend could be useful to many applications, that makes it less of a library for accessible data visualization and more like a widget for GUIs.

Although more costly in terms of development, a more reliable strategy would be for developers to solve these problems with native backends targeted at specific operating systems. Because this imposes a high development cost, these backends should appear over time, as the demand for each of these backends grows.

## For contributors

<!-- --8<-- [start:contributors] -->
Gnuplot is the default backend, but the library should not lean on it more than it has to. When you add a plot type, calculate its data in the library, as contours and histograms do, and give the backend the most primitive shapes you can, so that other backends are easier to write.

**Checked by:** review.
<!-- --8<-- [end:contributors] -->

## For users

<!-- --8<-- [start:users] -->
Gnuplot is the default backend: it shows interactive plots, exports to formats such as SVG and LaTeX, and hides the differences between operating systems. You do not need to write Gnuplot code. Matplot++ talks to it through a one-way pipe, so interactive plots have some limits.
<!-- --8<-- [end:users] -->
