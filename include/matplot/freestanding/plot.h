//
// Created by Alan Freitas on 2020-07-08.
//

#ifndef MATPLOTPLUSPLUS_PLOT_H
#define MATPLOTPLUSPLUS_PLOT_H

#include <matplot/util/concepts.h>
#include <matplot/util/handle_types.h>

#include <matplot/core/axes_type.h>
#include <matplot/core/figure_registry.h>

#include <matplot/axes_objects/function_line.h>
#include <matplot/axes_objects/string_function.h>

#include <matplot/freestanding/axes_functions.h>

/** Plotting library: figures, axes, plot objects and drawing functions

    These are the freestanding plot functions. They call the matching
    functions in the axes handle. If no axes handle is given, they call the
    function in the current axes handle of the current figure. If there is
    no current axes handle, one is created in the current figure. If there
    is no current figure, one is created.

    They forward the arguments as a parameter pack class ...Args. One
    problem with this is that the functions cannot infer what to do with
    initializer lists. So one needs to pass an explicit vector or array to
    the functions. In some cases, we define these shortcut functions without
    templates to make the use of initializer lists possible.
*/
namespace matplot {
    /** Draw a line plot in the current axes

        Calls the matching plot function of the current axes. The current
        figure and axes are created when they do not exist.

        @param x First argument of plot, such as the x values or the y
        values
        @param args Remaining arguments forwarded to plot of the axes, such
        as the y values, a line style, and more series
        @return Handle or handles to the new line objects
    */
    template <class T1, class... Args>
    auto plot(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->plot(x, std::forward<Args>(args)...);
    }

    /** Draw a line plot in a given axes

        Calls the matching plot function of the axes.

        @param ax Axes where the lines are added
        @param args Arguments forwarded to plot of the axes, such as the x
        and y values, a line style, and more series
        @return Handle or handles to the new line objects
    */
    template <class... Args> auto plot(axes_handle ax, Args&&... args) {
        return ax->plot(std::forward<Args>(args)...);
    }

    /** Draw a line plot of x and y in the current axes

        Creates one line through the points (x[i], y[i]). The current
        figure and axes are created when they do not exist.

        @param x Positions along the x axis
        @param y Values along the y axis
        @param line_spec Gnuplot line style; empty uses the color order
        @return Handle to the new line object
    */
    inline line_handle plot(const std::vector<double> &x,
                            const std::vector<double> &y,
                            std::string_view line_spec = "") {
        return gca()->plot(x, y, line_spec);
    }

    /** Draw a line plot of y with automatic x values in the current axes

        The points use x = 1, 2, ..., n. The current figure and axes are
        created when they do not exist.

        @param y Values along the y axis
        @param line_spec Gnuplot line style; empty uses the color order
        @return Handle to the new line object
    */
    inline line_handle plot(const std::vector<double> &y,
                            std::string_view line_spec = "") {
        return gca()->plot(y, line_spec);
    }

    /** Draw multiple line plots in the current axes, split by a line spec

        Draws the first line from x, y and line_spec and forwards the
        remaining arguments as another plot call. Each line spec separates
        one plot from the next. The current figure and axes are created
        when they do not exist.

        @param x Positions along the x axis of the first plot
        @param y Values along the y axis of the first plot
        @param line_spec Line style of the first plot
        @param args Remaining arguments of the plot call that starts the
        next plot
        @return Handles to the lines created by every plot call
    */
    template <class... Args>
    auto plot(const std::vector<double> &x, const std::vector<double> &y,
              std::string_view line_spec, Args&&... args) {
        return gca()->plot(x, y, line_spec, std::forward<Args>(args)...);
    }

    /** Draw multiple line plots in the current axes, split by x2

        Draws the first line from x and y and forwards the remaining
        arguments as another plot call that starts with x2. The current
        figure and axes are created when they do not exist.

        @param x Positions along the x axis of the first plot
        @param y Values along the y axis of the first plot
        @param x2 X values of the next plot
        @param args Remaining arguments of the plot call that starts the
        next plot
        @return Handles to the lines created by every plot call
    */
    template <class... Args>
    auto plot(const std::vector<double> &x, const std::vector<double> &y,
              const std::vector<double> &x2, Args&&... args) {
        return gca()->plot(x, y, x2, std::forward<Args>(args)...);
    }

    /** Draw multiple line plots in the current axes from y and a line spec

        Draws the first line from y with x = 1, 2, ..., n and line_spec,
        then forwards the remaining arguments as another plot call. The
        current figure and axes are created when they do not exist.

        @param y Values along the y axis of the first plot
        @param line_spec Line style of the first plot
        @param args Remaining arguments of the plot call that starts the
        next plot
        @return Handles to the lines created by every plot call
    */
    template <class... Args>
    auto plot(const std::vector<double> &y, std::string_view line_spec,
              Args&&... args) {
        return gca()->plot(y, line_spec, std::forward<Args>(args)...);
    }

    /** Draw a line plot of x and y in a given axes

        Creates one line through the points (x[i], y[i]).

        @param ax Axes where the line is added
        @param x Positions along the x axis
        @param y Values along the y axis
        @param line_spec Gnuplot line style; empty uses the color order
        @return Handle to the new line object
    */
    inline line_handle plot(axes_handle ax, const std::vector<double> &x,
                            const std::vector<double> &y,
                            std::string_view line_spec = "") {
        return ax->plot(x, y, line_spec);
    }

    /** Draw a line plot of y with automatic x values in a given axes

        The points use x = 1, 2, ..., n.

        @param ax Axes where the line is added
        @param y Values along the y axis
        @param line_spec Gnuplot line style; empty uses the color order
        @return Handle to the new line object
    */
    inline line_handle plot(axes_handle ax, const std::vector<double> &y,
                            std::string_view line_spec = "") {
        return ax->plot(y, line_spec);
    }

    /** Draw multiple line plots in a given axes, split by a line spec

        Draws the first line from x, y and line_spec in the axes and
        forwards the remaining arguments as another plot call. Each line
        spec separates one plot from the next.

        @param ax Axes where the lines are added
        @param x Positions along the x axis of the first plot
        @param y Values along the y axis of the first plot
        @param line_spec Line style of the first plot
        @param args Remaining arguments of the plot call that starts the
        next plot
        @return Handles to the lines created by every plot call
    */
    template <class... Args>
    auto plot(axes_handle ax, const std::vector<double> &x,
              const std::vector<double> &y, std::string_view line_spec,
              Args&&... args) {
        return ax->plot(x, y, line_spec, std::forward<Args>(args)...);
    }

    /** Draw multiple line plots in a given axes, split by x2

        Draws the first line from x and y in the axes and forwards the
        remaining arguments as another plot call that starts with x2.

        @param ax Axes where the lines are added
        @param x Positions along the x axis of the first plot
        @param y Values along the y axis of the first plot
        @param x2 X values of the next plot
        @param args Remaining arguments of the plot call that starts the
        next plot
        @return Handles to the lines created by every plot call
    */
    template <class... Args>
    auto plot(axes_handle ax, const std::vector<double> &x,
              const std::vector<double> &y, const std::vector<double> &x2,
              Args&&... args) {
        return ax->plot(x, y, x2, std::forward<Args>(args)...);
    }

    /** Draw multiple line plots in a given axes from y and a line spec

        Draws the first line from y with x = 1, 2, ..., n and line_spec in
        the axes, then forwards the remaining arguments as another plot
        call.

        @param ax Axes where the lines are added
        @param y Values along the y axis of the first plot
        @param line_spec Line style of the first plot
        @param args Remaining arguments of the plot call that starts the
        next plot
        @return Handles to the lines created by every plot call
    */
    template <class... Args>
    auto plot(axes_handle ax, const std::vector<double> &y,
              std::string_view line_spec, Args&&... args) {
        return ax->plot(y, line_spec, std::forward<Args>(args)...);
    }

    /** Draw a line plot with log scales on both axes in the current axes

        Calls the matching plot function of the current axes, then sets the
        x and y axes to log scale. The current figure and axes are created
        when they do not exist.

        @param x First argument of the plot, such as the x values or the y
        values
        @param args Remaining arguments forwarded to loglog of the axes, as
        accepted by plot
        @return Handle or handles to the new line objects

        @relates line
    */
    template <class T1, class... Args>
    auto loglog(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->loglog(x, std::forward<Args>(args)...);
    }

    /** Draw a line plot with log scales on both axes in a given axes

        Calls the matching plot function of the axes, then sets the x and y
        axes to log scale.

        @param ax Axes whose x and y axes are set to log scale
        @param args Arguments forwarded to loglog of the axes, as accepted
        by plot
        @return Handle or handles to the new line objects

        @relates line
    */
    template <class... Args> auto loglog(axes_handle ax, Args&&... args) {
        return ax->loglog(std::forward<Args>(args)...);
    }

    /** Draw a line plot with a log scale on the x axis in the current axes

        Calls the matching plot function of the current axes, then sets the
        x axis to log scale. The current figure and axes are created when
        they do not exist.

        @param x First argument of the plot, such as the x values or the y
        values
        @param args Remaining arguments forwarded to semilogx of the axes,
        as accepted by plot
        @return Handle or handles to the new line objects

        @relates line
    */
    template <class T1, class... Args>
    auto semilogx(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->semilogx(x, std::forward<Args>(args)...);
    }

    /** Draw a line plot with a log scale on the x axis in a given axes

        Calls the matching plot function of the axes, then sets the x axis
        to log scale.

        @param ax Axes whose x axis is set to log scale
        @param args Arguments forwarded to semilogx of the axes, as accepted
        by plot
        @return Handle or handles to the new line objects

        @relates line
    */
    template <class... Args> auto semilogx(axes_handle ax, Args&&... args) {
        return ax->semilogx(std::forward<Args>(args)...);
    }

    /** Draw a line plot with a log scale on the y axis in the current axes

        Calls the matching plot function of the current axes, then sets the
        y axis to log scale. The current figure and axes are created when
        they do not exist.

        @param x First argument of the plot, such as the x values or the y
        values
        @param args Remaining arguments forwarded to semilogy of the axes,
        as accepted by plot
        @return Handle or handles to the new line objects

        @relates line
    */
    template <class T1, class... Args>
    auto semilogy(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->semilogy(x, std::forward<Args>(args)...);
    }

    /** Draw a line plot with a log scale on the y axis in a given axes

        Calls the matching plot function of the axes, then sets the y axis
        to log scale.

        @param ax Axes whose y axis is set to log scale
        @param args Arguments forwarded to semilogy of the axes, as accepted
        by plot
        @return Handle or handles to the new line objects

        @relates line
    */
    template <class... Args> auto semilogy(axes_handle ax, Args&&... args) {
        return ax->semilogy(std::forward<Args>(args)...);
    }

    /** Plot the color components of a colormap in the current axes

        Calls the matching rgbplot function of the current axes, which draws
        the red, green and blue components of the colormap as lines and a
        marker line so gnuplot loads the palette. The current figure and
        axes are created when they do not exist.

        @param x Colormap with each color as red, green and blue components
        from 0 to 1
        @param args Remaining arguments forwarded to rgbplot of the axes
        @return Handles to the red, green and blue lines and the marker line
    */
    template <class T1, class... Args>
    auto rgbplot(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->rgbplot(x, std::forward<Args>(args)...);
    }

    /** Plot the color components of a colormap in a given axes

        Calls the matching rgbplot function of the axes, which draws the red,
        green and blue components of the colormap as lines and a marker line
        so gnuplot loads the palette.

        @param ax Axes where the lines are added
        @param args Arguments forwarded to rgbplot of the axes
        @return Handles to the red, green and blue lines and the marker line
    */
    template <class... Args> auto rgbplot(axes_handle ax, Args&&... args) {
        return ax->rgbplot(std::forward<Args>(args)...);
    }

    /** Draw 3D line plots in the current axes

        Calls the matching plot3 function of the current axes. The current
        figure and axes are created when they do not exist.

        @param x First argument of plot3, such as the x values
        @param args Remaining arguments forwarded to plot3 of the axes, such
        as the y and z values and a line style
        @return Handle or handles to the new line objects
    */
    template <class T1, class... Args>
    auto plot3(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->plot3(x, std::forward<Args>(args)...);
    }

    /** Draw 3D line plots in a given axes

        Calls the matching plot3 function of the axes.

        @param ax Axes where the 3D lines are added
        @param args Arguments forwarded to plot3 of the axes, such as the x,
        y, and z values and a line style
        @return Handle or handles to the new line objects
    */
    template <class... Args> auto plot3(axes_handle ax, Args&&... args) {
        return ax->plot3(std::forward<Args>(args)...);
    }

    /** Draw a stairs plot in the current axes

        Calls the matching stairs function of the current axes, which draws
        a line that changes x first and then y at each step. The current
        figure and axes are created when they do not exist.

        @param x First argument of stairs, such as the x values
        @param args Remaining arguments forwarded to stairs of the axes,
        such as the y values and a line style
        @return Handle or handles to the new stairs objects
    */
    template <class T1, class... Args>
    auto stairs(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->stairs(x, std::forward<Args>(args)...);
    }

