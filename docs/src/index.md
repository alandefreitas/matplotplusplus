---
title: Home
hide:
  - navigation
  - toc
---
<div class="home-intro" markdown>

# Matplot<span class="plusplus">++</span>

The C++ graphics library for data visualization

<div class="home-buttons" markdown>

[Get started](user/integration/cmake/embed-with-automatic-download.md){ .md-button .md-button--primary }
[Gallery](gallery/index.md){ .md-button }

</div>

</div>

=== "Contour"

    <div class="grid home-example" markdown>

    ```cpp
    --8<-- "examples/gallery/contour_plots/contourf/contourf_1.cpp"
    ```

    ![Filled contour plot](user/examples/contour_plots/contourf/contourf_1.svg)

    </div>

=== "Lines"

    <div class="grid home-example" markdown>

    ```cpp
    --8<-- "examples/gallery/line_plot/plot/plot_4.cpp"
    ```

    ![Line plot](user/examples/line_plot/plot/plot_4.svg)

    </div>

=== "Surface"

    <div class="grid home-example" markdown>

    ```cpp
    --8<-- "examples/gallery/surfaces/surf/surf_1.cpp"
    ```

    ![Surface plot](user/examples/surfaces/surf/surf_1.png)

    </div>

=== "Map"

    <div class="grid home-example" markdown>

    ```cpp
    --8<-- "examples/gallery/geography/geoscatter/geoscatter_1.cpp"
    ```

    ![Points on a world map](user/examples/geography/geoscatter/geoscatter_1.png)

    </div>

=== "Graph"

    <div class="grid home-example" markdown>

    ```cpp
    --8<-- "examples/gallery/graphs/digraph/digraph_1.cpp"
    ```

    ![Directed graph](user/examples/graphs/digraph/digraph_1.svg)

    </div>

<div class="home-why" markdown>

## Why Matplot++

<div class="grid cards home-cards" markdown>

- :material-chart-line: **Dozens of plot types**

    Lines, histograms, maps, contours, surfaces, graphs and more. See them all in the [gallery](gallery/index.md).

- :material-code-braces: **Familiar syntax**

    Short names consistent with similar libraries, with [free functions or objects](user/coding-styles/member-vs-free-standing-functions.md).

- :material-file-export: **Ready for publication**

    [Save plots](user/exporting/saving-programatically.md) as SVG, PDF, PNG, LaTeX and other formats.

- :material-cursor-default-click: **Interactive**

    Rotate and zoom in a window, or [update the plot](user/coding-styles/reactive-vs-quiet-figures.md) while the program runs.

</div>

</div>

## Where to go next

<div class="grid cards home-cards" markdown>

- :material-rocket-launch: **New to Matplot++?**

    [Add the library to your project](user/integration/cmake/embed-with-automatic-download.md), then draw your first [line plot](user/plot-types/line-plots/line-plot.md).

- :material-image-search: **Looking for a plot?**

    Find it by its picture in the [gallery](gallery/index.md) and copy the code.

- :material-palette: **Have a plot, but want it to look better?**

    Change [titles](user/appearance/labels/title.md), [colors](user/appearance/colormaps/colormap.md) and [axes](user/appearance/axes-object.md), or [save it](user/exporting/saving-programatically.md) for a paper.

- :material-source-pull: **Want to help?**

    Read the [contributing guidelines](contributor/contributing-guidelines.md) and the [roadmap](contributor/ideas-and-roadmap.md).

</div>

## Plot types

<div class="home-plots" markdown>

[![](user/examples/line_plot/plot/plot_4.svg) **Line Plots**](user/plot-types/line-plots/line-plot.md)

[![](user/examples/data_distribution/histogram/histogram_1.png) **Data Distribution**](user/plot-types/data-distribution/histogram.md)

[![](user/examples/discrete_data/bar/bar_1.png) **Discrete Data**](user/plot-types/discrete-data/bar-plot.md)

[![](user/examples/geography/geoscatter/geoscatter_1.png) **Geography**](user/plot-types/geography/geoscatter-plot.md)

[![](user/examples/polar_plots/polarplot/polarplot_1.svg) **Polar Plots**](user/plot-types/polar-plots/polar-line-plot.md)

[![](user/examples/contour_plots/contourf/contourf_1.svg) **Contour Plots**](user/plot-types/contour-plots/filled-contour.md)

[![](user/examples/vector_fields/quiver/quiver_1.svg) **Vector Fields**](user/plot-types/vector-fields/quiver.md)

[![](user/examples/surfaces/surf/surf_1.png) **Surfaces**](user/plot-types/surfaces/surface.md)

[![](user/examples/graphs/digraph/digraph_1.svg) **Graphs**](user/plot-types/graphs/directed-graph.md)

[![](user/examples/images/imagesc/imagesc_1.png) **Images**](user/plot-types/images/scaled-image.md)

</div>

[See the complete gallery](gallery/index.md){ .md-button }
