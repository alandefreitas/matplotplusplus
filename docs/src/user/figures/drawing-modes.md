# Drawing Modes

Drawing takes time. You choose whether each change draws the figure, or whether you say when. Figures have two modes:

| Mode | The figure is updated | Use it |
|---|---|---|
| [Reactive mode][glossary] (or interactive) | Whenever any of its child objects changes | To watch each change |
| [Quiet mode][glossary] | After a call to [`draw()`][matplot::figure_type::draw] or [`show()`][matplot::figure_type::show]. Unless these functions are called, nothing changes in the figure | To draw many changes at once |

[`save`](figure-files.md) draws the figure into the file by itself, so you do not need to call `draw()` before it.

Figures created by `figure()` and `gcf()` are in reactive mode. One can turn this reactive mode on and off with:

* [`ion()`][matplot::figure_type::ion] or [`ioff()`][matplot::figure_type::ioff] on the `figure` object
* [`reactive_mode(bool)`][matplot::figure_type::reactive_mode] or [`quiet_mode(bool)`][matplot::figure_type::quiet_mode] on the [`figure`][matplot::figure_type] object
* `figure(false)` or `figure(true)` when explicitly creating a new figure

A more complete example of the reactive mode is:

```cpp
--8<-- "tests/documentation/drawing_modes.cpp:reactive"
```

![The same line plot twice, thin and blue in the first, red and thick in the second](../img/figures/drawing-modes.svg)

For convenience, most examples of the gallery use the reactive mode.

## The `show` Function

The `show` function is a variant of `draw` that blocks the execution until you press Enter in the console. Closing the window does not end it. This is useful to make sure one can see the results before the execution terminates.

* With the default backend, `show` draws the figure and calls `wait`, which pauses the console.
* The default backend talks to Gnuplot through a pipe, which only goes one way, so the program does not know that the window was closed.

A similar example in quiet mode would be

```cpp
--8<-- "tests/documentation/drawing_modes.cpp:quiet"
```

In this example, the figure is only updated once. The user could replace the `show` function with the `draw` function, but the window would close as soon as execution completes.

!!! warning

    It is important to use `wait()` and `show()` with caution. These functions are meant for some particular executables so that an interactive plot does not close before the user can see it. It is probably unreasonable to call these functions inside a library because the user would have to manually interfere with the execution to continue.

??? design "Design rationale: two modes"

    --8<-- "docs/src/reference/design-rationale/reactive-figures.md:users"

    [The full design rationale](../../reference/design-rationale/reactive-figures.md)

## Figures Inside an Application

This section shows how to integrate plots into a minimal application. It shows how to manage handles and apply the [coding styles](functions-and-objects.md) in an application.

Create the figure in quiet mode, keep a handle to its subplot in your application, and call `draw()` when you want the plot on the screen:

```cpp
--8<-- "tests/documentation/drawing_modes.cpp:application"
```

```cpp
--8<-- "tests/documentation/drawing_modes.cpp:use-application"
```

If drawing often would slow your application down, also limit how often it calls `draw()`.

The library architecture allows tighter integration with GUIs with the development of [backends](../backends.md) that are specific to the domain of a GUI library.

### Drawing Rate Limit

If your program changes a plot many times a second, call `draw()` only when there is something new to show and the last drawing was long enough ago. In this function, long enough is more than a second:

```cpp
--8<-- "tests/documentation/drawing_modes.cpp:rate-limit"
```

A change that it skips stays pending, so call `draw()` once more when your work ends.

[Logistics](../advanced-scenarios/logistics.md) is a whole program that draws a route while it searches for a shorter one.