    /** Draw a stairs plot in a given axes

        Calls the matching stairs function of the axes, which draws a line
        that changes x first and then y at each step.

        @param ax Axes where the stairs plot is added
        @param args Arguments forwarded to stairs of the axes, such as the x
        and y values and a line style
        @return Handle or handles to the new stairs objects
    */
    template <class... Args> auto stairs(axes_handle ax, Args&&... args) {
        return ax->stairs(std::forward<Args>(args)...);
    }

    /** Draw an error bar plot in the current axes

        Calls the matching errorbar function of the current axes, which
        draws data points with error bars in the given direction. The
        current figure and axes are created when they do not exist.

        @param x First argument of errorbar, such as the x values
        @param args Remaining arguments forwarded to errorbar of the axes,
        such as the y values, the error values, the direction, and a line
        style
        @return Handle to the new error bar object
    */
    template <class T1, class... Args>
    auto errorbar(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->errorbar(x, std::forward<Args>(args)...);
    }

    /** Draw an error bar plot in a given axes

        Calls the matching errorbar function of the axes.

        @param ax Axes where the error bars are added
        @param args Arguments forwarded to errorbar of the axes, such as the
        x and y values, the error values, and a line style
        @return Handle to the new error bar object
    */
    template <class... Args> auto errorbar(axes_handle ax, Args&&... args) {
        return ax->errorbar(std::forward<Args>(args)...);
    }

    /** Draw a filled area plot in the current axes

        Calls the matching area function of the current axes, which fills
        the area between each line of y values and a base value. The
        current figure and axes are created when they do not exist.

        @param x First argument of area, such as the x values or the y
        values
        @param args Remaining arguments forwarded to area of the axes, such
        as the y values, the base value, the stacked flag, and a line style
        @return Handle or handles to the new filled area objects
    */
    template <class T1, class... Args>
    auto area(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->area(x, std::forward<Args>(args)...);
    }

    /** Draw a filled area plot in a given axes

        Calls the matching area function of the axes, which fills the area
        between each line of y values and a base value.

        @param ax Axes where the areas are added
        @param args Arguments forwarded to area of the axes, such as the x
        and y values, the base value, and a line style
        @return Handle or handles to the new filled area objects
    */
    template <class... Args> auto area(axes_handle ax, Args&&... args) {
        return ax->area(std::forward<Args>(args)...);
    }

    /** Draw a line plot of a function in the current axes

        Calls the matching fplot function of the current axes, which draws
        a function given as an equation string or a callable. The current
        figure and axes are created when they do not exist.

        @param x Function equation string or function `y = f(x)`
        @param args Remaining arguments forwarded to fplot of the axes, such
        as the x range, a second function for a parametric plot, and a line
        style
        @return Handle or handles to the new function objects
    */
    template <class T1, class... Args>
    auto fplot(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->fplot(x, std::forward<Args>(args)...);
    }

    /** Draw a line plot of a function in a given axes

        Calls the matching fplot function of the axes, which draws a
        function given as an equation string or a callable.

        @param ax Axes where the function line is added
        @param args Arguments forwarded to fplot of the axes, such as the
        equation, the range, and a line style
        @return Handle or handles to the new function objects
    */
    template <class... Args> auto fplot(axes_handle ax, Args&&... args) {
        return ax->fplot(std::forward<Args>(args)...);
    }

    /** Draw the zero contour of an implicit function in the current axes

        Calls the matching fimplicit function of the current axes, which
        evaluates f(x, y) on a grid and draws its zero contour. If there is
        no contour, a single point at (0, 0) is plotted. The current figure
        and axes are created when they do not exist.

        @param x Function f(x, y) whose zero contour is drawn
        @param args Remaining arguments forwarded to fimplicit of the axes,
        such as the xy interval and a line style
        @return Handle to the new line object
    */
    template <class T1, class... Args>
    auto fimplicit(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->fimplicit(x, std::forward<Args>(args)...);
    }

    /** Draw the zero contour of an implicit function in a given axes

        Calls the matching fimplicit function of the axes, which evaluates
        f(x, y) on a grid and draws its zero contour. If there is no
        contour, a single point at (0, 0) is plotted.

        @param ax Axes where the line is added
        @param args Arguments forwarded to fimplicit of the axes, such as
        the function, the xy interval, and a line style
        @return Handle to the new line object
    */
    template <class... Args> auto fimplicit(axes_handle ax, Args&&... args) {
        return ax->fimplicit(std::forward<Args>(args)...);
    }

    /** Draw a 3D parametric line plot in the current axes

        Calls the matching fplot3 function of the current axes, which draws
        the curve x = f(t), y = g(t), z = h(t) over a range of t. The
        current figure and axes are created when they do not exist.

        @param x Function `x = f(t)`
        @param args Remaining arguments forwarded to fplot3 of the axes,
        such as the y and z functions, the t range, and a line style
        @return Handle to the new function line object
    */
    template <class T1, class... Args>
    auto fplot3(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->fplot3(x, std::forward<Args>(args)...);
    }

    /** Draw a 3D parametric line plot in a given axes

        Calls the matching fplot3 function of the axes, which draws the
        curve x = f(t), y = g(t), z = h(t) over a range of t.

        @param ax Axes where the function line is added
        @param args Arguments forwarded to fplot3 of the axes, such as the
        three functions, the t range, and a line style
        @return Handle to the new function line object
    */
    template <class... Args> auto fplot3(axes_handle ax, Args&&... args) {
        return ax->fplot3(std::forward<Args>(args)...);
    }

    /** Draw a histogram in the current axes

        Calls the matching hist function of the current axes, which counts
        the values in bins. The data can be numbers or category strings. The
        current figure and axes are created when they do not exist.

        @param x Data values to count, or the category names
        @param args Remaining arguments forwarded to hist of the axes, such
        as the binning algorithm, the number of bins, the bin edges, or the
        normalization
        @return Handle to the new histogram object
    */
    template <class T1, class... Args>
    auto hist(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->hist(x, std::forward<Args>(args)...);
    }

    /** Draw a histogram in a given axes

        Calls the matching hist function of the axes, which counts the
        values in bins.

        @param ax Axes where the histogram is added
        @param args Arguments forwarded to hist of the axes, such as the
        data values, the number of bins, or the normalization
        @return Handle to the new histogram object
    */
    template <class... Args> auto hist(axes_handle ax, Args&&... args) {
        return ax->hist(std::forward<Args>(args)...);
    }

    /** Increase the number of bins of a histogram

        Sets the number of bins to ceil(n * (1 + bin_increase)), or one
        more bin when that does not change the count, with at least one
        bin.

        @param h Histogram to change
        @param bin_increase Fraction added to the bin count, 0.1 by default
        @return New number of bins
    */
    inline size_t morebins(histogram_handle h, double bin_increase = 0.1) {
        return h->morebins(bin_increase);
    }

    /** Decrease the number of bins of a histogram

        Sets the number of bins to ceil(n * (1 - bin_decrease)), or one
        fewer bin when that does not change the count, with at least one
        bin.

        @param h Histogram to change
        @param bin_decrease Fraction subtracted from the bin count, 0.1 by
        default
        @return New number of bins
    */
    inline size_t fewerbins(histogram_handle h, double bin_decrease = 0.1) {
        return h->fewerbins(bin_decrease);
    }

    /** Draw a binned scatter plot in the current axes

        Calls the matching binscatter function of the current axes, which
        counts the points in each pair of bins and shows the counts as
        points or a heatmap depending on the scatter style. The current
        figure and axes are created when they do not exist.

        @param x Values along the x axis
        @param args Remaining arguments forwarded to binscatter of the
        axes, such as the y values, the number of bins or bin edges, the
        scatter style, and the normalization
        @return Handle to the new scatter or matrix object
    */
    template <class T1, class... Args>
    auto binscatter(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->binscatter(x, std::forward<Args>(args)...);
    }

    /** Draw a binned scatter plot in a given axes

        Calls the matching binscatter function of the axes, which counts
        the points in each pair of bins.

        @param ax Axes where the binned scatter plot is added
        @param args Arguments forwarded to binscatter of the axes, such as
        the x and y values, the binning, the scatter style, and the
        normalization
        @return Handle to the new scatter or matrix object
    */
    template <class... Args> auto binscatter(axes_handle ax, Args&&... args) {
        return ax->binscatter(std::forward<Args>(args)...);
    }

    /** Draw a 2D histogram in the current axes

        Calls the matching binscatter function of the current axes, which
        usually draws each bin as a heatmap. The current figure and axes
        are created when they do not exist.

        @param x Values along the x axis
        @param args Remaining arguments forwarded to binscatter of the
        axes, such as the y values, the binning, the scatter style, and the
        normalization
        @return Handle to the new scatter or matrix object

        @relates axes_object
    */
    template <class T1, class... Args>
    auto hist2(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->hist2(x, std::forward<Args>(args)...);
    }

    /** Draw a 2D histogram in a given axes

        Calls the matching binscatter function of the axes, which usually
        draws each bin as a heatmap.

        @param ax Axes where the bins are added
        @param args Arguments forwarded to binscatter of the axes, such as
        the x and y values, the binning, the scatter style, and the
        normalization
        @return Handle to the new scatter or matrix object

        @relates axes_object
    */
    template <class... Args> auto hist2(axes_handle ax, Args&&... args) {
        return ax->hist2(std::forward<Args>(args)...);
    }

    /** Draw a bar plot in the current axes

        Calls the matching bar function of the current axes, which draws
        one bar for each height, with automatic x positions 1, 2, ..., n or
        given x positions. The current figure and axes are created when
        they do not exist.

        @param x Heights of the bars, x positions, or the first argument of
        bar
        @param args Remaining arguments forwarded to bar of the axes, such
        as the heights, the x positions, and the bar width
        @return Handle to the new bars object
    */
    template <class T1, class... Args>
    auto bar(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->bar(x, std::forward<Args>(args)...);
    }

    /** Draw a bar plot in a given axes

        Calls the matching bar function of the axes.

        @param ax Axes where the bars are added
        @param args Arguments forwarded to bar of the axes, such as the x
        and y values or the matrix of bar heights
        @return Handle to the new bars object
    */
    template <class... Args> auto bar(axes_handle ax, Args&&... args) {
        return ax->bar(std::forward<Args>(args)...);
    }

    /** Draw stacked bars in the current axes

        Calls the matching barstacked function of the current axes. Each
        row of Y adds a bar group on top of the previous rows, and positive
        and negative values stack separately. The current figure and axes
        are created when they do not exist.

        @param x First argument of barstacked, such as the x positions or
        the matrix of bar heights
        @param args Remaining arguments forwarded to barstacked of the
        axes, such as the matrix of heights
        @return Handles to the new bars objects, one per row of Y
    */
    template <class T1, class... Args>
    auto barstacked(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->barstacked(x, std::forward<Args>(args)...);
    }

    /** Draw stacked bars in a given axes

        Calls the matching barstacked function of the axes. Each row of Y
        adds a bar group on top of the previous rows, and positive and
        negative values stack separately.

        @param ax Axes where the bars are added
        @param args Arguments forwarded to barstacked of the axes, such as
        the x positions and the matrix of heights
        @return Handles to the new bars objects, one per row of Y
    */
    template <class... Args> auto barstacked(axes_handle ax, Args&&... args) {
        return ax->barstacked(std::forward<Args>(args)...);
    }

    /** Draw a candlestick chart in the current axes

        Calls the matching candle function of the current axes, which draws the
        prices of each period as a candle. The current figure and axes are
        created when they do not exist.

        @param x First argument of candle, which is the open prices, or the x
        positions when there are five vectors
        @param args Remaining arguments forwarded to candle of the axes: the
        open prices after the x positions, and the high, low and close prices
        @return Handle to the new candlesticks object
    */
    template <class T1, class... Args>
    auto candle(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->candle(x, std::forward<Args>(args)...);
    }

    /** Draw a candlestick chart in a given axes

        Calls the matching candle function of the axes.

        @param ax Axes where the candles are added
        @param args Arguments forwarded to candle of the axes, which are the
        open, high, low and close prices, after optional x positions
        @return Handle to the new candlesticks object
    */
    template <class... Args> auto candle(axes_handle ax, Args &&...args) {
        return ax->candle(std::forward<Args>(args)...);
    }

    /** Draw a heatmap in the current axes

        Calls the matching heatmap function of the current axes, which
        colors each cell of a matrix with the colormap, shows the colorbar,
        and sets one tick per row and column. The current figure and axes
        are created when they do not exist.

        @param x Matrix with one value per cell
        @param args Remaining arguments forwarded to heatmap of the axes
        @return Handle to the new matrix object
    */
    template <class T1, class... Args>
    auto heatmap(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->heatmap(x, std::forward<Args>(args)...);
    }

