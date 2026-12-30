# Logistics

You plan a route through many cities. Each city has to be visited once, and the shorter the route, the better. Searching for a good route takes a while, so you want to see whether the search gets better while it runs.

You can use the Travelling Salesman Problem (TSP) as a model to plan a Eurotrip. The application draws the route while it searches for a better one. This is the final image:

===! "Plot"

    [![Route for a Eurotrip](../examples/geography/geoplot/geoplot_6.png)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/geography/geoplot/geoplot_6.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/geography/geoplot/geoplot_6.cpp"
    ```

The line is the route: it goes through the cities in the order in which you visit them, and then returns to the first one. The circles are the cities, with their names where there is room for them. The title has the total distance of the route, which the search tries to make shorter.

The example is also in the gallery, as [Trip across Europe](../../gallery/geography/geoplot/trip-across-europe.md).

## The Cities

We can define the city names and their geographical positions:

```cpp
--8<-- "tests/documentation/scenarios/logistics.cpp:cities"
```

The complete example above has 44 cities.

## Keep the Cities and the Map Together

An object, `eurotrip_solver`, keeps the cities and the map, and searches for the route. It has the following interface:

```cpp
--8<-- "tests/documentation/scenarios/logistics.cpp:interface"
```

These are its members:

* `lat_`, `lon_` and `names_` are the cities.
* `ax_` is the handle to the [`axes`][matplot::axes_type] object where the map is drawn.
* `curr_tour_` is the route the search is improving now, and `curr_dist_` is its distance. A tour is the list of the cities, as indexes, in the order of the visit.
* `best_tour_` is the best route found so far, and `min_dist_` is its distance. This is the route on the map.

Because we are moving the handles around, we use the [object-oriented coding style](../figures/functions-or-objects.md).

The object draws on the axes of a figure in [quiet mode](../figures/when-a-figure-is-drawn.md), which is only drawn when we ask for it. We create the figure, pass its only `axes` object to the solver, and start the search:

```cpp
--8<-- "tests/documentation/scenarios/logistics.cpp:quiet-figure"
```

From there, the functions call each other:

1. `run` starts from many routes, and calls `iteration` to improve each one.
2. `iteration` moves to better routes, and calls `draw_if_improvement` after each route it tries.
3. `draw_if_improvement` calls `draw` when there is a better route to show.
4. `draw` puts the best route on the map.

## Search for a Better Route

The `run` function will generate a new starting tour `curr_tour_` and run an iteration of the algorithm `iterations` times:

```cpp
--8<-- "tests/documentation/scenarios/logistics.cpp:run"
```

The `iteration` function runs a local search algorithm on the starting tour. After it tries each neighbor of `curr_tour_`, a route with a small change, it calls the `draw_if_improvement` function:

```cpp
--8<-- "tests/documentation/scenarios/logistics.cpp:iteration"
```

??? note "How the search works"

    The function `setup_starting_point` creates an initial tour with a greedy algorithm that uses the current iteration as seed for its starting point. This is meant to generate a different starting point for each iteration. After it has started once from each city, it uses random tours instead.

    The `iteration` function visits the neighbors of `curr_tour_` and moves to the first one that is better, until there is none. The function `update_if_better` will update `curr_tour_` and `best_tour_` if the `neighbor` solution happens to be better than any of them.

    While calling `get_neighbors(curr_tour_)` to pre-calculate all neighbors is certainly not an efficient solution, it is an abstraction that serves this example well by abstracting away unnecessary details of the search algorithm.

## Watch the Route Improve

The `draw_if_improvement` function only calls `draw` if the search found a better route and more than a second passed since the last drawing, so the program does not spend more time plotting than searching:

```cpp
--8<-- "tests/documentation/scenarios/logistics.cpp:draw-if-improvement"
```

Finally, the `draw` function uses `ax_` to update the figure with the best tour:

```cpp
--8<-- "tests/documentation/scenarios/logistics.cpp:draw"
```

The `geolimits` function will adjust the map limits around Europe. The `geoplot` function will then create a line going through the cities according to the order indicated by the current best tour. The `geoscatter` function does not need the cities to be in order because it plots no lines. The `text` function creates an annotation on top of the map with the city names. The function `clear_overlapping_labels` is an auxiliary function to remove overlapping labels from the map. The `title` function creates a title with the current distance. The last line, `ax_->draw()`, draws the figure.

## Print the Map

Besides interactively showing intermediary results during the algorithm execution, the `run` function also [saves the figure](../figures/save-a-figure.md) as vector graphics, which are appropriate for printing the results at any size.

## Plan a Trip Across the Americas

A trip around the Americas is the same problem in another place:

===! "Plot"

    [![Route for a trip around the Americas](../examples/geography/geoplot/geoplot_7.png)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/geography/geoplot/geoplot_7.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/geography/geoplot/geoplot_7.cpp"
    ```

The example is also in the gallery, as [Trip across the Americas](../../gallery/geography/geoplot/trip-across-the-americas.md).

This program creates the plots once, and then only [changes the data](../data-and-plots/change-a-plot.md#change-the-data-of-a-plot) of the line of the route. The rest of the `americas_trip_solver` class remains the same as `eurotrip_solver`, except that the constructor calls `setup_axes` and the figure is saved to `americastrip.svg`.

## Next

- [Pick a Plot for Your Data](../data-and-plots/pick-a-plot.md#geography), for the other geography plots
- [Change a Plot After Creating It](../data-and-plots/change-a-plot.md)
- [Control When a Figure Is Drawn](../figures/when-a-figure-is-drawn.md)
