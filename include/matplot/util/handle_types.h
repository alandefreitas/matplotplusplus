//
// Created by Alan Freitas on 2020-07-06.
//

#ifndef MATPLOTPLUSPLUS_HANDLE_TYPES_H
#define MATPLOTPLUSPLUS_HANDLE_TYPES_H

#include <array>
#include <memory>

namespace matplot {
    /** Color with alpha, red, green and blue values from 0 to 1

        Alpha 0 is opaque. The same array type holds the face, edge,
        marker and line colors of axes objects.
    */
    using color_array = std::array<float, 4>;

    class figure_type;
    using figure_handle = std::shared_ptr<class figure_type>;

    class axes_type;
    using axes_handle = std::shared_ptr<class axes_type>;

    class axes_object;
    /** Shared pointer to an axes object

        Objects drawn in an axes, such as a line, a bar plot or a
        surface, derive from axes_object. Plot functions return a typed
        handle such as line_handle that also converts to
        axes_object_handle. The binscatter function returns the generic
        handle because the object can be a scatter plot or a heatmap,
        and emplace_object takes an axes_object_handle to add the
        object to an axes.
    */
    using axes_object_handle = std::shared_ptr<class axes_object>;

    class legend;
    /** Shared pointer to an axes legend

        The legend holds one text entry for each plotted object of an
        axes, and the title, box, position and text style of the legend.
    */
    using legend_handle = std::shared_ptr<class legend>;

    class string_function;
    /** Shared pointer to a line from an equation string

        The equation is a string such as "sin(x)" that gnuplot
        evaluates when it draws the line. The fplot and ezpolar
        functions return a string_function_handle when their argument
        is a string.
    */
    using string_function_handle = std::shared_ptr<class string_function>;

    class line;
    /** Shared pointer to a line plot

        A line object draws the points of a series as a line, a marker
        or both. The plot, scatter, stem and fimplicit functions return
        a line_handle.
    */
    using line_handle = std::shared_ptr<class line>;
    /** Shared pointer to a scatter plot

        A scatter plot is a line with markers and no line style, so
        scatter_handle is the same type as line_handle.
    */
    using scatter_handle = std::shared_ptr<class line>;

    class stair;
    /** Shared pointer to a stair plot

        A stair plot is a line drawn as steps between the data points.
        The stairs function returns a stair_handle.
    */
    using stair_handle = std::shared_ptr<class stair>;

    class error_bar;
    /** Shared pointer to a line with error bars

        An error bar object draws a line through the data points with
        bars that show the positive and negative error at each point.
        The errorbar function returns an error_bar_handle.
    */
    using error_bar_handle = std::shared_ptr<class error_bar>;

    class filled_area;
    /** Shared pointer to a filled area plot

        A filled area is a line with the area between the line and base
        values filled with a face color. The area function returns a
        filled_area_handle.
    */
    using filled_area_handle = std::shared_ptr<class filled_area>;

    class function_line;
    /** Shared pointer to a line computed from a function

        The function is evaluated over a range to produce the points of
        the line. It can be a function of x, a parametric curve with two
        or three functions, or a polar function. The fplot function
        returns a function_line_handle when its argument is a function.
    */
    using function_line_handle = std::shared_ptr<class function_line>;

    class histogram;
    /** Shared pointer to a histogram

        The histogram object counts the values in bins and draws one
        bar or filled region for each bin. The hist and polarhistogram
        functions return a histogram_handle.
    */
    using histogram_handle = std::shared_ptr<class histogram>;

    class box_chart;
    /** Shared pointer to a box chart

        A box chart draws a box plot with a box and whiskers for each
        group of data. The boxplot function returns a box_chart_handle.
    */
    using box_chart_handle = std::shared_ptr<class box_chart>;

    class parallel_lines;
    /** Shared pointer to a parallel coordinates plot

        Each element of the data is one variable drawn on an axis, and
        the values at the same index in all variables are joined into
        one line. The parallelplot function returns a
        parallel_lines_handle.
    */
    using parallel_lines_handle = std::shared_ptr<class parallel_lines>;

