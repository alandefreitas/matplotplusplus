# Choose Functions or Objects

Like in Matplotlib, we support two coding styles: Free-standing functions and an Object-oriented interface.

Suppose another function, `my_function`, needs the axes of the plot. These two examples would generate the same plot:

=== "Free-standing functions"

    ```cpp
    --8<-- "tests/documentation/functions_or_objects.cpp:free-standing"
    ```

=== "Object-oriented interface"

    ```cpp
    --8<-- "tests/documentation/functions_or_objects.cpp:object-oriented"
    ```

The code of this guide assumes `using namespace matplot;`, and writes some names of `std` without `std::`. This is convenient here, but probably not recommendable in large projects, and surely not advisable in header files.

Note that, because the example needs the `axes` object for the function `my_function`, we also need to get a reference to the `axes` object with the free-standing functions. In that case, the free-standing functions are not less verbose than the object-oriented interface.

* Freestanding functions:
    - We call functions to create plots on the current axes
    - The global current [`axes`][matplot::axes_type] object is the current `axes` object in the current figure in the [global figure registry][glossary]
    - For instance, one can use `plot(y);` to create a line plot on the current axes (or create a new `axes` object if needed).
    - Also, one can use `plot(ax,y);` to create a line plot on the `axes` object `ax`.
    - This is less verbose for small projects and quick tests.
    - The library looks for existing axes to create the plot.

* Object-oriented interface:
    - We explicitly create figures and call methods on them
    - For instance, one can use `ax->plot(y);` to plot on the `axes` object `ax`
    - We can create the same line plot on the current axes by `auto ax = gca(); ax->plot(y);`
    - This is less verbose and provides better control in large projects where we need to pass these objects around
    - The user manages axes handles containing plots.

??? design "Design rationale: two coding styles"

    --8<-- "docs/src/reference/design-rationale/functions-and-objects.md:users"

    [The full design rationale](../../reference/design-rationale/functions-and-objects.md)
