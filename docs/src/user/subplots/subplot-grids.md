# Subplot Grids

You want several plots side by side, each with its own ticks and labels. Cut the figure into a grid with [`subplot(rows, cols, index)`][matplot::subplot], and plot in one cell at a time:

```cpp
--8<-- "tests/documentation/subplot_grids.cpp:subplot"
```

![A sine plot and a cosine plot side by side, below the title of the whole figure](../img/subplots/subplot-grid.svg)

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

## Cell Spans

Give a list of cells, and one subplot covers them all:

===! "Plot"

    [![example_subplot_3](../examples/appearance/multiplot/subplot/subplot_3.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/appearance/multiplot/subplot/subplot_3.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/appearance/multiplot/subplot/subplot_3.cpp"
    ```

## Shared Scale

Each subplot picks its own limits. To compare them, give all of them the same ones:

```cpp
--8<-- "tests/documentation/subplot_grids.cpp:same-limits"
```

![A sine and three times the same sine below it, both on a vertical scale from -3 to 3](../img/subplots/same-limits.svg)

## Tiled Layouts

With [`tiledlayout`][matplot::tiledlayout] you say the size of the grid once, and then ask for the next tile:

===! "Plot"

    [![example_tiledlayout_1](../examples/appearance/multiplot/tiledlayout/tiledlayout_1.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/appearance/multiplot/tiledlayout/tiledlayout_1.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/appearance/multiplot/tiledlayout/tiledlayout_1.cpp"
    ```

Our tiling functions are convenience shortcuts for the subplot functions. If you do not know how many tiles you need, give no size. If there is no room for the next tile, we automatically rearrange the subplots and increase the number of subplot rows or columns to fit it:

```cpp
--8<-- "tests/documentation/subplot_grids.cpp:flow"
```

![Three tiles, which made the grid grow to two rows and two columns](../img/subplots/tiledlayout-flow.svg)

With a size, the next tile after the last one goes back to the first. `tiledlayout` also removes the subplots that were in the figure. Use `subplot` for more control over the subplots.

## Figure Methods

The methods [`add_axes`][matplot::figure_type::add_axes], [`add_subplot`][matplot::figure_type::add_subplot], and [`nexttile`][matplot::figure_type::nexttile] of a figure create subplots and position them. They return [subplot handles](subplot-objects.md#subplot-handles).

* `add_axes` adds a subplot at any absolute position on the figure. It replaces a subplot in exactly the same position and keeps those that only overlap. Without a position, it uses the default one and returns the subplot already there; `add_axes(true)` replaces it and removes the subplots that overlap.
* `add_subplot` adds a subplot in a cell of a grid of `rows` rows and `cols` columns. It returns the subplot already in the cell; otherwise, it removes the subplots that overlap the new one, except in a 1 by 1 grid.
* `nexttile` adds the next tile of the grid defined by [`tiledlayout`][matplot::figure_type::tiledlayout]. Like `add_subplot`, it returns the subplot of a tile that is taken.

To put subplots anywhere, not in a grid, see [Free Placement](free-placement.md).

## Functions

<div class="gallery" markdown>

- [![](../examples/appearance/multiplot/subplot/subplot_1.svg){ loading=lazy } Subplots](../../gallery/appearance/multiplot/subplots/index.md) `subplot(rows, cols, id)`
- [![](../examples/appearance/multiplot/tiledlayout/tiledlayout_1.svg){ loading=lazy } Tiled Layout](../../gallery/appearance/multiplot/tiled-layout/index.md) `tiledlayout(rows, cols)` `nexttile()`
- [![](../examples/appearance/labels/sgtitle/sgtitle_1.png){ loading=lazy } Subplot Title](../../gallery/appearance/labels/subplot-title/index.md) `sgtitle(str)`

</div>
