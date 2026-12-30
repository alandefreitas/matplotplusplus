# Put Several Plots on the Same Axes

You want to compare two series in one plot. But each plot command replaces what was in the axes, so only the last one shows:

```cpp
--8<-- "tests/documentation/several_plots.cpp:replace"
```

## Hold

Call [`hold`][matplot::hold] with `on` before the second plot:

```cpp
--8<-- "tests/documentation/several_plots.cpp:hold"
```

![A cosine alone, and a sine and a cosine with a legend](../img/axes-and-subplots/hold.svg)

Each new line takes the next color, and the [legend](../appearance/legend.md) tells them apart. The limits grow to fit all the plots.

The [`hold`][matplot::hold] function sets the `next_plot_replace` property of the current axes. This property decides whether the next object we place in the axes should replace the current objects. `hold` expects a `bool`. As a convenience for users transitioning from Matlab, `on` and `off` are `constexpr` aliases for `true` and `false`. The setting belongs to one axes, so a new [subplot](subplots.md) starts with it off.

## Several Lines in One Call

If you have all the data at once, give `plot` each pair of `x` and `y`:

```cpp
--8<-- "tests/documentation/several_plots.cpp:one-call"
```

## Start Again

After `hold(off)`, the next plot replaces all the plots in the axes. The title, labels and [limits](limits.md) you set stay. To remove the plots and the legend yourself, [clear the axes](axes.md#clear-the-axes).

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
