# Legends

A legend says which line is which when there is more than one plot in the same subplot.

## Plot Names

Give the names in the order of the plots:

```cpp
--8<-- "tests/documentation/legends.cpp:names"
```

`::matplot::legend` is the full name of the function, which also works where another `legend` is visible.

To give a name to chosen plots, pass their handles. The other objects in the subplot are listed as `data1`, `data2`, and so on:

```cpp
--8<-- "tests/documentation/legends.cpp:chosen"
```

===! "Plot"

    [![example_legend_4](../examples/appearance/labels/legend/legend_4.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/appearance/labels/legend/legend_4.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/appearance/labels/legend/legend_4.cpp"
    ```

## Labels and Display Names

If the subplot has a [legend][glossary] object, it stores labels for the data in the subplot and manages the presentation of the box with these labels. The `legend` function creates such an object in the current subplot. It returns a `legend_handle` we can use to set its appearance.

The plot objects can get their labels from the `legend` object or from their [`display_name`][matplot::axes_object::display_name]. For instance, given a set of line plots, we can combine both strategies:

```cpp
--8<-- "examples/gallery/appearance/labels/legend/legend_9.cpp"
```

![A legend with three labels](../img/legend.svg)

In this example, `plot` receives four lines as input and returns a list of line handles. We use the `legend` function to give a label to the first two lines, which have no display name. The third line has its label defined with `display_name`. The fourth line has no legend.

## Position and Layout

Move the legend when it covers the data, or spread it over several columns:

```cpp
--8<-- "tests/documentation/legends.cpp:layout"
```

![The default legend, and a legend at the bottom with three columns and no box](../img/appearance/legend-layout.svg)

To place it next to the plot, which gets narrower:

```cpp
--8<-- "tests/documentation/legends.cpp:outside"
```

![A legend at the right of the plot, out of the axes](../img/appearance/legend-outside.svg)

To hide it:

```cpp
--8<-- "tests/documentation/legends.cpp:hide"
```

## Common Mistakes

* **A name is on the wrong line.** Every object in the subplot takes the next name, also a [shape or an arrow](../annotations/shapes-and-boxes.md). Add them after the plots you name.
* **A new plot keeps the old names.** A legend belongs to the subplot. Call `legend` again after you replace a plot.

## Functions

<div class="gallery" markdown>

- [![](../examples/appearance/labels/legend/legend_1.svg){ loading=lazy } Legend](../../gallery/appearance/labels/legend/index.md) `legend({str1, str2, str3})`

</div>
