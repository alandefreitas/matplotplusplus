# Shapes and Boxes

Shapes mark a region of a plot, such as a safe range or a group of points.

The rectangle object can have a border curvature from $0$ to $1$.

```cpp
--8<-- "tests/documentation/shapes_and_boxes.cpp:rectangles"
```

An ellipse fits in the rectangle you give. A polygon takes its corners and a color:

```cpp
--8<-- "tests/documentation/shapes_and_boxes.cpp:others"
```

## Filled Shapes

A rectangle and an ellipse are outlines. Fill them with a color:

```cpp
--8<-- "tests/documentation/shapes_and_boxes.cpp:filled"
```

![Rectangles with three curvatures, an ellipse, a polygon and a filled rectangle](../img/annotations/shapes.svg)

===! "Plot"

    [![example_rectangle_5](../examples/annotations/rectangle/rectangle_5.png)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/annotations/rectangle/rectangle_5.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/annotations/rectangle/rectangle_5.cpp"
    ```

## Common Mistakes

* **A circle looks like an ellipse.** The `x` and `y` axes have their own scales. Call [`axis(equal)`](../subplots/limits-and-aspect-ratio.md) to use the same one.
* **A filled shape hides the data.** It is drawn over what was there before. Draw the shape first, call `hold(on)`, and then plot.

To put text in a box, use [`textbox`](text.md#text-in-a-box).

## Functions

<div class="gallery" markdown>

- [![](../examples/annotations/rectangle/rectangle_1.svg){ loading=lazy } Rectangle](../../gallery/annotations/rectangle/index.md) `rectangle(x, y, w, h)`
- [![](../examples/annotations/ellipse/ellipse_1.svg){ loading=lazy } Ellipse](../../gallery/annotations/ellipse/index.md) `ellipse(x, y, w, h)`
- [![](../examples/annotations/fill/fill_1.svg){ loading=lazy } Filled Polygon](../../gallery/annotations/filled-polygon/index.md) `polygon(x0, y0, color)`

</div>

Next, [write text on a plot](text.md), or [save the figure](../figures/figure-files.md).
