# Control When a Figure Is Drawn

There are also two modes for figures: reactive (or interactive) mode and quiet mode.

=== "Reactive mode"

    ```cpp
    // Reactive mode
    auto f = figure(false);
    auto ax = f->gca();
    auto p = ax->plot(ax, x, y);   // draws once
    p->color("red").line_width(2); // draws twice more
    show();                        // pause console
    ```

=== "Quiet mode"

    ```cpp
    // Quiet mode
    auto f = figure(true);
    auto ax = f->gca();
    auto p = ax->plot(x,y);        // does not draw
    p->color("red").line_width(2); // does not draw
    f->show();                     // draw only once and pause console
    ```

Figures in [reactive mode][glossary] are updated whenever any of their child objects change.

Figures in [quiet mode][glossary] are updated by calling the functions [`draw()`][matplot::figure_type::draw] or [`show()`][matplot::figure_type::show] (Section [Reactive Figures](../white-paper.md#reactive-figures)). Unless these functions are called, nothing changes in the figure.

By default, new figures are in reactive mode, unless it is using an non-interactive backend. One can turn this reactive mode on and off with:

* [`ion()`][matplot::figure_type::ion] or [`ioff()`][matplot::figure_type::ioff] on the `figure` object
* [`reactive_mode(bool)`][matplot::figure_type::reactive_mode] or [`quiet_mode(bool)`][matplot::figure_type::quiet_mode] on the [`figure`][matplot::figure_type] object
* `figure(true)` or `figure(false)` when explicitly creating a new figure

For convenience, the examples in Section [Examples](../white-paper.md#examples) use the reactive mode. The `show` function pauses the console until the user interacts with the plot window. If the backend is based on process pipes, because these are unidirectional, closing the window is not enough to resume. The user needs to use the console to unblock execution. A similar example is quiet mode would be

In this example, the figure is only updated once. The user could replace the `show` function with the `draw` function, but the window would close as soon as execution completes. It is important to use `show()` with caution. These functions are meant for some particular executables so that an interactive plot does not close before the user can see it. It is probably unreasonable to call these functions inside a library because the user would have to manually interfere with the execution to continue.

??? design "Design rationale: two modes"

    --8<-- "docs/src/reference/design-rationale/reactive-figures.md:users"

    [The full design rationale](../../reference/design-rationale/reactive-figures.md)
