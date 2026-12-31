# Free Placement

A grid is not enough when you want one large plot, or a small plot inside another. Then give the position of each subplot yourself.

## Position

The position is `{left, bottom, width, height}`, as fractions of the figure from 0 to 1. The function [`axes`][matplot::axes] creates a subplot there:

```cpp
--8<-- "tests/documentation/free_placement.cpp:position"
```

![A subplot on the left half of the figure](../img/subplots/position.svg)

The default position is `{0.13, 0.11, 0.775, 0.815}`, which leaves room for the ticks and labels.

## Zoomed Inset

Subplots that overlap are drawn one on top of the other. Use this for an inset, a small plot with a detail of the large one:

```cpp
--8<-- "tests/documentation/free_placement.cpp:inset"
```

![A plot with a small zoomed plot on top](../img/subplots/inset.svg)

The inset can also show the same data in another way:

===! "Plot"

    [![example_axes_2](../examples/appearance/axes/axes_2.png)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/appearance/axes/axes_2.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/appearance/axes/axes_2.cpp"
    ```

## Current Subplot

Plots go to the last subplot you added or went back to. Call `axes(handle)` to make another one current, which also draws it on top:

===! "Plot"

    [![example_axes_3](../examples/appearance/axes/axes_3.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/appearance/axes/axes_3.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/appearance/axes/axes_3.cpp"
    ```

## Overlapping Subplots

Overlaps need `axes`. `subplot` also takes a position, but it removes the subplots that overlap the new one. It is the right call for panels of different sizes that do not touch:

===! "Plot"

    [![example_subplot_5](../examples/appearance/multiplot/subplot/subplot_5.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/appearance/multiplot/subplot/subplot_5.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/appearance/multiplot/subplot/subplot_5.cpp"
    ```

The figure has the same functions as methods, [`add_axes` and `add_subplot`](subplot-grids.md#figure-methods).