    class circles;
    /** Shared pointer to a plot of circles

        Each circle has a center, a radius and start and end angles, so
        the same object also draws arcs and pie charts. The pie and
        geobubble functions return a circles_handle.
    */
    using circles_handle = std::shared_ptr<class circles>;

    class labels;
    /** Shared pointer to a plot of text labels

        Each label is a string drawn at an x and y position with its
        own color and font size. The text and wordcloud functions
        return a labels_handle.
    */
    using labels_handle = std::shared_ptr<class labels>;

    class matrix;
    /** Shared pointer to a heatmap or image

        A matrix object draws one matrix as a heatmap, or draws
        matrices as image channels: one for a black and white image,
        or three or four for the red, green, blue and alpha channels.
    */
    using matrix_handle = std::shared_ptr<class matrix>;

    class bars;
    /** Shared pointer to a bar plot

        The bars object draws one bar at each x position for each group
        of bars, with the bars of one position side by side. The bar
        and barstacked functions return a bars_handle.
    */
    using bars_handle = std::shared_ptr<class bars>;

    class candlesticks;
    /** Shared pointer to a candlestick chart

        The candlesticks object draws the open, high, low and close prices of
        each period as a candle. The candle function returns a
        candlesticks_handle.
    */
    using candlesticks_handle = std::shared_ptr<class candlesticks>;

    class vectors;
    /** Shared pointer to a vector field plot

        Each vector starts at a point and has u, v and w components.
        The quiver, quiver3, feather, compass and arrow functions
        return a vectors_handle.
    */
    using vectors_handle = std::shared_ptr<class vectors>;

    class contours;
    /** Shared pointer to a contour plot

        The contours object draws contour lines or filled regions for
        the levels of a grid of values. The contour, contourf and
        fcontour functions return a contours_handle.
    */
    using contours_handle = std::shared_ptr<class contours>;

    class surface;
    /** Shared pointer to a 3D surface

        The surface object draws a grid or parametric surface, a mesh
        or a surface with contour lines. Functions such as surf, mesh,
        ribbon and fence return a surface_handle.
    */
    using surface_handle = std::shared_ptr<class surface>;

    class network;
    /** Shared pointer to a network graph

        The network object holds vertices and edges and draws the graph
        with an automatic, force, circle, kawai or random layout. The
        graph function returns a network_handle.
    */
    using network_handle = std::shared_ptr<class network>;

    /** Bin scatter style */
    enum class bin_scatter_style {
        /** Use point_size

            The binscatter function replaces automatic with point_size
            before it draws the plot.
        */
        automatic,
        /** Draw one point at the center of each bin with size from the count

            The marker size of a point is the bin count divided by the
            largest bin count, times 20 times the larger of the middle x
            bin width and the middle y bin width. The points have filled
            markers in the current marker color with alpha 0.2.
        */
        point_size,
        /** Draw one point per bin from white to the marker color

            The binscatter function sets the colormap to white
            {1, 1, 1} and the default marker color with each red, green
            and blue value reduced by one third, and colors each point
            by its bin count through this colormap. The color box is
            shown on a logarithmic scale.
        */
        point_alpha,
        /** Draw random points inside each bin in number from the bin count

            Each point has a random position inside its bin. There are
            about 500 points in all bins, and each bin gets a share
            proportional to its count.
        */
        jitter,
        /** Draw one point at the center of each bin colored by the colormap

            The points have filled markers colored by the current
            colormap according to the bin count. The color box is shown
            on a logarithmic scale.
        */
        point_colormap,
        /** Draw the bin counts as cells of a heatmap

            Each bin is drawn as a cell of a matrix object that covers
            the given edges, with the blues colormap and a color box.
            The matrix labels are hidden and the y axis points up.
        */
        heatmap
    };

} // namespace matplot

#endif // MATPLOTPLUSPLUS_HANDLE_TYPES_H
