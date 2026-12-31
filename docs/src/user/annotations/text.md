# Text

Write on a plot to name a point, or to say what the reader should notice. Give the position in the units of the data:

```cpp
--8<-- "tests/documentation/text.cpp:text"
```

The annotations category is meant to create individual objects on the plot rather than representations of data sets. It also has [arrows and lines](arrows-and-lines.md) and [shapes and boxes](shapes-and-boxes.md). These subcategories depend on the object types `labels`, [`line`][matplot::line], and `vectors`. An important difference between the annotations category and other categories is that, by default, the annotations do not replace the plot that already exists in the subplot, even if the user does not call the `hold` function.

===! "Plot"

    [![example_text_3](../examples/annotations/text/text_3.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/annotations/text/text_3.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/annotations/text/text_3.cpp"
    ```

## Several Texts

```cpp
--8<-- "tests/documentation/text.cpp:several"
```

![Three texts at their own positions above a curve](../img/annotations/text-several.svg)

## Color, Size and Alignment

```cpp
--8<-- "tests/documentation/text.cpp:style"
```

![A text in red and larger than the numbers of the axes](../img/annotations/text-style.svg)

The alignment says which part of the text is at the position:

```cpp
--8<-- "tests/documentation/text.cpp:alignment"
```

![Texts aligned left, center and right of a point](../img/annotations/text-alignment.svg)

For powers, indices and several lines, see [the markup of titles and labels](../appearance/titles-and-labels.md#powers-indices-and-lines).

## Text in a Box

[`textbox`][matplot::textbox] takes the lower left corner, the width and the height of the box:

```cpp
--8<-- "tests/documentation/text.cpp:textbox"
```

![A box of the width and height that were given, with the text in the middle](../img/annotations/text-textbox.svg)

## Common Mistakes

* **The text disappears.** The next plot replaces everything in the subplot, text too. Write the text after the plot, or call `hold(on)`.
* **The plot gets small.** A text far from the data makes the axis limits larger to include it.

## Functions

<div class="gallery" markdown>

- [![](../examples/annotations/text/text_1.svg){ loading=lazy } Text](../../gallery/annotations/text/index.md) `text(x0, y0, str)`
- [![](../examples/annotations/textbox/textbox_1.svg){ loading=lazy } Textbox](../../gallery/annotations/textbox/index.md) `textbox(x, y, w, h, str)`

</div>