    /** Draw a heatmap in a given axes

        Calls the matching heatmap function of the axes, which colors each
        cell of a matrix with the colormap, shows the colorbar, and sets one
        tick per row and column.

        @param ax Axes where the heatmap is added
        @param args Arguments forwarded to heatmap of the axes, such as the
        matrix of values
        @return Handle to the new matrix object
    */
    template <class... Args> auto heatmap(axes_handle ax, Args&&... args) {
        return ax->heatmap(std::forward<Args>(args)...);
    }

    /** Draw a pseudocolor plot in the current axes

        Calls the matching pcolor function of the current axes, which colors
        each cell of a matrix with the colormap and draws grid lines between
        cells, with no colorbar and no cell labels. The current figure and
        axes are created when they do not exist.

        @param x Matrix with one value per cell
        @param args Remaining arguments forwarded to pcolor of the axes
        @return Handle to the new matrix object
    */
    template <class T1, class... Args>
    auto pcolor(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->pcolor(x, std::forward<Args>(args)...);
    }

    /** Draw a pseudocolor plot in a given axes

        Calls the matching pcolor function of the axes, which colors each
        cell of a matrix with the colormap and draws grid lines between
        cells, with no colorbar and no cell labels.

        @param ax Axes where the cells are added
        @param args Arguments forwarded to pcolor of the axes, such as the
        matrix of values
        @return Handle to the new matrix object
    */
    template <class... Args> auto pcolor(axes_handle ax, Args&&... args) {
        return ax->pcolor(std::forward<Args>(args)...);
    }

    /** Draw a parallel coordinates plot in the current axes

        Calls the matching parallelplot function of the current axes. Each
        row of X is one vertical axis and each column is one observation,
        and a line connects the values of each observation across the axes.
        The current figure and axes are created when they do not exist.

        @param x One row per parallel axis, with one value per observation
        @param args Remaining arguments forwarded to parallelplot of the
        axes, such as the colors and a line style
        @return Handle to the new parallel lines object
    */
    template <class T1, class... Args>
    auto parallelplot(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->parallelplot(x, std::forward<Args>(args)...);
    }

    /** Draw a parallel coordinates plot in a given axes

        Calls the matching parallelplot function of the axes. Each row of X
        is one vertical axis and each column is one observation.

        @param ax Axes where the lines are added
        @param args Arguments forwarded to parallelplot of the axes, such as
        the matrix of values, the colors, and a line style
        @return Handle to the new parallel lines object
    */
    template <class... Args> auto parallelplot(axes_handle ax, Args&&... args) {
        return ax->parallelplot(std::forward<Args>(args)...);
    }

    /** Draw a pie chart in the current axes

        Calls the matching pie function of the current axes, which draws one
        slice for each value of x with optional exploded slices and labels.
        The current figure and axes are created when they do not exist.

        @param x Size of each slice
        @param args Remaining arguments forwarded to pie of the axes, such
        as the explode offsets and the slice labels
        @return Handle to the new circles object
    */
    template <class T1, class... Args>
    auto pie(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->pie(x, std::forward<Args>(args)...);
    }

    /** Draw a pie chart in a given axes

        Calls the matching pie function of the axes, which draws one slice
        for each value of x.

        @param ax Axes where the slices are added
        @param args Arguments forwarded to pie of the axes, such as the
        slice sizes, the explode offsets, and the labels
        @return Handle to the new circles object
    */
    template <class... Args> auto pie(axes_handle ax, Args&&... args) {
        return ax->pie(std::forward<Args>(args)...);
    }

    /** Draw a pie chart with lists in braces in the current axes

        @param x Size of each slice
        @param explode Offset factor for each slice; empty for no explosion
        @param labels Text after each slice; missing labels show the
        percentage of the slice
        @return Handle to the new circles object
    */
    inline circles_handle pie(const std::vector<double> &x,
                              const std::vector<double> &explode,
                              const std::vector<std::string> &labels = {}) {
        return gca()->pie(x, explode, labels);
    }

    /** Draw a pie chart with a list of labels in the current axes

        @param x Size of each slice
        @param labels Text after each slice; missing labels show the
        percentage of the slice
        @return Handle to the new circles object
    */
    inline circles_handle pie(const std::vector<double> &x,
                              const std::vector<std::string> &labels) {
        return gca()->pie(x, labels);
    }

    /** Draw a pie chart with labels in braces in the current axes

        @param x Size of each slice
        @param labels Text after each slice; missing labels show the
        percentage of the slice
        @return Handle to the new circles object
    */
    template <class T,
              class = std::enable_if_t<std::is_same_v<T, const char *>>>
    circles_handle pie(const std::vector<double> &x,
                       std::initializer_list<T> labels) {
        return gca()->pie(x, labels);
    }

    /** Draw a pie chart with lists in braces in a given axes

        @param ax Axes where the slices are added
        @param x Size of each slice
        @param explode Offset factor for each slice; empty for no explosion
        @param labels Text after each slice; missing labels show the
        percentage of the slice
        @return Handle to the new circles object
    */
    inline circles_handle pie(axes_handle ax, const std::vector<double> &x,
                              const std::vector<double> &explode,
                              const std::vector<std::string> &labels = {}) {
        return ax->pie(x, explode, labels);
    }

    /** Draw a pie chart with a list of labels in a given axes

        @param ax Axes where the slices are added
        @param x Size of each slice
        @param labels Text after each slice; missing labels show the
        percentage of the slice
        @return Handle to the new circles object
    */
    inline circles_handle pie(axes_handle ax, const std::vector<double> &x,
                              const std::vector<std::string> &labels) {
        return ax->pie(x, labels);
    }

    /** Draw a pie chart with labels in braces in a given axes

        @param ax Axes where the slices are added
        @param x Size of each slice
        @param labels Text after each slice; missing labels show the
        percentage of the slice
        @return Handle to the new circles object
    */
    template <class T,
              class = std::enable_if_t<std::is_same_v<T, const char *>>>
    circles_handle pie(axes_handle ax, const std::vector<double> &x,
                       std::initializer_list<T> labels) {
        return ax->pie(x, labels);
    }

    /** Draw a matrix of scatter plots in the current figure

        Calls the matching plotmatrix function of the current figure. Each
        row of X and Y is one variable, each cell compares one row of X with
        one row of Y, and the diagonal can show histograms. The current
        figure is created when it does not exist.

        @param x One row of values per variable
        @param args Remaining arguments forwarded to plotmatrix of the
        figure, such as the Y matrix, the line style, and the
        histogram_on_diagonals flag
        @return Tuple of the scatter handles, the histogram handles and the
        axes handles
    */
    template <class T1, class... Args>
    auto plotmatrix(const NotFigureHandle<T1> &x, Args &&...args) {
        return gcf()->plotmatrix(x, std::forward<Args>(args)...);
    }

    /** Draw a matrix of scatter plots in a given figure

        Calls the matching plotmatrix function of the figure. Each row of X
        and Y is one variable, and each cell compares one row of X with one
        row of Y.

        @param f Figure where the matrix of axes is created
        @param args Arguments forwarded to plotmatrix of the figure, such as
        the X and Y matrices, the line style, and the histogram_on_diagonals
        flag
        @return Tuple of the scatter handles, the histogram handles and the
        axes handles
    */
    template <class... Args> auto plotmatrix(figure_handle f, Args&&... args) {
        return f->plotmatrix(std::forward<Args>(args)...);
    }

    /** Draw a scatter plot in the current axes

        Calls the matching scatter function of the current axes, which draws
        one marker at each (x, y) point with optional marker sizes and
        colors. The current figure and axes are created when they do not
        exist.

        @param x Values along the x axis
        @param args Remaining arguments forwarded to scatter of the axes,
        such as the y values, the marker sizes, and the colors
        @return Handle to the new line object
    */
    template <class T1, class... Args>
    auto scatter(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->scatter(x, std::forward<Args>(args)...);
    }

    /** Draw a scatter plot in a given axes

        Calls the matching scatter function of the axes, which draws one
        marker at each (x, y) point.

        @param ax Axes where the markers are added
        @param args Arguments forwarded to scatter of the axes, such as the
        x and y values, the marker sizes, and the colors
        @return Handle to the new line object
    */
    template <class... Args> auto scatter(axes_handle ax, Args&&... args) {
        return ax->scatter(std::forward<Args>(args)...);
    }

    /** Draw a 3D scatter plot in the current axes

        Calls the matching scatter3 function of the current axes, which
        draws one marker at each (x, y, z) point with optional marker sizes
        and colors. The current figure and axes are created when they do not
        exist.

        @param x Positions along the x axis
        @param args Remaining arguments forwarded to scatter3 of the axes,
        such as the y and z values, the marker sizes, the colors, and a line
        style
        @return Handle to the new line object
    */
    template <class T1, class... Args>
    auto scatter3(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->scatter3(x, std::forward<Args>(args)...);
    }

    /** Draw a 3D scatter plot in a given axes

        Calls the matching scatter3 function of the axes, which draws one
        marker at each (x, y, z) point.

        @param ax Axes where the markers are added
        @param args Arguments forwarded to scatter3 of the axes, such as the
        x, y, and z values, the marker sizes, the colors, and a line style
        @return Handle to the new line object
    */
    template <class... Args> auto scatter3(axes_handle ax, Args&&... args) {
        return ax->scatter3(std::forward<Args>(args)...);
    }

    /** Draw a word cloud in the current axes

        Calls the matching wordcloud function of the current axes, which
        places each word as a label without overlap and sets the text size
        proportional to its size value. The current figure and axes are
        created when they do not exist.

        @param x Words shown in the cloud, or the text to count
        @param args Remaining arguments forwarded to wordcloud of the axes,
        such as the sizes, the colors, the black list, and the delimiters
        @return Handle to the new labels object
    */
    template <class T1, class... Args>
    auto wordcloud(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->wordcloud(x, std::forward<Args>(args)...);
    }

    /** Draw a word cloud in a given axes

        Calls the matching wordcloud function of the axes, which places each
        word as a label without overlap.

        @param ax Axes where the words are added
        @param args Arguments forwarded to wordcloud of the axes, such as
        the words, the sizes, and the colors
        @return Handle to the new labels object
    */
    template <class... Args> auto wordcloud(axes_handle ax, Args&&... args) {
        return ax->wordcloud(std::forward<Args>(args)...);
    }

    /** Draw a Pareto chart in the current axes

        Calls the matching pareto function of the current axes, which shows
        the values as bars sorted from largest to smallest and their
        cumulative percentage as a line on the right y axis. The current
        figure and axes are created when they do not exist.

        @param x Values shown as bars
        @param args Remaining arguments forwarded to pareto of the axes,
        such as the names, the p threshold, and the item threshold
        @return Pair of handles to the new bars object and cumulative line
    */
    template <class T1, class... Args>
    auto pareto(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->pareto(x, std::forward<Args>(args)...);
    }

    /** Draw a Pareto chart in a given axes

        Calls the matching pareto function of the axes, which shows the
        values as bars sorted from largest to smallest and their cumulative
        percentage as a line on the right y axis.

        @param ax Axes where the bars and line are added
        @param args Arguments forwarded to pareto of the axes, such as the
        values, the names, and the thresholds
        @return Pair of handles to the new bars object and cumulative line
    */
    template <class... Args> auto pareto(axes_handle ax, Args&&... args) {
        return ax->pareto(std::forward<Args>(args)...);
    }

    /** Draw a stem plot in the current axes

        Calls the matching stem function of the current axes, which draws a
        marker at each point and a vertical line from the zero axis to the
        marker. The current figure and axes are created when they do not
        exist.

        @param x First argument of stem, such as the x values or the y
        values
        @param args Remaining arguments forwarded to stem of the axes, such
        as the y values and a line style
        @return Handle or handles to the new line objects
    */
    template <class T1, class... Args>
    auto stem(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->stem(x, std::forward<Args>(args)...);
    }

    /** Draw a stem plot in a given axes

        Calls the matching stem function of the axes, which draws a marker
        at each point and a vertical line from the zero axis to the marker.

        @param ax Axes where the stems are added
        @param args Arguments forwarded to stem of the axes, such as the x
        and y values and a line style
        @return Handle or handles to the new line objects
    */
    template <class... Args> auto stem(axes_handle ax, Args&&... args) {
        return ax->stem(std::forward<Args>(args)...);
    }

    /** Draw a 3D stem plot in the current axes

        Calls the matching stem3 function of the current axes, which draws
        a marker at each 3D point and a vertical line from the xy plane to
        the marker. The current figure and axes are created when they do not
        exist.

        @param x First argument of stem3, such as the x values, the z
        values, or a matrix of z values
        @param args Remaining arguments forwarded to stem3 of the axes, such
        as the y and z values and a line style
        @return Handle or handles to the new line objects
    */
    template <class T1, class... Args>
    auto stem3(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->stem3(x, std::forward<Args>(args)...);
    }

