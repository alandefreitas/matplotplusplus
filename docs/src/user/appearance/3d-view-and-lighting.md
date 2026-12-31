# 3D View and Lighting

A 3D plot hides part of itself. Turn it so the part that matters faces the reader, and use light to make its shape easier to see.

## View

The `view` and `rotate` functions change the camera position of three-dimensional plots. The azimuth turns the camera around the vertical axis, and the elevation raises it. Both are in degrees, and the default is -37.5 and 30. In the window, you can also turn a 3D plot with the mouse, [unless the figure has more than one subplot](../backends.md#limits-of-gnuplot).

```cpp
--8<-- "tests/documentation/3d_view_and_lighting.cpp:view"
```

```cpp
--8<-- "tests/documentation/3d_view_and_lighting.cpp:rotate"
```

The same surface after `rotate(20, 10)`:

![The surface turned 20 degrees and raised 10](../img/appearance/rotate-20-10.png)

To look straight down, as at a map:

```cpp
--8<-- "tests/documentation/3d_view_and_lighting.cpp:above"
```

The same surface with four views:

| `view(-37.5, 30)`, the default | `view(30, 45)` |
|---|---|
| ![The surface from the default view](../img/appearance/view-default.svg) | ![The surface turned and seen from higher](../img/appearance/view-30-45.svg) |
| `view(2)`, from above | `view(0, 0)`, from the side |
| ![The surface from above, as a map](../img/appearance/view-above.svg) | ![The outline of the surface from the side](../img/appearance/view-side.svg) |

## Lighting

The `lighting` setting of a surface turns the lighting on, and `primary` and `specular` change the light:

```cpp
--8<-- "tests/documentation/3d_view_and_lighting.cpp:lighting"
```

* `lighting(true)` shades each face by the direction it points to.
* `primary`, from 0 to 1, is how much of the light comes from one source instead of all around. More makes a stronger contrast between the faces.
* `specular`, from 0 to 1, is the strength of the bright highlights.

The same surface and view, where only the light changes:

| Without light | With the light above |
|---|---|
| ![The surface without light](../img/appearance/view-default.svg) | ![The surface with shaded faces and highlights](../img/appearance/light-on.svg) |

The next example shows two camera and lighting configurations for the Ackley function.

===! "Plot"

    [![example_view_6](../examples/appearance/camera/view/view_6.png)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/appearance/camera/view/view_6.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/appearance/camera/view/view_6.cpp"
    ```

## Common Mistakes

* **The light does not change.** `primary` and `specular` do nothing without `lighting(true)`.
* **The view turns too far.** `rotate` adds to the current angles, so two calls turn twice. To set the angles, use `view`.

## Functions

<div class="gallery" markdown>

- [![](../examples/appearance/camera/view/view_1.png){ loading=lazy } View](../../gallery/appearance/camera/view/index.md) `view(az, el)` `rotate(az, el)`
- [![](../examples/appearance/camera/lighting/lighting_1.png){ loading=lazy } Lighting](../../gallery/appearance/camera/lighting/index.md) `surf(x, y, z)->lighting(true)`

</div>

Next, [choose the colormap](colormaps-and-color-bars.md) of the surface, or [save the figure](../figures/figure-files.md).
