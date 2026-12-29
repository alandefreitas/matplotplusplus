# Function Plot

```cpp
fplot(fx);
```

===! "Plot"

    [![example_fplot_1](../../examples/line_plot/fplot/fplot_1.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/line_plot/fplot/fplot_1.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/line_plot/fplot/fplot_1.cpp"
    ```

**More Examples:**

===! "Plot"

    [![example_fplot_2](../../examples/line_plot/fplot/fplot_2.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/line_plot/fplot/fplot_2.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/line_plot/fplot/fplot_2.cpp"
    ```

===! "Plot"

    [![example_fplot_3](../../examples/line_plot/fplot/fplot_3.png)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/line_plot/fplot/fplot_3.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/line_plot/fplot/fplot_3.cpp"
    ```

===! "Plot"

    [![example_fplot_4](../../examples/line_plot/fplot/fplot_4.png)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/line_plot/fplot/fplot_4.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/line_plot/fplot/fplot_4.cpp"
    ```

===! "Plot"

    [![example_fplot_5](../../examples/line_plot/fplot/fplot_5.png)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/line_plot/fplot/fplot_5.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/line_plot/fplot/fplot_5.cpp"
    ```

===! "Plot"

    [![example_fplot_6](../../examples/line_plot/fplot/fplot_6.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/line_plot/fplot/fplot_6.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/line_plot/fplot/fplot_6.cpp"
    ```

Instead of storing data points, the objects [`function line`][matplot::function_line] and [`string function`][matplot::string_function] store a function as a lambda function or as a string with an expression. These objects use lazy evaluation to generate absolute data points. The data is generated only when the `draw` function is called.
