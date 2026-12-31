# Logistics

A route search finds its big savings at once and then crawls after the last few percent. With the best route on a map and its length on a plot while your C++ program searches, you watch the tangle come apart and decide when the gain no longer pays for the wait.

The problem here is one round trip through 44 European capitals, the travelling salesman problem:

* **Program**: [`examples/scenarios/logistics.cpp`](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/scenarios/logistics.cpp)
* **Distances**: in a straight line over a sphere, not by road
* **Start**: the capitals in the order of their list
* **Search**: the best 2-opt change until none helps, then 1000 attempts to shake the best route and shorten it again

## Live Plot

![A tangled route on a map of Europe comes apart into one loop, while its length falls steeply in the first panel below and then in a few small steps in the second](../img/logistics/logistics.gif)

## Route Loop

```cpp
--8<-- "examples/scenarios/logistics.cpp:loop"
```

* **One call for the plot**: after each change of the first search, then for each shorter route and each 100 attempts
* **Your stops**: replace `capitals` with your own places, and `kilometers` with your travel costs
* **Early stop**: Ctrl+C in the terminal ends the program

## Figure Update

```cpp
--8<-- "examples/scenarios/logistics.cpp:update"
```

* **One drawing per update**: a [quiet figure](../figures/drawing-modes.md) changes only at `draw()`
* **New data**: `x_data` and `y_data` move the line of the route, and the map stays as it is
* **Pace**: the sleep slows down the search through these few cities, and a large one needs none
* **Window**: it may flicker or take the focus at each update

??? note "Figure setup"

    ```cpp
    --8<-- "examples/scenarios/logistics.cpp:figure"
    ```

??? note "Lighter map"

    ```cpp
    --8<-- "examples/scenarios/logistics.cpp:thin"
    ```

??? note "Distances and 2-opt"

    ```cpp
    --8<-- "examples/scenarios/logistics.cpp:search"
    ```

??? note "Cities"

    ```cpp
    --8<-- "examples/scenarios/logistics.cpp:cities"
    ```

## Route Findings

| Changes tried | Length | Stage |
|---|---|---|
| 0 | 63,478 km | Order of the list |
| 35 | 19,348 km | No single change helps |
| 71 | 18,959 km | Shaken and shortened |
| 4356 | 18,699 km | Last shorter route |

* **Fast gain**: 35 changes remove more than two thirds of the length
* **Dead end**: a search that stops on its own is not done, here it ends 3.5% above a route found later
* **Slow tail**: the steps get rare, and the last one comes close to the end of the run
* **No proof**: the last route is the best one seen, and nothing shows that it is the shortest

## Next

- [Plot Types](../data/plot-types.md#geography), for the other geography plots
- [Plot Updates](../data/plot-updates.md), for new data in an existing plot
- [Trip across the Americas](../../gallery/geography/geoplot/trip-across-the-americas.md), a route on another map, in the gallery
