# Pass Data to Plot Functions

The plotting functions work on any range of elements convertible to `double`. For instance, we can create a line plot from a set of elements by

```cpp
--8<-- "tests/documentation/pass_data.cpp:range"
```

Any object that has the functions [`begin`][std::begin] and [`end`][std::end] are considered iterable ranges. Most `axes object` subclasses use `vector<double>` or `vector<vector<double>>` to store their data. For convenience, the `common.h` header file includes the aliases `vector_1d` and `vector_2d` to these data types.

These conversions also work on ranges of ranges:

```cpp
--8<-- "tests/documentation/pass_data.cpp:range-of-ranges"
```

Unfortunately, because of how templated functions work, one exception is initializer lists. Initializer lists only work for functions that are explicitly defined for them.
