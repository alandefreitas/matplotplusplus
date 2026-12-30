# Legend

===! "Plot"

    [![example_legend_4](../examples/appearance/labels/legend/legend_4.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/appearance/labels/legend/legend_4.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/appearance/labels/legend/legend_4.cpp"
    ```

## Functions

<div class="gallery" markdown>

- [![](../examples/appearance/labels/legend/legend_1.svg){ loading=lazy } Legend](../../gallery/appearance/labels/legend/index.md) `legend({str1, str2, str3})`

</div>

## Labels and Display Names

If the axes object has a [legend][glossary] object, it stores labels for the data in the axes and manages the presentation of the box with these labels. The `legend` function creates such an object in the current axes. It returns a `legend_handle` we can use to set its appearance.

The plot objects can get their labels from the `legend` object or from their [`display_name`][matplot::axes_object::display_name]. For instance, given a set of line plots, we can combine both strategies:

```cpp
--8<-- "examples/gallery/appearance/labels/legend/legend_9.cpp"
```

![A legend with three labels](../img/legend.svg)

In this example, `plot` receives four lines as input and returns a list of line handles. We use the `legend` function to give a label to the first two lines, which have no display name. The third line has its label defined with `display_name`. The fourth line has no legend.
