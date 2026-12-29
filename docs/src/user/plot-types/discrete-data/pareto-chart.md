# Pareto Chart

```cpp
pareto(y);
```

===! "Plot"

    [![example_pareto_1](../../examples/discrete_data/pareto/pareto_1.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/discrete_data/pareto/pareto_1.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/discrete_data/pareto/pareto_1.cpp"
    ```

**More Examples:**

===! "Plot"

    [![example_pareto_2](../../examples/discrete_data/pareto/pareto_2.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/discrete_data/pareto/pareto_2.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/discrete_data/pareto/pareto_2.cpp"
    ```

===! "Plot"

    [![example_pareto_3](../../examples/discrete_data/pareto/pareto_3.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/discrete_data/pareto/pareto_3.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/discrete_data/pareto/pareto_3.cpp"
    ```

===! "Plot"

    [![example_pareto_4](../../examples/discrete_data/pareto/pareto_4.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/discrete_data/pareto/pareto_4.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/discrete_data/pareto/pareto_4.cpp"
    ```

Pareto Charts are a type of chart that uses both $y$ axes. The $y_1$ axis is used to represent bars with the data values in descending order. The $y_2$ axis is used to represent the cumulative distribution function of the data in the $y_1$ axis. By default, a Pareto Chart includes up to 10 items or as many items as needed to represent 95% of the cumulative distribution.

If you need Pareto *fronts* rather than Pareto *charts*, we refer to [Scatter Plots](../data-distribution/scatter-plot.md) for two-dimensional fronts, [Plot matrices](../data-distribution/plot-matrix.md) for three-dimensional fronts, or [Parallel Coordinate Plots](../data-distribution/parallel-coordinates.md) for many-objective fronts. These plot subcategories are described in Section [Data Distribution](../data-distribution/histogram.md). If you also need a tool to calculate these fronts efficiently, we refer to the [Pareto Front Library](https://github.com/alandefreitas/pareto-front).
