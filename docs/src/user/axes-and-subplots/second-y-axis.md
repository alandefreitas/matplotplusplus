# Use a Second Y Axis

Two series with the same `x` can have very different sizes, such as a temperature near 27 °C and a rainfall of up to 330 mm. On one y axis, the smaller one looks flat. A second y axis, on the right, gives it a scale of its own.

===! "One Axis"

    ![Temperature looks flat under the rainfall](../img/axes-and-subplots/one-y-axis.svg)

    ```cpp
    --8<-- "tests/documentation/second_y_axis.cpp:one-axis"
    ```

=== "Two Axes"

    ![Temperature on the left axis and rainfall on the right one](../img/axes-and-subplots/yyaxis.svg)

    ```cpp
    --8<-- "tests/documentation/second_y_axis.cpp:use-y2"
    ```

## Plot on the Second Axis

We can use the `y2` axis with `use_y2(true)`, after [`hold(on)`](several-plots.md#hold), as in the tab above.

Note how we call `use_y2` through method chaining, which can directly alter properties on the handle. `hold` keeps the first line in the axes. Without it, the second plot replaces the first.

* With lines, each y axis takes the color of its line: the first color of the axes on the left, the second on the right.
* Name the right axis with `y2label`, and set its range with `y2lim`. `ylabel` and `ylim` change the left one.
* Networks and vectors can use `y2` too. For them, also call `gca()->y2_axis().visible(true)`.

Another example, with two scatter plots:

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
