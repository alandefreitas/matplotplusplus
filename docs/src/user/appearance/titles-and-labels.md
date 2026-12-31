# Titles and Labels

A reader needs to know what a plot shows and what its numbers are. Give it a title, and name each axis with its unit.

```cpp
--8<-- "tests/documentation/titles_and_labels.cpp:labels"
```

===! "Plot"

    [![example_plot_7](../examples/line_plot/plot/plot_7.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/line_plot/plot/plot_7.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/line_plot/plot/plot_7.cpp"
    ```

## Powers, Indices and Lines

Some characters of a text are markup:

```cpp
--8<-- "tests/documentation/titles_and_labels.cpp:markup"
```

| In C++ | Shows |
|---|---|
| `x^2` | x<sup>2</sup> |
| `a_{max}` | a<sub>max</sub> |
| `\\n` or `\n` | A new line |
| `Δ`, `α` and other characters | The same characters, from a UTF-8 source file |

![The markup as it is written, and the result](../img/appearance/label-markup.svg)

## Fonts and Colors

The font size of the subplot changes the title and the numbers of the ticks. Each axis holds the size and the color of its own label:

```cpp
--8<-- "tests/documentation/titles_and_labels.cpp:fonts"
```

![The default title and x label, beside the bigger red title and the blue label](../img/appearance/title-fonts.svg)

## One Title for Several Plots

[`sgtitle`][matplot::sgtitle] writes over all the [subplots](../subplots/subplot-grids.md) of a figure:

```cpp
--8<-- "tests/documentation/titles_and_labels.cpp:sgtitle"
```

![The title Both Plots over the two subplots](../img/appearance/sgtitle.svg)

## Common Mistakes

* **The first line of a title is cut.** A subplot in its default place makes room for a title of two lines. In a grid of subplots, or after you move a subplot, make it less tall with [`position`][matplot::axes_type::position].
* **A name loses its underscore.** In a name such as `max_value`, the letter after the underscore becomes an index. Put backslashes before it:

```cpp
--8<-- "tests/documentation/titles_and_labels.cpp:literal"
```

The same works in labels, legends and [texts](../annotations/text.md), and with `^`.

## Functions

<div class="gallery" markdown>

- [![](../examples/appearance/labels/title/title_1.svg){ loading=lazy } Title](../../gallery/appearance/labels/title/index.md) `title(str)`
- [![](../examples/appearance/labels/xlabel/xlabel_1.svg){ loading=lazy } X Label](../../gallery/appearance/labels/x-label/index.md) `xlabel(str)`
- [![](../examples/appearance/labels/ylabel/ylabel_1.svg){ loading=lazy } Y Label](../../gallery/appearance/labels/y-label/index.md) `ylabel(str)`
- [![](../examples/appearance/labels/zlabel/zlabel_1.png){ loading=lazy } Z Label](../../gallery/appearance/labels/z-label/index.md) `zlabel(str)`

</div>
