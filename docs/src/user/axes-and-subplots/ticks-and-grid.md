# Control Ticks and Grid

Ticks are the marked values along an axis, and the grid continues them across the plot. Change them so readers see the values that matter, with words and units they know.

![A plot with automatic ticks, and with its own positions, labels, format, angle and grid](../img/axes-and-subplots/ticks.svg)

## Grid

```cpp
--8<-- "tests/documentation/ticks_and_grid.cpp:grid"
```

<div class="gallery" markdown>

- [![](../examples/appearance/grid/grid/grid_1.svg){ loading=lazy } Grid Background](../../gallery/appearance/grid/grid/index.md) `grid(on)`

</div>

## Ticks

Give the positions of the ticks:

```cpp
--8<-- "tests/documentation/ticks_and_grid.cpp:ticks"
```

To let the library choose them again:

```cpp
--8<-- "tests/documentation/ticks_and_grid.cpp:automatic"
```

<div class="gallery" markdown>

- [![](../examples/appearance/grid/xticks/xticks_1.svg){ loading=lazy } X Ticks](../../gallery/appearance/grid/x-ticks/index.md) `xticks(xs)`
- [![](../examples/appearance/grid/yticks/yticks_1.svg){ loading=lazy } Y Ticks](../../gallery/appearance/grid/y-ticks/index.md) `yticks(ys)`
- [![](../examples/appearance/grid/zticks/zticks_1.png){ loading=lazy } Z Ticks](../../gallery/appearance/grid/z-ticks/index.md) `zticks(zs)`

</div>

## Tick Labels

Replace the numbers with your own words:

```cpp
--8<-- "tests/documentation/ticks_and_grid.cpp:labels"
```

!!! warning

    Set the positions before the labels. Without your own positions, the labels do not show.

===! "Plot"

    [![example_xticks_1](../examples/appearance/grid/xticks/xticks_1.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/appearance/grid/xticks/xticks_1.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/appearance/grid/xticks/xticks_1.cpp"
    ```

<div class="gallery" markdown>

- [![](../examples/appearance/grid/xticklabels/xticklabels_1.svg){ loading=lazy } X Tick Labels](../../gallery/appearance/grid/x-tick-labels/index.md) `xticklabels(xstrs)`
- [![](../examples/appearance/grid/yticklabels/yticklabels_1.svg){ loading=lazy } Y Tick Labels](../../gallery/appearance/grid/y-tick-labels/index.md) `yticklabels(ystrs)`

</div>

## Tick Format

To keep the numbers and add a unit or change the decimals, give a `printf` format for a decimal number, such as `%.0f`, not `%d`:

```cpp
--8<-- "tests/documentation/ticks_and_grid.cpp:format"
```

The names `"usd"`, `"degrees"` and `"percentage"` are shortcuts for common formats.

<div class="gallery" markdown>

- [![](../examples/appearance/grid/xtickformat/xtickformat_1.svg){ loading=lazy } X Tick Format](../../gallery/appearance/grid/x-tick-format/index.md) `xtickformat(fmtstr)`
- [![](../examples/appearance/grid/ytickformat/ytickformat_1.svg){ loading=lazy } Y Tick Format](../../gallery/appearance/grid/y-tick-format/index.md) `ytickformat(fmtstr)`
- [![](../examples/appearance/grid/ztickformat/ztickformat_1.svg){ loading=lazy } Z Tick Format](../../gallery/appearance/grid/z-tick-format/index.md) `ztickformat(fmtstr)`

</div>

## Tick Angle

Turn long labels so they do not run into each other. The angle is in degrees:

```cpp
--8<-- "tests/documentation/ticks_and_grid.cpp:angle"
```

<div class="gallery" markdown>

- [![](../examples/appearance/grid/xtickangle/xtickangle_1.svg){ loading=lazy } X Tick Angle](../../gallery/appearance/grid/x-tick-angle/index.md) `xtickangle(ang)`
- [![](../examples/appearance/grid/ytickangle/ytickangle_1.svg){ loading=lazy } Y Tick Angle](../../gallery/appearance/grid/y-tick-angle/index.md) `ytickangle(ang)`

</div>

Next, [pass your data](../data-and-plots/pass-data.md) to a plot, or [save the figure](../figures/save-a-figure.md).
