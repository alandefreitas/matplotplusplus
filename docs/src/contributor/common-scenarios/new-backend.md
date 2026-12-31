# New Backend

You want to save a line plot on a server, and you cannot install Gnuplot there. This page writes a small class that saves the plot as an SVG file without it.

The part of Matplot++ that draws the figures is the [backend][glossary]. The default backend sends them to Gnuplot. Your own backend can send them to a file, or to a window of your application.

!!! warning "The interface for backends is not stable"

    Nothing in `matplot::backend` is a stable API. Its classes and functions can change or disappear in any release.

## Two Kinds of Backend

A backend is a class that inherits from `backend_interface`. Its function `consumes_gnuplot_commands` tells the library to send commands or drawing calls:

| Kind | `consumes_gnuplot_commands` | Input | Plot types it can draw |
| --- | --- | --- | --- |
| Command backend | `true` | Gnuplot commands as text, one command in each call | All of them |
| Drawing backend | `false` | Calls that draw: the background, the plot area, and the lines of the axes and of the data | Line plots |

* **Command backend**: the Gnuplot backend is one. A command can have many lines, because the data of a plot arrives in one call to `run_command`.
* **Drawing backend**: the OpenGL backend is one. It does not need Gnuplot, so the server needs this kind.

## A Backend for SVG Files

The library calls `draw_path` for each line of the figure. The class writes each one as a `<polyline>` of the SVG file:

```cpp
--8<-- "tests/documentation/new_backend.cpp:backend"
```

| Function | Work |
| --- | --- |
| `output` | Takes the file name from `save`, and refuses a name that does not end in `.svg` |
| `draw_background`, `draw_rectangle` | Draw the background of the figure and of the plot area |
| `draw_path` | Adds one line of the axes or of the data |
| `new_frame` | Starts an empty figure |
| `render_data` | Writes the file, and returns false when it cannot |

After a `save`, the library calls `output` again with an empty name. The next drawing then writes no file. `save` does not read the result of `render_data` yet, so it returns true even if the directory does not exist.

To use the class, pass it to [`figure`][matplot::figure] as a template argument. The rest of the program does not change:

```cpp
--8<-- "tests/documentation/new_backend.cpp:use"
```

![A line plot drawn by the SVG backend](../img/svg-backend.svg)

## Plot Types It Cannot Draw

The same program with `bar` gives axes with no bars:

```cpp
--8<-- "tests/documentation/new_backend.cpp:bar"
```

![The same figure with bars](../img/svg-backend-bars.svg)

Most plot objects only know their Gnuplot command, and a drawing backend never asks for it. The class `line` also has drawing calls. The classes that inherit from it, such as `stair` and `error_bar`, have them too:

| Result | Plot types |
| --- | --- |
| A line through the data points | `plot`, `scatter`, `stem`, `fplot`, `stairs`, `errorbar`, `area` |
| Nothing but the axes | `bar`, `hist`, `boxplot`, `pie`, `heatmap`, `surf` |

Other parts of the figure are missing too:

* **Details of a plot**: the markers of `scatter` and `stem`, the steps of `stairs`, the bars of `errorbar` and the fill of `area`. They exist only in the Gnuplot command.
* **Text**: the title, the axis labels, the tick numbers and the legend. The library does not call `draw_text` yet. A backend that needs the text has to read it from the figure and draw it.

## The Change Ready to Send

To add the backend to the library, split the class in two files and write a test:

| File | Content |
| --- | --- |
| `include/matplot/backend/svg.h` | The class, with the MIT header of the other files |
| `src/matplot/backend/svg.cpp` | The bodies of the functions, with the same header. CMake finds the file by itself |
| `tests/core/svg_backend.cpp` and `tests/core/CMakeLists.txt` | A test that saves a line plot and reads the file, and its target |

The code of this page is in `tests/documentation/new_backend.cpp`, which is a good start for the test. Then run the checks of [Developer Workflow](../developer-workflow.md).

## Next Pages

| Goal | Page |
| --- | --- |
| Put the backend in the repository and send it | [Developer Workflow](../developer-workflow.md) |
| Find the file of each part | [Codebase Layout](../codebase-layout.md) |
| Add an example to the gallery | [New Gallery Example](new-gallery-example.md) |
