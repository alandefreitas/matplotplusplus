# Subplot Objects

A [subplot][glossary] is the object responsible for maintaining the plots. A simple [figure][glossary] usually has one subplot that stores them. You work with it to name a plot, frame it, or remove what is in it.

!!! note "Subplots and the name `axes`"

    In the code, a subplot is an [`axes`][matplot::axes_type] object. The name is historical and comes from Matlab. The object represents the whole subplot, not only its axes.

## Current Subplot

`plot` draws in the current subplot. [`gca()`][matplot::gca] gives you a [handle][glossary] to it:

```cpp
--8<-- "tests/documentation/subplot_objects.cpp:current"
```

Just as `gcf()` returns the current figure, `gca()` returns a handle to the current subplot in the current figure. If there is no current subplot in the figure, `gca()` creates a new one.

===! "Plot"

    [![example_axes_1](../examples/appearance/axes/axes_1.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/appearance/axes/axes_1.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/appearance/axes/axes_1.cpp"
    ```

## Subplot Handles

The functions [`add_axes`, `add_subplot`, and `nexttile`](subplot-grids.md#figure-methods) return an `axes_handle`, which is a shared pointer to an [`axes`][matplot::axes_type] object. You can use this handle to update the properties of the subplot. After the last shared pointer to a subplot ceases to exist, the subplot is deallocated from memory. A figure keeps a handle to each of its subplots, so a subplot stays alive while it is in a figure.

The figure also holds a handle, [`current_axes`][matplot::figure_type::current_axes], which points to the last subplot you added to the figure or went back to.

## Box

The box is the frame around the plot:

```cpp
--8<-- "tests/documentation/subplot_objects.cpp:box"
```

![The same plot with and without the box](../img/subplots/box.svg)

## The `cla` Function

To draw something else in the same place, clear the subplot:

```cpp
--8<-- "tests/documentation/subplot_objects.cpp:cla"
```

![The subplot with its line, and the same subplot empty but still titled and labelled](../img/subplots/cla.svg)

It also sets the limits back to automatic. A [log scale](logarithmic-scales.md) stays.

## A New Subplot

A new subplot has no child objects and no legend. It has only its original collection of axis objects, with default attributes for each coordinate. If we draw this new subplot, we get a figure like this one, with a gray background to help tell the figure and the subplot apart.

![An empty subplot](../img/empty_axes.svg)

## Subplot Controls

A subplot has dozens of methods to control its appearance. They can determine:

* The location of the subplot, and the camera position (for 3D plots).
* The appearance of the axis objects, with shortcuts.
* Its title and font properties.
* Colors, grids behind the data, and boxes around the subplot.

There are also dozens of shortcuts to construct and emplace objects representing diverse plot categories. These methods are described in the reference of [`axes_type`][matplot::axes_type].

## Axis Objects

Each subplot has eight axis objects, and each one depicts a specific coordinate. For most users, the most important are `x`, `y`, and `z`.

| Axis | Used by |
|---|---|
| `x`, `y` | Two-dimensional plots |
| `x2`, `y2` | Extra axes of two-dimensional plots. Lines, networks and vectors can use [`y2`](secondary-y-axis.md); no plot draws its data against `x2` yet |
| `x`, `y`, `z` | Three-dimensional plots |
| `r`, `t` | Polar plots |
| `cb` | The range of [color bars](../appearance/colormaps-and-color-bars.md), which give a third dimension to two-dimensional plots |

## Functions

<div class="gallery" markdown>

- [![](../examples/appearance/axes/axes_1.svg){ loading=lazy } Axes Object](../../gallery/appearance/axes-object/index.md) `gca()`
- [![](../examples/appearance/cla/cla_1.svg){ loading=lazy } Clear Axes](../../gallery/appearance/clear-axes/index.md) `cla()`
- [![](../examples/appearance/axis/box/box_1.png){ loading=lazy } Box](../../gallery/appearance/axis/box/index.md) `box(on)`

</div>
