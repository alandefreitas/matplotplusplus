# Reactive Figures

A figure in Matplot++ can draw on each change, or only when asked.

## Two Styles of Plotting

If we combine interactive figures with free-standing functions, we have a "Matlab-like style" for plots. This is a coding pattern where the figure registry works as a stream for plots. The problem with this coding style is that the user might unnecessarily create useless intermediary plots.

The combination of the object-oriented coding style and quiet mode is the "OO-Matplotlib-like style" for plots.

We generally use free-standing functions with reactive mode and the object-oriented interface with quiet mode.

## How a Change Reaches the Screen

Figures in reactive mode are updated through the [`touch`][matplot::axes_object::touch] function, that gets called on any child object when it changes its appearance. The function calls `draw` only if the figure is in reactive mode. It is meant to be used internally by child objects.

## For contributors

<!-- --8<-- [start:contributors] -->
In a setter that changes how the figure looks, change the member and then call `touch`, not `draw`. Only `touch` decides whether to draw, from the mode of the figure. A few functions do it their own way: `title`, `view`, `azimuth` and `elevation` of the axes check the mode themselves, to send only what changed, and `figure_type::children`, `figure_type::backend` and `figure_type::tiledlayout` do not redraw. A function that makes many changes can put the figure in quiet mode, restore the previous mode at the end, and then draw once if the figure was reactive.

**Checked by:** review.
<!-- --8<-- [end:contributors] -->

## For users

<!-- --8<-- [start:users] -->
Figures have two modes. [Reactive mode][glossary] is an interactive mode in which figures are updated as soon as we adjust their properties. In [quiet mode][glossary], the user explicitly decides when the plot is shown or updated, with [`draw()`][matplot::figure_type::draw] or [`show()`][matplot::figure_type::show]. This is beneficial to applications that cannot waste computational resources on intermediary figures that might not be valuable to the application.
<!-- --8<-- [end:users] -->
