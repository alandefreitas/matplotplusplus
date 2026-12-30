# Style Lines and Markers

===! "Plot"

    [![example_line_spec_1](../examples/appearance/line_spec/line_spec_1.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/appearance/line_spec/line_spec_1.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/appearance/line_spec/line_spec_1.cpp"
    ```

## Functions

<div class="gallery" markdown>

- [![](../examples/appearance/line_spec/line_spec_1.svg){ loading=lazy } Line Specs](../../gallery/appearance/line-specs/index.md) `fplot(fn, spec_str)`

</div>

## Other Appearance Settings

All objects have numerous methods to control their appearance. This control is fundamental for high-quality publication images.

* The `axes` object has functions to control the [labels](titles-and-labels.md) for each axis, the subplot title, and the [legends](legend.md) for child objects.
* Each [`axis`][matplot::axis_type] object has functions to control its [limits](../axes-and-subplots/limits.md), manually adjust the [axis ticks](../axes-and-subplots/ticks-and-grid.md), define labels for manual ticks, and label formats for automatic ticks.
* There are various functions that allow and facilitate multiplots in a figure. The `hold` and [`use_y2`](../axes-and-subplots/second-y-axis.md) functions allow [multiple plots](../axes-and-subplots/several-plots.md) on the same `axes` object. The `subplot` and `nexttile` functions allow a [layout](../axes-and-subplots/subplots.md) with many `axes` objects on the same `figure`. Another option is to create extra `figure` objects, which would open more plot windows.
* [Colors](colors.md), [colormaps](colormaps.md), and the [camera and lighting](view-and-lighting.md) of 3D plots have their own pages.
