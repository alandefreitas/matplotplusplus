# Data Arguments

A plot function takes your values and draws them. You can pass the containers your program already has, with no conversion.

## Values

Most plotting functions work on any range of elements convertible to `double`. For instance, you can create a line plot from a set of elements by

```cpp
--8<-- "tests/documentation/data_arguments.cpp:range"
```

Any object that works in a range-based `for` is a range: containers, C arrays, `std::span`, and the views of C++20. The plot copies the values, so your data can change or go away after the call.

With only one range, the values go on the `y` axis, and `x` is 1, 2, 3, and so on. To choose the `x` values, pass two ranges:

```cpp
--8<-- "tests/documentation/data_arguments.cpp:x-and-y"
```

![A line of five values numbered 1 to 5, beside the same kind of line on the x values that were given](../img/data/values.svg)

## Several Lines

These conversions also work on ranges of ranges:

```cpp
--8<-- "tests/documentation/data_arguments.cpp:range-of-ranges"
```

![Two lines, one for each of the two ranges, in the colors of the palette](../img/data/several-lines.svg)

Each inner range is one line. A matrix, such as a `std::vector<std::vector<double>>`, draws one line for each row.

## Data Generation

The library has a few functions to create the values to plot:

| Function | Gives |
|---|---|
| [`linspace(a, b, n)`][matplot::linspace] | `n` values from `a` to `b`, 100 if you leave `n` out |
| [`logspace(a, b, n)`][matplot::logspace] | `n` values from 10<sup>`a`</sup> to 10<sup>`b`</sup> |
| [`iota(a, b)`][matplot::iota] | `a`, `a + 1`, and so on up to `b` |
| [`iota(a, step, b)`][matplot::iota] | The same, with another step |
| [`transform(x, fn)`][matplot::transform] | `fn` of each value of `x` |
| [`meshgrid(x, y)`][matplot::meshgrid] | All the pairs of a value of `x` and a value of `y` |

```cpp
--8<-- "tests/documentation/data_arguments.cpp:make-data"
```

## Common Utilities

The headers `common.h` and `colors.h` have more small functions, which the examples use. They are not a library of utilities, and most of the numeric ones only work on `std::vector<double>`.

* **Vectors and strings:** `linspace`, `iota`, `transform`, `num2str`
* **Colors:** `to_array`, from a name to alpha, red, green, and blue
* **Polar coordinates:** `pol2cart`, `vector_radians`, `vector_magnitude`
* **Files:** `fileread`, from a file to a string
* **Gradients:** `gradient`
* **Images:** `imread`, `imwrite`, `rgb2gray`
* **Random numbers:** `rand`, `randn`, `randi`

## Functions Instead of Data

If your data comes from a formula, pass the function itself. The library chooses the points:

```cpp
--8<-- "tests/documentation/data_arguments.cpp:functions"
```

![A sine from a formula, beside the surface of a formula of two variables](../img/data/functions.png)

## Values on a Grid

Surfaces and contours need one value for each point of a grid. `meshgrid` makes two matrices with the `x` and the `y` of each point, and `transform` calculates the values:

```cpp
--8<-- "tests/documentation/data_arguments.cpp:grid"
```

![A saddle, the product of the two values of each point of the grid](../img/data/grid.png)

## Missing Values

Use `NaN` for a value you do not have. A line has a gap there, so it does not suggest a value that was never measured:

```cpp
--8<-- "tests/documentation/data_arguments.cpp:missing"
```

![A line with a gap at the third value](../img/data/missing-values.svg)

The same happens with infinite values. A bar plot leaves the place of the bar empty, a scatter plot skips the point, and a surface has a hole.

## Common Mistakes

* **A list of text or ticks does not compile.** Names, labels, ticks and colormaps are not plot data, so they need a `std::vector`. For instance, `legend` takes a `std::vector<std::string>`, not a `std::list`.
* **A braced list does not compile.** Initializer lists only work for functions that are explicitly defined for them. `plot({1, 3, 2})` works, but `bar({1, 3, 2})` does not: put the values in a `std::vector` first.
* **Points are missing.** If `x` and `y` have different sizes, `plot` leaves the extra values out, with no error.

??? design "Design rationale: any range as data"

    --8<-- "docs/src/reference/design-rationale/any-range-as-data.md:users"

    [The full design rationale](../../reference/design-rationale/any-range-as-data.md)

Next, [change a plot after creating it](plot-updates.md), or [pick a plot for your data](plot-types.md).
