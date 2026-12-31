# Polar and 3D Coordinates

Use polar coordinates when a value depends on a direction or repeats with each turn. Use three dimensions when each point has a third value.

## Polar Plots

Use `polarplot` for a curve over angles, `polarscatter` for separate points, `polarhistogram` to count how often each direction appears, `compass` for arrows from the center, and `ezpolar` when you have a formula.

Give an angle, in radians, and a distance from the center for each point:

```cpp
--8<-- "tests/documentation/polar_and_3d_coordinates.cpp:polar"
```

![A cardioid, the curve of a distance of one plus the cosine of the angle](../img/data/polar.svg)

<div class="gallery" markdown>

- [![](../examples/polar_plots/polarplot/polarplot_1.svg){ loading=lazy } Polar Line Plot](../../gallery/polar-plots/polar-line-plot/index.md) `polarplot(theta, rho)`
- [![](../examples/polar_plots/polarscatter/polarscatter_1.svg){ loading=lazy } Polar Scatter Plot](../../gallery/polar-plots/polar-scatter-plot/index.md) `polarscatter(theta, rho)`
- [![](../examples/polar_plots/polarhistogram/polarhistogram_1.svg){ loading=lazy } Polar Histogram](../../gallery/polar-plots/polar-histogram/index.md) `polarhistogram(theta, 6)`
- [![](../examples/polar_plots/compass/compass_1.svg){ loading=lazy } Compass](../../gallery/polar-plots/compass/index.md) `compass(u, v)`
- [![](../examples/polar_plots/ezpolar/ezpolar_1.svg){ loading=lazy } Polar Function](../../gallery/polar-plots/polar-function/index.md) `ezpolar(fn)`

</div>

* By emplacing a polar plot in a subplot, the subplot moves to a polar mode, where we use the $r$ and $t$ axis instead of the $x$ and $y$ axis.
* From the backend point of view, these axes are an abstraction to the user. The data points in the $r$ and $t$ axis are drawn by converting the positions from the polar coordinates $r$ and $t$ to the Cartesian coordinates $x$ and $y$ with the relationships $x=r\cos{t}$ and $y=r\sin{t}$.
* Aside from this conversion, these plot subcategories are analogous to line plots, scatter plots, histograms, quiver plots, and line functions.

The function `polarhistogram` distributes the data into the number of bins provided as its second parameter.

[![Polar histogram with 25 bins](../examples/polar_plots/polarhistogram/polarhistogram_5.svg){ loading=lazy }](../../gallery/polar-plots/polar-histogram/pareto-samples.md)

??? note "Code of this plot"

    ```cpp title="examples/gallery/polar_plots/polarhistogram/polarhistogram_5.cpp"
    --8<-- "examples/gallery/polar_plots/polarhistogram/polarhistogram_5.cpp"
    ```

## 3D Plots

Use `plot3` for a path in space, `fplot3` when you have formulas, `scatter3` for separate points, `stem3` to show the height of each point, and `quiver3` for vectors in space.

Give three ranges, one for each axis:

```cpp
--8<-- "tests/documentation/polar_and_3d_coordinates.cpp:three-dimensions"
```

![A helix, the path of a point that turns while it rises](../img/data/plot3.svg)

To look at it from another side, [set the view](../appearance/3d-view-and-lighting.md).

<div class="gallery" markdown>

- [![](../examples/line_plot/plot3/plot3_1.svg){ loading=lazy } Line Plot 3D](../../gallery/line-plots/line-plot-3d/index.md) `plot3(x, y, z)`
- [![](../examples/line_plot/fplot3/fplot3_1.svg){ loading=lazy } Function Plot 3D](../../gallery/line-plots/function-plot-3d/index.md) `fplot3(fx, fy, fz)`
- [![](../examples/data_distribution/scatter3/scatter3_1.svg){ loading=lazy } Scatter Plot 3D](../../gallery/data-distribution/scatter-plot-3d/index.md) `scatter3(x, y, z)`
- [![](../examples/discrete_data/stem3/stem3_1.svg){ loading=lazy } Stem Plot 3D](../../gallery/discrete-data/stem-plot-3d/index.md) `stem3(z)`
- [![](../examples/vector_fields/quiver3/quiver3_1.svg){ loading=lazy } Quiver 3D](../../gallery/vector-fields/quiver-3d/index.md) `quiver3(Z, U, V, W)`

