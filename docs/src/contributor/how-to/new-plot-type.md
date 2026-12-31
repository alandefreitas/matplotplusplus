# New Plot Type

`pizza_chart` is a pie chart in which the percentage of each slice is its number of pepperoni pieces. Nobody asked for this feature. The files are real.

Before a new class, look at the [plot objects](../concepts/architecture.md#plot-objects). Many new plots are one of them with other settings. A lollipop plot is a stem plot with round markers:

```cpp
--8<-- "tests/documentation/new_plot_type.cpp:lollipop"
```

A function can also combine existing plots. A class is for a plot that prepares its own data, such as this one, networks, contours and histograms.

## Files

| Step | File | Change |
| --- | --- | --- |
| 1 | `include/matplot/axes_objects/pizza_chart.h` | The class, with `MATPLOT_EXPORTS` and a comment for each public function |
| 2 | `src/matplot/axes_objects/pizza_chart.cpp` | The bodies. CMake finds the file by itself |
| 3 | `include/matplot/util/handle_types.h` | The forward declaration of the class, and `pizza_chart_handle` |
| 4 | `include/matplot/core/axes_type.h`, `src/matplot/core/axes_type.cpp` | A member `pizza` of the axes, next to `pie`, with the include of the header |
| 5 | `include/matplot/freestanding/plot.h` | The free function that calls the member |
| 6 | `include/matplot/matplot.h` | The include of the header |

## Code

The class inherits from [`axes_object`][matplot::axes_object] and overrides these functions:

```cpp
--8<-- "tests/documentation/new_plot_type.cpp:class"
```

| The class should | Functions to override, in `axes_object.h` |
| --- | --- |
| Draw itself | `plot_string`, which every class has to override, with `data_string` for its data. `run_draw_commands` for backends that do not use Gnuplot commands |
| Return its range in each axis, which `xlim()` and `ylim()` report while the limits are automatic | `xmin`, `xmax`, `ymin`, `ymax`, `zmin`, `zmax` |
| Say the coordinates it uses: two-dimensional, three-dimensional, or polar | `axes_category` |
| Consume labels from the `legend` object | `legend_string` |
| Return a tag that other functions can look for | `tag` |
| Change Gnuplot settings around its plot command | `set_variables_string`, `unset_variables_string` |
| Need no colormap | `requires_colormap`, true by default |

The signatures of these functions can change between versions of the library.

`plot_string` names one Gnuplot element for each part of the drawing, and `data_string` writes their data in the same order:

```cpp
--8<-- "tests/documentation/new_plot_type.cpp:plot"
```

Text of the user goes through `escape`, from `matplot/util/common.h`: a quote or a line break would end the command.

The member of step 4 creates the object and adds it with [`emplace_object`](../concepts/architecture.md#adding-an-object-to-the-axes). Here the same lines are in a program, with equal limits and no visible axes:

```cpp
--8<-- "tests/documentation/new_plot_type.cpp:use"
```

Gnuplot does not read `xmin` and the others: without limits, it takes the range from the data. So the member sets the limits from the range of the chart.

## Result

![A pizza with four slices and one hundred pieces of pepperoni](../img/pizza-chart.svg)

## Tests

* A test in `tests/axes_objects`, with its target, as in [Bug Fix](bug-fix.md#code).
* The data: here, 100 pieces for any values with a positive sum.
* Empty data, as in `tests/axes_objects/empty_data.cpp`.
* Fewer names than values: a slice with no name has an empty label.
* The commands of a figure with the `recorder` of `tests/core/recorder.h`, which needs no Gnuplot.

## Pages to Update

* A [gallery example](new-gallery-example.md), with its page and menu line.
* The list of plots in [Plot Types](../../user/data/plot-types.md).
* The class diagram in [Architecture](../concepts/architecture.md#plot-objects).
* The reference comes from the comments of the headers.
