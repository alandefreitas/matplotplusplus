# Scientific Research

You solved a problem with a numerical method, and you want to put the results in a paper. Here the problem is the temperature of a square plate, and the method is finite differences. Where is the heat, does the error fall as fast as the theory says, and can you show both in one figure?

This is the figure:

![Two panels: the temperature of the plate as filled contours, and the error of the method against the grid spacing on log axes](../img/scientific-research/paper-figure.svg)

The plate is hot near the middle of its top edge, and the error falls along the line of order 2, as expected for this method.

## Where Is the Heat?

The top edge of the plate is at 100 sin(πx) degrees, so it is hottest in the middle, and the other three edges are at 0 degrees. The program solves for the steady temperature on a grid of 64 by 64 intervals:

![Filled contours of the temperature, one band for each 10 degrees](../img/scientific-research/temperature.svg)

The heat stays close to the top. Below y = 0.3, the whole plate is under 10 degrees, and the center is at 19.9 degrees. The bands are narrow at the top, where the temperature changes quickly.

```cpp
--8<-- "tests/documentation/scenarios/scientific_research.cpp:temperature"
```

??? note "The finite difference solver"

    ```cpp
    --8<-- "tests/documentation/scenarios/scientific_research.cpp:data"
    ```

## How Fast Does the Error Fall?

This problem has an exact solution, sin(πx) sinh(πy) / sinh(π) times 100, so you can measure the error. Halve the spacing h of the grid, and the error of a method of order 2 should fall to a quarter. On two log axes, that is a straight line with slope 2:

![The largest error against the grid spacing, along a line of order 2](../img/scientific-research/convergence.svg)

The points run parallel to the dashed line. The error goes from 1.66 degrees with h = 1/4 to 0.0017 degrees with h = 1/128, and each halving divides it by almost 4, from 3.8 for the first halving to 4.0 for the last.

```cpp
--8<-- "tests/documentation/scenarios/scientific_research.cpp:convergence"
```

## Make a Figure for the Paper

A journal wants one figure with labelled panels, and a vector file that stays sharp at any size:

```cpp
--8<-- "tests/documentation/scenarios/scientific_research.cpp:figure"
```

```cpp
--8<-- "tests/documentation/scenarios/scientific_research.cpp:save"
```

The SVG file has the size of the figure. The PDF file, for a LaTeX document, is drawn on a page of the default size of Gnuplot, so look at it before you submit it.

The whole program is in [`scientific_research.cpp`](https://github.com/alandefreitas/matplotplusplus/blob/master/tests/documentation/scenarios/scientific_research.cpp).

## Next

- [Save a Figure](../figures/save-a-figure.md), with the other file formats
- [Use Colormaps and Color Bars](../appearance/colormaps.md)
- [Arrange Subplots](../axes-and-subplots/subplots.md)
- [Control Ticks and Grid](../axes-and-subplots/ticks-and-grid.md)
- In the gallery: [filled contours](../../gallery/contour-plots/filled-contour/index.md), [surfaces](../../gallery/surfaces/surface/index.md), and [log plots](../../gallery/line-plots/loglog-plot/index.md)