    /** Draw a 3D stem plot in a given axes

        Calls the matching stem3 function of the axes, which draws a marker
        at each 3D point and a vertical line from the xy plane to the
        marker.

        @param ax Axes where the stems are added
        @param args Arguments forwarded to stem3 of the axes, such as the x,
        y, and z values and a line style
        @return Handle or handles to the new line objects
    */
    template <class... Args> auto stem3(axes_handle ax, Args&&... args) {
        return ax->stem3(std::forward<Args>(args)...);
    }

    /** Draw a bubble chart on a world map in the current axes

        Calls the matching geobubble function of the current axes, which
        draws the world map and one bubble for each point, scaled so the
        largest bubble has size 10. The current figure and axes are created
        when they do not exist.

        @param x Latitude of each bubble
        @param args Remaining arguments forwarded to geobubble of the axes,
        such as the longitude, the sizes, and the colors
        @return Handle to the new circles object
    */
    template <class T1, class... Args>
    auto geobubble(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->geobubble(x, std::forward<Args>(args)...);
    }

    /** Draw a bubble chart on a world map in a given axes

        Calls the matching geobubble function of the axes, which draws the
        world map and one bubble for each point.

        @param ax Axes where the map and bubbles are added
        @param args Arguments forwarded to geobubble of the axes, such as
        the latitude, longitude, sizes, and colors
        @return Handle to the new circles object
    */
    template <class... Args> auto geobubble(axes_handle ax, Args&&... args) {
        return ax->geobubble(std::forward<Args>(args)...);
    }

    /** Draw a density plot on a world map in the current axes

        Calls the matching geodensityplot function of the current axes,
        which counts the weighted points in a 200 by 200 grid and shows each
        non-empty cell as a colored point. The current figure and axes are
        created when they do not exist.

        @param x Latitude of each point
        @param args Remaining arguments forwarded to geodensityplot of the
        axes, such as the longitude and the weights
        @return Handle to the new scatter line object
    */
    template <class T1, class... Args>
    auto geodensityplot(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->geodensityplot(x, std::forward<Args>(args)...);
    }

    /** Draw a density plot on a world map in a given axes

        Calls the matching geodensityplot function of the axes, which counts
        the weighted points in a 200 by 200 grid.

        @param ax Axes where the map and density points are added
        @param args Arguments forwarded to geodensityplot of the axes, such
        as the latitude, longitude, and weights
        @return Handle to the new scatter line object
    */
    template <class... Args> auto geodensityplot(axes_handle ax, Args&&... args) {
        return ax->geodensityplot(std::forward<Args>(args)...);
    }

    /** Draw a line plot on a world map in the current axes

        Calls the matching geoplot function of the current axes, which draws
        the world map first when the axes has none. The current figure and
        axes are created when they do not exist.

        @param x Latitude of each point
        @param args Remaining arguments forwarded to geoplot of the axes,
        such as the longitude and a line style
        @return Handle to the new line object
    */
    template <class T1, class... Args>
    auto geoplot(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->geoplot(x, std::forward<Args>(args)...);
    }

    /** Draw a line plot on a world map in a given axes

        Calls the matching geoplot function of the axes, which draws the
        world map first when the axes has none.

        @param ax Axes where the map and line are added
        @param args Arguments forwarded to geoplot of the axes, such as the
        latitude, longitude, and line style
        @return Handle to the new line object
    */
    template <class... Args> auto geoplot(axes_handle ax, Args&&... args) {
        return ax->geoplot(std::forward<Args>(args)...);
    }

    /** Draw the world map in the current axes

        Uses the existing map object when there is one. Sets geographic
        ticks and the Longitude and Latitude labels. The current figure and
        axes are created when they do not exist.

        @return Handle to the new map line object
    */
    inline auto geoplot() { return gca()->geoplot(); }

    /** Set the map limits in the current axes

        Calls the matching geolimits function of the current axes, which
        sets the limits and reloads the map detail for the region, choosing
        a 10 m, 50 m or 110 m world map resolution. The current figure and
        axes are created when they do not exist.

        @param x First argument of geolimits, such as the latitude limits
        @param args Remaining arguments forwarded to geolimits of the axes,
        such as the longitude limits
    */
    template <class T1, class... Args>
    void geolimits(const NotAxesHandle<T1> &x, Args &&...args) {
        gca()->geolimits(x, std::forward<Args>(args)...);
    }

    /** Set the map limits in a given axes

        Calls the matching geolimits function of the axes, which sets the
        limits and reloads the map detail for the region.

        @param ax Axes whose map limits are set
        @param args Arguments forwarded to geolimits of the axes, such as
        the latitude and longitude limits
    */
    template <class... Args> void geolimits(axes_handle ax, Args&&... args) {
        ax->geolimits(std::forward<Args>(args)...);
    }

    /** Set the map limits and reload the map detail in the current axes

        Chooses a 10 m, 50 m or 110 m world map resolution according to the
        size of the region in pixels and keeps the map points that cross the
        new limits. The current figure and axes are created when they do not
        exist.

        @param latitude Minimum and maximum latitude
        @param longitude Minimum and maximum longitude
    */
    inline void geolimits(const std::array<double, 2> &latitude,
                          const std::array<double, 2> &longitude) {
        gca()->geolimits(latitude, longitude);
    }

    /** Set the map limits and reload the map detail in a given axes

        Chooses a 10 m, 50 m or 110 m world map resolution according to the
        size of the region in pixels and keeps the map points that cross the
        new limits.

        @param ax Axes whose map limits are set
        @param latitude Minimum and maximum latitude
        @param longitude Minimum and maximum longitude
    */
    inline void geolimits(axes_handle ax, const std::array<double, 2> &latitude,
                          const std::array<double, 2> &longitude) {
        ax->geolimits(latitude, longitude);
    }

    /** Draw a scatter plot on a world map in the current axes

        Calls the matching geoscatter function of the current axes, which
        draws the world map first when the axes has none. The current figure
        and axes are created when they do not exist.

        @param x Latitude of each point
        @param args Remaining arguments forwarded to geoscatter of the axes,
        such as the longitude, the marker sizes, and the colors
        @return Handle to the new scatter line object
    */
    template <class T1, class... Args>
    auto geoscatter(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->geoscatter(x, std::forward<Args>(args)...);
    }

    /** Draw a scatter plot on a world map in a given axes

        Calls the matching geoscatter function of the axes, which draws the
        world map first when the axes has none.

        @param ax Axes where the map and markers are added
        @param args Arguments forwarded to geoscatter of the axes, such as
        the latitude, longitude, sizes, and colors
        @return Handle to the new scatter line object
    */
    template <class... Args> auto geoscatter(axes_handle ax, Args&&... args) {
        return ax->geoscatter(std::forward<Args>(args)...);
    }

    /** Draw a compass plot in the current axes

        Calls the matching compass function of the current axes, which draws
        one arrow from the origin for each vector. The angle and length of
        each arrow are the angle and magnitude of the vector. The current
        figure and axes are created when they do not exist.

        @param x X component of each vector
        @param args Remaining arguments forwarded to compass of the axes,
        such as the y components and a line style
        @return Handle to the new vectors object
    */
    template <class T1, class... Args>
    auto compass(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->compass(x, std::forward<Args>(args)...);
    }

    /** Draw a compass plot in a given axes

        Calls the matching compass function of the axes, which draws one
        arrow from the origin for each vector.

        @param ax Axes where the arrows are added
        @param args Arguments forwarded to compass of the axes, such as the
        x and y components and a line style
        @return Handle to the new vectors object
    */
    template <class... Args> auto compass(axes_handle ax, Args&&... args) {
        return ax->compass(std::forward<Args>(args)...);
    }

    /** Draw a polar plot of a function in the current axes

        Calls the matching ezpolar function of the current axes, which plots
        the radius as a function of the angle over 0 to 2*pi by default. The
        function can be an equation string or a callable. The current figure
        and axes are created when they do not exist.

        @param x Function expression with the radius as a function of the
        angle, or the function itself
        @param args Remaining arguments forwarded to ezpolar of the axes,
        such as the angle range, a second function, and a line style
        @return Handle or handles to the new function objects
    */
    template <class T1, class... Args>
    auto ezpolar(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->ezpolar(x, std::forward<Args>(args)...);
    }

    /** Draw a polar plot of a function in a given axes

        Calls the matching ezpolar function of the axes, which plots the
        radius as a function of the angle.

        @param ax Axes where the function line is added
        @param args Arguments forwarded to ezpolar of the axes, such as the
        equation, the angle range, and a line style
        @return Handle or handles to the new function objects
    */
    template <class... Args> auto ezpolar(axes_handle ax, Args&&... args) {
        return ax->ezpolar(std::forward<Args>(args)...);
    }

    /** Draw a polar histogram in the current axes

        Calls the matching polarhistogram function of the current axes,
        which counts the angles in angular bins. Negative angles are wrapped
        to 0 to 2*pi. The current figure and axes are created when they do
        not exist.

        @param x Angles in radians
        @param args Remaining arguments forwarded to polarhistogram of the
        axes, such as the number of bins
        @return Handle to the new histogram object
    */
    template <class T1, class... Args>
    auto polarhistogram(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->polarhistogram(x, std::forward<Args>(args)...);
    }

    /** Draw a polar histogram in a given axes

        Calls the matching polarhistogram function of the axes, which counts
        the angles in angular bins.

        @param ax Axes where the histogram is added
        @param args Arguments forwarded to polarhistogram of the axes, such
        as the angles and the number of bins
        @return Handle to the new histogram object
    */
    template <class... Args> auto polarhistogram(axes_handle ax, Args&&... args) {
        return ax->polarhistogram(std::forward<Args>(args)...);
    }

    /** Draw a polar plot in the current axes

        Calls the matching polarplot function of the current axes, which
        draws the radius rho at each angle theta in polar coordinates. With
        no theta, the angles are spaced evenly from 0 to 2*pi. Complex
        values use their angle and magnitude. The current figure and axes
        are created when they do not exist.

        @param x Angles in radians, radii, or complex values
        @param args Remaining arguments forwarded to polarplot of the axes,
        such as the radius at each angle and a line style
        @return Handle to the new line object
    */
    template <class T1, class... Args>
    auto polarplot(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->polarplot(x, std::forward<Args>(args)...);
    }

    /** Draw a polar plot in a given axes

        Calls the matching polarplot function of the axes, which draws the
        radius rho at each angle theta in polar coordinates.

        @param ax Axes where the line is added
        @param args Arguments forwarded to polarplot of the axes, such as
        the angles, the radii, and a line style
        @return Handle to the new line object
    */
    template <class... Args> auto polarplot(axes_handle ax, Args&&... args) {
        return ax->polarplot(std::forward<Args>(args)...);
    }

    /** Draw a polar scatter plot in the current axes

        Calls the matching polarscatter function of the current axes, which
        draws one marker at each (theta, rho) point with optional marker
        sizes and colors. The current figure and axes are created when they
        do not exist.

        @param x Angles in radians
        @param args Remaining arguments forwarded to polarscatter of the
        axes, such as the radius at each angle, the marker sizes, the
        colors, and a line style
        @return Handle to the new line object
    */
    template <class T1, class... Args>
    auto polarscatter(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->polarscatter(x, std::forward<Args>(args)...);
    }

    /** Draw a polar scatter plot in a given axes

        Calls the matching polarscatter function of the axes, which draws
        one marker at each (theta, rho) point.

        @param ax Axes where the markers are added
        @param args Arguments forwarded to polarscatter of the axes, such as
        the angles, the radii, the marker sizes, and the colors
        @return Handle to the new line object
    */
    template <class... Args> auto polarscatter(axes_handle ax, Args&&... args) {
        return ax->polarscatter(std::forward<Args>(args)...);
    }

    /** Draw contour lines in a given axes

        Calls the matching contour function of the axes.

        @param ax Axes where the contour lines are added
        @param args Arguments forwarded to contour of the axes, such as the
        X, Y, and Z grids, the levels, and a line style
        @return Handle to the new contour object
    */
    template <class... Args> auto contour(axes_handle ax, Args&&... args) {
        return ax->contour(std::forward<Args>(args)...);
    }

    /** Draw contour lines at the given levels in a given axes

        The first three arguments are the X, Y, and Z grids of the surface,
        and the fourth argument gives the heights of the contour lines. The
        call selects the contour function of the axes that takes manual
        levels.

        @param ax Axes where the contour lines are added
        @param v1 Grid of x coordinates
        @param v2 Grid of y coordinates
        @param v3 Grid of z heights
        @param il Heights of the contour lines
        @return Handle to the new contour object
    */
    template <class T1, class T2, class T3>
    auto contour(axes_handle ax, T1 v1, T2 v2, T3 v3,
                 const std::vector<double> &il) {
        return ax->contour(v1, v2, v3, il);
    }

