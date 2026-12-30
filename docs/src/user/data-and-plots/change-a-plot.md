# Change a Plot After Creating It

To support a more compact syntax, the library allows method chaining on plot objects. For instance, we can create a simple line plot and modify its appearance by

=== "Object Handle"

    ```cpp
    --8<-- "tests/documentation/change_a_plot.cpp:object-handle"
    ```

=== "Method Chaining"

    ```cpp
    --8<-- "tests/documentation/change_a_plot.cpp:method-chaining"
    ```

`plot` returns a `line_handle` to the object in the [`axes`][matplot::axes_type]. We can use this line [handle][glossary] to modify the line plot.

To change the data of a plot in a loop, see [Update a Plot Instead of Creating It Again](../common-scenarios/update-a-plot.md).

??? design "Design rationale: method chaining"

    --8<-- "docs/src/reference/design-rationale/method-chaining.md:users"

    [The full design rationale](../../reference/design-rationale/method-chaining.md)
