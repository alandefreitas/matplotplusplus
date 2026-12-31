# Colormaps and Color Bars

A colormap turns numbers into colors. Surfaces, contours, images and heatmaps use it to show one more value, and a color bar says which color is which number.

## Colormap Choice

```cpp
--8<-- "tests/documentation/colormaps_and_color_bars.cpp:pick"
```

![A filled contour of the peaks, with the viridis colormap and its color bar](../img/appearance/colormap-pick.svg)

The functions of the [`palette`][matplot::palette] namespace give the colormaps. Pick one by what your values mean:

| Your values | Use | Such as |
|---|---|---|
| Go from low to high | A smooth or a sequential map | `viridis`, `blues` |
| Go to both sides of a middle value | A diverging map, with the middle at that value | `rdbu` |
| Are categories with no order | A qualitative map | `set1` |
| Are angles | A map that ends where it starts | `hsv` |

!!! warning

    Rainbow maps such as `jet` change brightness unevenly, so they can show edges that are not in the data. `viridis`, `magma`, `inferno` and `plasma` are perceptually uniform: equal steps of value look like equal steps of color.

## The Colormaps

As a convenience, the `colors.h` header contains many functions to generate colors from strings and vice-versa. It also contains dozens of functions to generate colormaps.

===! "Smooth"

    ![Smooth colormaps](../img/appearance/colormaps-smooth.svg)

=== "Sequential"

    ![Sequential colormaps](../img/appearance/colormaps-sequential.svg)

=== "Diverging"

    ![Diverging colormaps](../img/appearance/colormaps-diverging.svg)

=== "Qualitative"

    ![Qualitative colormaps](../img/appearance/colormaps-qualitative.svg)

=== "Other"

    ![The hsv, jet and turbo colormaps](../img/appearance/colormaps-other.svg)

`palette::white()` is not in the pictures: all its colors are white.

===! "Plot"

    [![example_colormap_8](../examples/appearance/colormaps/colormap/colormap_8.png)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/appearance/colormaps/colormap/colormap_8.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/appearance/colormaps/colormap/colormap_8.cpp"
    ```

## Custom Colormaps

A colormap is a list of `{red, green, blue}` colors from 0 to 1. Reverse it to swap the colors of low and high values:

```cpp
--8<-- "tests/documentation/colormaps_and_color_bars.cpp:reversed"
```

A surface with `viridis` on the left, and with the colors reversed on the right:

![A surface with viridis on the left and the colors of viridis reversed on the right](../img/appearance/colormap-reversed.png)

Or write your own:

```cpp
--8<-- "tests/documentation/colormaps_and_color_bars.cpp:custom"
```

![The same surface with the dark blue, white and dark red of the example](../img/appearance/colormap-custom.png)

## The Range of the Color Bar

By default, the colors cover all the values. Set the range to compare two plots, or to keep a few extreme values from hiding the rest:

```cpp
--8<-- "tests/documentation/colormaps_and_color_bars.cpp:range"
```

The peaks, with the whole range on the left and `caxis({-4, 4})` on the right:

![The color bar of all the values on the left and of the range that was set on the right](../img/appearance/color-range.png)

## Functions

<div class="gallery" markdown>

- [![](../examples/appearance/colormaps/colormap/colormap_1.png){ loading=lazy } Colormap](../../gallery/appearance/colormaps/colormap/index.md) `colormap(colors)`
- [![](../examples/appearance/colormaps/colorbar/colorbar_1.png){ loading=lazy } Color Bar](../../gallery/appearance/colormaps/color-bar/index.md) `colorbar()`

</div>
