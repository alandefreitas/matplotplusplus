# New Colormap

`sad_beige` is a colormap that goes from beige to a slightly sadder beige. Nobody asked for this feature. The files are real.

## Files

| Step | File | Change |
| --- | --- | --- |
| 1 | `include/matplot/util/colors.h` | The declaration in `namespace palette`, with its comment |
| 2 | `src/matplot/util/colors.cpp` | The body, in the same namespace |
| 3 | `tests/core` | A test and its target |
| 4 | `tests/documentation/colormaps_and_color_bars.cpp` | The colormap in the list of pictures |

## Code

The declaration sits with the other colormaps:

<!-- not tested: a declaration in colors.h -->
```cpp
MATPLOT_EXPORTS
std::vector<std::vector<double>> sad_beige(size_t n = 64);
```

A colormap is a list of colors, each one `{red, green, blue}` from 0 to 1. Every function of `palette` takes the number of colors. The default is the size of its own table, such as 8 for `blues`, 64 for `jet` and 256 for `viridis`. This one blends two colors:

```cpp
--8<-- "tests/documentation/new_colormap.cpp:colormap"
```

* In `colors.cpp` the parameter is `size_t n`, because the default value stays in the declaration.
* Most colormaps of the library hold a table of colors in `colors.cpp`, and interpolate it for other sizes. Both forms are fine.

Nothing else needs a list of names. A program passes the colors to `colormap`:

```cpp
--8<-- "tests/documentation/new_colormap.cpp:use"
```

## Result

![A contour plot of the peaks function in shades of beige, with a beige color bar](../img/sad-beige.svg)

## Tests

* The number of colors, for the default and for another size.
* Components from 0 to 1.
* The first and the last color.

## Pages to Update

* [Colormaps and Color Bars](../../user/appearance/colormaps-and-color-bars.md): its test file has a function `save_pictures`, which draws the strips of colors with Gnuplot and which `main` does not call. Call `save_pictures("docs/src/user/img/appearance")` in `main` for one run from the root of the repository, then remove the call. Keep the picture that has the new colormap.
* A [gallery example](new-gallery-example.md), if the colormap deserves one. This one does not.
* The reference comes from the comment. Check it with `python3 -I utils/lint/check_reference.py`.
