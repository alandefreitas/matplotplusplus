# Figure Window

A new figure is a window with a number in its title bar. You can change its name, size and title, and some of these changes also show in the files you [save](figure-files.md).

## Window Name

The name goes in the title bar, so you can tell your windows apart:

```cpp
--8<-- "tests/documentation/figure_window.cpp:name"
```

![A drawing of the window, with the name in the title bar](../img/figures/window-name.svg)

A real window draws its title bar in the style of your system, so the drawing shows only where the name goes.

## Size and Position

Sizes and positions are in pixels. A new window is 560 by 420. This code makes it wide and low:

```cpp
--8<-- "tests/documentation/figure_window.cpp:size"
```

**560 by 420, the default window**

![A line plot in the default window](../img/figures/window-size-default.svg)

**800 by 300**

![The same line plot in a wide window](../img/figures/window-size-wide.svg)

The position counts from the top left corner of the screen. Only the `qt`, `wxt` and `windows` terminals of gnuplot use it.

![A drawing of the window 100 pixels from the left and the top of the screen](../img/figures/window-position.svg)

## Title and Font

The title of a figure is above all its subplots. Each subplot can also have a [title of its own](../appearance/titles-and-labels.md).

```cpp
--8<-- "tests/documentation/figure_window.cpp:title"
```

Set the font before you plot: each subplot copies it when it is created.

![The title in bold above the subplot, and larger text in it](../img/figures/window-title.svg)

## Background Color

```cpp
--8<-- "tests/documentation/figure_window.cpp:color"
```

The color shows in the window and in saved files.

![A figure with a light blue background and a title](../img/figures/window-color.svg)

## Closed Figures

A figure stays open until your program ends, with a Gnuplot process of its own. A program that draws many figures reaches the limit of open files of the system, with the error `Opening the gnuplot failed: pipe: Too many open files`. Close each figure when you no longer need it:

```cpp
--8<-- "tests/documentation/figure_window.cpp:close"
```

[`close`][matplot::close] waits for Gnuplot, so the file is complete when it returns. Without an argument, it closes the current figure.

## Properties by Output

The default [backend](../backends.md) does not use every property in every output:

| Property | Window | Saved file |
|---|---|---|
| Name | Title bar | No |
| Position | With the `qt`, `wxt` and `windows` terminals of gnuplot | No |
| Size | Yes | PNG, SVG, JPEG, GIF, PDF and EPS, with 72 pixels for each inch in the last two. Not LaTeX |
| Title | Yes | Yes |
| Font name | Yes | SVG, PNG, PDF and EPS. In JPEG and GIF, only the figure title and the text inside the plot. Not LaTeX |
| Background color | Yes | Yes |

## Functions

<div class="gallery" markdown>

- [![](../examples/appearance/figure/figure_1.svg){ loading=lazy } Figure Object](../../gallery/appearance/figure-object/index.md) `figure()`

</div>

To open more than one window, see [First Figure](first-figure.md#multiple-figures). All the properties are in the reference of [`figure_type`][matplot::figure_type].
