# A Separate Backend Interface

Matplot++ keeps the objects that manage a plot apart from the backend that draws it.

## Separation of Objects and Drawing

**Matplot++** provides a shared representation for plots. Many technologies can turn these objects into interactive or non-interactive images:

- Images exported for scientific papers.
- Metrics monitored in real time.
- Images for GUIs that involve several libraries.
- Plots on a web page, through WebGL.
- Plots streamed to the console.

It is unrealistic to anticipate the technologies involved in all applications that might benefit from **Matplot++**. Separating the implementation layers that manage objects from the layers that generate the images opens these possibilities to users, who can reuse the **Matplot++** data structures in any application. For this reason, the [`figure`][matplot::figure_type] object stores a shared pointer to a [`backend_interface`][matplot::backend::backend_interface] that draws the plots.

The implementation layer is open to more advanced users, who can adapt the library to their needs. This makes it viable to use **Matplot++** in countless contexts. Other plotting libraries also draw through [several backends](../research/plotting-libraries.md#backends-in-other-libraries).

## Three Groups of Functions

The `backend_interface` has many virtual functions to override in a new backend:

- **Operation mode.** [`is_interactive`][matplot::backend::backend_interface::is_interactive] returns whether a backend is in interactive mode. A backend can work in both modes, from its parameters: a Gnuplot backend works in interactive or non-interactive mode, from its output file and terminal, and an OpenGL backend in non-interactive mode would export its current pixels to an image file. [`output`][matplot::backend::backend_interface::output] defines the output file name and file format for non-interactive plots.
- **Figure properties.** Functions to set or get the width, height and position of the figure. The position is mostly relevant for interactive plots. Although we can set the image size through the `figure` object, the width and height properties are ultimately stored in the backend, because in interactive plots the user might move and resize the window by hand, and the `figure` object has to respond accordingly. The Gnuplot backend [cannot read this back](../../user/backends.md#limits-of-gnuplot) from its window.
- **Drawing.** Functions that take commands or vertices, as in the next section.

## Command and Vertex Backends

There are two types of backends: some, like a Gnuplot backend, are based on commands, and some, like an OpenGL backend, are based on vertices. Recreating Gnuplot commands that emulate a library based on vertices would be wasteful:

- The Gnuplot backend would need workarounds to bypass its default axes objects.
- It would recreate projections by hand.
- The Gnuplot pipe would execute more commands than the plots need.

Our preliminary solution has been to include interfaces for commands and vertices. A backend based on commands overrides functions such as [`run_command`][matplot::backend::backend_interface::run_command] to consume these commands. A backend based on vertices overrides functions such as [`draw_path`][matplot::backend::backend_interface::draw_path] and [`draw_image`][matplot::backend::backend_interface::draw_image] to directly draw the specified vertices on the canvas.

Because the library is in an embryonic stage regarding its available backends, the `backend_interface` is open for change as we identify new demands from backend developers. It is not a stable API. These extensions might involve more complex strategies for unifying the types of backends, internal algorithms for 3D graphical projections, or abstractions to draw different types of objects through the backend.

## For contributors

<!-- --8<-- [start:contributors] -->
In new code, a figure and its children send output to a window or a file only through the [`backend_interface`][matplot::backend::backend_interface] of the figure, without calling a concrete backend class. Today there are exceptions: the figure and the axes call static functions of `backend::gnuplot`, and the objects write the Gnuplot commands themselves, in functions such as `plot_string`.

- A backend based on commands overrides functions such as `run_command`.
- A backend based on vertices overrides functions such as `draw_path` and `draw_image`.
- The interface is not a stable API, and it can change as new backends need it.

**Checked by:** review.
<!-- --8<-- [end:contributors] -->

## For users

<!-- --8<-- [start:users] -->
Matplot++ keeps the objects that describe your plots apart from the backend that draws them. The same figure can be shown in a window or saved to a file, and advanced users can adapt the library to their needs, which makes it viable to use in countless contexts.
<!-- --8<-- [end:users] -->
