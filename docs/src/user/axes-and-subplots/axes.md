# Work with Axes

The [axes][glossary] object is the object responsible for maintaining the plots. A simple [figure][glossary] usually has one axes object that stores them. You work with it to name a plot, frame it, or remove what is in it.

## Change the Current Axes

`plot` draws in the current axes. [`gca()`][matplot::gca] gives you a [handle][glossary] to it:

```cpp
--8<-- "tests/documentation/axes.cpp:current"
```

Just as `gcf()` returns the current figure, `gca()` returns a handle to the current axes in the current figure. If there is no current axes in the figure, `gca()` creates a new one.

===! "Plot"

    [![example_axes_1](../examples/appearance/axes/axes_1.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/appearance/axes/axes_1.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/appearance/axes/axes_1.cpp"
    ```

## Axes Handles

The functions [`add_axes`, `add_subplot`, and `nexttile`](subplots.md#add-axes-to-a-figure) return an `axes_handle`, which is a shared pointer to an [`axes`][matplot::axes_type] object. You can use this handle to update the axes properties. When the last shared pointer to an axes ceases to exist, the axes is deallocated from memory. A figure keeps a handle to each of its axes, so an axes stays alive while it is in a figure.

The figure also holds a handle, [`current_axes`][matplot::figure_type::current_axes], which points to the last axes added to the figure, unless you change it.

## Remove the Box

The box is the frame around the plot:

```cpp
--8<-- "tests/documentation/axes.cpp:box"
```

![The same plot with and without the box](../img/axes-and-subplots/box.svg)

## Clear the Axes

To draw something else in the same place, clear the axes:

```cpp
--8<-- "tests/documentation/axes.cpp:cla"
```

It also sets the limits back to automatic. A [log scale](log-scales.md) stays.

## A New Axes

A new axes object has no child objects and no legend. It has only its original collection of axis objects, with default attributes for each coordinate. If we draw this new axes object, we get a figure like this one, with a gray background to help tell the figure and the axes apart.

![An empty axes](../img/empty_axes.svg)

## What the Axes Controls

The axes object has dozens of methods to control its appearance. They can determine:

* The location of the axes, and the camera position (for 3D plots).
* The appearance of the axis objects, with shortcuts.
* Its title and font properties.
* Colors, grids behind the data, and boxes around the axes.

There are also dozens of shortcuts to construct and emplace objects representing diverse plot categories. These methods are described in the reference of [`axes_type`][matplot::axes_type].

## Axis Objects

Each axes has eight axis objects, and each one depicts a specific coordinate. For most users, the most important are `x`, `y`, and `z`.

| Axis | Used by |
|---|---|
| `x`, `y` | Two-dimensional plots |
| `x2`, `y2` | Extra axes of two-dimensional plots. Lines, networks and vectors can use [`y2`](second-y-axis.md); no plot draws its data against `x2` yet |
| `x`, `y`, `z` | Three-dimensional plots |
| `r`, `t` | Polar plots |
| `cb` | The range of [color bars](../appearance/colormaps.md), which give a third dimension to two-dimensional plots |

## Functions

<div class="gallery" markdown>

- [![](../examples/appearance/axes/axes_1.svg){ loading=lazy } Axes Object](../../gallery/appearance/axes-object/index.md) `gca()`
- [![](../examples/appearance/cla/cla_1.svg){ loading=lazy } Clear Axes](../../gallery/appearance/clear-axes/index.md) `cla()`
- [![](../examples/appearance/axis/box/box_1.png){ loading=lazy } Box](../../gallery/appearance/axis/box/index.md) `box(on)`

</div>