    /** Draw contour lines in the current axes

        Calls the matching contour function of the current axes. The current
        figure and axes are created when they do not exist.

        @param x First argument of the contours, such as the X grid
        @param args Remaining arguments forwarded to contour of the axes,
        such as the Y and Z grids, the levels, and a line style
        @return Handle to the new contour object
    */
    template <class T1, class... Args>
    auto contour(const NotAxesHandle<T1> &x, Args &&...args) {
        return contour(gca(), x, std::forward<Args>(args)...);
    }

    /** Draw filled contours in a given axes

        Calls the matching contourf function of the axes. The regions
        between the contour levels are filled and their edges are drawn as
        black lines.

        @param ax Axes where the filled contours are added
        @param args Arguments forwarded to contourf of the axes, such as the
        X, Y, and Z grids, the levels, and a line style
        @return Handle to the new contour object
    */
    template <class... Args> auto contourf(axes_handle ax, Args&&... args) {
        return ax->contourf(std::forward<Args>(args)...);
    }

    /** Draw filled contours at the given levels in a given axes

        The first three arguments are the X, Y, and Z grids of the surface,
        and the fourth argument gives the heights of the contour lines. The
        regions between the levels are filled and their edges are drawn as
        black lines.

        @param ax Axes where the filled contours are added
        @param v1 Grid of x coordinates
        @param v2 Grid of y coordinates
        @param v3 Grid of z heights
        @param il Heights of the contour lines
        @return Handle to the new contour object
    */
    template <class T1, class T2, class T3>
    auto contourf(axes_handle ax, T1 v1, T2 v2, T3 v3,
                  const std::vector<double> &il) {
        return ax->contourf(v1, v2, v3, il);
    }

    /** Draw filled contours at the given levels in the current axes

        The first three arguments are the X, Y, and Z grids of the surface,
        and the fourth argument gives the heights of the contour lines. The
        regions between the levels are filled and their edges are drawn as
        black lines. The current figure and axes are created when they do
        not exist.

        @param v1 Grid of x coordinates
        @param v2 Grid of y coordinates
        @param v3 Grid of z heights
        @param il Heights of the contour lines
        @return Handle to the new contour object
    */
    template <class T1, class T2, class T3>
    auto contourf(T1 v1, T2 v2, T3 v3, const std::vector<double> &il) {
        return gca()->contourf(v1, v2, v3, il);
    }

    /** Draw filled contours in the current axes

        Calls the matching contourf function of the current axes. The
        regions between the contour levels are filled and their edges are
        drawn as black lines. The current figure and axes are created when
        they do not exist.

        @param x First argument of the contours, such as the X grid
        @param args Remaining arguments forwarded to contourf of the axes,
        such as the Y and Z grids, the levels, and a line style
        @return Handle to the new contour object
    */
    template <class T1, class... Args>
    auto contourf(const NotAxesHandle<T1> &x, Args &&...args) {
        return contourf(gca(), x, std::forward<Args>(args)...);
    }

    /** Draw contour lines of a function in a given axes

        Calls the matching fcontour function of the axes, which evaluates
        the function on a grid and draws the contour lines at the given
        levels.

        @param ax Axes where the contour lines are added
        @param args Arguments forwarded to fcontour of the axes, such as the
        function, the xy range, the levels, and a line style
        @return Handle to the new contour object
    */
    template <class... Args> auto fcontour(axes_handle ax, Args&&... args) {
        return ax->fcontour(std::forward<Args>(args)...);
    }

    /** Draw contour lines of a function in the current axes

        Calls the matching fcontour function of the current axes, which
        evaluates the function on a grid and draws the contour lines at the
        given levels. The current figure and axes are created when they do
        not exist.

        @param x Function of two variables, or the first argument of the
        fcontour function of the axes
        @param args Remaining arguments forwarded to fcontour of the axes,
        such as the xy range, the levels, and a line style
        @return Handle to the new contour object
    */
    template <class T1, class... Args>
    auto fcontour(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->fcontour(x, std::forward<Args>(args)...);
    }

    /** Draw contour lines of a function in the current axes

        The function is evaluated on a 100 by 100 grid over the xy range and
        the contour lines are drawn at the given levels. The current figure
        and axes are created when they do not exist.

        @param fn Function z = f(x, y) evaluated at the grid points
        @param xy_range Range as {x min, x max, y min, y max}
        @param levels Heights of the contour lines, or empty for automatic
        levels
        @param line_spec Line style of the contour lines
        @return Handle to the new contour object
    */
    inline contours_handle fcontour(axes_type::fcontour_function_type fn,
                                    const std::array<double, 4> &xy_range,
                                    std::vector<double> levels = {},
                                    std::string_view line_spec = "") {
        return gca()->fcontour(fn, xy_range, levels, line_spec);
    }

    /** Draw contour lines with automatic levels in the current axes

        The function is evaluated over x and y from -5 to 5 on a 100 by 100
        grid and 9 contour levels are used. The current figure and axes are
        created when they do not exist.

        @param fn Function z = f(x, y) evaluated at the grid points
        @param line_spec Line style of the contour lines
        @return Handle to the new contour object
    */
    inline contours_handle fcontour(axes_type::fcontour_function_type fn,
                                    std::string_view line_spec) {
        return gca()->fcontour(fn, line_spec);
    }

    /** Draw contour lines of a function in a given axes

        The function is evaluated on a 100 by 100 grid over the xy range and
        the contour lines are drawn at the given levels.

        @param ax Axes where the contour lines are added
        @param fn Function z = f(x, y) evaluated at the grid points
        @param xy_range Range as {x min, x max, y min, y max}
        @param levels Heights of the contour lines, or empty for automatic
        levels
        @param line_spec Line style of the contour lines
        @return Handle to the new contour object
    */
    inline contours_handle fcontour(axes_handle ax,
                                    axes_type::fcontour_function_type fn,
                                    const std::array<double, 4> &xy_range,
                                    std::vector<double> levels = {},
                                    std::string_view line_spec = "") {
        return ax->fcontour(fn, xy_range, levels, line_spec);
    }

    /** Draw contour lines with automatic levels in a given axes

        The function is evaluated over x and y from -5 to 5 on a 100 by 100
        grid and 9 contour levels are used.

        @param ax Axes where the contour lines are added
        @param fn Function z = f(x, y) evaluated at the grid points
        @param line_spec Line style of the contour lines
        @return Handle to the new contour object
    */
    inline contours_handle fcontour(axes_handle ax,
                                    axes_type::fcontour_function_type fn,
                                    std::string_view line_spec) {
        return ax->fcontour(fn, line_spec);
    }

    /** Draw feather vectors in the current axes

        Each vector starts at the origin (0, 0) with components (u, v). A
        line at y = 0 spans the x range of the data with the same color as
        the vectors. The current figure and axes are created when they do
        not exist.

        @param x U components of the vectors
        @param args Remaining arguments forwarded to feather of the axes:
        the V components and a line style
        @return Handle to the new vectors object
    */
    template <class T1, class... Args>
    auto feather(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->feather(x, std::forward<Args>(args)...);
    }

    /** Draw feather vectors in a given axes

        Each vector starts at the origin (0, 0) with components (u, v).

        @param ax Axes where the vectors are added
        @param args Arguments forwarded to feather of the axes: the U and V
        components and a line style
        @return Handle to the new vectors object
    */
    template <class... Args> auto feather(axes_handle ax, Args&&... args) {
        return ax->feather(std::forward<Args>(args)...);
    }

    /** Draw 2D vectors in the current axes

        Each vector starts at (x, y) and has components (u, v). The
        arguments are forwarded to the matching quiver function of the
        current axes. The current figure and axes are created when they do
        not exist.

        @param x X coordinates of the vector bases
        @param args Remaining arguments forwarded to quiver of the axes:
        the y coordinates, the components, the color values, the scale, and
        a line style
        @return Handle to the new vectors object
    */
    template <class T1, class... Args>
    auto quiver(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->quiver(x, std::forward<Args>(args)...);
    }

    /** Draw 2D vectors in a given axes

        Each vector starts at (x, y) and has components (u, v).

        @param ax Axes where the vectors are added
        @param args Arguments forwarded to quiver of the axes: the x and y
        coordinates, the components, the color values, the scale, and a line
        style
        @return Handle to the new vectors object
    */
    template <class... Args> auto quiver(axes_handle ax, Args&&... args) {
        return ax->quiver(std::forward<Args>(args)...);
    }

    /** Draw 3D vectors in the current axes

        Each vector starts at (x, y, z) and has components (u, v, w). The
        arguments are forwarded to the matching quiver3 function of the
        current axes. The current figure and axes are created when they do
        not exist.

        @param x X coordinates of the vector bases
        @param args Remaining arguments forwarded to quiver3 of the axes:
        the y and z coordinates, the components, the color values, the
        scale, and a line style
        @return Handle to the new vectors object
    */
    template <class T1, class... Args>
    auto quiver3(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->quiver3(x, std::forward<Args>(args)...);
    }

    /** Draw 3D vectors in a given axes

        Each vector starts at (x, y, z) and has components (u, v, w).

        @param ax Axes where the vectors are added
        @param args Arguments forwarded to quiver3 of the axes: the x, y,
        and z coordinates, the components, the color values, the scale, and
        a line style
        @return Handle to the new vectors object
    */
    template <class... Args> auto quiver3(axes_handle ax, Args&&... args) {
        return ax->quiver3(std::forward<Args>(args)...);
    }

    /** Draw a fence plot in the current axes

        Same as mesh, with each row of the surface drawn as a filled fence
        from its points down to the minimum z value. The current figure and
        axes are created when they do not exist.

        @param x Grid of x coordinates
        @param args Remaining arguments forwarded to fence of the axes: the
        Y and Z grids and optional color values
        @return Handle to the new surface object
    */
    template <class T1, class... Args>
    auto fence(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->fence(x, std::forward<Args>(args)...);
    }

    /** Draw a fence plot in a given axes

        Same as mesh, with each row of the surface drawn as a filled fence
        from its points down to the minimum z value.

        @param ax Axes where the surface is added
        @param args Arguments forwarded to fence of the axes: the X, Y, and
        Z grids and optional color values
        @return Handle to the new surface object
    */
    template <class... Args> auto fence(axes_handle ax, Args&&... args) {
        return ax->fence(std::forward<Args>(args)...);
    }

    /** Draw a function mesh in the current axes

        The arguments are forwarded to the matching fmesh function of the
        current axes, which evaluates the function on a grid and draws the
        mesh. The current figure and axes are created when they do not
        exist.

        @param x Function z = f(x, y), or the function that gives the x
        coordinate of a parametric mesh
        @param args Remaining arguments forwarded to fmesh of the axes, such
        as the ranges, the other parametric functions, and the mesh density
        @return Handle to the new surface object
    */
    template <class T1, class... Args>
    auto fmesh(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->fmesh(x, std::forward<Args>(args)...);
    }

    /** Draw a function mesh in a given axes

        @param ax Axes where the mesh is added
        @param args Arguments forwarded to fmesh of the axes, such as the
        function, the ranges, and the mesh density
        @return Handle to the new surface object
    */
    template <class... Args> auto fmesh(axes_handle ax, Args&&... args) {
        return ax->fmesh(std::forward<Args>(args)...);
    }

    /** Draw a function surface in the current axes

        The arguments are forwarded to the matching fsurf function of the
        current axes, which evaluates the function on a grid and draws the
        surface. The current figure and axes are created when they do not
        exist.

        @param x Function z = f(x, y), or the function that gives the x
        coordinate of a parametric surface
        @param args Remaining arguments forwarded to fsurf of the axes, such
        as the ranges, the other parametric functions, a line style, and the
        mesh density
        @return Handle to the new surface object
    */
    template <class T1, class... Args>
    auto fsurf(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->fsurf(x, std::forward<Args>(args)...);
    }

    /** Draw a function surface in a given axes

        @param ax Axes where the surface is added
        @param args Arguments forwarded to fsurf of the axes, such as the
        function, the ranges, the line style, and the mesh density
        @return Handle to the new surface object
    */
    template <class... Args> auto fsurf(axes_handle ax, Args&&... args) {
        return ax->fsurf(std::forward<Args>(args)...);
    }

    /** Draw the surface z = f(x, y) in the current axes

        The function is evaluated on a mesh_density by mesh_density grid
        over the x and y ranges, and the surface is drawn with surf. The
        current figure and axes are created when they do not exist.

        @param fn Function z = f(x, y) evaluated at the grid points
        @param x_range X range as {min, max}
        @param y_range Y range as {min, max}
        @param line_spec Line style of the surface mesh
        @param mesh_density Number of grid points along each axis, 40 by
        default
        @return Handle to the new surface object
    */
    inline surface_handle fsurf(axes_type::fcontour_function_type fn,
                                const std::array<double, 2> &x_range,
                                const std::array<double, 2> &y_range,
                                std::string_view line_spec = "",
                                double mesh_density = 40) {
        return gca()->fsurf(fn, x_range, y_range, line_spec, mesh_density);
    }

