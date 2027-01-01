# Multiple Plots

You want to compare two series in one plot. But each plot command replaces what was in the subplot, so only the last one shows:

```cpp
--8<-- "tests/documentation/multiple_plots.cpp:replace"
```

## Hold

Call [`hold`][matplot::hold] with `on` before the second plot:

```cpp
--8<-- "tests/documentation/multiple_plots.cpp:hold"
```

![A cosine alone, and a sine and a cosine with a legend](../img/subplots/hold.svg)

Each new line takes the next color, and the [legend](../appearance/legends.md) tells them apart. The limits grow to fit all the plots.

The [`hold`][matplot::hold] function sets the `next_plot_replace` property of the current subplot. This property decides whether the next object we place in the subplot should replace the current objects. `hold` expects a `bool`. As a convenience for users transitioning from Matlab, `on` and `off` are `constexpr` aliases for `true` and `false`. The setting belongs to one subplot, so a [new one](subplot-grids.md) starts with it off.

## Several Lines in One Call

If you have all the data at once, give `plot` each pair of `x` and `y`:

```cpp
--8<-- "tests/documentation/multiple_plots.cpp:one-call"
```

![A sine and a cosine drawn in one call](../img/subplots/one-call.svg)

## Plots After `hold(off)`

After `hold(off)`, the next plot replaces all the plots in the subplot. The title, labels and [limits](limits-and-aspect-ratio.md) you set stay. The settings of the old plot, such as the reversed y axis of a [heatmap][matplot::heatmap], do not. To remove the plots and the legend yourself, [clear the subplot](subplot-objects.md#the-cla-function).

===! "Plot"

    [![example_hold_1](../examples/appearance/multiplot/hold/hold_1.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/appearance/multiplot/hold/hold_1.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/appearance/multiplot/hold/hold_1.cpp"
    ```

## Functions

<div class="gallery" markdown>

- [![](../examples/appearance/multiplot/hold/hold_1.svg){ loading=lazy } Hold](../../gallery/appearance/multiplot/hold/index.md) `hold(on)`

</div>
