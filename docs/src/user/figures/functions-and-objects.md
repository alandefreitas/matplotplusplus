# Functions and Objects

You can plot by calling functions, or by calling methods on objects that you keep. Like in Matplotlib, we support two coding styles: Free-standing functions and an Object-oriented interface.

Suppose another function, `my_function`, needs the subplot where you plot, an `axes` object in the code. These two examples would generate the same plot:

=== "Free-standing functions"

    ```cpp
    --8<-- "tests/documentation/functions_and_objects.cpp:free-standing"
    ```

=== "Object-oriented interface"

    ```cpp
    --8<-- "tests/documentation/functions_and_objects.cpp:object-oriented"
    ```

Both examples draw the same line on the current subplot.

![The red line of the four points, of double width](../img/figures/functions-and-objects.svg)

The code of this guide assumes `using namespace matplot;`, and writes some names of `std` without `std::`. This is convenient here, but probably not recommendable in large projects, and surely not advisable in header files.

--8<-- "docs/src/reference/design-rationale/functions-and-objects.md:axes-needed"

## Free-Standing Functions

- We call functions to create plots on the current subplot
- The global current subplot is the current [`axes`][matplot::axes_type] object in the current figure in the [global figure registry][glossary]
- For instance, one can use `plot(y);` to create a line plot on the current subplot (or create a new one if needed).
- Also, one can use `plot(ax,y);` to create a line plot on the subplot `ax`.
- This is less verbose for small projects and quick tests.
- The library looks for existing subplots to create the plot.

## Object-Oriented Interface

- We keep handles to figures and subplots, and call methods on them
- For instance, one can use `ax->plot(y);` to plot on the subplot `ax`
- We can create the same line plot on the current subplot by `auto ax = gca(); ax->plot(y);`
- This provides better control in large projects where we need to pass these objects around
- The user manages the handles of the subplots that contain plots.

## Choice of Style

**Matplot++** can work at various levels of complexity and abstraction. Free-standing functions are a solution for users who want to create simple plots for experiments. The object-oriented interface and its handles also serve more complex applications that require more efficient interactive plots, such as the one that [changes the data of a plot](../data/plot-updates.md#data-of-an-existing-plot).

??? design "Design rationale: two coding styles"

    --8<-- "docs/src/reference/design-rationale/functions-and-objects.md:users"

    [The full design rationale](../../reference/design-rationale/functions-and-objects.md)
