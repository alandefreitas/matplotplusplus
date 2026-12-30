# Draw Arrows and Lines

An arrow points at the value you talk about. A line marks a level or connects two places.

```cpp
--8<-- "tests/documentation/arrows_and_lines.cpp:arrow"
```

Both take the start and the end, in the units of the data.

===! "Plot"

    [![example_line_1](../examples/annotations/line/line_1.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/annotations/line/line_1.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/annotations/line/line_1.cpp"
    ```

## Color, Width and Style

Both are black. Change them with the handle they return:

```cpp
--8<-- "tests/documentation/arrows_and_lines.cpp:style"
```

## Text With an Arrow

[`textarrow`][matplot::textarrow] writes a text at the start of the arrow and returns both, so you can style each one:

```cpp
--8<-- "tests/documentation/arrows_and_lines.cpp:textarrow"
```

![An arrow and a line, the same with a style, and a text with an arrow](../img/annotations/arrows-and-lines.svg)

## What Can Go Wrong

* **The arrow points the wrong way.** The head is at the second point.
* **The arrow disappears.** As with [text](text.md#what-can-go-wrong), the next plot replaces it unless you call `hold(on)`.

## Functions

<div class="gallery" markdown>

- [![](../examples/annotations/arrow/arrow_1.svg){ loading=lazy } Arrow](../../gallery/annotations/arrow/index.md) `arrow(x1, y1, x2, y2)`
- [![](../examples/annotations/line/line_1.svg){ loading=lazy } Line](../../gallery/annotations/line/index.md) `line(x1, y1, x2, y2)`
- [![](../examples/annotations/textarrow/textarrow_1.svg){ loading=lazy } Text with Arrow](../../gallery/annotations/text-with-arrow/index.md) `textarrow(x1, y1, x2, y2, str)`

</div>