</div>

`plot3` with method chaining:

```cpp
--8<-- "tests/documentation/polar_and_3d_coordinates.cpp:plot3-chaining"
```

![The three points joined by a red line of double width](../img/data/plot3-chaining.svg)

## Surfaces

Use `surf` to see a shape with colored faces, `mesh` to see it as a wire frame, `surfc` or `meshc` to add contour lines below, `fsurf` or `fmesh` when you have a formula, and `waterfall`, `fence`, or `ribbon` to compare slices.

`surf` and `mesh` need [values on a grid](data-arguments.md#values-on-a-grid).

<div class="gallery" markdown>

- [![](../examples/surfaces/surf/surf_1.png){ loading=lazy } Surface](../../gallery/surfaces/surface/index.md) `surf(X, Y, Z)`
- [![](../examples/surfaces/surfc/surfc_1.png){ loading=lazy } Surface with Contour](../../gallery/surfaces/surface-with-contour/index.md) `surfc(X, Y, Z)`
- [![](../examples/surfaces/mesh/mesh_1.png){ loading=lazy } Mesh](../../gallery/surfaces/mesh/index.md) `mesh(X, Y, Z)`
- [![](../examples/surfaces/meshc/meshc_1.png){ loading=lazy } Mesh with Contour](../../gallery/surfaces/mesh-with-contour/index.md) `meshc(X, Y, Z)`
- [![](../examples/surfaces/meshz/meshz_1.png){ loading=lazy } Mesh with Curtain](../../gallery/surfaces/mesh-with-curtain/index.md) `meshz(X, Y, Z)`
- [![](../examples/surfaces/fsurf/fsurf_1.png){ loading=lazy } Function Surface](../../gallery/surfaces/function-surface/index.md) `fsurf(fn)`
- [![](../examples/surfaces/fmesh/fmesh_1.png){ loading=lazy } Function Mesh](../../gallery/surfaces/function-mesh/index.md) `fmesh(fn)`
- [![](../examples/surfaces/waterfall/waterfall_1.png){ loading=lazy } Waterfall](../../gallery/surfaces/waterfall/index.md) `waterfall(X, Y, Z)`
- [![](../examples/surfaces/fence/fence_1.png){ loading=lazy } Fence](../../gallery/surfaces/fence/index.md) `fence(X, Y, Z)`
- [![](../examples/surfaces/ribbon/ribbon_1.png){ loading=lazy } Ribbon](../../gallery/surfaces/ribbon/index.md) `ribbon(X, Y, Z)`

</div>

The Waterfall and Fence subcategories create surface slices for each value of $y$. The Ribbon subcategory creates surface slices for each value of $x$.

For instance, this is the Ribbon plot of the [Rastrigin function](plot-types.md#contour-plots), a test function with many peaks. To make the visualization more comfortable, we define a larger step size on the $x$ axis.

[![Ribbon plot of the Rastrigin function](../examples/surfaces/ribbon/ribbon_4.png){ loading=lazy }](../../gallery/surfaces/ribbon/rastrigin-function.md)

??? note "Code of this plot"

    ```cpp title="examples/gallery/surfaces/ribbon/ribbon_4.cpp"
    --8<-- "examples/gallery/surfaces/ribbon/ribbon_4.cpp"
    ```

Next, [style the lines](../appearance/lines-and-markers.md), or [choose a colormap](../appearance/colormaps-and-color-bars.md) for your surface.
