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
