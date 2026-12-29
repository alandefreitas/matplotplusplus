# Change a Plot After Creating It

To support a more compact syntax, the library allows method chaining on plot objects. For instance, we can create a simple line plot and modify its appearance by

=== "Object Handle"

    ```cpp
    // Using the line handle
    auto p = plot(x,y,"--gs");
    p->line_width(2);
    p->marker_size(10);
    p->marker_color("b");
    p->marker_face_color({.5,.5,.5});
    ```

=== "Method Chaining"

    ```cpp
    // Method chaining
    plot(x,y,"--gs")
      ->line_width(2)
      .marker_size(10)
      .marker_color("b")
      .marker_face_color({.5,.5,.5});
    ```

The first code snippet works because `plot` returns a `line_handle` to the object in the [`axes`][matplot::axes_type]. We can use this line [handle][glossary] to modify the line plot. Whenever we modify a property, the setter function calls [`touch`][matplot::axes_object::touch], which will [`draw`][matplot::figure_type::draw] the figure again if it is in reactive mode. The second option works because setters return a reference to `*this` rather than void.
