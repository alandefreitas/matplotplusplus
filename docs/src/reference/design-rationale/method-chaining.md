# Method Chaining

## Two Ways to Change a Plot

To support a more compact syntax, the library allows method chaining on plot objects. The other way to adjust plot properties is to keep the smart pointer to the object and call one setter at a time.

=== "Object Handle"

    ```cpp
    --8<-- "tests/documentation/change_a_plot.cpp:object-handle"
    ```

=== "Method Chaining"

    ```cpp
    --8<-- "tests/documentation/change_a_plot.cpp:method-chaining"
    ```

The first code snippet works because `plot` returns a `line_handle` to the object in the [`axes`][matplot::axes_type]. Whenever we modify a property, the setter function calls [`touch`][matplot::axes_object::touch], which will [`draw`][matplot::figure_type::draw] the figure again if it is in reactive mode. The second option works because setters return a reference to `*this` rather than void.

## For contributors

<!-- --8<-- [start:contributors] -->
A public setter of a plot object returns a reference to the object, so calls can be chained. The exceptions are `display_name`, `parent` and `tag`, which every plot object gets from `axes_object`, and the setters of `axes_type`, `figure_type`, `legend` and `line_spec`: all of these return `void`.

**Checked by:** review.
<!-- --8<-- [end:contributors] -->

## For users

<!-- --8<-- [start:users] -->
Plot objects allow method chaining, a more compact syntax to modify a plot. The handle that a plot function returns can also be kept, to call one setter at a time.
<!-- --8<-- [end:users] -->
