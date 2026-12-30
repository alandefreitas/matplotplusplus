# Control When a Figure Is Drawn

Drawing takes time. You choose whether each change draws the figure, or whether you say when. Figures have two modes:

| Mode | The figure is updated | Use it |
|---|---|---|
| [Reactive mode][glossary] (or interactive) | Whenever any of its child objects changes | To watch each change |
| [Quiet mode][glossary] | When you call [`draw()`][matplot::figure_type::draw] or [`show()`][matplot::figure_type::show]. Unless these functions are called, nothing changes in the figure | When you draw many changes at once |

Figures created by `figure()` and `gcf()` are in reactive mode. One can turn this reactive mode on and off with:

* [`ion()`][matplot::figure_type::ion] or [`ioff()`][matplot::figure_type::ioff] on the `figure` object
* [`reactive_mode(bool)`][matplot::figure_type::reactive_mode] or [`quiet_mode(bool)`][matplot::figure_type::quiet_mode] on the [`figure`][matplot::figure_type] object
* `figure(false)` or `figure(true)` when explicitly creating a new figure

A more complete example of the reactive mode is:

```cpp
--8<-- "tests/documentation/when_a_figure_is_drawn.cpp:reactive"
```

For convenience, most examples of the gallery use the reactive mode.

## Keep the Window Open

The `show` function is a variant of `draw` that blocks the execution until the user closes the figure or interacts with the console. This is useful to make sure one can see the results before the execution terminates.

* With the default backend, `show` draws the figure and calls `wait`, which pauses the console.
* If the backend is based on process pipes, because these are unidirectional, closing the window is not enough to resume. The user needs to use the console to unblock execution.

A similar example in quiet mode would be

```cpp
--8<-- "tests/documentation/when_a_figure_is_drawn.cpp:quiet"
```

In this example, the figure is only updated once. The user could replace the `show` function with the `draw` function, but the window would close as soon as execution completes.

!!! warning

    It is important to use `wait()` and `show()` with caution. These functions are meant for some particular executables so that an interactive plot does not close before the user can see it. It is probably unreasonable to call these functions inside a library because the user would have to manually interfere with the execution to continue.

??? design "Design rationale: two modes"

    --8<-- "docs/src/reference/design-rationale/reactive-figures.md:users"

    [The full design rationale](../../reference/design-rationale/reactive-figures.md)

## Draw Inside an Application

This section shows how to integrate plots into a minimal application. It shows how to manage handles and apply the [coding styles](functions-or-objects.md) in an application.

Create the figure in quiet mode, keep a handle to its axes in your application, and call `draw()` when you want the plot on the screen:

```cpp
--8<-- "tests/documentation/when_a_figure_is_drawn.cpp:application"
```

```cpp
--8<-- "tests/documentation/when_a_figure_is_drawn.cpp:use-application"
```

If drawing often would slow your application down, also limit how often it calls `draw()`.

The library architecture allows tighter integration with GUIs with the development of [backends](../backends.md) that are specific to the domain of a GUI library.

### A Route on a Map

A larger application plans a route through many cities, and draws the route while it searches for a better one. [Logistics](../common-scenarios/logistics.md) shows the whole program, in an object called `eurotrip_solver`.

Because the `axes` object is going to be managed inside an application, we create a quiet figure and pass its only `axes` object to our object `eurotrip_solver` representing the application. Here `lat`, `lon` and `names` are the positions and names of the cities, and `run` searches for the route:

```cpp
--8<-- "tests/documentation/scenarios/logistics.cpp:quiet-figure"
```

### Limit How Often the Figure Is Drawn

The search calls `draw_if_improvement` after each route it tries. This function will only call `draw` if both are true:

* There has been some improvement on the best solution, whose distance is in `min_dist_`.
* The last call to `draw` was long enough ago. We skip the function call if the frame rate happens to be higher than necessary, which here means more than once a second.

This is useful in this sort of algorithm to make sure we do not spend more time plotting than searching for solutions.

```cpp
--8<-- "tests/documentation/scenarios/logistics.cpp:draw-if-improvement"
```

The `draw` function changes the `axes` object and ends with `ax_->draw()`. Because the figure is in quiet mode, we need this call. In this case, the quiet mode avoided rendering the figure many times with unnecessary intermediary plots.
