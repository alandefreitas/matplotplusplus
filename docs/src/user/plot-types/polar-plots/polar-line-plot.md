# Polar Line Plot

```cpp
polarplot(theta, rho);
```

===! "Plot"

    [![example_polarplot_1](../../examples/polar_plots/polarplot/polarplot_1.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/polar_plots/polarplot/polarplot_1.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/polar_plots/polarplot/polarplot_1.cpp"
    ```

**More Examples:**

===! "Plot"

    [![example_polarplot_2](../../examples/polar_plots/polarplot/polarplot_2.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/polar_plots/polarplot/polarplot_2.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/polar_plots/polarplot/polarplot_2.cpp"
    ```

===! "Plot"

    [![example_polarplot_3](../../examples/polar_plots/polarplot/polarplot_3.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/polar_plots/polarplot/polarplot_3.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/polar_plots/polarplot/polarplot_3.cpp"
    ```

===! "Plot"

    [![example_polarplot_4](../../examples/polar_plots/polarplot/polarplot_4.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/polar_plots/polarplot/polarplot_4.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/polar_plots/polarplot/polarplot_4.cpp"
    ```

===! "Plot"

    [![example_polarplot_5](../../examples/polar_plots/polarplot/polarplot_5.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/polar_plots/polarplot/polarplot_5.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/polar_plots/polarplot/polarplot_5.cpp"
    ```

===! "Plot"

    [![example_polarplot_6](../../examples/polar_plots/polarplot/polarplot_6.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/polar_plots/polarplot/polarplot_6.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/polar_plots/polarplot/polarplot_6.cpp"
    ```

===! "Plot"

    [![example_polarplot_7](../../examples/polar_plots/polarplot/polarplot_7.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/polar_plots/polarplot/polarplot_7.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/polar_plots/polarplot/polarplot_7.cpp"
    ```

===! "Plot"

    [![example_polarplot_8](../../examples/polar_plots/polarplot/polarplot_8.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/polar_plots/polarplot/polarplot_8.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/polar_plots/polarplot/polarplot_8.cpp"
    ```

By emplacing a polar plot in the `axes`, the `axes` move to a polar mode, where we use the <img src="https://render.githubusercontent.com/render/math?math=r"> and <img src="https://render.githubusercontent.com/render/math?math=t"> axis instead of the <img src="https://render.githubusercontent.com/render/math?math=x"> and <img src="https://render.githubusercontent.com/render/math?math=y"> axis.

From the backend point of view, these axes are an abstraction to the user. The data points in the <img src="https://render.githubusercontent.com/render/math?math=r"> and <img src="https://render.githubusercontent.com/render/math?math=t"> axis are drawn by converting the positions from the polar coordinates <img src="https://render.githubusercontent.com/render/math?math=r"> and <img src="https://render.githubusercontent.com/render/math?math=t"> to the Cartesian coordinates <img src="https://render.githubusercontent.com/render/math?math=x"> and <img src="https://render.githubusercontent.com/render/math?math=y"> with the relationships <img src="https://render.githubusercontent.com/render/math?math=x=r\cos{t}"> and <img src="https://render.githubusercontent.com/render/math?math=y=r\sin{t}">.

Aside from this conversion, these plot subcategories are analogous to line plots, scatter plots, histograms, quiver plots, and line functions.
