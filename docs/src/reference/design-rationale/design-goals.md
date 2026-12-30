# Design Goals

Matplot++ has three design goals: interactive plotting, exporting tools, and productivity.

- **Interactive plotting**: figures are refreshed as they change, so you can monitor your metrics in real time.
- **Exporting tools**: figures are exported in high-quality formats, to communicate results in scientific writing.
- **Productivity**: including a plot should cost near zero development time, so it does not take time from the main problem.

They are the [three aims](../research/plotting-libraries.md#three-aims) that plotting libraries tend to share, and they serve the [purposes of data visualization](../research/plotting-libraries.md#data-visualization).

## Productivity

A common plot should take a single function call. Additional commands should be required solely to attach supplementary plots to a figure or to customize plot features. Programmers should not spend substantial development time to produce plots. The development cost of including plots should be near zero.

## What Matplot++ Offers

**Matplot++** is a graphics library for data visualization that provides interactive plotting, means for exporting plots in high-quality formats for scientific publications, a compact syntax consistent with similar libraries, dozens of plot categories with specialized algorithms, multiple coding styles, and supports generic backends. It is a [native C++ library](native-cpp-library.md).

The library maintains a high-level hierarchical structure to manage plots the user can create transparently with single function calls. The main library objects represent [figures][glossary] and [axes][glossary] that can hierarchically store child objects that can collectively represent plots in many categories. Each plot category includes algorithms to solve numerous hurdles demanded in data visualization. For instance, producing plots might involve calculating multi-dimensional histogram bins, generating word clouds, efficiently cropping maps, converting data between coordinate systems, identifying contour lines, producing network layouts, and applying filters to images.

## Performance

We are incrementally improving the code for performance and avoid any counter-productive coding patterns. Some objects that depend on expensive calculations, such as histograms, function lines and contour lines, use [lazy evaluation][glossary] to avoid calculating data for unnecessary plots. Having said that, **Matplot++** concentrates intensively on the design goals above: interactive plotting, high-quality exporting tools, and productivity. The rationale is that, for now, most applications of interest are environments where plotting is inexpensive compared to the processes we are monitoring. Directions for more work include continuous performance gains, further specialized backends for multiple operating systems, and more types of backends in the present plot categories.

## For contributors

<!-- --8<-- [start:contributors] -->
A common plot takes one function call, such as `plot(x, y)`, and more calls are only needed to add other plots to a figure or to customize a plot. Keep it that way for every new plot type. When an object depends on an expensive calculation, prefer [lazy evaluation][glossary], as histograms and contour lines do, so no data is calculated for unnecessary plots. A few functions still calculate at once, such as `binscatter`, `fsurf` and `graph`.

**Checked by:** review.
<!-- --8<-- [end:contributors] -->

## For users

<!-- --8<-- [start:users] -->
Matplot++ has three design goals: interactive plots, which are refreshed as their figure changes, export in high-quality formats for scientific writing, and productivity. The most common plots take a single function call, so the development cost of including plots in a program is near zero.
<!-- --8<-- [end:users] -->
