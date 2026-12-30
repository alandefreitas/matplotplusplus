# Show Your First Figure

You have some numbers and want to see them. Plot them, then show the window:

```cpp
--8<-- "tests/documentation/first_figure.cpp:hello"
```

![A window with a line plot of the squares of 1 to 4](../img/figures/first-figure.svg)

`plot` draws the line, and `show` keeps the window open until you press Enter in the console. The default [backend](../backends.md) draws with gnuplot, so [install it](../getting-started/installation.md) first. The lines above go in `main`, with `using namespace matplot;`: [Basic Usage](../getting-started/basic-usage.md) shows how to build a program.

## What Is in a Figure

The central object in Matplot++ is a [figure][glossary], which describes a window or image on which we can plot one or more [axes][glossary] objects.

```mermaid
flowchart TD
    F["Figure: a window or an image"] --> A1["Axes: x and y, ticks, labels, title"]
    F --> A2["Axes"]
    A1 --> P1["Plot: a line"]
    A1 --> P2["Plot: bars, points, ..."]
    A2 --> P3["Plot"]
```

You rarely create these objects first. `plot` uses the current figure and its current axes, and creates them if there are none. When you want to change one of them, keep its [handle][glossary]:

```cpp
--8<-- "tests/documentation/first_figure.cpp:handles"
```

## Get the Current Figure

If you call a plotting command, it uses the current figure in the [figure registry][glossary]. The free-standing function [`gcf()`][matplot::gcf] returns a handle to the current figure. If there is no current figure, `gcf()` adds a new figure to the registry and returns its handle. The free-standing functions that create plots rely on `gcf()`, so the registry creates a figure for your first plot command. This lets you use the library to stream your data without thinking about figures.

Unless you need to control these objects directly, generating and maintaining the figure of a plot is transparent. A data scientist running a short experiment would probably just call a single command to stream their data to whatever plot category seems more suitable.

## Open More Than One Figure

You can create multiple figures in the same process. If they are all interactive figures, this opens multiple windows in the same process. All new figures go to a global figure registry of figure handles.

Call [`figure()`][matplot::figure] to make a new figure, and `figure(handle)` to go back to one you already have:

```cpp
--8<-- "tests/documentation/first_figure.cpp:two-figures"
```

A figure made with `figure()` draws each change as you make it. A [quiet figure](when-a-figure-is-drawn.md) waits for you to call `draw()`.

## Where to Go Next

* Pass the figure around in a larger program: [Choose Functions or Objects](functions-or-objects.md).
* Change the size, title or colors of the window: [Set Up the Figure Window](figure-window.md).
* Put more than one set of axes in a figure: [Arrange Subplots](../axes-and-subplots/subplots.md).
* Keep the result in a file: [Save a Figure](save-a-figure.md).
