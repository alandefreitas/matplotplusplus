# New Plot Type

You track the money in an account. Some months it grows, and some months it shrinks. You want one chart with every step, and the library does not have it.

This page starts with the plots the library has. Then it writes a small class for the part they cannot do.

## Existing Objects

Look at the list of [plot objects](../concepts/architecture.md#plot-objects) first. Many new plots are one of them with other settings, and need no new class. For example, a lollipop plot is a stem plot with round markers:

```cpp
--8<-- "tests/documentation/new_plot_type.cpp:lollipop"
```

## A Combination in a Function

The chart of the account is a bridge chart. Each bar starts at the end of the bar before it. The first try uses only the library: `std::partial_sum` adds up the changes, and `bar` draws the totals:

```cpp
--8<-- "tests/documentation/new_plot_type.cpp:combine"
```

![Bars from zero](../img/bridge-bars.svg)

## The Limit

The picture shows the total of each month, but not the change. The reason is that `bar` starts every bar at zero.

The `rectangle` function can draw a bar at any height. Then each bar is an object of its own. A new color means a change to every object, and new data means all of them again.

## A Class of Its Own

Write a class when the plot has to prepare its own data. Networks, contours and histograms are classes for this reason. The class of the bridge chart computes the two ends of each bar, and the user has one object for the whole chart:

```cpp
--8<-- "tests/documentation/new_plot_type.cpp:class"
```

| Part | Work |
| --- | --- |
| The constructor | Turns the changes into the bottom and the top of each bar |
| `rise_color`, `fall_color` | Change the color of one direction, and redraw the figure with `touch` |
| `plot_string` | The gnuplot command that draws the bars |
| `data_string` | The data of that command |
| `xmin` to `ymax` | The range of the chart, with zero always in it |
| `requires_colormap` | False, because the chart brings its own colors |

The library has a three-dimensional `waterfall` for surfaces, so the class takes the name `bridge_chart`.

## The New Plot Type

[`emplace_object`](../concepts/architecture.md#adding-an-object-to-the-axes) adds the chart to the subplot. Without limits, Gnuplot picks the range of the axes from the data. The program sets them from the range of the chart, with a little room at the top:

```cpp
--8<-- "tests/documentation/new_plot_type.cpp:use"
```

![A bridge chart](../img/bridge.svg)

The data is the same as in the first picture. Now each bar shows one change: blue for a rise, and orange for a fall.

## The Change to Send

| File | Content |
| --- | --- |
| `include/matplot/axes_objects/bridge_chart.h` | The class, with `MATPLOT_EXPORTS` and a comment for each public function |
| `src/matplot/axes_objects/bridge_chart.cpp` | The body of every function |
| `include/matplot/core/axes_type.h` and `src/matplot/core/axes_type.cpp` | The member of the axes that creates the chart, next to `bar` and `boxplot` |
| `include/matplot/freestanding/plot.h` | The free function that calls that member |
| `include/matplot/matplot.h` | The include of the header |
| `tests/axes_objects/bridge_chart.cpp` and `tests/axes_objects/CMakeLists.txt` | The test of the object, and its target |
| `examples/gallery`, `docs/src/gallery` and `docs/mkdocs.yml` | The example, its page and the menu line, as in [New Gallery Example](new-gallery-example.md) |

## Functions to Override

| The class should | Functions to override, in `axes_object.h` |
|---|---|
| Draw itself | `plot_string`, which every class has to override, with `data_string` for its data. `run_draw_commands` for backends that do not use gnuplot commands |
| Return its range in each axis. `xlim()` and `ylim()` report it while the limits are automatic | `xmin`, `xmax`, `ymin`, `ymax`, `zmin`, `zmax` |
| Say which coordinates it uses: two-dimensional, three-dimensional, or polar | `axes_category` |
| Consume labels from the `legend` object | `legend_string` |
| Return a tag that other functions can look for | `tag` |
| Optionally, change the gnuplot settings around its plot command | `set_variables_string`, `unset_variables_string` |
| Optionally, say that the axes needs no colormap | `requires_colormap`, true by default |

The signatures of these functions can change between versions of the library.

## Next Pages

| Goal | Page |
| --- | --- |
| Put the class in the repository and send it | [Developer Workflow](../developer-workflow.md) |
| Find the file of each part | [Codebase Layout](../codebase-layout.md) |
| Change how the figures reach the screen | [New Backend](new-backend.md) |
