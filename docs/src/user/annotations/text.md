# Text

===! "Plot"

    [![example_text_3](../examples/annotations/text/text_3.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/annotations/text/text_3.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/annotations/text/text_3.cpp"
    ```

## Functions

<div class="gallery" markdown>

- [![](../examples/annotations/text/text_1.svg){ loading=lazy } Text](../../gallery/annotations/text/index.md) `text(x0, y0, str)`
- [![](../examples/annotations/textbox/textbox_1.svg){ loading=lazy } Textbox](../../gallery/annotations/textbox/index.md) `textbox(x, y, w, h, str)`

</div>

The annotations category is meant to create individual objects on the plot rather than representations of data sets. It also has [arrows and lines](arrows-and-lines.md) and [shapes and boxes](shapes.md). These subcategories depend on the object types `labels`, [`line`][matplot::line], and `vectors`. An important difference between the annotations category and other categories is that, by default, the annotations do not replace the plot that already exists in the [`axes`][matplot::axes_type] object, even if the user does not call the `hold` function.