    /** Draw a parametric surface in the current axes

        The three functions are evaluated on a mesh_density by mesh_density
        grid of u and v values, and the surface is drawn with surf. The
        current figure and axes are created when they do not exist.

        @param funx Function that gives the x coordinate from u and v
        @param funy Function that gives the y coordinate from u and v
        @param funz Function that gives the z coordinate from u and v
        @param u_range U range as {min, max}
        @param v_range V range as {min, max}
        @param line_spec Line style of the surface mesh
        @param mesh_density Number of grid points along each axis, 40 by
        default
        @return Handle to the new surface object
    */
    inline surface_handle fsurf(axes_type::fcontour_function_type funx,
                                axes_type::fcontour_function_type funy,
                                axes_type::fcontour_function_type funz,
                                const std::array<double, 2> &u_range,
                                const std::array<double, 2> &v_range,
                                std::string_view line_spec = "",
                                double mesh_density = 40) {
        return gca()->fsurf(funx, funy, funz, u_range, v_range, line_spec,
                            mesh_density);
    }

    /** Draw the surface z = f(x, y) over separate x and y ranges

        The x and y ranges are given in one array of four values. The
        function is evaluated on a mesh_density by mesh_density grid and the
        surface is drawn with surf. The current figure and axes are created
        when they do not exist.

        @param fn Function z = f(x, y) evaluated at the grid points
        @param xy_range Ranges as {x min, x max, y min, y max}
        @param line_spec Line style of the surface mesh
        @param mesh_density Number of grid points along each axis, 40 by
        default
        @return Handle to the new surface object
    */
    inline surface_handle fsurf(axes_type::fcontour_function_type fn,
                                const std::array<double, 4> &xy_range,
                                std::string_view line_spec = "",
                                double mesh_density = 40) {
        return gca()->fsurf(fn, xy_range, line_spec, mesh_density);
    }

    /** Draw the surface z = f(x, y) from a list of ranges in the current axes

        The list must have size 2, used for both x and y, or size 4 for
        separate ranges. Any other size throws std::invalid_argument. The
        function is evaluated on a mesh_density by mesh_density grid and the
        surface is drawn with surf. The current figure and axes are created
        when they do not exist.

        @param fn Function z = f(x, y) evaluated at the grid points
        @param xy_range Ranges as {x min, x max, y min, y max} or {min, max}
        for both axes
        @param line_spec Line style of the surface mesh
        @param mesh_density Number of grid points along each axis, 40 by
        default
        @return Handle to the new surface object
    */
    inline surface_handle fsurf(axes_type::fcontour_function_type fn,
                                std::initializer_list<double> xy_range,
                                std::string_view line_spec = "",
                                double mesh_density = 40) {
        return gca()->fsurf(fn, xy_range, line_spec, mesh_density);
    }

    /** Draw a parametric surface over separate u and v ranges

        The u and v ranges are given in one array of four values. The three
        functions are evaluated on a mesh_density by mesh_density grid and
        the surface is drawn with surf. The current figure and axes are
        created when they do not exist.

        @param funx Function that gives the x coordinate from u and v
        @param funy Function that gives the y coordinate from u and v
        @param funz Function that gives the z coordinate from u and v
        @param uv_range Ranges as {u min, u max, v min, v max}
        @param line_spec Line style of the surface mesh
        @param mesh_density Number of grid points along each axis, 40 by
        default
        @return Handle to the new surface object
    */
    inline surface_handle fsurf(axes_type::fcontour_function_type funx,
                                axes_type::fcontour_function_type funy,
                                axes_type::fcontour_function_type funz,
                                const std::array<double, 4> &uv_range,
                                std::string_view line_spec = "",
                                double mesh_density = 40) {
        return gca()->fsurf(funx, funy, funz, uv_range, line_spec,
                            mesh_density);
    }

    /** Draw the surface z = f(x, y) over a common range in the current axes

        The same range is used for x and y. The function is evaluated on a
        mesh_density by mesh_density grid and the surface is drawn with
        surf. The current figure and axes are created when they do not
        exist.

        @param fn Function z = f(x, y) evaluated at the grid points
        @param xy_range Range used for both axes as {min, max}, from -5 to 5
        by default
        @param line_spec Line style of the surface mesh
        @param mesh_density Number of grid points along each axis, 40 by
        default
        @return Handle to the new surface object
    */
    inline surface_handle
    fsurf(axes_type::fcontour_function_type fn,
          const std::array<double, 2> &xy_range = {-5, +5},
          std::string_view line_spec = "", double mesh_density = 40) {
        return gca()->fsurf(fn, xy_range, line_spec, mesh_density);
    }

    /** Draw a parametric surface over a common range in the current axes

        The same range is used for u and v. The three functions are
        evaluated on a mesh_density by mesh_density grid and the surface is
        drawn with surf. The current figure and axes are created when they
        do not exist.

        @param funx Function that gives the x coordinate from u and v
        @param funy Function that gives the y coordinate from u and v
        @param funz Function that gives the z coordinate from u and v
        @param uv_range Range used for both axes as {min, max}, from -5 to 5
        by default
        @param line_spec Line style of the surface mesh
        @param mesh_density Number of grid points along each axis, 40 by
        default
        @return Handle to the new surface object
    */
    inline surface_handle
    fsurf(axes_type::fcontour_function_type funx,
          axes_type::fcontour_function_type funy,
          axes_type::fcontour_function_type funz,
          const std::array<double, 2> &uv_range = {-5, +5},
          std::string_view line_spec = "", double mesh_density = 40) {
        return gca()->fsurf(funx, funy, funz, uv_range, line_spec,
                            mesh_density);
    }

    /** Draw a parametric surface from a list of ranges in the current axes

        The list must have size 2, used for both u and v, or size 4 for
        separate ranges. Any other size throws std::invalid_argument. The
        three functions are evaluated on a mesh_density by mesh_density grid
        and the surface is drawn with surf. The current figure and axes are
        created when they do not exist.

        @param funx Function that gives the x coordinate from u and v
        @param funy Function that gives the y coordinate from u and v
        @param funz Function that gives the z coordinate from u and v
        @param uv_range Ranges as {u min, u max, v min, v max} or {min, max}
        for both axes
        @param line_spec Line style of the surface mesh
        @param mesh_density Number of grid points along each axis, 40 by
        default
        @return Handle to the new surface object
    */
    inline surface_handle fsurf(axes_type::fcontour_function_type funx,
                                axes_type::fcontour_function_type funy,
                                axes_type::fcontour_function_type funz,
                                std::initializer_list<double> &uv_range,
                                std::string_view line_spec = "",
                                double mesh_density = 40) {
        return gca()->fsurf(funx, funy, funz, uv_range, line_spec,
                            mesh_density);
    }

    /** Draw the surface z = f(x, y) in a given axes

        The function is evaluated on a mesh_density by mesh_density grid
        over the x and y ranges, and the surface is drawn with surf.

        @param ax Axes where the surface is added
        @param fn Function z = f(x, y) evaluated at the grid points
        @param x_range X range as {min, max}
        @param y_range Y range as {min, max}
        @param line_spec Line style of the surface mesh
        @param mesh_density Number of grid points along each axis, 40 by
        default
        @return Handle to the new surface object
    */
    inline surface_handle fsurf(axes_handle ax,
                                axes_type::fcontour_function_type fn,
                                const std::array<double, 2> &x_range,
                                const std::array<double, 2> &y_range,
                                std::string_view line_spec = "",
                                double mesh_density = 40) {
        return ax->fsurf(fn, x_range, y_range, line_spec, mesh_density);
    }

    /** Draw a parametric surface in a given axes

        The three functions are evaluated on a mesh_density by mesh_density
        grid of u and v values, and the surface is drawn with surf.

        @param ax Axes where the surface is added
        @param funx Function that gives the x coordinate from u and v
        @param funy Function that gives the y coordinate from u and v
        @param funz Function that gives the z coordinate from u and v
        @param u_range U range as {min, max}
        @param v_range V range as {min, max}
        @param line_spec Line style of the surface mesh
        @param mesh_density Number of grid points along each axis, 40 by
        default
        @return Handle to the new surface object
    */
    inline surface_handle fsurf(axes_handle ax,
                                axes_type::fcontour_function_type funx,
                                axes_type::fcontour_function_type funy,
                                axes_type::fcontour_function_type funz,
                                const std::array<double, 2> &u_range,
                                const std::array<double, 2> &v_range,
                                std::string_view line_spec = "",
                                double mesh_density = 40) {
        return ax->fsurf(funx, funy, funz, u_range, v_range, line_spec,
                         mesh_density);
    }

    /** Draw the surface z = f(x, y) over separate x and y ranges in a given
        axes

        The x and y ranges are given in one array of four values. The
        function is evaluated on a mesh_density by mesh_density grid and the
        surface is drawn with surf.

        @param ax Axes where the surface is added
        @param fn Function z = f(x, y) evaluated at the grid points
        @param xy_range Ranges as {x min, x max, y min, y max}
        @param line_spec Line style of the surface mesh
        @param mesh_density Number of grid points along each axis, 40 by
        default
        @return Handle to the new surface object
    */
    inline surface_handle fsurf(axes_handle ax,
                                axes_type::fcontour_function_type fn,
                                const std::array<double, 4> &xy_range,
                                std::string_view line_spec = "",
                                double mesh_density = 40) {
        return ax->fsurf(fn, xy_range, line_spec, mesh_density);
    }

    /** Draw a parametric surface over separate u and v ranges in a given axes

        The u and v ranges are given in one array of four values. The three
        functions are evaluated on a mesh_density by mesh_density grid and
        the surface is drawn with surf.

        @param ax Axes where the surface is added
        @param funx Function that gives the x coordinate from u and v
        @param funy Function that gives the y coordinate from u and v
        @param funz Function that gives the z coordinate from u and v
        @param uv_range Ranges as {u min, u max, v min, v max}
        @param line_spec Line style of the surface mesh
        @param mesh_density Number of grid points along each axis, 40 by
        default
        @return Handle to the new surface object
    */
    inline surface_handle fsurf(axes_handle ax,
                                axes_type::fcontour_function_type funx,
                                axes_type::fcontour_function_type funy,
                                axes_type::fcontour_function_type funz,
                                const std::array<double, 4> &uv_range,
                                std::string_view line_spec = "",
                                double mesh_density = 40) {
        return ax->fsurf(funx, funy, funz, uv_range, line_spec, mesh_density);
    }

    /** Draw the surface z = f(x, y) over a common range in a given axes

        The same range is used for x and y. The function is evaluated on a
        mesh_density by mesh_density grid and the surface is drawn with
        surf.

        @param ax Axes where the surface is added
        @param fn Function z = f(x, y) evaluated at the grid points
        @param xy_range Range used for both axes as {min, max}, from -5 to 5
        by default
        @param line_spec Line style of the surface mesh
        @param mesh_density Number of grid points along each axis, 40 by
        default
        @return Handle to the new surface object
    */
    inline surface_handle
    fsurf(axes_handle ax, axes_type::fcontour_function_type fn,
          const std::array<double, 2> &xy_range = {-5, +5},
          std::string_view line_spec = "", double mesh_density = 40) {
        return ax->fsurf(fn, xy_range, line_spec, mesh_density);
    }

    /** Draw a parametric surface over a common range in a given axes

        The same range is used for u and v. The three functions are
        evaluated on a mesh_density by mesh_density grid and the surface is
        drawn with surf.

        @param ax Axes where the surface is added
        @param funx Function that gives the x coordinate from u and v
        @param funy Function that gives the y coordinate from u and v
        @param funz Function that gives the z coordinate from u and v
        @param uv_range Range used for both axes as {min, max}, from -5 to 5
        by default
        @param line_spec Line style of the surface mesh
        @param mesh_density Number of grid points along each axis, 40 by
        default
        @return Handle to the new surface object
    */
    inline surface_handle
    fsurf(axes_handle ax, axes_type::fcontour_function_type funx,
          axes_type::fcontour_function_type funy,
          axes_type::fcontour_function_type funz,
          const std::array<double, 2> &uv_range = {-5, +5},
          std::string_view line_spec = "", double mesh_density = 40) {
        return ax->fsurf(funx, funy, funz, uv_range, line_spec, mesh_density);
    }

    /** Draw a parametric surface from a list of ranges in a given axes

        The list must have size 2, used for both u and v, or size 4 for
        separate ranges. Any other size throws std::invalid_argument. The
        three functions are evaluated on a mesh_density by mesh_density grid
        and the surface is drawn with surf.

        @param ax Axes where the surface is added
        @param funx Function that gives the x coordinate from u and v
        @param funy Function that gives the y coordinate from u and v
        @param funz Function that gives the z coordinate from u and v
        @param uv_range Ranges as {u min, u max, v min, v max} or {min, max}
        for both axes
        @param line_spec Line style of the surface mesh
        @param mesh_density Number of grid points along each axis, 40 by
        default
        @return Handle to the new surface object
    */
    inline surface_handle fsurf(axes_handle ax,
                                axes_type::fcontour_function_type funx,
                                axes_type::fcontour_function_type funy,
                                axes_type::fcontour_function_type funz,
                                std::initializer_list<double> &uv_range,
                                std::string_view line_spec = "",
                                double mesh_density = 40) {
        return ax->fsurf(funx, funy, funz, uv_range, line_spec, mesh_density);
    }

