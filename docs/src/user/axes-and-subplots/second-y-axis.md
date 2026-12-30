# Use a Second Y Axis

===! "Plot"

    [![example_yyaxis_2](../examples/appearance/multiplot/yyaxis/yyaxis_2.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/appearance/multiplot/yyaxis/yyaxis_2.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/appearance/multiplot/yyaxis/yyaxis_2.cpp"
    ```

## Functions

<div class="gallery" markdown>

- [![](../examples/appearance/multiplot/yyaxis/yyaxis_1.svg){ loading=lazy } YY-axis](../../gallery/appearance/multiplot/yy-axis/index.md) `plot(x, y)->use_y2(true)`

</div>

## Plot on the Second Axis

We can use the `y2` axis with:

```cpp
--8<-- "tests/documentation/second_y_axis.cpp:use-y2"
```

Note how we call `use_y2` through method chaining, which can directly alter properties on the handle. [`hold`](several-plots.md#hold) keeps the first line in the axes. This is the resulting plot:

![A plot with a second y axis](../img/yyaxis.svg)
