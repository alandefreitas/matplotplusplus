# Pass Data to Plot Functions

Most plotting functions work on any range of elements convertible to `double`. For instance, we can create a line plot from a set of elements by

```cpp
--8<-- "tests/documentation/pass_data.cpp:range"
```

Any object that has the functions [`begin`][std::begin] and [`end`][std::end] are considered iterable ranges.

These conversions also work on ranges of ranges:

```cpp
--8<-- "tests/documentation/pass_data.cpp:range-of-ranges"
```

One exception is initializer lists. Initializer lists only work for functions that are explicitly defined for them.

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
