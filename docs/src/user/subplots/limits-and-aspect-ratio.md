# Limits and Aspect Ratio

The limits of an axis are its first and last values. By default they follow the data. Set them to zoom in, to compare plots, or to keep a plot still while its data changes.

## Limits

```cpp
--8<-- "tests/documentation/limits_and_aspect_ratio.cpp:limits"
```

![The automatic limits, tight limits and limits set with xlim and ylim](../img/subplots/limits.svg)

The middle plot uses `axis(tight)`, which ends the axes where the data ends. It needs a plot made from data points, such as `plot(x, y)`; for bars or an `fplot` of a text, use `xlim` and `ylim`:

```cpp
--8<-- "tests/documentation/limits_and_aspect_ratio.cpp:tight"
```

Use `zlim` for 3D plots, `rlim` for polar plots, and `y2lim` for the [second y axis](secondary-y-axis.md).

## All Four Limits at Once

`axis` takes `{xmin, xmax, ymin, ymax}`. Use `inf` for a side that should stay automatic:

```cpp
--8<-- "tests/documentation/limits_and_aspect_ratio.cpp:inf"
```

===! "Plot"

    [![example_axis_1](../examples/appearance/axis/axis/axis_1.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/appearance/axis/axis/axis_1.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/appearance/axis/axis/axis_1.cpp"
    ```

## Automatic Limits

Limits that you set stay when you plot again in the same subplot. `bar` and `hist` set some too, so call `xlim` after them. If new data does not show, this is the likely reason:

```cpp
--8<-- "tests/documentation/limits_and_aspect_ratio.cpp:automatic"
```

![A new line cut by the limits that were set, and the whole line after axis(automatic)](../img/subplots/automatic-limits.svg)

## Aspect Ratio

A circle looks like an ellipse when one unit of `x` is not as long as one unit of `y`. Fix it with `axis(equal)`:

```cpp
--8<-- "tests/documentation/limits_and_aspect_ratio.cpp:equal"
```

===! "Automatic"

    ![A circle drawn wider than tall](../img/subplots/axis-auto.svg)

=== "axis(equal)"

    ![The same circle, round](../img/subplots/axis-equal.svg)

`axis(equal)` changes the limits to fit the data that is in the subplot at that moment, so call it after you plot. Like `tight`, it needs data points.

To change the shape of the box, `axis(square)` makes it as wide as it is tall and keeps your limits:

```cpp
--8<-- "tests/documentation/limits_and_aspect_ratio.cpp:square"
```

The call `axis(ij)` turns the y axis upside down, as in the indices of a matrix.

## Functions

<div class="gallery" markdown>

- [![](../examples/appearance/axis/xlim/xlim_1.svg){ loading=lazy } X Limits](../../gallery/appearance/axis/x-limits/index.md) `xlim({xmin, xmax})`
- [![](../examples/appearance/axis/ylim/ylim_1.svg){ loading=lazy } Y Limits](../../gallery/appearance/axis/y-limits/index.md) `ylim({ymin, ymax})`
- [![](../examples/appearance/axis/zlim/zlim_1.png){ loading=lazy } Z Limits](../../gallery/appearance/axis/z-limits/index.md) `zlim({zmin, zmax})`
- [![](../examples/appearance/axis/axis/axis_1.svg){ loading=lazy } Adjust Axis](../../gallery/appearance/axis/adjust-axis/index.md) `axis({xmin, xmax, ymin, ymax})`

</div>
