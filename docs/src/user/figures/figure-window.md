# Figure Window

A new figure is a window with a number in its title bar. You can change its name, size and title, and some of these changes also show in the files you [save](figure-files.md).

## Window Name

The name goes in the title bar, so you can tell your windows apart:

```cpp
--8<-- "tests/documentation/figure_window.cpp:name"
```

## Size and Position

Sizes and positions are in pixels. A new window is 560 by 420.

```cpp
--8<-- "tests/documentation/figure_window.cpp:size"
```

## Title and Font

The title of a figure is above all its subplots. Each subplot can also have a [title of its own](../appearance/titles-and-labels.md).

```cpp
--8<-- "tests/documentation/figure_window.cpp:title"
```

Set the font before you plot: each subplot copies it when it is created.

## Background Color

```cpp
--8<-- "tests/documentation/figure_window.cpp:color"
```

The color shows only in the window of a figure with no title.

## Properties by Output

The default [backend](../backends.md) does not use every property in every output:

| Property | Window | Saved file |
|---|---|---|
| Name | Title bar | No |
| Position | With the `qt`, `wxt` and `windows` terminals of gnuplot | No |
| Size | Yes | PNG, SVG, JPEG and GIF. Not PDF, EPS or LaTeX |
| Title | Yes | Yes |
| Font name | Yes | SVG, PNG and EPS. In JPEG and GIF, only the figure title. Not PDF or LaTeX |
| Background color | Without a title | No |

## Functions

<div class="gallery" markdown>

- [![](../examples/appearance/figure/figure_1.svg){ loading=lazy } Figure Object](../../gallery/appearance/figure-object/index.md) `figure()`

</div>

To open more than one window, see [First Figure](first-figure.md#multiple-figures). All the properties are in the reference of [`figure_type`][matplot::figure_type].
