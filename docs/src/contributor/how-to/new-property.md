# New Property

`cups_of_coffee(n)` is a property of a line: the line trembles more with each cup. Nobody asked for this feature. The files are real.

## Files

| Step | File | Change |
| --- | --- | --- |
| 1 | `include/matplot/axes_objects/line.h` | The getter, the setter and the member of class `line`, with their comments |
| 2 | `src/matplot/axes_objects/line.cpp` | The bodies |
| 3 | The same file, `data_string` | The effect on the Gnuplot backend |
| 4 | The same file, `run_draw_commands` | The effect on the other backends |
| 5 | The same file, `ymin` and `ymax` | A range wide enough for the tremble: the axes place the ticks before the line moves. The example leaves this step out |

A property of the stroke, such as a color or a width, goes in `line_spec` instead, in `include/matplot/core/line_spec.h` and its source file.

## Code

The example is a class that inherits from `line`, so it compiles without a change to the library. In the library, the getter, the setter, `tremble` and the member go in `line` itself. Its `data_string` and `run_draw_commands` have no base function to call, so their present bodies read a trembling copy instead of `y_data_`. The classes `error_bar`, `filled_area` and `string_function` write their own `data_string`, and need the same change.

```cpp
--8<-- "tests/documentation/coffee_line.h:class"
```

Two rules hold for every setter:

* **Redraw**: it calls `touch`, never `draw`. See [Reactive Figures](../../reference/design-rationale/reactive-figures.md).
* **Chaining**: it returns `*this`. See [Method Chaining](../../reference/design-rationale/method-chaining.md).

The tremble changes a copy of the values. The data of the user stays as it was:

```cpp
--8<-- "tests/documentation/coffee_line.h:tremble"
```

A program then sets the property as any other:

```cpp
--8<-- "tests/documentation/new_property.cpp:use"
```

## Result

![Three lines: a smooth one with 0 cups, a nervous one with 3 cups, and a very nervous one with 9 cups](../img/coffee.svg)

## Tests

* The commands and vertices of plot objects, in `tests/axes_objects`, such as `plot_commands.cpp` and `line_vertices.cpp`.
* The default value, which leaves old figures as they were. [Bug Fix](bug-fix.md) has the story of this one.
* A getter that returns the value of the setter.

## Pages to Update

* [Lines and Markers](../../user/appearance/lines-and-markers.md), with a snippet and a picture.
* The reference comes from the comments. Check them with `python3 -I utils/lint/check_reference.py`.
