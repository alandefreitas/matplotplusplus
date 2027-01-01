# Architecture

Matplot++ is a native object-oriented library for data visualization in C++. Objects are organized in a hierarchical structure where parent objects recursively render themselves and their child objects. Meanwhile, users can stream data to these objects with short commands that update these elements to create plots in many representative categories.

## The Main Classes

The following diagram summarizes the main classes in Matplot++.

```mermaid
classDiagram
    figure_type *-- "0..*" axes_type
    axes_type *-- "8" axis_type
    axes_type *-- "0..*" axes_object
    axes_type *-- "0..1" legend
```

The [`figure_type`][matplot::figure_type] object is the object that ultimately connects to a backend. This might be a backend to render interactive plots or to export graphics to a file. A figure might have multiple subplots, represented by [`axes_type`][matplot::axes_type] objects. Each subplot has eight [axis objects](../../user/subplots/subplot-objects.md#axis-objects).

A subplot holds a collection of [`axes_object`][matplot::axes_object], the primitives that represent plots. Lastly, a `legend` object is responsible for storing a list of labels we can associate with each object in the subplot, and the appearance of the box where we present these labels.

## Figures and Subplots

```mermaid
classDiagram
    class figure_type {
        -quiet_mode_ bool
        -backend_ backend_interface
        -tiledlayout_rows_ size_t
        -tiledlayout_cols_ size_t
        -current_tile_index_ size_t
        -current_axes_ axes_handle
        +draw() void
        +show() void
        +touch() void
        +add_axes(position) axes_handle
        +add_subplot(rows, cols, plot_id) axes_handle
        +nexttile() axes_handle
    }
    figure_type *-- "0..*" axes_type
```

The [figure registry][glossary] is not a class: `figure_registry.cpp` keeps the figures and the current one, behind free functions of `matplot::detail`, such as `current_figure_handle`.

## Inside a Subplot

```mermaid
classDiagram
    class axes_type {
        -next_plot_replace_ bool
        +draw() void
        +touch() void
        +emplace_object(obj) void
    }
    class axis_type {
        +limits() array
        +touch() void
    }
    class axes_object {
        #display_name_ string
        +touch() void
        +plot_string() string
        +run_draw_commands() void
    }
    class legend {
        -strings_ vector~string~
        +touch() void
    }
    axes_type *-- "8" axis_type
    axes_type *-- "0..*" axes_object
    axes_type *-- "0..1" legend
```

## Drawing Order

A figure in [quiet mode][glossary] is only updated when the user calls [`draw`][matplot::figure_type::draw], [`show`][matplot::figure_type::show] or [`save`][matplot::figure_type::save]. `draw` sends the appropriate commands or vertices to the backend. For that, the figure asks each of its subplots for them, and each subplot asks each of its objects:

* For a backend that draws vertices, the figure calls `run_draw_commands` on each subplot, which calls `run_draw_commands` on each object.
* For a backend that consumes gnuplot commands, such as the default one, the figure calls `run_commands` on each subplot, which builds one plot command from the `plot_string` of its objects.

If a figure is not in quiet mode, updating a property in any child object calls `draw`. The objects ask for it with `touch`, which goes up to the figure: see [How a Change Reaches the Screen](../../reference/design-rationale/reactive-figures.md#how-a-change-reaches-the-screen).

## New Objects in a Subplot { #adding-an-object-to-the-axes }

The method [`emplace_object`][matplot::axes_type::emplace_object] pushes a new `axes_object` to the subplot. With `next_plot_replace` true, which is the default, it first removes the objects already there.

This method is not expected to be used directly. A variety of auxiliary methods create the appropriate `axes_object` for a given plot category and make the necessary calls to `emplace_object`. For instance,

```cpp
--8<-- "tests/documentation/architecture.cpp:plot"
```

is internally equivalent to

```cpp
--8<-- "tests/documentation/architecture.cpp:emplace"
```

Both would generate this line plot:

![A line plot](../../user/img/emplace_object.svg)

## Handles and Lifetime

Figures, subplots, legends and plot objects are held by shared pointers, such as `figure_handle` and `axes_handle`: see [Subplot Handles](../../user/subplots/subplot-objects.md#subplot-handles). The registry holds the figures, a figure holds its subplots, and a subplot holds its legend and plot objects. A child keeps a plain pointer back to its parent, so it does not keep the parent alive.

## Plot Objects

`axes_object` is an abstract class that represents what should be drawn in the subplot. The following diagram shows the classes that inherit from it. Each arrow points to the base class.

```mermaid
flowchart RL
    bars --> axes_object
    box_chart --> axes_object
    candlesticks --> axes_object
    circles --> axes_object
    contours --> axes_object
    histogram --> axes_object
    labels --> axes_object
    line --> axes_object
    matrix --> axes_object
    network --> axes_object
    parallel_lines --> axes_object
    surface --> axes_object
    vectors --> axes_object
    error_bar --> line
    filled_area --> line
    function_line --> line
    stair --> line
    string_function --> line
```

These objects represent primitives that can compose a plot. A plot category might depend on more than one `axes_object`. For instance, a text box is made of a `line` and a `labels` object. The same class can also serve a number of plot categories. For instance, a `matrix` can represent heatmaps and images.

See [New Plot Type](../how-to/new-plot-type.md) to make new ones.
