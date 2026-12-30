# Any Range as Data

## Templates for Many Types

Our interface employs templates to enable the functions to operate on a range of data types and data structures. In most functions, any range of elements convertible to `double` works, and so do ranges of ranges.

Unfortunately, because of how templated functions work, one exception is initializer lists. Initializer lists only work for functions that are explicitly defined for them.

## For contributors

<!-- --8<-- [start:contributors] -->
A plot function does its work in the overload that takes `std::vector<double>`, or a vector of them. A template that takes other ranges only converts the data, with `to_vector_1d` or `to_vector_2d`, and calls that overload, so the work is written once. The exceptions are the templates of `imshow`, which convert each channel with `detail::to_image_channel`, and the edges of `graph`, which become pairs of vertex indices.

**Checked by:** review.
<!-- --8<-- [end:contributors] -->

## For users

<!-- --8<-- [start:users] -->
Most plotting functions work on any range of elements convertible to `double`. Most `axes_object` subclasses use `vector<double>` or `vector<vector<double>>` to store their data. For convenience, the `common.h` header file includes the aliases `vector_1d` and `vector_2d` to these data types.
<!-- --8<-- [end:users] -->
