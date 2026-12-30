# Add a Plot Type

There are two options for creating new plot styles: combining the existing plot styles, or creating a class that inherits from [`axes_object`][matplot::axes_object].

## Combine the Existing Objects

This is probably enough for most cases, because there are already many [primitives](../concepts/architecture.md#plot-objects) that can form new plot types. In fact, most plot types are combinations of `axes_object` subclasses rather than different primitives.

## Write a New Class

Creating a new class that inherits from `axes_object` is only necessary if we are working on a new plot category that needs to manage its own pre-processed data, like networks, contours, and histograms. Note that, if it were not for the algorithms involved in these types of plots, we could comfortably replace networks, contours, and histograms with a combination of scatter plots, line plots, filled polygons, and bar plots.

To create a new class inheriting from `axes_object`, you need to override several virtual functions. Although the exact function types might slightly change between library versions, these functions should:

| The class should | Functions to override, in `axes_object.h` |
|---|---|
| Return the object boundaries in each axis, so that the axes knows how to adjust the automatic axis objects | `xmin`, `xmax`, `ymin`, `ymax`, `zmin`, `zmax` |
| Say which coordinates it uses: two-dimensional, three-dimensional, or polar | `axes_category` |
| Consume labels from the `legend` object | `legend_string` |
| Return an optional tag that describes the plot category | `tag` |
| Draw itself | `plot_string`, which every class has to override, with `data_string` for its data. `run_draw_commands` for backends that do not use gnuplot commands |
| Optionally, change the gnuplot settings around its plot command | `set_variables_string`, `unset_variables_string` |
| Optionally, say that it needs no colormap | `requires_colormap`, true by default |

The object is then added to the axes with [`emplace_object`](../concepts/architecture.md#adding-an-object-to-the-axes).
