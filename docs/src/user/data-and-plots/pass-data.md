# Pass Data to Plot Functions

A plot function takes your values and draws them. You can pass the containers your program already has, with no conversion.

## Values

Most plotting functions work on any range of elements convertible to `double`. For instance, you can create a line plot from a set of elements by

```cpp
--8<-- "tests/documentation/pass_data.cpp:range"
```

Any object that has the functions [`begin`][std::begin] and [`end`][std::end] are considered iterable ranges.

With only one range, the values go on the `y` axis, and `x` is 1, 2, 3, and so on. To choose the `x` values, pass two ranges:

```cpp
--8<-- "tests/documentation/pass_data.cpp:x-and-y"
```

## Several Lines

These conversions also work on ranges of ranges:

```cpp
--8<-- "tests/documentation/pass_data.cpp:range-of-ranges"
```

Each inner range is one line. A matrix, such as a `std::vector<std::vector<double>>`, draws one line for each row.

## Make Data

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
--8<-- "tests/documentation/pass_data.cpp:make-data"
```

## Functions Instead of Data

If your data comes from a formula, pass the function itself. The library chooses the points:

```cpp
--8<-- "tests/documentation/pass_data.cpp:functions"
```

## Values on a Grid

Surfaces and contours need one value for each point of a grid. `meshgrid` makes two matrices with the `x` and the `y` of each point, and `transform` calculates the values:

```cpp
--8<-- "tests/documentation/pass_data.cpp:grid"
```

## Missing Values

Use `NaN` for a value you do not have. A line has a gap there, so it does not suggest a value that was never measured:

```cpp
--8<-- "tests/documentation/pass_data.cpp:missing"
```

![A line with a gap at the third value](../img/data-and-plots/missing-values.svg)

The same happens with infinite values. A bar plot leaves the place of the bar empty, a scatter plot skips the point, and a surface has a hole.

## What Can Go Wrong

* **A C array does not compile.** `int y[] = {1, 4, 9};` has no `begin` function. Use a `std::array` or a `std::vector`.
* **A braced list does not compile.** Initializer lists only work for functions that are explicitly defined for them. `plot({1, 3, 2})` works, but `bar({1, 3, 2})` does not: put the values in a `std::vector` first.
* **Points are missing.** If `x` and `y` have different sizes, `plot` leaves the extra values out, with no error.

??? design "Design rationale: any range as data"

    --8<-- "docs/src/reference/design-rationale/any-range-as-data.md:users"

    [The full design rationale](../../reference/design-rationale/any-range-as-data.md)

## Common Utilities

The headers `common.h` and `colors.h` include a number of utilities we use in our examples. These include naive functions to:

* generate and manipulate vectors and strings;
* handle RGBA color arrays;
* convert points to and from polar coordinates;
* read files to strings;
* write strings to files;
* calculate gradients;
* read, write, and manipulate images;
* and generate vectors with random numbers.

Although some of these functions might be helpful, most functions only operate on `std::vector<double>` and they are not intended to be a library of utilities. The sole purpose of these algorithms is to simplify the examples.

Next, [change a plot after creating it](change-a-plot.md), or [pick a plot for your data](pick-a-plot.md).
