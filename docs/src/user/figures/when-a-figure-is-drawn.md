# Control When a Figure Is Drawn

There are also two modes for figures: reactive (or interactive) mode and quiet mode.

Figures in [reactive mode][glossary] are updated whenever any of their child objects change.

Figures in [quiet mode][glossary] are updated by calling the functions [`draw()`][matplot::figure_type::draw] or [`show()`][matplot::figure_type::show]. Unless these functions are called, nothing changes in the figure.

Figures created by `figure()` and `gcf()` are in reactive mode. One can turn this reactive mode on and off with:

* [`ion()`][matplot::figure_type::ion] or [`ioff()`][matplot::figure_type::ioff] on the `figure` object
* [`reactive_mode(bool)`][matplot::figure_type::reactive_mode] or [`quiet_mode(bool)`][matplot::figure_type::quiet_mode] on the [`figure`][matplot::figure_type] object
* `figure(false)` or `figure(true)` when explicitly creating a new figure

A more complete example of the reactive mode is:

```cpp
--8<-- "tests/documentation/when_a_figure_is_drawn.cpp:reactive"
```

For convenience, most examples of the gallery use the reactive mode. The `show` function is a variant of `draw` that blocks the execution until the user closes the figure or interacts with the console. This is useful to make sure one can see the results before the execution terminates. With the default backend, `show` draws the figure and calls `wait`, which pauses the console. If the backend is based on process pipes, because these are unidirectional, closing the window is not enough to resume. The user needs to use the console to unblock execution. A similar example in quiet mode would be

```cpp
--8<-- "tests/documentation/when_a_figure_is_drawn.cpp:quiet"
```

In this example, the figure is only updated once. The user could replace the `show` function with the `draw` function, but the window would close as soon as execution completes. It is important to use `wait()` and `show()` with caution. These functions are meant for some particular executables so that an interactive plot does not close before the user can see it. It is probably unreasonable to call these functions inside a library because the user would have to manually interfere with the execution to continue.

??? design "Design rationale: two modes"

    --8<-- "docs/src/reference/design-rationale/reactive-figures.md:users"

    [The full design rationale](../../reference/design-rationale/reactive-figures.md)
