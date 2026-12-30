# Arrange Subplots

===! "Plot"

    [![example_subplot_2](../examples/appearance/multiplot/subplot/subplot_2.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/appearance/multiplot/subplot/subplot_2.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/appearance/multiplot/subplot/subplot_2.cpp"
    ```

## Functions

<div class="gallery" markdown>

- [![](../examples/appearance/multiplot/subplot/subplot_1.svg){ loading=lazy } Subplots](../../gallery/appearance/multiplot/subplots/index.md) `subplot(rows, cols, id)`
- [![](../examples/appearance/multiplot/tiledlayout/tiledlayout_1.svg){ loading=lazy } Tiled Layout](../../gallery/appearance/multiplot/tiled-layout/index.md) `tiledlayout(rows, cols)` `nexttile()`
- [![](../examples/appearance/labels/sgtitle/sgtitle_1.png){ loading=lazy } Subplot Title](../../gallery/appearance/labels/subplot-title/index.md) `sgtitle(str)`

</div>

Unlike other libraries, subplots uses 0-based indices.

Our tiling functions are convenience shortcuts for the subplot functions. If there is no room for the next tile, we automatically rearrange the axes and increase the number of subplot rows or columns to fit the next tile. Use subplots for more control over the subplots.

## Add Axes to a Figure

The methods [`add_axes`][matplot::figure_type::add_axes], [`add_subplot`][matplot::figure_type::add_subplot], and [`nexttile`][matplot::figure_type::nexttile] of a figure create axes and position them. They return [axes handles](axes.md#axes-handles).

* `add_axes` adds axes at any absolute position on the figure. It replaces axes in exactly the same position and keeps those that only overlap. Without a position, it uses the default one and returns the axes already there; `add_axes(true)` replaces them and removes the axes that overlap.
* `add_subplot` adds axes in a cell of a grid of `rows` rows and `cols` columns. It returns the axes already in the cell; otherwise, it removes the axes that overlap the new ones, except in a 1 by 1 grid.
* `nexttile` adds the next tile of the grid defined by [`tiledlayout`][matplot::figure_type::tiledlayout]. Like `add_subplot`, it returns the axes of a tile that is taken.
