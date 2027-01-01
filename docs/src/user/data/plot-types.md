# Plot Types

The [gallery](../../gallery/index.md) has hundreds of examples, which cover all plot categories. [Polar and 3D Coordinates](polar-and-3d-coordinates.md) has the polar plots, the 3D plots and the surfaces.

A subplot can hold plots in many categories. Find yours by what you want to show:

| You want to show | Category | Start with |
|---|---|---|
| Changes of a value, or a function | [Line Plots](#line-plots) | `plot`, `fplot` |
| Spread of values, or the relation of two | [Data Distribution](#data-distribution) | `hist`, `scatter`, `boxplot` |
| Amounts of separate items | [Discrete Data](#discrete-data) | `bar`, `candle`, `stem` |
| Values that depend on an angle | [Polar Plots](polar-and-3d-coordinates.md#polar-plots) | `polarplot` |
| Places on a map | [Geography](#geography) | `geoplot`, `geoscatter` |
| Level lines of a value over an area | [Contour Plots](#contour-plots) | `contour`, `contourf` |
| A direction and a size at each point | [Vector Fields](#vector-fields) | `quiver` |
| A value over an area, as a surface | [Surfaces](polar-and-3d-coordinates.md#surfaces) | `surf`, `mesh` |
| Points or a path in space | [3D Plots](polar-and-3d-coordinates.md#3d-plots) | `plot3`, `scatter3` |
| Things and the links between them | [Graphs](#graphs) | `graph`, `digraph` |
| A picture, or a matrix as colors | [Images](#images) | `imshow`, `imagesc` |
| Text, arrows and shapes on a plot | [Annotations](../annotations/text.md) | `text`, `arrow` |

??? note "Plot objects"

    Plots are made of objects that inherit from [`axes_object`][matplot::axes_object], an abstract class that represents what should be drawn in the subplot. For instance, a pie chart depends on `circles` and `labels`. The [class diagram](../../contributor/concepts/architecture.md#plot-objects) shows these objects and how they compose plots.

    * **Line plots** depend on the [`line`][matplot::line] object. This object stores data for two or three-dimensional lines. The `stair` object renders the line with stairs between data points to denote discrete data. The `error bar` object includes extra lines to represent error around data points.
    * **Data distribution** plots depend on the object types `histogram`, `box chart`, [`line`][matplot::line], `matrix`, `parallel lines`, `circles`, and `labels`. Scatter plots also depend on the `line` object. As the line object can represent lines with markers, the `scatter` function simply creates markers without the lines.
    * **Discrete data** plots depend on the object types `bars` and [`line`][matplot::line]. Bar Plots depend on the `bars` object, and Candlestick Charts on the `candlesticks` object. Pareto Charts emplace a combination of `bars` and [`line`][matplot::line]. Stem plots rely on the `line` object.
    * **Geography** plots use the [`line`][matplot::line] object to draw the world map. Geoplot, Geoscatter, and Geodensity also draw the data over the map with it, while Geobubble draws `circles`.
    * **Contour plots** depend on the `contours` type. They also depend on lazy evaluation for generating the contour lines. A call to [`draw`][matplot::figure_type::draw] in the `contours` class preprocesses all contour lines for a three-dimensional function.
    * **Vector fields** depend on the `vectors` object type.
    * **Graphs** depend on the `network` class.
    * **Images** depend on the `matrix` class.
    * **Polar plots** depend on the object types [`line`][matplot::line], `histogram`, `vectors`, `string function`, and `function line`.
    * **Surfaces** depend on the [`surface`][matplot::surface] class.

## Line Plots

Use `plot` for values in an order, such as over time, `fplot` when you have a formula, `stairs` for values that hold until the next one, `errorbar` when each value has an uncertainty, `area` to show parts of a total, and `loglog`, `semilogx`, or `semilogy` when values span many orders of magnitude.

<div class="gallery" markdown>

- [![](../examples/line_plot/plot/plot_1.svg){ loading=lazy } Line Plot](../../gallery/line-plots/line-plot/index.md) `plot(x, y)`
- [![](../examples/line_plot/stairs/stairs_2.svg){ loading=lazy } Stairs](../../gallery/line-plots/stairs/index.md) `stairs(x, y)`
- [![](../examples/line_plot/errorbar/errorbar_1.svg){ loading=lazy } Error Bars](../../gallery/line-plots/error-bars/index.md) `errorbar(x, y, err)`
- [![](../examples/line_plot/area/area_1.svg){ loading=lazy } Area](../../gallery/line-plots/area/index.md) `area(Y)`
- [![](../examples/line_plot/loglog/loglog_1.svg){ loading=lazy } Loglog Plot](../../gallery/line-plots/loglog-plot/index.md) `loglog(x, y)`
- [![](../examples/line_plot/semilogx/semilogx_1.svg){ loading=lazy } Semilogx Plot](../../gallery/line-plots/semilogx-plot/index.md) `semilogx(x, y)`
- [![](../examples/line_plot/semilogy/semilogy_1.svg){ loading=lazy } Semilogy Plot](../../gallery/line-plots/semilogy-plot/index.md) `semilogy(x, y)`
- [![](../examples/line_plot/fplot/fplot_1.svg){ loading=lazy } Function Plot](../../gallery/line-plots/function-plot/index.md) `fplot(fx)`
- [![](../examples/line_plot/fimplicit/fimplicit_1.svg){ loading=lazy } Implicit function](../../gallery/line-plots/implicit-function/index.md) `fimplicit(fxy)`

</div>

In `plot(x, y)`, `x` and `y` are [any value ranges](data-arguments.md).

Log plots are utility functions that adjust the x or y axes to a [logarithmic scale](../subplots/logarithmic-scales.md).

### Area

The [`filled area`][matplot::filled_area] object creates a polygon filling the area between each line and a base value, which is the $x$ axis by default. For instance, `area(Y, -4.)` fills from `-4`, and a third boolean parameter tells whether the lines in `Y` should be stacked. They are stacked by default.

[![Stacked and not stacked areas](../examples/line_plot/area/area_4.svg){ loading=lazy }](../../gallery/line-plots/area/saved-to-a-file.md)

??? note "Code of this plot"

    ```cpp title="examples/gallery/line_plot/area/area_4.cpp"
    --8<-- "examples/gallery/line_plot/area/area_4.cpp"
    ```

### Function Plot

Instead of storing data points, the objects [`function line`][matplot::function_line] and [`string function`][matplot::string_function] store a function as a lambda function or as a string with an expression. These objects use [lazy evaluation][glossary] to generate absolute data points. The data is generated only when the `draw` function is called.

```cpp
--8<-- "tests/documentation/plot_types.cpp:function-plot"
```

![A sine from a lambda function beside a cosine from a string expression](../img/data/function-plot.svg)

## Data Distribution

Use `hist` for the shape of one variable, `boxplot` to compare groups, `scatter` for how two variables relate, `binscatter` when there are too many points for that, `plotmatrix` or `parallelplot` for more than two variables, `pie` for shares of a whole, `heatmap` for a table of values, and `wordcloud` for how often words appear.

<div class="gallery" markdown>

- [![](../examples/data_distribution/histogram/histogram_1.png){ loading=lazy } Histogram](../../gallery/data-distribution/histogram/index.md) `hist(data)`
- [![](../examples/data_distribution/boxplot/boxplot_1.svg){ loading=lazy } Boxplot](../../gallery/data-distribution/boxplot/index.md) `boxplot(data)`
- [![](../examples/data_distribution/scatter/scatter_1.svg){ loading=lazy } Scatter Plot](../../gallery/data-distribution/scatter-plot/index.md) `scatter(x, y)`
- [![](../examples/data_distribution/binscatter/binscatter_1.png){ loading=lazy } Binned Scatter Plots](../../gallery/data-distribution/binned-scatter-plots/index.md) `binscatter(x, y)`
- [![](../examples/data_distribution/plotmatrix/plotmatrix_1.svg){ loading=lazy } Plot Matrix](../../gallery/data-distribution/plot-matrix/index.md) `plotmatrix(X)`
- [![](../examples/data_distribution/parallelplot/parallelplot_1.svg){ loading=lazy } Parallel Coordinates](../../gallery/data-distribution/parallel-coordinates/index.md) `parallelplot(X)`
- [![](../examples/data_distribution/pie/pie_1.svg){ loading=lazy } Pie Chart](../../gallery/data-distribution/pie-chart/index.md) `pie(x)`
- [![](../examples/data_distribution/heatmap/heatmap_1.png){ loading=lazy } Heatmap](../../gallery/data-distribution/heatmap/index.md) `heatmap(data)`
- [![](../examples/data_distribution/wordcloud/wordcloud_1.png){ loading=lazy } Word Cloud](../../gallery/data-distribution/word-cloud/index.md) `wordcloud(text, black_list)`

</div>

* Binned scatter plots use variations of the [histogram](#histogram) algorithms as an extra step to place all the data into two-dimensional bins that can be represented with varying colors or sizes. This is useful when there are so many data points that a scatter plot would be impractical for visualizing the data.
* The Plot Matrix subcategory is a combination of histograms and scatter plots. It creates a matrix of subplots on the [`figure`][matplot::figure_type] and creates a scatter plot for each pair of data sets.

### Histogram

??? note "Calculation of histogram edges and bins"

    The `histogram` object creates the histogram edges and bins when the `draw` function is called for the first time with lazy evaluation. Lazy evaluation avoids calculating edges unnecessarily in case the user changes the object parameters before calling `draw`.

The `histogram` object has several algorithms to calculate the edges and bins. Some of them:

[![Six binning algorithms on the same data](../img/histogram_2.png){ loading=lazy }](../../gallery/data-distribution/histogram/binning-algorithms.md)

### Heatmap

Each cell of a heatmap has its value, with 4 digits. As in MATLAB, this is automatic by default: a value that does not fit has a smaller font, and a heatmap with very small cells has only its colors. The [`matrix`][matplot::matrix] object that `heatmap` returns changes this:

| Function | Example |
| --- | --- |
| `label_format` | `h->label_format("%.2f")` draws 0.611382 as 0.61 |
| `label_font_size` | `h->label_font_size(5)` draws every number in this size, also in small cells |
| `always_show_labels` | `h->always_show_labels(true)` draws the numbers in cells of any size |
| `always_hide_labels` | `h->always_hide_labels(true)` draws only the colors |

### Parallel Coordinates

The function `parallelplot` creates a plot with Parallel Coordinates. In this type of plot, a [`parallel lines`][matplot::parallel_lines] object stores an arbitrary set of [`axis`][matplot::axis_type] objects to represent multi-dimensional data. These axes are generated on top of a two-dimensional subplot.

The second parameter of `parallelplot` determines the color of each line. The next example uses `X[2]` for it. The functions `randn` and `transform` are shortcuts to generate random numbers with a normal distribution and to transform data.

[![Parallel coordinates with line colors](../examples/data_distribution/parallelplot/parallelplot_3.svg){ loading=lazy }](../../gallery/data-distribution/parallel-coordinates/line-colors.md)

??? note "Code of this plot"

    ```cpp title="examples/gallery/data_distribution/parallelplot/parallelplot_3.cpp"
    --8<-- "examples/gallery/data_distribution/parallelplot/parallelplot_3.cpp"
    ```

### Word Cloud

Word clouds are generated from text or pairs of words and their frequency.

??? note "Word placement"

    After attributing a size proportional to each word frequency, the algorithm to position the labels iterates words from the largest to the smallest. For each word, it spins the word in polar coordinates converted to Cartesian coordinates until it does not overlap with any other word.

For instance, `wordcloud(tokens, count)` takes the words and their frequencies:

[![Word cloud of words and counts](../examples/data_distribution/wordcloud/wordcloud_2.svg){ loading=lazy }](../../gallery/data-distribution/word-cloud/words-and-counts.md)

??? note "Code of this plot"

    ```cpp title="examples/gallery/data_distribution/wordcloud/wordcloud_2.cpp"
    --8<-- "examples/gallery/data_distribution/wordcloud/wordcloud_2.cpp"
    ```

By default, the colors and the sizes depend on the word frequencies. We can customize the colors by passing a third parameter to the `wordcloud` function.

[![Word cloud with custom colors](../examples/data_distribution/wordcloud/wordcloud_4.png){ loading=lazy }](../../gallery/data-distribution/word-cloud/random-colors.md)

## Discrete Data

Use `bar` to compare the amounts of separate items, `candle` for the prices of each day, `pareto` to find the few items that make most of the total, and `stem` for samples at separate points, such as a signal.

<div class="gallery" markdown>

- [![](../examples/discrete_data/bar/bar_1.png){ loading=lazy } Bar Plot](../../gallery/discrete-data/bar-plot/index.md) `bar(y)`
- [![](../examples/discrete_data/candle/candle_1.svg){ loading=lazy } Candlestick Chart](../../gallery/discrete-data/candlestick-chart/index.md) `candle(open, high, low, close)`
- [![](../examples/discrete_data/pareto/pareto_1.svg){ loading=lazy } Pareto Chart](../../gallery/discrete-data/pareto-chart/index.md) `pareto(y)`
- [![](../examples/discrete_data/stem/stem_1.svg){ loading=lazy } Stem Plot](../../gallery/discrete-data/stem-plot/index.md) `stem(Y)`

</div>

### Candlestick Chart

The function `candle` takes four vectors of the same size: the open, high, low and close prices. Put a vector of `x` values before them for other positions than 1, 2, 3. A price that is `NaN` leaves a gap. The [`candlesticks`][matplot::candlesticks] object that it returns has the colors and the width of the bodies.

[![Candlestick chart with gaps](../examples/discrete_data/candle/candle_2.svg){ loading=lazy }](../../gallery/discrete-data/candlestick-chart/days-and-colors.md)

??? note "Code of this plot"

    ```cpp title="examples/gallery/discrete_data/candle/candle_2.cpp"
    --8<-- "examples/gallery/discrete_data/candle/candle_2.cpp"
    ```

### Pareto Chart

Pareto Charts are a type of chart that uses both $y$ axes. The $y_1$ axis is used to represent bars with the data values in descending order. The $y_2$ axis is used to represent the cumulative distribution function of the data in the $y_1$ axis. By default, a Pareto Chart includes up to 10 items or as many items as needed to represent 95% of the cumulative distribution.

[![Pareto chart of unsorted values](../examples/discrete_data/pareto/pareto_4.svg){ loading=lazy }](../../gallery/discrete-data/pareto-chart/unsorted-values.md)

??? note "Code of this plot"

    ```cpp title="examples/gallery/discrete_data/pareto/pareto_4.cpp"
    --8<-- "examples/gallery/discrete_data/pareto/pareto_4.cpp"
    ```

If you need Pareto *fronts* rather than Pareto *charts*, we refer to [Scatter Plots](../../gallery/data-distribution/scatter-plot/index.md) for two-dimensional fronts, [Plot matrices](../../gallery/data-distribution/plot-matrix/index.md) for three-dimensional fronts, or [Parallel Coordinate Plots](../../gallery/data-distribution/parallel-coordinates/index.md) for many-objective fronts. These plot subcategories are described in Section [Data Distribution](#data-distribution). If you also need a tool to calculate these fronts efficiently, we refer to the [Pareto Front Library](https://github.com/alandefreitas/pareto-front) [@freitas2020].

## Geography

Use `geoplot` for a route or a border, `geoscatter` for places, `geobubble` when each place has an amount, and `geodensityplot` to see where places crowd together.

<div class="gallery" markdown>

- [![](../examples/geography/geoplot/geoplot_1.png){ loading=lazy } Geoplot](../../gallery/geography/geoplot/index.md) `geoplot(lat, lon)`
- [![](../examples/geography/geoscatter/geoscatter_1.png){ loading=lazy } Geoscatter Plot](../../gallery/geography/geoscatter-plot/index.md) `geoscatter(lat, lon)`
- [![](../examples/geography/geobubble/geobubble_1.png){ loading=lazy } Geobubble](../../gallery/geography/geobubble/index.md) `geobubble(lat, lon, sizes)`
- [![](../examples/geography/geodensityplot/geodensityplot_1.png){ loading=lazy } Geodensity Plot](../../gallery/geography/geodensity-plot/index.md) `geodensityplot(lat, lon)`

</div>

### Geoplot

For the first geography plot, **Matplot++** calls `geoplot()`, which creates a filled polygon with the world map. This first plot receives the tag `"map"` so that subsequent geography plots recognize there is no need to recreate this world map.

The data for the world map comes from [Natural Earth](https://www.naturalearthdata.com/) [@naturalearth2018]. They provide data at 1:10m, 1:50m, and 1:110m scales.

* **First drawing.** The `geoplot` function will initially use the data at the 1:110m scales.
* **New limits.** The `geolimits` function can be used to update the axis limits for geography plots. The difference between the usual functions for adjusting axis limits (`xlim` and `ylim`) and `geolimits` is that the latter will also update the map resolution according to the new limits for the $x$ and $y$ axis.

??? note "Updates and cropping of the world map"

    The `geolimits` function will query the `figure` size and, depending on the new limits for the axes, update the map to the 1:10m, or 1:50m scales if needed. Because it would be very inefficient to render the whole world map at a 1:10m or 1:50m scale only to display a region of this map, the `geolimits` function also crops the data pertinent to the new region being displayed.

    Note that this does not only involve removing data points outside the new limits but it also needs to create new data points on the correct borders to create new polygons coherent with the map entry points in the region. For this reason, the algorithm needs to track all submaps represented as closed polygons in the original world map:

    * **Submaps completely inside the new ranges.** We include the data points.
    * **Submaps completely outside the new ranges.** We dismiss the data points.
    * **Submaps only partially inside the new limits.** To generate the correct borders for the polygons, we track all points outside the limits to classify their directions. We do that by only including points that change quadrants around the new limits so that the map entry points create polygons that look like they would if the complete world map were still being rendered outside these new limits.

If you are not interested in geographic plots, the CMake option `MATPLOTPP_BUILD_HIGH_RESOLUTION_WORLD_MAP=OFF` removes the high-resolution maps at 1:10m and 1:50m scales from the library. In this case, the library will always use the map at a 1:110m scale no matter the axis limits.

The function `world_cities` returns a list of major world cities. Its parameters define the minimum distances between cities in the $x$ and $y$ axes. The `greedy_tsp` function is a naive greedy algorithm to find a route between these cities as a Traveling Salesman Problem (TSP). We use the `geoplot` function to draw this route. Note that we use method chaining to define some further plot properties. Finally, the `text` function includes the city names in the map.

[![Shortest path between world cities](../examples/geography/geoplot/geoplot_3.png){ loading=lazy }](../../gallery/geography/geoplot/shortest-path.md)

??? note "Code of this plot"

    ```cpp title="examples/gallery/geography/geoplot/geoplot_3.cpp"
    --8<-- "examples/gallery/geography/geoplot/geoplot_3.cpp"
    ```

## Contour Plots

Use `contour` to follow the lines of each level, `contourf` to see high and low regions at a glance, and `fcontour` when you have a formula.

<div class="gallery" markdown>

- [![](../examples/contour_plots/contour/contour_1.svg){ loading=lazy } Contour](../../gallery/contour-plots/contour/index.md) `contour(X, Y, Z)`
- [![](../examples/contour_plots/contourf/contourf_1.svg){ loading=lazy } Filled Contour](../../gallery/contour-plots/filled-contour/index.md) `contourf(X, Y, Z)`
- [![](../examples/contour_plots/fcontour/fcontour_1.svg){ loading=lazy } Function Contour](../../gallery/contour-plots/function-contour/index.md) `fcontour(f)`

</div>

??? note "Calculation of contour lines"

    Although it is relatively simple to show a heatmap with the values for the $z$-axis, calculating contour lines relative to the $z$-axis is more complex than it might seem at first. We provide the function `contourc` for calculating contour lines. This function uses an adaptation of the algorithm adopted by Matplotlib.

    * **Grid.** The algorithm creates a quad grid defined by the $x$ and $y$ values. It uses this grid to infer a contour line passing through positions with the same $z$ value.
    * **Sweeps.** The algorithm sweeps through the grid twice to generate these lines. The first sweep looks for lines that start on the boundaries. The second sweep looks for interior closed loops.
    * **Filled contours.** Filled contours are closed polygons for pairs of contour levels. Some polygons for filled contours might be holes inside other polygons. The algorithm needs to keep track of these relationships so that we can render the polygons in their accurate order. To avoid an extra step that identifies this relationship between the polygons, the sweeping algorithm already identifies which polygons are holes for each level.
    * **Interpolation.** Once we find the quads with the contour line, the line is generated by interpolating the $z$ values around that quad.

By default, the function `fcontour` will generate 9 contour lines from a lambda function. The functions `contour` and `contourf`, on the other hand, plot contour lines and filled contour lines from a grid of data points for $x$, $y$, and $z$.

For instance, consider the Rastrigin function. `fcontour(rastrigin)->filled(true)` draws its filled contour lines:

[![Filled contour of the Rastrigin function](../examples/contour_plots/fcontour/fcontour_9.png){ loading=lazy }](../../gallery/contour-plots/function-contour/rastrigin-function.md)

??? note "Code of this plot"

    ```cpp title="examples/gallery/contour_plots/fcontour/fcontour_9.cpp"
    --8<-- "examples/gallery/contour_plots/fcontour/fcontour_9.cpp"
    ```

## Vector Fields

Use `quiver` for a vector at each point of a plane, such as a wind field, and `feather` for a series of vectors along the `x` axis, such as the wind over time.

<div class="gallery" markdown>

- [![](../examples/vector_fields/quiver/quiver_1.svg){ loading=lazy } Quiver](../../gallery/vector-fields/quiver/index.md) `quiver(x, y, u, v)`
- [![](../examples/vector_fields/feather/feather_1.svg){ loading=lazy } Feather](../../gallery/vector-fields/feather/index.md) `feather(u, v)`

</div>

* In a two-dimensional plot, for each value of $x$ and $y$ with the position of a vector, it also requires the value of $u$ and $v$ indicating its direction and magnitude. In a three-dimensional plot, the direction and magnitude are defined by $u$, $v$, and $w$.
* A [quiver plot][glossary] (or velocity plot) shows a grid of vectors whose direction and magnitude are scaled to prevent the overlap between vectors in subsequent quads.

Still considering the Rastrigin function, we can generate a grid with its data values and its gradient with `meshgrid`, `transform`, and `gradient`, which are simple convenience functions. We can then present the contour lines and the gradient directions. In the results, the quiver vectors help us identify the directions in which the function is increasing in the contour plot.

[![Gradient of the Rastrigin function over its contour lines](../examples/vector_fields/quiver/quiver_5.svg){ loading=lazy }](../../gallery/vector-fields/quiver/rastrigin-gradient.md)

??? note "Code of this plot"

    ```cpp title="examples/gallery/vector_fields/quiver/quiver_5.cpp"
    --8<-- "examples/gallery/vector_fields/quiver/quiver_5.cpp"
    ```

## Graphs

Use `graph` when a link goes both ways, such as a road, and `digraph` when it has a direction, such as a dependency.

<div class="gallery" markdown>

- [![](../examples/graphs/graph/graph_1.svg){ loading=lazy } Undirected Graph](../../gallery/graphs/undirected-graph/index.md) `graph(edges)`
- [![](../examples/graphs/digraph/digraph_1.svg){ loading=lazy } Directed Graph](../../gallery/graphs/directed-graph/index.md) `digraph(edges)`

</div>

Graphs are abstract structures that represent objects and relationships between these objects. The objects are represented as vertices and the relationships are depicted as edges.

??? note "Calculation of graph layouts"

    In an abstract graph, the vertices have no specific position in space. Mathematically, a graph does not depend on its layout. However, the graph layout has a large impact on its understandability. The `network` class can calculate appropriate positions for graph vertices with several algorithms: Kamada Kawai algorithm [@kamada1989], Fruchterman-Reingold algorithm [@fruchterman1991], circle layout, random layout, and automatic layout.

    The implementation of the Kamada Kawai and Fruchterman-Reingold algorithms depend on the NodeSoup library [@birot2020]. The automatic layout uses the Kamada Kawai algorithm for small graphs and the Fruchterman-Reingold algorithm for larger graphs.

For instance, this example uses `edge_labels` to write a weight as the label of each edge of an undirected graph:

[![Undirected graph with edge weights](../examples/graphs/graph/graph_6.svg){ loading=lazy }](../../gallery/graphs/undirected-graph/edge-labels.md)

??? note "Code of this plot"

    ```cpp title="examples/gallery/graphs/graph/graph_6.cpp"
    --8<-- "examples/gallery/graphs/graph/graph_6.cpp"
    ```

## Images

Use `imshow` for a picture, `image` for a matrix of color numbers, and `imagesc` to scale a matrix of values to the colormap.

<div class="gallery" markdown>

- [![](../examples/images/imshow/imshow_1.png){ loading=lazy } Image Show](../../gallery/images/image-show/index.md) `imshow(image)`
- [![](../examples/images/image/image_1.png){ loading=lazy } Image Matrix](../../gallery/images/image-matrix/index.md) `image(C)`
- [![](../examples/images/imagesc/imagesc_1.png){ loading=lazy } Scaled Image](../../gallery/images/scaled-image/index.md) `imagesc(C)`

</div>

An image can have up to four matrices. If it has only one matrix, it is represented with a colormap. If it has three matrices, they represent the red, green, and blue channels. If it has four matrices, the fourth matrix represents an alpha channel to control the transparency of each pixel.

??? note "Libraries for image formats"

    We use the CImg library [@tschumperle2020] to load and save images. CImg can handle many common image formats as long as it has access to the appropriate libraries.

    * **Linked libraries.** The build needs the JPEG [@ijg2020], TIFF [@leffler2020], ZLIB [@gailly2020], and PNG [@schalnat2020] [libraries](../getting-started/installation.md#dependencies), and also links LAPACK [@angerson1990], BLAS [@kagstrom2020], and FFTW [@frigo1998] to **Matplot++** if it finds them.
    * **Other libraries.** CImg can also use OpenCV [@intel2020], X11 [@xorg2020], OpenEXR [@kainz2003], and Magick++ [@imagemagick2020], but **Matplot++** does not link them today.

**Matplot++** includes a few convenience functions to manipulate matrices with images: `imread`, `rgb2gray`, `gray2rgb`, `imresize`, and `imwrite`. All these functions work with lists of matrices.

For instance, this example reads a gray image and shows it with a colormap:

* **Channels.** Because `image`{ .no-link } is a list of matrices, `image[0]` is a matrix with the gray channel. If we used `imread` to load a colored image, `image[0]` would represent the red channel.
* **Colormap.** Because the matrix has only one channel, it is drawn with a colormap. By default, the `imshow` function sets the grayscale colormap as the colormap of the subplot. We use the `colormap` function to change it to the default colormap and generate a colored image.

[![Gray image with the default colormap](../examples/images/imshow/imshow_6.png){ loading=lazy }](../../gallery/images/image-show/default-colormap.md)

??? note "Code of this plot"

    ```cpp title="examples/gallery/images/imshow/imshow_6.cpp"
    --8<-- "examples/gallery/images/imshow/imshow_6.cpp"
    ```

??? design "Design rationale: design goals"

    --8<-- "docs/src/reference/design-rationale/design-goals.md:users"

    [The full design rationale](../../reference/design-rationale/design-goals.md)
