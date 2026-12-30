# A Separate Backend Interface

## Why Objects and Drawing Are Separate

While **Matplot++** provides a shared representation for plots, there are innumerable technologies through which these objects can become interactive or non-interactive images. Users might want to export images, monitor metrics in real-time, or generate images for GUIs that might involve several libraries. It is unrealistic to anticipate the technologies involved in all applications that might benefit from **Matplot++**.

The only way to open these possibilities to users is by separating the implementation layers managing objects from the layers that generate the images for a given application. This enables users to reuse the **Matplot++** data structures in any application. For this reason, the [`figure`][matplot::figure_type] object stores a shared pointer to a [`backend_interface`][matplot::backend::backend_interface] that is responsible for ultimately drawing the plots.

Libraries such as Matplotlib, and languages with plotting capabilities, like Octave, usually have many backends for drawing objects, depending on the operating system and user demands. For interactive plots, these usually involve backends that are specific to the operating system.

## Three Groups of Functions

The `backend_interface` has many virtual functions that can be overridden to create new backends for these plots.

The first set of functions identifies the operation mode of a backend. The function [`is_interactive`][matplot::backend::backend_interface::is_interactive] returns whether a backend is in interactive mode. Note that a backend can operate in both modes, depending on its parameters. For instance, a Gnuplot backend can work in interactive or non-interactive mode, depending on its output file and terminal. Also, an OpenGL backend could work in non-interactive mode, in which case we would export its current pixels to an image file. The function [`output`][matplot::backend::backend_interface::output] defines the output file name and file format for non-interactive plots.

The next set of functions is related to figure properties. These include functions to set or get the width, height and position of the figure. The position is mostly relevant for interactive plots. Note that although we can set the image size through the `figure` object, the width and height properties are ultimately stored in the backend. The reason for this is that, in interactive plots, the user might manually move and resize the window, and the `figure` object has to respond accordingly. The Gnuplot backend [cannot read this back](../../user/backends.md#limits-of-gnuplot) from its window.

The last set of functions is related to drawing.

## Command and Vertex Backends

There are two types of backends. Some backends, like a Gnuplot backend, are based on commands and some backends, like an OpenGL backend, are based on vertices. We could try to recreate Gnuplot commands that would emulate a library based on vertices, but such a strategy would be wasteful. It would require the Gnuplot backend to find workarounds to bypass its default axes objects, manually recreate projections, and require the Gnuplot pipe to execute more commands than would be necessary for the plots.

In that case, our preliminary solution has been to include interfaces for commands and vertices. If a backend is based on commands, functions such as [`run_command`][matplot::backend::backend_interface::run_command] should be overridden to consume these commands. If a backend is based on vertices, functions such as [`draw_path`][matplot::backend::backend_interface::draw_path] and [`draw_image`][matplot::backend::backend_interface::draw_image] should be overridden to directly draw the specified vertices on the canvas.

Because the library is in an embryonic stage regarding its available backends, the `backend_interface` is open for change as we identify new demands from backend developers. It is not a stable API. These extensions might involve more complex strategies for unifying the types of backends, internal algorithms for 3D graphical projections, or abstractions to draw different types of objects through the backend.

## Non-Interactive Backends

The discussion about [OpenGL and the main thread](gnuplot-by-default.md#why-not-opengl) does not even include non-interactive backends. Users might need to handle technologies specific to the operating system, integrate plots into an existing GUI, display their plots on a web page through WebGL, export images for scientific papers, or stream their plots to the console. There are too many possibilities and use cases for data visualization, and that is precisely the rationale for the backend interface. What is most important is that the implementation layer is open for more advanced users to adapt the library to their needs. This makes it viable to use **Matplot++** in countless contexts.

## For contributors

<!-- --8<-- [start:contributors] -->
In new code, a figure and its children send output to a window or a file only through the [`backend_interface`][matplot::backend::backend_interface] of the figure, without calling a concrete backend class. Today there are exceptions: the figure and the axes call static functions of `backend::gnuplot`, and the objects write the Gnuplot commands themselves, in functions such as `plot_string`. A backend based on commands overrides functions such as `run_command`, and one based on vertices overrides functions such as `draw_path` and `draw_image`. The interface is not a stable API, and it can change as new backends need it.

**Checked by:** review.
<!-- --8<-- [end:contributors] -->

## For users

<!-- --8<-- [start:users] -->
Matplot++ keeps the objects that describe your plots apart from the backend that draws them. The same figure can be shown in a window or saved to a file, and advanced users can adapt the library to their needs, which makes it viable to use in countless contexts.
<!-- --8<-- [end:users] -->
