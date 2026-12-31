# First Figure

You have some numbers and want to see them. Plot them, then show the window:

```cpp
--8<-- "tests/documentation/first_figure.cpp:hello"
```

![A window with a line plot of the squares of 1 to 4](../img/figures/first-figure.svg)

`plot` draws the line, and `show` keeps the window open until you press Enter in the console. The default [backend](../backends.md) draws with gnuplot, so [install it](../getting-started/installation.md) first. The lines above go in `main`, with `using namespace matplot;`: [Basic Usage](../getting-started/basic-usage.md) shows how to build a program.

## Parts of a Figure

The central object in Matplot++ is a [figure][glossary], which describes a window or image on which we can plot one or more [subplots][glossary].

```mermaid
flowchart TD
    F["Figure: a window or an image"] --> A1["Subplot: x and y, ticks, labels, title"]
    F --> A2["Subplot"]
    A1 --> P1["Plot: a line"]
    A1 --> P2["Plot: bars, points, ..."]
    A2 --> P3["Plot"]
```

You rarely create these objects first. `plot` uses the current figure and its current subplot, and creates them if there are none. To change one of them, keep its [handle][glossary]:

```cpp
--8<-- "tests/documentation/first_figure.cpp:handles"
```

![A thick line, with the title of the subplot above the plot and the title of the figure above that](../img/figures/handles.svg)

## Current Figure

If you call a plotting command, it uses the current figure in the [figure registry][glossary]. The free-standing function [`gcf()`][matplot::gcf] returns a handle to the current figure. If there is no current figure, `gcf()` adds a new figure to the registry and returns its handle. The free-standing functions that create plots rely on `gcf()`, so the registry creates a figure for your first plot command. This lets you use the library to stream your data without thinking about figures.

Unless you need to control these objects directly, generating and maintaining the figure of a plot is transparent. A data scientist running a short experiment would probably just call a single command to stream their data to whatever plot category seems more suitable.

## Multiple Figures

You can create multiple figures in the same process. If they are all interactive figures, this opens multiple windows in the same process. All new figures go to a global figure registry of figure handles.

Call [`figure()`][matplot::figure] to make a new figure, and `figure(handle)` to go back to one you already have:

```cpp
--8<-- "tests/documentation/first_figure.cpp:two-figures"
```

The two figures of the example, one at a time:

| Figure 1, with its title | Figure 2 |
|---|---|
| ![A line that rises, with the title Increasing](../img/figures/two-figures-1.svg) | ![A line that falls](../img/figures/two-figures-2.svg) |

A figure made with `figure()` draws each change as you make it. A [quiet figure](drawing-modes.md) waits for you to call `draw()`.

<div class="next-steps" markdown>

## Next Steps

<div class="grid cards" markdown>

- :material-function-variant: **You have functions of your own that plot**

    Give them the figure or the subplot, with [functions or objects](functions-and-objects.md).

- :material-window-maximize: **Your window needs another size or name**

    Set them in [Figure Window](figure-window.md).

- :material-view-grid: **One plot is not enough**

    Draw them side by side in [a grid](../subplots/subplot-grids.md), or on [the same axes](../subplots/multiple-plots.md).

- :material-file-export: **You need the picture as a file**

    Pick a format and save it with [Figure Files](figure-files.md).

</div>

</div>
