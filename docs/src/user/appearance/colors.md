# Colors

Colors tell plots apart and draw the eye to what matters. The library picks them for you, and you can change one plot or all of them.

## Color Values

The `color` function of a plot takes a color in any of these ways:

```cpp
--8<-- "tests/documentation/colors.cpp:ways"
```

![One wave for each way to give a color](../img/appearance/color-ways.svg)

* The names are `black`, `red`, `green`, `blue`, `cyan`, `magenta`, `yellow` and `white`, or their [letters](lines-and-markers.md#the-style-string). Only these eight names are known, and any other name throws `std::invalid_argument`. For any other color, use its hexadecimal or RGB form, such as `"#FF8800"` for orange.
* Hexadecimal colors are `#RRGGBB`. With eight digits, the first two are the alpha: `#AARRGGBB`.
* In the arrays of numbers, the alpha comes first, and it is the transparency: 0 is opaque and 1 is invisible.

## Color Order

Each plot without a color of its own takes the next color of a list, so plots in the same subplot look different. Replace the list with [`colororder`][matplot::colororder]:

```cpp
--8<-- "tests/documentation/colors.cpp:order"
```

![The default colors and own colors](../img/appearance/colors.svg)

===! "Plot"

    [![example_colororder_1](../examples/appearance/multiplot/colororder/colororder_1.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/appearance/multiplot/colororder/colororder_1.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/appearance/multiplot/colororder/colororder_1.cpp"
    ```

## Transparency

A transparent line shows what is behind it:

```cpp
--8<-- "tests/documentation/colors.cpp:transparency"
```

![A half-transparent line over an opaque one](../img/appearance/transparency.svg)

For a surface, set how opaque its faces are, from 0 (invisible) to 1:

```cpp
--8<-- "tests/documentation/colors.cpp:face-alpha"
```

The same surface, with opaque faces on the left and `face_alpha(0.5)` on the right:

![A surface with opaque faces on the left and half-transparent faces on the right](../img/appearance/face-alpha.png)

## Common Mistakes

* **The plot disappears.** An alpha of 1 is fully transparent, the opposite of many other libraries.

To color by a value, as in a surface, use a [colormap](colormaps-and-color-bars.md).

## Functions

<div class="gallery" markdown>

- [![](../examples/appearance/multiplot/colororder/colororder_1.svg){ loading=lazy } Color Order](../../gallery/appearance/multiplot/color-order/index.md) `colororder(colors)`
- [![](../examples/appearance/colormaps/rgbplot/rgbplot_1.svg){ loading=lazy } RGB Plot](../../gallery/appearance/colormaps/rgb-plot/index.md) `rgbplot(colors)`

</div>
