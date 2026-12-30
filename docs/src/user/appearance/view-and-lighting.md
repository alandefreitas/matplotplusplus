# 3D View and Lighting

The `view` and `rotate` functions change the camera position of three-dimensional plots. The `lighting` setting of a surface turns the lighting on, and `primary` and `specular` change the light. The next example shows two camera and lighting configurations for the Ackley function.

===! "Plot"

    [![example_view_6](../examples/appearance/camera/view/view_6.png)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/appearance/camera/view/view_6.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/appearance/camera/view/view_6.cpp"
    ```

## Functions

<div class="gallery" markdown>

- [![](../examples/appearance/camera/view/view_1.png){ loading=lazy } View](../../gallery/appearance/camera/view/index.md) `view(az, el)` `rotate(az, el)`
- [![](../examples/appearance/camera/lighting/lighting_1.png){ loading=lazy } Lighting](../../gallery/appearance/camera/lighting/index.md) `surf(x, y, z)->lighting(true)`

</div>
