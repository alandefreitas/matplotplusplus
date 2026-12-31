# A Native C++ Library

Matplot++ is a native C++ library for data visualization, not a binding to a plotting library of another language.

## Alternatives to a Native Library

C++ is [well suited to scientific computing](../research/cpp-for-scientific-computing.md), so programmers need accessible data visualization in C++ itself. The [other ways to plot in C++](../research/plotting-alternatives.md) do not attend to the [design goals](design-goals.md) we expect from scientific libraries. Each one falls short:

- [Bindings](../research/plotting-alternatives.md#bindings) might need large extra dependencies, and are restricted by the features of the original library.
- [Exporting data](../research/plotting-alternatives.md#exporting-data) to another tool is unproductive in development cost, and by hand it is not interactive.
- [Plotting widgets](../research/plotting-alternatives.md#plotting-widgets) need a GUI library, and are usually not meant for publication quality.
- [Gnuplot pipes](../research/plotting-alternatives.md#gnuplot-pipes) make users write code in another language to create a plot.

## Matplotlib and Matlab

Although the internal structure of **Matplot++** is not the same as Matplotlib or the Matlab graphics functions, all interfaces are very similar. The comparable function names are mostly intended as a convenience to the transitioning user who is not concerned about specific internal details of the library.

We cover almost all plot categories that exist in Matplotlib and Matlab. **Matplot++** has neither the intention nor the capacity to compete in the domain of the [Matlab toolboxes](../research/plotting-libraries.md#networks-and-toolboxes).

## For contributors

<!-- --8<-- [start:contributors] -->
Matplot++ is a native C++ library: plots do not depend on bindings to a plotting library of another language. Give functions names comparable to the ones of Matplotlib and Matlab, as a convenience to users who come from them. The internal structure does not have to be the same. Graphics for specific domains, like the ones of the Matlab toolboxes, are out of scope.

**Checked by:** review.
<!-- --8<-- [end:contributors] -->

## For users

<!-- --8<-- [start:users] -->
Matplot++ is a native C++ library for data visualization, so there is no binding to another language to set up. You can look at your data without exporting it to another tool, writing Gnuplot code, or choosing a GUI library first. Function names are similar to the ones of Matplotlib and Matlab.
<!-- --8<-- [end:users] -->
