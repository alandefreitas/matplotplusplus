# Polar Line Plot

```cpp
polarplot(theta, rho);
```

===! "Plot"

    [![example_polarplot_1](../../examples/polar_plots/polarplot/polarplot_1.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/polar_plots/polarplot/polarplot_1.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/polar_plots/polarplot/polarplot_1.cpp"
    ```

**More Examples:**

===! "Plot"

    [![example_polarplot_2](../../examples/polar_plots/polarplot/polarplot_2.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/polar_plots/polarplot/polarplot_2.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/polar_plots/polarplot/polarplot_2.cpp"
    ```

===! "Plot"

    [![example_polarplot_3](../../examples/polar_plots/polarplot/polarplot_3.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/polar_plots/polarplot/polarplot_3.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/polar_plots/polarplot/polarplot_3.cpp"
    ```

===! "Plot"

    [![example_polarplot_4](../../examples/polar_plots/polarplot/polarplot_4.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/polar_plots/polarplot/polarplot_4.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/polar_plots/polarplot/polarplot_4.cpp"
    ```

===! "Plot"

    [![example_polarplot_5](../../examples/polar_plots/polarplot/polarplot_5.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/polar_plots/polarplot/polarplot_5.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/polar_plots/polarplot/polarplot_5.cpp"
    ```

===! "Plot"

    [![example_polarplot_6](../../examples/polar_plots/polarplot/polarplot_6.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/polar_plots/polarplot/polarplot_6.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/polar_plots/polarplot/polarplot_6.cpp"
    ```

===! "Plot"

    [![example_polarplot_7](../../examples/polar_plots/polarplot/polarplot_7.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/polar_plots/polarplot/polarplot_7.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/polar_plots/polarplot/polarplot_7.cpp"
    ```

===! "Plot"

    [![example_polarplot_8](../../examples/polar_plots/polarplot/polarplot_8.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/polar_plots/polarplot/polarplot_8.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/polar_plots/polarplot/polarplot_8.cpp"
    ```

By emplacing a polar plot in the [`axes`][matplot::axes_type], the `axes` move to a polar mode, where we use the $r$ and $t$ axis instead of the $x$ and $y$ axis.

From the backend point of view, these axes are an abstraction to the user. The data points in the $r$ and $t$ axis are drawn by converting the positions from the polar coordinates $r$ and $t$ to the Cartesian coordinates $x$ and $y$ with the relationships $x=r\cos{t}$ and $y=r\sin{t}$.

Aside from this conversion, these plot subcategories are analogous to line plots, scatter plots, histograms, quiver plots, and line functions.