    /** Draw a wireframe mesh in the current axes

        The surface is drawn as lines along the rows of the grids and the
        hidden lines are removed. The current figure and axes are created
        when they do not exist.

        @param x Grid of x coordinates
        @param args Remaining arguments forwarded to mesh of the axes: the
        Y and Z grids and optional color values
        @return Handle to the new surface object
    */
    template <class T1, class... Args>
    auto mesh(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->mesh(x, std::forward<Args>(args)...);
    }

    /** Draw a wireframe mesh in a given axes

        The surface is drawn as lines along the rows of the grids and the
        hidden lines are removed.

        @param ax Axes where the surface is added
        @param args Arguments forwarded to mesh of the axes: the X, Y, and Z
        grids and optional color values
        @return Handle to the new surface object
    */
    template <class... Args> auto mesh(axes_handle ax, Args&&... args) {
        return ax->mesh(std::forward<Args>(args)...);
    }

    /** Draw a mesh with contour lines at the base in the current axes

        Same as mesh, with contour lines drawn on the base plane. The
        current figure and axes are created when they do not exist.

        @param x Grid of x coordinates
        @param args Remaining arguments forwarded to meshc of the axes: the
        Y and Z grids and optional color values
        @return Handle to the new surface object
    */
    template <class T1, class... Args>
    auto meshc(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->meshc(x, std::forward<Args>(args)...);
    }

    /** Draw a mesh with contour lines at the base in a given axes

        Same as mesh, with contour lines drawn on the base plane.

        @param ax Axes where the surface is added
        @param args Arguments forwarded to meshc of the axes: the X, Y, and
        Z grids and optional color values
        @return Handle to the new surface object
    */
    template <class... Args> auto meshc(axes_handle ax, Args&&... args) {
        return ax->meshc(std::forward<Args>(args)...);
    }

    /** Draw a mesh with a curtain in the current axes

        Same as mesh, with a curtain from the edges of the surface down to
        the minimum z value. The current figure and axes are created when
        they do not exist.

        @param x Grid of x coordinates
        @param args Remaining arguments forwarded to meshz of the axes: the
        Y and Z grids and optional color values
        @return Handle to the new surface object
    */
    template <class T1, class... Args>
    auto meshz(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->meshz(x, std::forward<Args>(args)...);
    }

    /** Draw a mesh with a curtain in a given axes

        Same as mesh, with a curtain from the edges of the surface down to
        the minimum z value.

        @param ax Axes where the surface is added
        @param args Arguments forwarded to meshz of the axes: the X, Y, and
        Z grids and optional color values
        @return Handle to the new surface object
    */
    template <class... Args> auto meshz(axes_handle ax, Args&&... args) {
        return ax->meshz(std::forward<Args>(args)...);
    }

    /** Draw a ribbon plot in the current axes

        Same as surf, with each column of the surface drawn as a ribbon. The
        ribbon width is a fraction of the distance between consecutive x
        values, 0.75 by default. The current figure and axes are created
        when they do not exist.

        @param x Grid of x coordinates
        @param args Remaining arguments forwarded to ribbon of the axes: the
        Y and Z grids, optional color values, and the ribbon width
        @return Handle to the new surface object
    */
    template <class T1, class... Args>
    auto ribbon(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->ribbon(x, std::forward<Args>(args)...);
    }

    /** Draw a ribbon plot in a given axes

        Same as surf, with each column of the surface drawn as a ribbon.

        @param ax Axes where the surface is added
        @param args Arguments forwarded to ribbon of the axes: the X, Y, and
        Z grids, optional color values, and the ribbon width
        @return Handle to the new surface object
    */
    template <class... Args> auto ribbon(axes_handle ax, Args&&... args) {
        return ax->ribbon(std::forward<Args>(args)...);
    }

    /** Draw a solid surface in the current axes

        The surface is colored with the axes colormap. Optional color values
        C set the color of each vertex; without C the colors follow the z
        values. The current figure and axes are created when they do not
        exist.

        @param x Grid of x coordinates
        @param args Remaining arguments forwarded to surf of the axes: the
        Y and Z grids, optional color values, and a line style
        @return Handle to the new surface object
    */
    template <class T1, class... Args>
    auto surf(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->surf(x, std::forward<Args>(args)...);
    }

    /** Draw a solid surface in a given axes

        The surface is colored with the axes colormap.

        @param ax Axes where the surface is added
        @param args Arguments forwarded to surf of the axes: the X, Y, and Z
        grids, optional color values, and a line style
        @return Handle to the new surface object
    */
    template <class... Args> auto surf(axes_handle ax, Args&&... args) {
        return ax->surf(std::forward<Args>(args)...);
    }

    /** Draw a surface with a contour at its base in the current axes

        Same as surf, with contour lines drawn on the base plane. The
        current figure and axes are created when they do not exist.

        @param x Grid of x coordinates
        @param args Remaining arguments forwarded to surfc of the axes: the
        Y and Z grids and optional color values
        @return Handle to the new surface object
    */
    template <class T1, class... Args>
    auto surfc(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->surfc(x, std::forward<Args>(args)...);
    }

    /** Draw a surface with a contour at its base in a given axes

        Same as surf, with contour lines drawn on the base plane.

        @param ax Axes where the surface is added
        @param args Arguments forwarded to surfc of the axes: the X, Y, and
        Z grids and optional color values
        @return Handle to the new surface object
    */
    template <class... Args> auto surfc(axes_handle ax, Args&&... args) {
        return ax->surfc(std::forward<Args>(args)...);
    }

    /** Draw a waterfall plot in the current axes

        Same as mesh, with a curtain from each row of the surface down to
        the minimum z value. The current figure and axes are created when
        they do not exist.

        @param x Grid of x coordinates
        @param args Remaining arguments forwarded to waterfall of the axes:
        the Y and Z grids and optional color values
        @return Handle to the new surface object
    */
    template <class T1, class... Args>
    auto waterfall(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->waterfall(x, std::forward<Args>(args)...);
    }

    /** Draw a waterfall plot in a given axes

        Same as mesh, with a curtain from each row of the surface down to
        the minimum z value.

        @param ax Axes where the surface is added
        @param args Arguments forwarded to waterfall of the axes: the X, Y,
        and Z grids and optional color values
        @return Handle to the new surface object
    */
    template <class... Args> auto waterfall(axes_handle ax, Args&&... args) {
        return ax->waterfall(std::forward<Args>(args)...);
    }

    /** Draw a graph in the current axes

        The graph is laid out in the axes and the x and y axes are hidden.
        When the axis limits are automatic, they are set to the bounds of
        the graph. The current figure and axes are created when they do not
        exist.

        @param x Edges of the graph as pairs of vertex indices
        @param args Remaining arguments forwarded to graph of the axes, such
        as the edge weights, the number of vertices, and a line style
        @return Handle to the new network object
    */
    template <class T1, class... Args>
    auto graph(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->graph(x, std::forward<Args>(args)...);
    }

    /** Draw a graph in a given axes

        The graph is laid out in the axes and the x and y axes are hidden.

        @param ax Axes where the graph is added
        @param args Arguments forwarded to graph of the axes, such as the
        edges, the weights, the number of vertices, and a line style
        @return Handle to the new network object
    */
    template <class... Args> auto graph(axes_handle ax, Args&&... args) {
        return ax->graph(std::forward<Args>(args)...);
    }

    /** Draw an image in the current axes

        The image can be a grayscale matrix, red, green, blue, and alpha
        channel matrices, a list of channel matrices, or a file name. The
        axes are set to equal aspect with the x and y axes hidden and the y
        axis reversed. The current figure and axes are created when they do
        not exist.

        @param x Image as a grayscale matrix, channel matrices, a vector of
        channel matrices, or a file name
        @param args Remaining arguments forwarded to imshow of the axes:
        the channel matrices when the first argument is the red channel
        @return Handle to the new image object
    */
    template <class T1, class... Args>
    auto imshow(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->imshow(x, std::forward<Args>(args)...);
    }

    /** Draw an image in a given axes

        The axes are set to equal aspect with the x and y axes hidden and
        the y axis reversed.

        @param ax Axes where the image is added
        @param args Arguments forwarded to imshow of the axes, such as the
        grayscale matrix, the channel matrices, or a file name
        @return Handle to the new image object
    */
    template <class... Args> auto imshow(axes_handle ax, Args&&... args) {
        return ax->imshow(std::forward<Args>(args)...);
    }

    /** Draw a matrix as an image in the current axes

        The arguments are forwarded to the matching image function of the
        current axes. The current figure and axes are created when they do
        not exist.

        @param x Matrix of values, channel matrices, a coordinate range
        followed by a matrix, or a tuple of channel matrices
        @param args Remaining arguments forwarded to image of the axes,
        such as the channel matrices, the coordinate range, or the
        scaled_colorbar flag
        @return Handle to the new image object
    */
    template <class T1, class... Args>
    auto image(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->image(x, std::forward<Args>(args)...);
    }

    /** Draw a matrix as an image in a given axes

        @param ax Axes where the image is added
        @param args Arguments forwarded to image of the axes, such as the
        matrix of values or the channel matrices
        @return Handle to the new image object
    */
    template <class... Args> auto image(axes_handle ax, Args&&... args) {
        return ax->image(std::forward<Args>(args)...);
    }

    /** Draw text in the current axes

        The arguments are forwarded to the matching text function of the
        current axes. The current figure and axes are created when they do
        not exist.

        @param x X coordinate or x coordinates of the text
        @param args Remaining arguments forwarded to text of the axes: the
        y coordinate or y coordinates, and the text or texts
        @return Handle to the new labels object
    */
    template <class T1, class... Args>
    auto text(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->text(x, std::forward<Args>(args)...);
    }

    /** Draw text in a given axes

        @param ax Axes where the text is added
        @param args Arguments forwarded to text of the axes: the x and y
        coordinates (numbers or vectors) and the text or texts
        @return Handle to the new labels object
    */
    template <class... Args> auto text(axes_handle ax, Args&&... args) {
        return ax->text(std::forward<Args>(args)...);
    }

    /** Draw one text per position in the current axes

        Each label is aligned to the left of its position. The current
        figure and axes are created when they do not exist.

        @param x X coordinate of each label
        @param y Y coordinate of each label
        @param texts Text of each label, one per position
        @return Handle to the new labels object
    */
    inline labels_handle text(const std::vector<double> &x,
                              const std::vector<double> &y,
                              const std::vector<std::string> &texts) {
        return gca()->text(x, y, texts);
    }

    /** Draw the same text at several positions in the current axes

        Each label is aligned to the left of its position. The current
        figure and axes are created when they do not exist.

        @param x X coordinate of each label
        @param y Y coordinate of each label
        @param str Text of every label
        @return Handle to the new labels object
    */
    inline labels_handle text(const std::vector<double> &x,
                              const std::vector<double> &y,
                              std::string_view str) {
        return gca()->text(x, y, str);
    }

    /** Draw one text per position in a given axes

        Each label is aligned to the left of its position.

        @param ax Axes where the labels are added
        @param x X coordinate of each label
        @param y Y coordinate of each label
        @param texts Text of each label, one per position
        @return Handle to the new labels object
    */
    inline labels_handle text(axes_handle ax, const std::vector<double> &x,
                              const std::vector<double> &y,
                              const std::vector<std::string> &texts) {
        return ax->text(x, y, texts);
    }

    /** Draw the same text at several positions in a given axes

        Each label is aligned to the left of its position.

        @param ax Axes where the labels are added
        @param x X coordinate of each label
        @param y Y coordinate of each label
        @param str Text of every label
        @return Handle to the new labels object
    */
    inline labels_handle text(axes_handle ax, const std::vector<double> &x,
                              const std::vector<double> &y,
                              std::string_view str) {
        return ax->text(x, y, str);
    }

    /** Draw an arrow in the current axes

        The arrow goes from (x1, y1) to (x2, y2) and is drawn as a vector
        with a black line. The current figure and axes are created when they
        do not exist.

        @param x X coordinate where the arrow starts
        @param args Remaining arguments forwarded to arrow of the axes: the
        start y and the end coordinates
        @return Handle to the new vectors object
    */
    template <class T1, class... Args>
    auto arrow(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->arrow(x, std::forward<Args>(args)...);
    }

    /** Draw an arrow in a given axes

        The arrow goes from (x1, y1) to (x2, y2) and is drawn as a vector
        with a black line.

        @param ax Axes where the arrow is added
        @param args Arguments forwarded to arrow of the axes: the start
        coordinates and the end coordinates
        @return Handle to the new vectors object
    */
    template <class... Args> auto arrow(axes_handle ax, Args&&... args) {
        return ax->arrow(std::forward<Args>(args)...);
    }

