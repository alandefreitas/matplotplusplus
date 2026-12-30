# Put Several Plots on the Same Axes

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

## Hold

The [`hold`][matplot::hold] function sets the `next_plot_replace` property of the current axes. This property decides whether the next object we place in the axes should replace the current objects. `hold` expects a `bool`. As a convenience for users transitioning from Matlab, `on` and `off` are `constexpr` aliases for `true` and `false`.
