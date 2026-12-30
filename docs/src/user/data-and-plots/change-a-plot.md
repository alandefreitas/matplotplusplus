# Change a Plot After Creating It

Every plot function returns a handle to what it drew. Keep it, and you can change the plot without creating it again.

To support a more compact syntax, the library allows method chaining on plot objects. For instance, we can create a simple line plot and modify its appearance by

=== "Object Handle"

    ```cpp
    --8<-- "tests/documentation/change_a_plot.cpp:object-handle"
    ```

=== "Method Chaining"

    ```cpp
    --8<-- "tests/documentation/change_a_plot.cpp:method-chaining"
    ```

`plot` returns a `line_handle` to the object in the [`axes`][matplot::axes_type]. We can use this line [handle][glossary] to modify the line plot.

??? design "Design rationale: method chaining"

    --8<-- "docs/src/reference/design-rationale/method-chaining.md:users"

    [The full design rationale](../../reference/design-rationale/method-chaining.md)

## Change the Look

Use the handle to set how the plot looks:

```cpp
--8<-- "tests/documentation/change_a_plot.cpp:look"
```

![A thin blue line, and the same line wide, red and with markers](../img/data-and-plots/change-the-look.svg)

[Style Lines and Markers](../appearance/lines-and-markers.md) has all the properties of a line.

## Change the Data of a Plot

To change the data of a plot that already exists, keep the handle that `plot` returns and set the new data with it. In a [quiet figure](../figures/when-a-figure-is-drawn.md), nothing is drawn until you call `draw()`, so you can draw once for each step:

```cpp
--8<-- "tests/documentation/change_a_plot.cpp:change-data-figure"
--8<-- "tests/documentation/change_a_plot.cpp:change-data"
```

### A Route on a Map

The [Logistics](../common-scenarios/logistics.md#plan-a-trip-across-the-americas) scenario draws a route through many cities on a map, and draws it again when its search finds a better one. The whole program is also in the gallery, as [Trip across the Americas](../../gallery/geography/geoplot/trip-across-the-americas.md).

* A program that clears the axes and creates the plots again every time it draws repeats work. For instance, it recalculates the same limits of the map every time.
* If the program keeps a handle to a plot, and not only to the `axes` object, it can create the plots once and then only change their data.

We define the cities:

```cpp
--8<-- "tests/documentation/change_a_plot.cpp:cities"
```

The `americas_trip_solver` object keeps the cities, a handle to the `axes` object, and a handle to the line plot of the route:

```cpp
--8<-- "tests/documentation/change_a_plot.cpp:interface"
```

The figure is in quiet mode:

```cpp
--8<-- "tests/documentation/change_a_plot.cpp:route-figure"
```

This matters here: in [reactive mode](../figures/when-a-figure-is-drawn.md), setting the longitudes of the line would draw it at once, still with the old latitudes. In quiet mode, only `ax_->draw()` draws.

The handle to the line plot allows us to only modify the data in that plot instead of recreating all the plots. We plot almost everything in the `setup_axes` function, which the constructor calls:

```cpp
--8<-- "tests/documentation/change_a_plot.cpp:setup-axes"
```

Notice that we do not need to recreate the map, the scatter points, or the text annotation when drawing the plot. When plotting the route, we keep a handle to the [`line`][matplot::line] object in `lh_`. This is the only element we need to update when drawing the plot with a new route. The search changes `best_tour_` and then calls `draw`:

```cpp
--8<-- "tests/documentation/change_a_plot.cpp:draw"
```

The function is only responsible for changing the data of the line to the current route and updating the title. This significantly simplifies the process of refreshing the figure. All other children of the [`axes`][matplot::axes_type] stay as they are.

## What Can Go Wrong

* **A change has no effect.** A new plot replaces the previous one, unless you call [`hold`](../axes-and-subplots/several-plots.md) first. The old handle still exists, but its plot is no longer in the axes.
* **The changes are slow.** In [reactive mode](../figures/when-a-figure-is-drawn.md), each change draws the figure again. To make many changes, use a quiet figure and draw once at the end.
