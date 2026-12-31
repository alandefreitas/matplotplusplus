# Lines and Markers

Change the style of lines and markers to tell plots apart, also when they are printed in gray. A short string does the most common changes:

```cpp
--8<-- "tests/documentation/lines_and_markers.cpp:spec"
```

![A dashed red line with circles](../img/appearance/line-spec-string.svg)

This draws a dashed line (`--`) with circles (`o`) in red (`r`).

## The Style String

Join at most one line style, one marker and one color, in any order:

===! "Lines"

    | String | Line |
    |---|---|
    | `-` | Solid |
    | `--` | Dashed |
    | `:` | Dotted |
    | `-.` | Dash and dot |

=== "Markers"

    | String | Marker |
    |---|---|
    | `+` | Plus |
    | `o` | Circle |
    | `*` | Asterisk |
    | `.` | Point |
    | `x` | Cross |
    | `s` | Square |
    | `d` | Diamond |
    | `^` | Triangle up |
    | `v` | Triangle down |
    | `p` | Pentagon |

=== "Colors"

    | String | Color |
    |---|---|
    | `k` | Black |
    | `r` | Red |
    | `g` | Green |
    | `b` | Blue |
    | `c` | Cyan |
    | `m` | Magenta |
    | `y` | Yellow |
    | `w` | White |

Add `f` to fill the marker, as in `of`. `-.` is the dash and dot line, so write `.-` for a solid line with points.

![Each line style, marker and color of the style string](../img/appearance/line-specs.svg)

The string decides what is drawn:

| String | Result |
|---|---|
| `""` or `"r"` | A solid line |
| `"o"` | Markers only |
| `"-o"` | A line with markers |

Without a color, each plot takes the next one of the [color order](colors.md#color-order).

===! "Plot"

    [![example_line_spec_1](../examples/appearance/line_spec/line_spec_1.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/appearance/line_spec/line_spec_1.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/appearance/line_spec/line_spec_1.cpp"
    ```

## Widths, Sizes and Marker Colors

For what the string cannot say, set the properties of the handle that the plot function returns:

```cpp
--8<-- "tests/documentation/lines_and_markers.cpp:properties"
```

![A plot with the default style, and with a wide line and large yellow markers](../img/appearance/line-properties.svg)

## Common Mistakes

* **A color name draws something else.** The string is read one letter at a time, so `"red"` is red (`r`) diamonds (`d`) with no line. Use the letter, or [`color("red")`](colors.md) on the handle.
* **A white line is missing.** `w` is invisible on the white background.

## Functions

<div class="gallery" markdown>

- [![](../examples/appearance/line_spec/line_spec_1.svg){ loading=lazy } Line Specs](../../gallery/appearance/line-specs/index.md) `fplot(fn, spec_str)`

</div>

## Other Appearance Settings

All objects have numerous methods to control their appearance. This control is fundamental for high-quality publication images.

* Each subplot has functions to control the [labels](titles-and-labels.md) for each axis, the subplot title, and the [legends](legends.md) for child objects.
* Each [`axis`][matplot::axis_type] object has functions to control its [limits](../subplots/limits-and-aspect-ratio.md), manually adjust the [axis ticks](../subplots/ticks-and-grid.md), define labels for manual ticks, and label formats for automatic ticks.
* There are various functions that allow and facilitate multiplots in a figure. The `hold` and [`use_y2`](../subplots/secondary-y-axis.md) functions allow [multiple plots](../subplots/multiple-plots.md) on the same subplot. The `subplot` and `nexttile` functions allow a [layout](../subplots/subplot-grids.md) with many subplots on the same `figure`, and you can [place them](../subplots/free-placement.md) anywhere in it. Another option is to create extra `figure` objects, which would open more plot windows.
* [Colors](colors.md), [colormaps](colormaps-and-color-bars.md), and the [camera and lighting](3d-view-and-lighting.md) of 3D plots have their own pages.
