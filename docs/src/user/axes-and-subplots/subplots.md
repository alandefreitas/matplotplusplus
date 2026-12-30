# Arrange Subplots

You want several plots side by side, each with its own axes. Cut the figure into a grid with [`subplot(rows, cols, index)`][matplot::subplot], and plot in one cell at a time:

```cpp
--8<-- "tests/documentation/subplots.cpp:subplot"
```

Unlike other libraries, subplots uses 0-based indices. Cells count from the left to the right, then from the top down:

| 2 by 2 grid | Left column | Right column |
|---|---|---|
| Top row | 0 | 1 |
| Bottom row | 2 | 3 |

!!! warning

    An index past the last cell wraps around. In a 2 by 2 grid, `subplot(2, 2, 4)` is the cell 0 again, not an error.

Call `subplot` again with the same index to go back to a cell.

===! "Plot"

    [![example_subplot_2](../examples/appearance/multiplot/subplot/subplot_2.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/appearance/multiplot/subplot/subplot_2.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/appearance/multiplot/subplot/subplot_2.cpp"
    ```

## Span Several Cells

Give a list of cells, and one axes covers them all:

===! "Plot"

    [![example_subplot_3](../examples/appearance/multiplot/subplot/subplot_3.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/appearance/multiplot/subplot/subplot_3.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/appearance/multiplot/subplot/subplot_3.cpp"
    ```

## Compare on the Same Scale

Each subplot picks its own limits. To compare them, give all of them the same ones:

```cpp
--8<-- "tests/documentation/subplots.cpp:same-limits"
```

## Tiled Layouts

With [`tiledlayout`][matplot::tiledlayout] you say the size of the grid once, and then ask for the next tile:

===! "Plot"

    [![example_tiledlayout_1](../examples/appearance/multiplot/tiledlayout/tiledlayout_1.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/appearance/multiplot/tiledlayout/tiledlayout_1.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/appearance/multiplot/tiledlayout/tiledlayout_1.cpp"
    ```

Our tiling functions are convenience shortcuts for the subplot functions. If you do not know how many tiles you need, give no size. When there is no room for the next tile, we automatically rearrange the axes and increase the number of subplot rows or columns to fit it:

```cpp
--8<-- "tests/documentation/subplots.cpp:flow"
```

With a size, the next tile after the last one goes back to the first. `tiledlayout` also removes the axes that were in the figure. Use subplots for more control over the subplots.

## Add Axes to a Figure

The methods [`add_axes`][matplot::figure_type::add_axes], [`add_subplot`][matplot::figure_type::add_subplot], and [`nexttile`][matplot::figure_type::nexttile] of a figure create axes and position them. They return [axes handles](axes.md#axes-handles).

* `add_axes` adds axes at any absolute position on the figure. It replaces axes in exactly the same position and keeps those that only overlap. Without a position, it uses the default one and returns the axes already there; `add_axes(true)` replaces them and removes the axes that overlap.
* `add_subplot` adds axes in a cell of a grid of `rows` rows and `cols` columns. It returns the axes already in the cell; otherwise, it removes the axes that overlap the new ones, except in a 1 by 1 grid.
* `nexttile` adds the next tile of the grid defined by [`tiledlayout`][matplot::figure_type::tiledlayout]. Like `add_subplot`, it returns the axes of a tile that is taken.

To put axes anywhere, not in a grid, see [Place Axes Freely](place-axes.md).

## Functions

<div class="gallery" markdown>

- [![](../examples/appearance/multiplot/subplot/subplot_1.svg){ loading=lazy } Subplots](../../gallery/appearance/multiplot/subplots/index.md) `subplot(rows, cols, id)`
- [![](../examples/appearance/multiplot/tiledlayout/tiledlayout_1.svg){ loading=lazy } Tiled Layout](../../gallery/appearance/multiplot/tiled-layout/index.md) `tiledlayout(rows, cols)` `nexttile()`
- [![](../examples/appearance/labels/sgtitle/sgtitle_1.png){ loading=lazy } Subplot Title](../../gallery/appearance/labels/subplot-title/index.md) `sgtitle(str)`

</div>
