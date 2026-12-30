# Set Up the Figure Window

The central object in Matplot++ is a [figure][glossary], which describes a window or image on which we can plot one or more [axes][glossary] objects.

===! "Plot"

    [![example_figure_2](../examples/appearance/figure/figure_2.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/appearance/figure/figure_2.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/appearance/figure/figure_2.cpp"
    ```

## Functions

<div class="gallery" markdown>

- [![](../examples/appearance/figure/figure_1.svg){ loading=lazy } Figure Object](../../gallery/appearance/figure-object/index.md) `figure()`

</div>

## Several Figures

You can create multiple figures in the same process. If they are all interactive figures, this opens multiple windows in the same process. All new figures go to a global [figure registry][glossary] of figure handles.

If you call a plotting command, it uses the current figure in the registry. The free-standing function [`gcf()`][matplot::gcf] returns a handle to the current figure. If there is no current figure, `gcf()` adds a new figure to the registry and returns its handle. The free-standing functions that create plots rely on `gcf()`, so the registry creates a figure for your first plot command. This lets you use the library to stream your data without thinking about figures.

Unless you need to control these objects directly, generating and maintaining the figure of a plot is transparent. A data scientist running a short experiment would probably just call a single command to stream their data to whatever plot category seems more suitable.