    /** Draw a line between two points in the current axes

        The line is drawn in black with width 1.5. The current figure and
        axes are created when they do not exist.

        @param x1 X coordinate of the first point
        @param y1 Y coordinate of the first point
        @param x2 X coordinate of the second point
        @param y2 Y coordinate of the second point
        @return Handle to the new line plot
    */
    inline auto line(double x1, double y1, double x2, double y2) {
        return gca()->line(x1, y1, x2, y2);
    }

    /** Draw a line between two points in a given axes

        The line is drawn in black with width 1.5.

        @param ax Axes where the line is added
        @param x1 X coordinate of the first point
        @param y1 Y coordinate of the first point
        @param x2 X coordinate of the second point
        @param y2 Y coordinate of the second point
        @return Handle to the new line plot
    */
    inline auto line(axes_handle ax, double x1, double y1, double x2,
                     double y2) {
        return ax->line(x1, y1, x2, y2);
    }

    /** Draw text with an arrow in the current axes

        The text is placed at (x1, y1) and the arrow goes from (x1, y1) to
        (x2, y2). The text is aligned to the right when the arrow points
        right. The current figure and axes are created when they do not
        exist.

        @param x X coordinate of the text and the start of the arrow
        @param args Remaining arguments forwarded to textarrow of the axes:
        the start y, the end coordinates, and the text
        @return Pair of handles to the new labels object and the arrow
        vectors object
    */
    template <class T1, class... Args>
    auto textarrow(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->textarrow(x, std::forward<Args>(args)...);
    }

    /** Draw text with an arrow in a given axes

        The text is placed at the start of the arrow and aligned to the
        right when the arrow points right.

        @param ax Axes where the text and the arrow are added
        @param args Arguments forwarded to textarrow of the axes: the start
        coordinates, the end coordinates, and the text
        @return Pair of handles to the new labels object and the arrow
        vectors object
    */
    template <class... Args> auto textarrow(axes_handle ax, Args&&... args) {
        return ax->textarrow(std::forward<Args>(args)...);
    }

    /** Draw a rectangle in the current axes

        The rectangle is drawn as a black line with lower-left corner (x, y)
        and size w by h. With curvature 0 the corners are square; otherwise
        the corner radius is min(w, h) * 0.5 * curvature. The current figure
        and axes are created when they do not exist.

        @param x X coordinate of the lower-left corner
        @param args Remaining arguments forwarded to rectangle of the axes:
        the lower-left y, the width, the height, and the corner curvature
        @return Handle to the new line plot
    */
    template <class T1, class... Args>
    auto rectangle(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->rectangle(x, std::forward<Args>(args)...);
    }

    /** Draw a rectangle in a given axes

        The rectangle is drawn as a black line with lower-left corner (x, y)
        and size w by h.

        @param ax Axes where the rectangle is added
        @param args Arguments forwarded to rectangle of the axes: the
        lower-left x and y, the width, the height, and the corner curvature
        @return Handle to the new line plot
    */
    template <class... Args> auto rectangle(axes_handle ax, Args&&... args) {
        return ax->rectangle(std::forward<Args>(args)...);
    }

    /** Draw text in a box in the current axes

        Draws a rectangle with lower-left corner (x, y) and size w by h, and
        centers the text inside it. The current figure and axes are created
        when they do not exist.

        @param x X coordinate of the lower-left corner of the box
        @param args Remaining arguments forwarded to textbox of the axes:
        the lower-left y, the width, the height, and the text
        @return Pair of handles to the new labels object and the box line
    */
    template <class T1, class... Args>
    auto textbox(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->textbox(x, std::forward<Args>(args)...);
    }

    /** Draw text in a box in a given axes

        Draws a rectangle and centers the text inside it.

        @param ax Axes where the box and the text are added
        @param args Arguments forwarded to textbox of the axes: the
        lower-left x and y, the width, the height, and the text
        @return Pair of handles to the new labels object and the box line
    */
    template <class... Args> auto textbox(axes_handle ax, Args&&... args) {
        return ax->textbox(std::forward<Args>(args)...);
    }

    /** Draw a filled polygon in the current axes

        The points are drawn as a line plot with the fill flag set, so
        gnuplot fills the area between the line and y = 0. The current
        figure and axes are created when they do not exist.

        @param x X coordinates of the polygon vertices
        @param args Remaining arguments forwarded to fill of the axes: the
        y coordinates and a line style
        @return Handle to the new line plot
    */
    template <class T1, class... Args>
    auto fill(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->fill(x, std::forward<Args>(args)...);
    }

    /** Draw a filled polygon in a given axes

        The points are drawn as a line plot with the fill flag set, so
        gnuplot fills the area between the line and y = 0.

        @param ax Axes where the polygon is added
        @param args Arguments forwarded to fill of the axes: the x and y
        coordinates of the vertices and a line style
        @return Handle to the new line plot
    */
    template <class... Args> auto fill(axes_handle ax, Args&&... args) {
        return ax->fill(std::forward<Args>(args)...);
    }

    /** Draw a filled polygon in the current axes

        Same as fill: the arguments are forwarded to fill of the current
        axes, which fills the area between the line and y = 0. The current
        figure and axes are created when they do not exist.

        @param x X coordinates of the polygon vertices
        @param args Remaining arguments forwarded to fill of the axes: the
        y coordinates and a line style
        @return Handle to the new line plot

        @relates line
    */
    template <class T1, class... Args>
    auto polygon(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->polygon(x, std::forward<Args>(args)...);
    }

    /** Draw a filled polygon in a given axes

        Same as fill: the arguments are forwarded to fill of the axes.

        @param ax Axes where the polygon is added
        @param args Arguments forwarded to fill of the axes: the x and y
        coordinates of the vertices and a line style
        @return Handle to the new line plot

        @relates line
    */
    template <class... Args> auto polygon(axes_handle ax, Args&&... args) {
        return ax->polygon(std::forward<Args>(args)...);
    }

    /** Draw an ellipse in the current axes

        The ellipse is drawn as a black line around the box with lower-left
        corner (x, y) and size w by h, so its center is at (x + w / 2,
        y + h / 2). The current figure and axes are created when they do not
        exist.

        @param x X coordinate of the lower-left corner of the bounding box
        @param args Remaining arguments forwarded to ellipse of the axes:
        the lower-left y, the width, and the height
        @return Handle to the new line plot
    */
    template <class T1, class... Args>
    auto ellipse(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->ellipse(x, std::forward<Args>(args)...);
    }

    /** Draw an ellipse in a given axes

        The ellipse is drawn as a black line around the box with lower-left
        corner (x, y) and size w by h.

        @param ax Axes where the ellipse is added
        @param args Arguments forwarded to ellipse of the axes: the
        lower-left x and y, the width, and the height
        @return Handle to the new line plot
    */
    template <class... Args> auto ellipse(axes_handle ax, Args&&... args) {
        return ax->ellipse(std::forward<Args>(args)...);
    }

    /** Draw a directed graph in the current axes

        Draws the same graph as graph and sets the edges to be directed.
        The current figure and axes are created when they do not exist.

        @param x Edges of the graph as pairs of vertex indices
        @param args Remaining arguments forwarded to graph of the axes, such
        as the edge weights, the number of vertices, and a line style
        @return Handle to the new network object

        @relates network
    */
    template <class T1, class... Args>
    auto digraph(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->digraph(x, std::forward<Args>(args)...);
    }

    /** Draw a directed graph in a given axes

        Draws the same graph as graph and sets the edges to be directed.

        @param ax Axes where the graph is added
        @param args Arguments forwarded to graph of the axes, such as the
        edges, the weights, the number of vertices, and a line style
        @return Handle to the new network object

        @relates network
    */
    template <class... Args> auto digraph(axes_handle ax, Args&&... args) {
        return ax->digraph(std::forward<Args>(args)...);
    }

    /** Draw an array as an image with a scaled color bar in the current axes

        Calls image on the current axes with the scaled_colorbar argument
        set to true, so the color box limits follow the data instead of 0 to
        255. The current figure and axes are created when they do not exist.

        @param x Matrix of values, channel matrices, a coordinate range
        followed by a matrix, or a tuple of channel matrices
        @param args Remaining arguments forwarded to image of the axes
        @return Handle to the new image object

        @relates matrix
    */
    template <class T1, class... Args>
    auto imagesc(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->imagesc(x, std::forward<Args>(args)...);
    }

    /** Draw an array as an image with a scaled color bar in a given axes

        Calls image on the axes with the scaled_colorbar argument set to
        true.

        @param ax Axes where the image is added
        @param args Arguments forwarded to image of the axes, such as the
        matrix of values or the channel matrices
        @return Handle to the new image object

        @relates matrix
    */
    template <class... Args> auto imagesc(axes_handle ax, Args&&... args) {
        return ax->imagesc(std::forward<Args>(args)...);
    }

    /** Draw a box plot in the current axes

        The arguments are forwarded to the matching boxplot function of the
        current axes. The current figure and axes are created when they do
        not exist.

        @param x Data values, or the values to group with the next argument
        @param args Remaining arguments forwarded to boxplot of the axes,
        such as numeric or string group labels
        @return Handle to the new box chart object
    */
    template <class T1, class... Args>
    auto boxplot(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->boxplot(x, std::forward<Args>(args)...);
    }

    /** Draw a box plot in a given axes

        @param ax Axes where the box plot is added
        @param args Arguments forwarded to boxplot of the axes, such as the
        data values and the group labels
        @return Handle to the new box chart object
    */
    template <class... Args> auto boxplot(axes_handle ax, Args&&... args) {
        return ax->boxplot(std::forward<Args>(args)...);
    }

    /** Draw a box plot in the current axes

        Same as boxplot, so calls that use the name boxchart also work. The
        current figure and axes are created when they do not exist.

        @param x Data values, or the values to group with the next argument
        @param args Remaining arguments forwarded to boxplot of the axes,
        such as numeric or string group labels
        @return Handle to the new box chart object

        @relates box_chart
    */
    template <class T1, class... Args>
    auto boxchart(const NotAxesHandle<T1> &x, Args &&...args) {
        return gca()->boxchart(x, std::forward<Args>(args)...);
    }

    /** Draw a box plot in a given axes

        Same as boxplot, so calls that use the name boxchart also work.

        @param ax Axes where the box plot is added
        @param args Arguments forwarded to boxplot of the axes, such as the
        data values and the group labels
        @return Handle to the new box chart object

        @relates box_chart
    */
    template <class... Args> auto boxchart(axes_handle ax, Args&&... args) {
        return ax->boxchart(std::forward<Args>(args)...);
    }

    /** Show the current figure

        Draws the current figure and waits for the user to continue, which
        keeps the window open at the end of a program. The gnuplot backend
        waits for Enter and the OpenGL backend draws until the window is
        closed. If there is no current figure, one is created.
    */
    inline void show() { return gcf()->show(); }

    /** Show a given figure

        Draws the figure and waits for the user to continue, in the same way
        as show() does for the current figure.

        @param f Figure to show
    */
    inline void show(figure_handle f) { f->show(); }

    /** Save the current figure to a file

        Draws the current figure with the output set to `filename` and then
        restores the previous output settings of the figure. If there is no
        current figure, one is created. The gnuplot backend chooses the
        format from the file extension.

        @param filename Path of the file to write
        @return True unless saving raised an exception
    */
    inline bool save(const std::string &filename) {
        return gcf()->save(filename);
    }

    /** Save a given figure to a file in a given format

        Draws the figure with the output set to `filename` and the given
        format, then restores the previous output settings of the figure.

        @param f Figure to save
        @param filename Path of the file to write
        @param format Output format, as a gnuplot terminal name such as
        pngcairo or svg
        @return True unless saving raised an exception
    */
    inline bool save(figure_handle f, const std::string &filename,
                     const std::string &format) {
        return f->save(filename, format);
    }

    /** Save the current figure to a file in a given format

        Draws the current figure with the output set to `filename` and the
        given format, then restores the previous output settings of the
        figure. If there is no current figure, one is created.

        @param filename Path of the file to write
        @param format Output format, as a gnuplot terminal name such as
        pngcairo or svg
        @return True unless saving raised an exception
    */
    inline bool save(const std::string &filename, const std::string &format) {
        return gcf()->save(filename, format);
    }

    /** Save a given figure to a file

        Draws the figure with the output set to `filename`, then restores
        the previous output settings of the figure. The gnuplot backend
        chooses the format from the file extension.

        @param f Figure to save
        @param filename Path of the file to write
        @return True unless saving raised an exception
    */
    inline bool save(figure_handle f, const std::string &filename) {
        return f->save(filename);
    }

} // namespace matplot

#endif // MATPLOTPLUSPLUS_PLOT_H
