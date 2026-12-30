# Update a Plot Instead of Creating It Again

In this page, we cache handles to the `axes` object and its plots to update the figure more efficiently. When we draw a better solution, we only update the plots instead of recreating them on the `axes` object.

This is a more high-level use case than [Plot While an Algorithm Runs](plot-while-an-algorithm-runs.md), where we only keep a handle for the `axes` object in our application. There, every time we call the `draw` function, we clear the `axes` object and recreate its plots. For instance, that algorithm is recalculating the same `geolimits` every time we update the plot. To differentiate the example, we consider the Americas:

===! "Plot"

    [![Route for a trip around the Americas](../examples/geography/geoplot/geoplot_7.png)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/geography/geoplot/geoplot_7.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/geography/geoplot/geoplot_7.cpp"
    ```

The example is also in the gallery, as [Trip across the Americas](../../gallery/geography/geoplot/trip-across-the-americas.md).

## Keep a handle to the plot

We define the cities as before:

```cpp
--8<-- "tests/documentation/update_a_plot.cpp:cities"
```

The `americas_trip_solver` now has two extra members in its interface:

```cpp
--8<-- "tests/documentation/update_a_plot.cpp:setup-axes-member"
--8<-- "tests/documentation/update_a_plot.cpp:line-handle-member"
```

The extra handle to the line plot inside the `axes` object allows us to only modify the data in that plot instead of recreating all the plots.

## Set up the axes once

The code that was previously in `draw` will now be split between `draw` and `setup_axes`. We plot almost everything in the `setup_axes` function:

```cpp
--8<-- "tests/documentation/update_a_plot.cpp:setup-axes"
```

## Change only the data of the line

Notice that we do not need to recreate the map, the scatter points, or the text annotation when drawing the plot. When plotting the route, we keep a handle to the [`line`][matplot::line] object in `lh_`. This is the only element we need to update when drawing the plot with a new route. Thus, the `draw` function is simplified to

```cpp
--8<-- "tests/documentation/update_a_plot.cpp:draw"
```

The function is only responsible for changing the data of the line to the current route and updating the title. This significantly simplifies the process of refreshing the figure. All other children of the [`axes`][matplot::axes_type] stay as they are. The rest of the `americas_trip_solver` class remains the same as `eurotrip_solver`, except that the constructor calls `setup_axes` and the figure is saved to `americastrip.svg`.

With the examples of the [gallery](../../gallery/index.md), the example of [Plot While an Algorithm Runs](plot-while-an-algorithm-runs.md) and this page should demonstrate how **Matplot++** can work at various levels of complexity and abstraction. That page exemplified **Matplot++** as a solution for users who want to create simple plots for experiments, while this one exemplifies a more complex application that requires more efficient interactive plots. Although this is more complicated, the library architecture also allows tighter integration with GUIs with the development of [backends](../backends.md) that are specific to the domain of a GUI library.
