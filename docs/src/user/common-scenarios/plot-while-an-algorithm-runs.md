# Plot While an Algorithm Runs

This page shows how to integrate plots into a minimal application. It shows how to manage handles and apply the [coding styles](../figures/functions-or-objects.md) in an application.

Let us suppose our data scientist is using the Travelling Salesman Problem (TSP) as a model to plan a Eurotrip. The application draws the route while it searches for a better one. This is the final image:

===! "Plot"

    [![Route for a Eurotrip](../examples/geography/geoplot/geoplot_6.png)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/geography/geoplot/geoplot_6.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/geography/geoplot/geoplot_6.cpp"
    ```

The example is also in the gallery, as [Trip across Europe](../../gallery/geography/geoplot/trip-across-europe.md).

## Use a Quiet Figure

We can define the city names and their geographical positions:

```cpp
--8<-- "tests/documentation/plot_while_an_algorithm_runs.cpp:cities"
```

The complete example above has 44 cities. Because the `axes` object is going to be managed inside an application, we create a [quiet figure](../figures/when-a-figure-is-drawn.md) and pass its only `axes` object to our object `eurotrip_solver` representing the application by

```cpp
--8<-- "tests/documentation/plot_while_an_algorithm_runs.cpp:quiet-figure"
```

## Keep the Axes in the Application

The `eurotrip_solver` has the following interface:

```cpp
--8<-- "tests/documentation/plot_while_an_algorithm_runs.cpp:interface"
```

A note to programmers not familiar with C++ is that [`size_t`][std::size_t] is an unsigned integer type commonly used to represent sizes and indexes. The `eurotrip_solver` object includes an `axes_handle` and [`vector`][std::vector]s with information about the cities. This is all the information we need to plot our map.

The `run` function will generate a new starting tour `curr_tour_` and run an iteration of the algorithm `iterations` times:

```cpp
--8<-- "tests/documentation/plot_while_an_algorithm_runs.cpp:run"
```

## Draw Only the Improvements

The `iteration` function runs a local search algorithm on the starting tour. After it tries each neighbor of `curr_tour_`, it calls the `draw_if_improvement` function:

```cpp
--8<-- "tests/documentation/plot_while_an_algorithm_runs.cpp:iteration"
```

The `draw_if_improvement` function will only call `draw` if there has been some improvement on the best solution. We also use this opportunity to check the last time we called `draw` and skip the function call if the frame rate happens to be higher than necessary, which here means more than once a second. This is useful in this sort of algorithm to make sure we do not spend more time plotting than searching for solutions.

```cpp
--8<-- "tests/documentation/plot_while_an_algorithm_runs.cpp:draw-if-improvement"
```

??? note "How the search works"

    The function `setup_starting_point` creates an initial tour with a greedy algorithm that uses the current iteration as seed for its starting point. This is meant to generate a different starting point for each iteration. After it has started once from each city, it uses random tours instead.

    The `iteration` function visits the neighbors of `curr_tour_` and moves to the first one that is better, until there is none. The function `update_if_better` will update `curr_tour_` and `best_tour_` if the `neighbor` solution happens to be better than any of them.

    While calling `get_neighbors(curr_tour_)` to pre-calculate all neighbors is certainly not an efficient solution, it is an abstraction that serves this example well by abstracting away unnecessary details of the search algorithm.

## Draw the Best Tour

Finally, the `draw` function uses our `axes_handle` to update the figure with the best tour:

```cpp
--8<-- "tests/documentation/plot_while_an_algorithm_runs.cpp:draw"
```

Because we are moving the handles around, we use the [object-oriented coding style](../figures/functions-or-objects.md). The `geolimits` function will adjust the map limits around Europe. The `geoplot` function will then create a line going through the cities according to the order indicated by the current best tour. The `geoscatter` function does not need the cities to be in order because it plots no lines. The `text` function creates an annotation on top of the map with the city names. The function `clear_overlapping_labels` is an auxiliary function to remove overlapping labels from the map. The `title` function creates a title with the current distance.

Because the figure is in quiet mode, we need to call `ax_->draw()`. In this case, the quiet mode avoided rendering the figure many times with unnecessary intermediary plots.

## Save the Result

Besides interactively showing intermediary results during the algorithm execution, the `run` function also [saves the figure](../figures/save-a-figure.md) as vector graphics, which are appropriate for printing the results at any size. The `save` function will temporarily change the output of the figure's backend to a Scalable Vector Graphics (SVG) file, draw the figure to that file, and then restore the output.
