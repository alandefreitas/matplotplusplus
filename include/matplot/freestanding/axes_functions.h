//
// Created by Alan Freitas on 10/08/20.
//

#ifndef MATPLOTPLUSPLUS_AXES_FUNCTIONS_H
#define MATPLOTPLUSPLUS_AXES_FUNCTIONS_H

#include <matplot/core/axes_type.h>
#include <matplot/detail/config.h>

namespace matplot {
    using axes_handle = std::shared_ptr<class axes_type>;

    /** Create new axes in the current figure

        The new axes starts at the default position and becomes the
        current axes. If axes already occupy that position, the existing
        axes becomes the current one and is returned instead.

        @return Handle to the new or existing axes

        @note An axes is one subplot. The name comes from Matlab.
    */
    MATPLOT_EXPORTS
    axes_handle axes();

    /** Create new axes in a figure

        The new axes starts at the default position and becomes the
        current axes of the figure. If axes already occupy that position,
        they become the current ones and are returned, unless
        `replace_if_overlap` is true.

        @param parent Figure that receives the axes
        @param replace_if_overlap True to remove axes that overlap the new
        axes, including axes in the same position
        @return Handle to the new or existing axes
    */
    MATPLOT_EXPORTS
    axes_handle axes(figure_handle parent, bool replace_if_overlap = false);

    /** Make axes the current axes of its figure

        The axes is brought to the front of its figure. It does nothing
        when the axes has no parent figure.

        @param h Axes to make current
        @return Handle to the same axes
    */
    MATPLOT_EXPORTS
    axes_handle axes(axes_handle h);

    /** Put existing axes in a figure

        The axes is added to the figure and made the current axes. If axes
        already occupy the same position, they become the current ones and
        are returned, unless `replace_if_overlap` is true.

        @param h Axes to put in the figure
        @param parent Figure that receives the axes
        @param replace_if_overlap True to remove axes that overlap the new
        axes, including axes in the same position
        @return Handle to the new or existing axes
    */
    MATPLOT_EXPORTS
    axes_handle axes(axes_handle h, figure_handle parent,
                     bool replace_if_overlap = false);

    /** Create new axes at a position in the current figure

        The position is {x, y, width, height} as fractions of the figure
        size, from 0 to 1. Axes in exactly the same position are replaced;
        axes that only overlap are kept.

        @param position Left, bottom, width and height of the axes, from
        0 to 1
        @return Handle to the new axes
    */
    MATPLOT_EXPORTS
    axes_handle axes(std::array<float, 4> position);

    /** Keep or remove plotted objects when a new object is added

        @param v True to keep the objects already in the current axes,
        false to remove them before the next plot
    */
    MATPLOT_EXPORTS
    void hold(bool v);
    /** Keep or remove plotted objects on given axes when a new object is
        added

        @param ax Axes to change
        @param v True to keep the objects already in the axes, false to
        remove them before the next plot
    */
    MATPLOT_EXPORTS
    void hold(axes_handle ax, bool v);
    /** Keep or remove plotted objects on several axes when a new object
        is added

        @param axs Axes to change
        @param v True to keep the objects already in the axes, false to
        remove them before the next plot
    */
    MATPLOT_EXPORTS
    void hold(const std::vector<axes_handle> &axs, bool v);

    /** Show or hide the box around the current axes

        @param v True to show the box, false to hide it
    */
    MATPLOT_EXPORTS
    void box(bool v);
    /** Show or hide the box around given axes

        @param ax Axes to change
        @param v True to show the box, false to hide it
    */
    MATPLOT_EXPORTS
    void box(axes_handle ax, bool v);

    /** Set the 3D view of the current axes

        @param azimuth Azimuth angle in degrees, from the negative y axis
        toward the x axis
        @param elevation Elevation angle in degrees, 90 looks from above
    */
    MATPLOT_EXPORTS
    void view(float azimuth, float elevation);
    /** Set the 3D view of given axes

        @param ax Axes to change
        @param azimuth Azimuth angle in degrees, from the negative y axis
        toward the x axis
        @param elevation Elevation angle in degrees, 90 looks from above
    */
    MATPLOT_EXPORTS
    void view(axes_handle ax, float azimuth, float elevation);

    /** Rotate the 3D view of the current axes

        The angles are added to the current azimuth and elevation.

        @param azimuth Degrees added to the azimuth, 10 by default
        @param elevation Degrees added to the elevation, 0 by default
    */
    MATPLOT_EXPORTS
    void rotate(float azimuth = 10., float elevation = 0.);
    /** Rotate the 3D view of given axes

        The angles are added to the current azimuth and elevation.

        @param ax Axes to change
        @param azimuth Degrees added to the azimuth, 10 by default
        @param elevation Degrees added to the elevation, 0 by default
    */
    MATPLOT_EXPORTS
    void rotate(axes_handle ax, float azimuth = 10., float elevation = 0.);

    /** Set the 3D view of the current axes from a line-of-sight vector

        The vector starts at the center of the plot box and points toward
        the viewer.

        @param x X component of the vector
        @param y Y component of the vector
        @param z Z component of the vector
        @return Azimuth and elevation of the view in degrees
    */
    MATPLOT_EXPORTS
    std::pair<float, float> view(float x, float y, float z);
    /** Set the 3D view of given axes from a line-of-sight vector

        The vector starts at the center of the plot box and points toward
        the viewer.

        @param ax Axes to change
        @param x X component of the vector
        @param y Y component of the vector
        @param z Z component of the vector
        @return Azimuth and elevation of the view in degrees
    */
    MATPLOT_EXPORTS
    std::pair<float, float> view(axes_handle ax, float x, float y, float z);

    /** Set the default view for plots of a given dimension on the current
        axes

        A dimension of 2 looks from above (azimuth 0, elevation 90), the
        map view. Any other dimension sets the default 3D view (azimuth
        -37.5, elevation 30).

        @param dim Dimension of the plot, 2 for the map view
    */
    MATPLOT_EXPORTS
    void view(size_t dim);
    /** Set the default view for plots of a given dimension on given axes

        A dimension of 2 looks from above (azimuth 0, elevation 90), the
        map view. Any other dimension sets the default 3D view (azimuth
        -37.5, elevation 30).

        @param ax Axes to change
        @param dim Dimension of the plot, 2 for the map view
    */
    MATPLOT_EXPORTS
    void view(axes_handle ax, size_t dim);

    /** Get the 3D view of the current axes

        @return Azimuth and elevation of the view in degrees
    */
    MATPLOT_EXPORTS
    std::pair<float, float> view();
    /** Get the 3D view of given axes

        @param ax Axes to read
        @return Azimuth and elevation of the view in degrees
    */
    MATPLOT_EXPORTS
    std::pair<float, float> view(axes_handle ax);

    /** Create new axes in one cell of a subplot grid in the current
        figure

        The cells count from 0 at the top left, moving right and then
        down. Axes that overlap the new position are removed. When axes
        already occupy the cell, they become the current ones and are
        returned, unless `replace_if_same_position` is true.

        @param rows Number of subplot rows
        @param cols Number of subplot columns
        @param plot_id Cell of the subplot, counting from 0 at the top
        left
        @param replace_if_same_position True to replace axes already in
        the cell, false to return them
        @return Handle to the axes in the cell
    */
    MATPLOT_EXPORTS
    axes_handle subplot(size_t rows, size_t cols, size_t plot_id,
                        bool replace_if_same_position = false);
    /** Create new axes in one cell of a subplot grid in a figure

        The cells count from 0 at the top left, moving right and then
        down. Axes that overlap the new position are removed. When axes
        already occupy the cell, they become the current ones and are
        returned, unless `replace_if_same_position` is true.

        @param f Figure that receives the subplot
        @param rows Number of subplot rows
        @param cols Number of subplot columns
        @param plot_id Cell of the subplot, counting from 0 at the top
        left
        @param replace_if_same_position True to replace axes already in
        the cell, false to return them
        @return Handle to the axes in the cell
    */
    MATPLOT_EXPORTS
    axes_handle subplot(figure_handle f, size_t rows, size_t cols,
                        size_t plot_id, bool replace_if_same_position = false);

    /** Move existing axes to a cell of a subplot grid in the current
        figure

        The position of the axes is set to the cell. When the axes is not
        yet in the current figure, it is added and axes that overlap its
        position are removed. An axes already in the figure becomes the
        current axes.

        @param rows Number of subplot rows
        @param cols Number of subplot columns
        @param plot_id Cell of the subplot, counting from 0 at the top
        left
        @param axes Existing axes to place in the cell
        @return Handle to the axes in the cell
    */
    MATPLOT_EXPORTS
    axes_handle subplot(size_t rows, size_t cols, size_t plot_id,
                        axes_handle axes);

    /** Create new axes covering several cells of a subplot grid

        The axes covers the bounding box of the cells listed in `P`. It
        throws `std::invalid_argument` when a cell index is not smaller
        than `rows * cols`.

        @param rows Number of subplot rows
        @param cols Number of subplot columns
        @param P Cells covered by the axes, counting from 0 at the top
        left
        @param replace_if_same_position True to replace axes already in
        the position, false to return them
        @return Handle to the axes
    */
    MATPLOT_EXPORTS
    axes_handle subplot(size_t rows, size_t cols,
                        std::initializer_list<size_t> P,
                        bool replace_if_same_position = false);

    /** Create new axes at a position in a figure

        The position is {x, y, width, height} as fractions of the figure
        size, from 0 to 1. Axes that overlap the new position are removed.
        When axes already occupy the exact position, they become the
        current ones and are returned, unless `replace_if_same_position` is
        true.

        @param f Figure that receives the axes
        @param position Left, bottom, width and height of the axes, from
        0 to 1
        @param replace_if_same_position True to replace axes in the same
        position, false to return them
        @return Handle to the axes in the position
    */
    MATPLOT_EXPORTS
    axes_handle subplot(figure_handle f, std::array<float, 4> position,
                        bool replace_if_same_position = false);
    /** Create new axes at a position in the current figure

        The position is {x, y, width, height} as fractions of the figure
        size, from 0 to 1. Axes that overlap the new position are removed.
        When axes already occupy the exact position, they become the
        current ones and are returned, unless `replace_if_same_position` is
        true.

        @param position Left, bottom, width and height of the axes, from
        0 to 1
        @param replace_if_same_position True to replace axes in the same
        position, false to return them
        @return Handle to the axes in the position
    */
    MATPLOT_EXPORTS
    axes_handle subplot(std::array<float, 4> position,
                        bool replace_if_same_position = false);

    /** Make axes the current axes of its figure

        Another way to call `axes(h)`.

        @param h Axes to make current
        @return Handle to the same axes
    */
    MATPLOT_EXPORTS
    axes_handle subplot(axes_handle h);

    /** Start a tiled layout in the current figure

        The axes in the figure are removed and the next tile is the first
        position. The grid starts with one row and one column and grows
        when there are more tiles than cells. The layout has no options
        for padding, spacing or title.
    */
    MATPLOT_EXPORTS
    void tiledlayout();
    /** Start a tiled layout with a fixed grid of rows and columns

        The axes in the current figure are removed and the next tile is
        the first position. When the tiles fill the grid, the next tile
        wraps to the first position. The layout has no options for
        padding, spacing or title.

        @param rows Number of tile rows
        @param cols Number of tile columns
    */
    MATPLOT_EXPORTS
    void tiledlayout(size_t rows, size_t cols);
    /** Start a tiled layout with a fixed number of rows and one column

        It has the same effect as `tiledlayout(rows, 1)`.

        @param rows Number of tile rows
    */
    MATPLOT_EXPORTS
    void tiledlayout(size_t rows);
    /** Add the next tile to the tiled layout of the current figure

        With the layout from `tiledlayout()` without arguments, the grid
        grows by a row or a column when all cells are used. In a fixed
        grid, the position wraps to the first cell, and its existing axes
        becomes the current one and is returned.

        @return Handle to the axes of the tile
    */
    MATPLOT_EXPORTS
    axes_handle nexttile();
    /** Add the tile at a given position in the tiled layout

        The axes of the tile, new or existing, become the current axes.

        @param index Position of the tile, counting from 0
        @return Handle to the axes of the tile
    */
    MATPLOT_EXPORTS
    axes_handle nexttile(size_t index);

    /** Set the title of the current axes

        @param str Text of the title
    */
    MATPLOT_EXPORTS
    void title(std::string_view str);
    /** Set the title and title color of the current axes

        @param str Text of the title
        @param c Title color as {alpha, red, green, blue} from 0 to 1
    */
    MATPLOT_EXPORTS
    void title(std::string_view str, const color_array &c);

    /** Set the title and title color of the current axes from a color
        value

        @param str Text of the title
        @param c Title color as a `matplot::color`, a color string or a
        vector of three (red, green, blue) or four (alpha, red, green,
        blue) values from 0 to 1
    */
    template <class COLOR_TYPE> void title(std::string_view str, COLOR_TYPE c) {
        title(str, to_array(c));
    }

    /** Set the title of given axes

        @param ax Axes that receive the title
        @param str Text of the title
    */
    MATPLOT_EXPORTS
    void title(axes_handle ax, std::string_view str);
    /** Set the title and title color of given axes

        @param ax Axes that receive the title
        @param str Text of the title
        @param c Title color as {alpha, red, green, blue} from 0 to 1
    */
    MATPLOT_EXPORTS
    void title(axes_handle ax, std::string_view str, const color_array &c);

    /** Set the title and title color of given axes from a color value

        @param ax Axes that receive the title
        @param str Text of the title
        @param c Title color as a `matplot::color`, a color string or a
        vector of three (red, green, blue) or four (alpha, red, green,
        blue) values from 0 to 1
    */
    template <class COLOR_TYPE>
    void title(axes_handle ax, std::string_view str, COLOR_TYPE c) {
        title(ax, str, to_array(c));
    }

    /** Set the title of a legend

        @param lgd Legend that receives the title
        @param str Text of the title
    */
    MATPLOT_EXPORTS
    void title(legend_handle lgd, std::string_view str);

    /** Set the title of the figure that holds the current axes

        The title is drawn above all subplots in the figure.

        @param str Text of the title
    */
    MATPLOT_EXPORTS
    void sgtitle(std::string_view str);
    /** Set the title and title color of the figure of the current axes

        The title is drawn above all subplots in the figure.

        @param str Text of the title
        @param c Title color as {alpha, red, green, blue} from 0 to 1
    */
    MATPLOT_EXPORTS
    void sgtitle(std::string_view str, const color_array &c);

    /** Set the title and title color of the figure of the current axes
        from a color value

        @param str Text of the title
        @param c Title color as a `matplot::color`, a color string or a
        vector of three (red, green, blue) or four (alpha, red, green,
        blue) values from 0 to 1
    */
    template <class COLOR_TYPE>
    void sgtitle(std::string_view str, COLOR_TYPE c) {
        sgtitle(str, to_array(c));
    }

    /** Set the title of the figure that contains given axes

        The title is drawn above all subplots in the figure.

        @param ax Axes whose figure receives the title
        @param str Text of the title
    */
    MATPLOT_EXPORTS
    void sgtitle(axes_handle ax, std::string_view str);
    /** Set the title and title color of the figure of given axes

        The title is drawn above all subplots in the figure.

        @param ax Axes whose figure receives the title
        @param str Text of the title
        @param c Title color as {alpha, red, green, blue} from 0 to 1
    */
    MATPLOT_EXPORTS
    void sgtitle(axes_handle ax, std::string_view str, const color_array &c);

    /** Set the title and title color of the figure of given axes from a
        color value

        @param ax Axes whose figure receives the title
        @param str Text of the title
        @param c Title color as a `matplot::color`, a color string or a
        vector of three (red, green, blue) or four (alpha, red, green,
        blue) values from 0 to 1
    */
    template <class COLOR_TYPE>
    void sgtitle(axes_handle ax, std::string_view str, COLOR_TYPE c) {
        sgtitle(ax, str, to_array(c));
    }

    /** Set the x axis label of the current axes

        @param str Text of the label
    */
    MATPLOT_EXPORTS
    void xlabel(std::string_view str);
    /** Set the x axis label of given axes

        @param ax Axes to change
        @param str Text of the label
    */
    MATPLOT_EXPORTS
    void xlabel(axes_handle ax, std::string_view str);
    /** Set the y axis label of the current axes

        @param str Text of the label
    */
    MATPLOT_EXPORTS
    void ylabel(std::string_view str);
    /** Set the y axis label of given axes

        @param ax Axes to change
        @param str Text of the label
    */
    MATPLOT_EXPORTS
    void ylabel(axes_handle ax, std::string_view str);
    /** Set the second y axis label of the current axes

        @param str Text of the label
    */
    MATPLOT_EXPORTS
    void y2label(std::string_view str);
    /** Set the second y axis label of given axes

        @param ax Axes to change
        @param str Text of the label
    */
    MATPLOT_EXPORTS
    void y2label(axes_handle ax, std::string_view str);
    /** Set the z axis label of the current axes

        @param str Text of the label
    */
    MATPLOT_EXPORTS
    void zlabel(std::string_view str);
    /** Set the z axis label of given axes

        @param ax Axes to change
        @param str Text of the label
    */
    MATPLOT_EXPORTS
    void zlabel(axes_handle ax, std::string_view str);

    /** Set the x tick label format of the current axes

        `str` is a printf-style format such as `"%.2f"`, or one of the
        keywords `"usd"`, `"degrees"`, `"percentage"` and `"auto"`, which
        become `"$%.2f"`, `"%g°"`, `"%g%%"` and `"%g"`.

        @param str Format of the x tick labels
    */
    MATPLOT_EXPORTS
    void xtickformat(std::string_view str);
    /** Set the x tick label format of given axes

        @param ax Axes to change
        @param str Format of the x tick labels
    */
    MATPLOT_EXPORTS
    void xtickformat(axes_handle ax, std::string_view str);
    /** Set the y tick label format of the current axes

        `str` is a printf-style format such as `"%.2f"`, or one of the
        keywords `"usd"`, `"degrees"`, `"percentage"` and `"auto"`, which
        become `"$%.2f"`, `"%g°"`, `"%g%%"` and `"%g"`.

        @param str Format of the y tick labels
    */
    MATPLOT_EXPORTS
    void ytickformat(std::string_view str);
    /** Set the y tick label format of given axes

        @param ax Axes to change
        @param str Format of the y tick labels
    */
    MATPLOT_EXPORTS
    void ytickformat(axes_handle ax, std::string_view str);
    /** Set the z tick label format of the current axes

        `str` is a printf-style format such as `"%.2f"`, or one of the
        keywords `"usd"`, `"degrees"`, `"percentage"` and `"auto"`, which
        become `"$%.2f"`, `"%g°"`, `"%g%%"` and `"%g"`.

        @param str Format of the z tick labels
    */
    MATPLOT_EXPORTS
    void ztickformat(std::string_view str);
    /** Set the z tick label format of given axes

        @param ax Axes to change
        @param str Format of the z tick labels
    */
    MATPLOT_EXPORTS
    void ztickformat(axes_handle ax, std::string_view str);

    /** Get the x tick label format of the current axes

        @return Format of the x tick labels, `"%g"` by default
    */
    MATPLOT_EXPORTS
    std::string xtickformat();
    /** Get the x tick label format of given axes

        @param ax Axes to read
        @return Format of the x tick labels, `"%g"` by default
    */
    MATPLOT_EXPORTS
    std::string xtickformat(axes_handle ax);
    /** Get the y tick label format of the current axes

        @return Format of the y tick labels, `"%g"` by default
    */
    MATPLOT_EXPORTS
    std::string ytickformat();
    /** Get the y tick label format of given axes

        @param ax Axes to read
        @return Format of the y tick labels, `"%g"` by default
    */
    MATPLOT_EXPORTS
    std::string ytickformat(axes_handle ax);
    /** Get the z tick label format of the current axes

        @return Format of the z tick labels, `"%g"` by default
    */
    MATPLOT_EXPORTS
    std::string ztickformat();
    /** Get the z tick label format of given axes

        @param ax Axes to read
        @return Format of the z tick labels, `"%g"` by default
    */
    MATPLOT_EXPORTS
    std::string ztickformat(axes_handle ax);

    /** Set the x tick positions of the current axes

        The x axis stops choosing its tick positions automatically.

        @param ticks Tick positions of the x axis
    */
    MATPLOT_EXPORTS
    void xticks(const std::vector<double> &ticks);
    /** Set the x tick positions of given axes

        The x axis stops choosing its tick positions automatically.

        @param ax Axes to change
        @param ticks Tick positions of the x axis
    */
    MATPLOT_EXPORTS
    void xticks(axes_handle ax, const std::vector<double> &ticks);
    /** Set the y tick positions of the current axes

        The y axis stops choosing its tick positions automatically.

        @param ticks Tick positions of the y axis
    */
    MATPLOT_EXPORTS
    void yticks(const std::vector<double> &ticks);
    /** Set the y tick positions of given axes

        The y axis stops choosing its tick positions automatically.

        @param ax Axes to change
        @param ticks Tick positions of the y axis
    */
    MATPLOT_EXPORTS
    void yticks(axes_handle ax, const std::vector<double> &ticks);
    /** Set the second y tick positions of the current axes

        The second y axis stops choosing its tick positions automatically.

        @param ticks Tick positions of the second y axis
    */
    MATPLOT_EXPORTS
    void y2ticks(const std::vector<double> &ticks);
    /** Set the second y tick positions of given axes

        The second y axis stops choosing its tick positions automatically.

        @param ax Axes to change
        @param ticks Tick positions of the second y axis
    */
    MATPLOT_EXPORTS
    void y2ticks(axes_handle ax, const std::vector<double> &ticks);
    /** Set the z tick positions of the current axes

        The z axis stops choosing its tick positions automatically.

        @param ticks Tick positions of the z axis
    */
    MATPLOT_EXPORTS
    void zticks(const std::vector<double> &ticks);
    /** Set the z tick positions of given axes

        The z axis stops choosing its tick positions automatically.

        @param ax Axes to change
        @param ticks Tick positions of the z axis
    */
    MATPLOT_EXPORTS
    void zticks(axes_handle ax, const std::vector<double> &ticks);

    /** Set the x tick positions of the current axes from a list

        The x axis stops choosing its tick positions automatically.

        @param ticks Tick positions of the x axis
    */
    MATPLOT_EXPORTS
    void xticks(std::initializer_list<double> ticks);
    /** Set the x tick positions of given axes from a list

        @param ax Axes to change
        @param ticks Tick positions of the x axis
    */
    MATPLOT_EXPORTS
    void xticks(axes_handle ax, std::initializer_list<double> ticks);
    /** Set the y tick positions of the current axes from a list

        The y axis stops choosing its tick positions automatically.

        @param ticks Tick positions of the y axis
    */
    MATPLOT_EXPORTS
    void yticks(std::initializer_list<double> ticks);
    /** Set the y tick positions of given axes from a list

        @param ax Axes to change
        @param ticks Tick positions of the y axis
    */
    MATPLOT_EXPORTS
    void yticks(axes_handle ax, std::initializer_list<double> ticks);
    /** Set the second y tick positions of the current axes from a list

        The second y axis stops choosing its tick positions automatically.

        @param ticks Tick positions of the second y axis
    */
    MATPLOT_EXPORTS
    void y2ticks(std::initializer_list<double> ticks);
    /** Set the second y tick positions of given axes from a list

        @param ax Axes to change
        @param ticks Tick positions of the second y axis
    */
    MATPLOT_EXPORTS
    void y2ticks(axes_handle ax, std::initializer_list<double> ticks);
    /** Set the z tick positions of the current axes from a list

        The z axis stops choosing its tick positions automatically.

        @param ticks Tick positions of the z axis
    */
    MATPLOT_EXPORTS
    void zticks(std::initializer_list<double> ticks);
    /** Set the z tick positions of given axes from a list

        @param ax Axes to change
        @param ticks Tick positions of the z axis
    */
    MATPLOT_EXPORTS
    void zticks(axes_handle ax, std::initializer_list<double> ticks);

    /** Use automatic x tick positions on the current axes

        The x axis chooses its tick positions again instead of the
        positions set by `xticks`.

        @param automatic Keyword that turns automatic tick positions on
    */
    MATPLOT_EXPORTS
    void xticks(keyword_automatic_type automatic);
    /** Use automatic x tick positions on given axes

        @param ax Axes to change
        @param automatic Keyword that turns automatic tick positions on
    */
    MATPLOT_EXPORTS
    void xticks(axes_handle ax, keyword_automatic_type automatic);
    /** Use automatic y tick positions on the current axes

        The y axis chooses its tick positions again instead of the
        positions set by `yticks`.

        @param automatic Keyword that turns automatic tick positions on
    */
    MATPLOT_EXPORTS
    void yticks(keyword_automatic_type automatic);
    /** Use automatic y tick positions on given axes

        @param ax Axes to change
        @param automatic Keyword that turns automatic tick positions on
    */
    MATPLOT_EXPORTS
    void yticks(axes_handle ax, keyword_automatic_type automatic);
    /** Use automatic second y tick positions on the current axes

        The second y axis chooses its tick positions again instead of the
        positions set by `y2ticks`.

        @param automatic Keyword that turns automatic tick positions on
    */
    MATPLOT_EXPORTS
    void y2ticks(keyword_automatic_type automatic);
    /** Use automatic second y tick positions on given axes

        @param ax Axes to change
        @param automatic Keyword that turns automatic tick positions on
    */
    MATPLOT_EXPORTS
    void y2ticks(axes_handle ax, keyword_automatic_type automatic);
    /** Use automatic z tick positions on the current axes

        The z axis chooses its tick positions again instead of the
        positions set by `zticks`.

        @param automatic Keyword that turns automatic tick positions on
    */
    MATPLOT_EXPORTS
    void zticks(keyword_automatic_type automatic);
    /** Use automatic z tick positions on given axes

        @param ax Axes to change
        @param automatic Keyword that turns automatic tick positions on
    */
    MATPLOT_EXPORTS
    void zticks(axes_handle ax, keyword_automatic_type automatic);

    /** Set the x tick labels of the current axes

        Each label replaces the automatic label of the tick at the same
        position. An empty list removes the ticks of the x axis.

        @param ticks Tick labels of the x axis
    */
    MATPLOT_EXPORTS
    void xticklabels(const std::vector<std::string> &ticks);
    /** Set the x tick labels of given axes

        Each label replaces the automatic label of the tick at the same
        position. An empty list removes the ticks of the x axis.

        @param ax Axes to change
        @param ticks Tick labels of the x axis
    */
    MATPLOT_EXPORTS
    void xticklabels(axes_handle ax, const std::vector<std::string> &ticks);
    /** Set the y tick labels of the current axes

        Each label replaces the automatic label of the tick at the same
        position. An empty list removes the ticks of the y axis.

        @param ticks Tick labels of the y axis
    */
    MATPLOT_EXPORTS
    void yticklabels(const std::vector<std::string> &ticks);
    /** Set the y tick labels of given axes

        Each label replaces the automatic label of the tick at the same
        position. An empty list removes the ticks of the y axis.

        @param ax Axes to change
        @param ticks Tick labels of the y axis
    */
    MATPLOT_EXPORTS
    void yticklabels(axes_handle ax, const std::vector<std::string> &ticks);
    /** Set the second y tick labels of the current axes

        Each label replaces the automatic label of the tick at the same
        position. An empty list removes the ticks of the second y axis.

        @param ticks Tick labels of the second y axis
    */
    MATPLOT_EXPORTS
    void y2ticklabels(const std::vector<std::string> &ticks);
    /** Set the second y tick labels of given axes

        Each label replaces the automatic label of the tick at the same
        position. An empty list removes the ticks of the second y axis.

        @param ax Axes to change
        @param ticks Tick labels of the second y axis
    */
    MATPLOT_EXPORTS
    void y2ticklabels(axes_handle ax, const std::vector<std::string> &ticks);
    /** Set the z tick labels of the current axes

        Each label replaces the automatic label of the tick at the same
        position. An empty list removes the ticks of the z axis.

        @param ticks Tick labels of the z axis
    */
    MATPLOT_EXPORTS
    void zticklabels(const std::vector<std::string> &ticks);
    /** Set the z tick labels of given axes

        Each label replaces the automatic label of the tick at the same
        position. An empty list removes the ticks of the z axis.

        @param ax Axes to change
        @param ticks Tick labels of the z axis
    */
    MATPLOT_EXPORTS
    void zticklabels(axes_handle ax, const std::vector<std::string> &ticks);

    /** Set the x tick labels of the current axes from a list

        @param ticks Tick labels of the x axis
    */
    MATPLOT_EXPORTS
    void xticklabels(std::initializer_list<std::string> ticks);
    /** Set the x tick labels of given axes from a list

        @param ax Axes to change
        @param ticks Tick labels of the x axis
    */
    MATPLOT_EXPORTS
    void xticklabels(axes_handle ax, std::initializer_list<std::string> ticks);
    /** Set the y tick labels of the current axes from a list

        @param ticks Tick labels of the y axis
    */
    MATPLOT_EXPORTS
    void yticklabels(std::initializer_list<std::string> ticks);
    /** Set the y tick labels of given axes from a list

        @param ax Axes to change
        @param ticks Tick labels of the y axis
    */
    MATPLOT_EXPORTS
    void yticklabels(axes_handle ax, std::initializer_list<std::string> ticks);
    /** Set the second y tick labels of the current axes from a list

        @param ticks Tick labels of the second y axis
    */
    MATPLOT_EXPORTS
    void y2ticklabels(std::initializer_list<std::string> ticks);
    /** Set the second y tick labels of given axes from a list

        @param ax Axes to change
        @param ticks Tick labels of the second y axis
    */
    MATPLOT_EXPORTS
    void y2ticklabels(axes_handle ax, std::initializer_list<std::string> ticks);
    /** Set the z tick labels of the current axes from a list

        @param ticks Tick labels of the z axis
    */
    MATPLOT_EXPORTS
    void zticklabels(std::initializer_list<std::string> ticks);
    /** Set the z tick labels of given axes from a list

        @param ax Axes to change
        @param ticks Tick labels of the z axis
    */
    MATPLOT_EXPORTS
    void zticklabels(axes_handle ax, std::initializer_list<std::string> ticks);

    /** Use automatic x tick labels on the current axes

        Labels set by `xticklabels` are ignored and the x axis follows
        its tick format again.

        @param automatic Keyword that turns automatic tick labels on
    */
    MATPLOT_EXPORTS
    void xticklabels(keyword_automatic_type automatic);
    /** Use automatic x tick labels on given axes

        @param ax Axes to change
        @param automatic Keyword that turns automatic tick labels on
    */
    MATPLOT_EXPORTS
    void xticklabels(axes_handle ax, keyword_automatic_type automatic);
    /** Use automatic y tick labels on the current axes

        Labels set by `yticklabels` are ignored and the y axis follows
        its tick format again.

        @param automatic Keyword that turns automatic tick labels on
    */
    MATPLOT_EXPORTS
    void yticklabels(keyword_automatic_type automatic);
    /** Use automatic y tick labels on given axes

        @param ax Axes to change
        @param automatic Keyword that turns automatic tick labels on
    */
    MATPLOT_EXPORTS
    void yticklabels(axes_handle ax, keyword_automatic_type automatic);
    /** Use automatic second y tick labels on the current axes

        Labels set by `y2ticklabels` are ignored and the second y axis
        follows its tick format again.

        @param automatic Keyword that turns automatic tick labels on
    */
    MATPLOT_EXPORTS
    void y2ticklabels(keyword_automatic_type automatic);
    /** Use automatic second y tick labels on given axes

        @param ax Axes to change
        @param automatic Keyword that turns automatic tick labels on
    */
    MATPLOT_EXPORTS
    void y2ticklabels(axes_handle ax, keyword_automatic_type automatic);
    /** Use automatic z tick labels on the current axes

        Labels set by `zticklabels` are ignored and the z axis follows
        its tick format again.

        @param automatic Keyword that turns automatic tick labels on
    */
    MATPLOT_EXPORTS
    void zticklabels(keyword_automatic_type automatic);
    /** Use automatic z tick labels on given axes

        @param ax Axes to change
        @param automatic Keyword that turns automatic tick labels on
    */
    MATPLOT_EXPORTS
    void zticklabels(axes_handle ax, keyword_automatic_type automatic);

    /** Set the rotation angle of the x tick labels on the current axes

        @param degrees Angle in degrees, 0 keeps the labels horizontal
    */
    MATPLOT_EXPORTS
    void xtickangle(double degrees);
    /** Set the rotation angle of the x tick labels on given axes

        @param ax Axes to change
        @param degrees Angle in degrees, 0 keeps the labels horizontal
    */
    MATPLOT_EXPORTS
    void xtickangle(axes_handle ax, double degrees);
    /** Set the rotation angle of the y tick labels on the current axes

        @param degrees Angle in degrees, 0 keeps the labels horizontal
    */
    MATPLOT_EXPORTS
    void ytickangle(double degrees);
    /** Set the rotation angle of the y tick labels on given axes

        @param ax Axes to change
        @param degrees Angle in degrees, 0 keeps the labels horizontal
    */
    MATPLOT_EXPORTS
    void ytickangle(axes_handle ax, double degrees);
    /** Set the rotation angle of the second y tick labels on the current
        axes

        @param degrees Angle in degrees, 0 keeps the labels horizontal
    */
    MATPLOT_EXPORTS
    void y2tickangle(double degrees);
    /** Set the rotation angle of the second y tick labels on given axes

        @param ax Axes to change
        @param degrees Angle in degrees, 0 keeps the labels horizontal
    */
    MATPLOT_EXPORTS
    void y2tickangle(axes_handle ax, double degrees);
    /** Set the rotation angle of the z tick labels on the current axes

        @param degrees Angle in degrees, 0 keeps the labels horizontal
    */
    MATPLOT_EXPORTS
    void ztickangle(double degrees);
    /** Set the rotation angle of the z tick labels on given axes

        @param ax Axes to change
        @param degrees Angle in degrees, 0 keeps the labels horizontal
    */
    MATPLOT_EXPORTS
    void ztickangle(axes_handle ax, double degrees);

    /** Get the rotation angle of the x tick labels on the current axes

        @return Angle in degrees, 0 when the labels are horizontal
    */
    MATPLOT_EXPORTS
    double xtickangle();
    /** Get the rotation angle of the x tick labels on given axes

        @param ax Axes to read
        @return Angle in degrees, 0 when the labels are horizontal
    */
    MATPLOT_EXPORTS
    double xtickangle(axes_handle ax);
    /** Get the rotation angle of the y tick labels on the current axes

        @return Angle in degrees, 0 when the labels are horizontal
    */
    MATPLOT_EXPORTS
    double ytickangle();
    /** Get the rotation angle of the y tick labels on given axes

        @param ax Axes to read
        @return Angle in degrees, 0 when the labels are horizontal
    */
    MATPLOT_EXPORTS
    double ytickangle(axes_handle ax);
    /** Get the rotation angle of the second y tick labels on the current
        axes

        @return Angle in degrees, 0 when the labels are horizontal
    */
    MATPLOT_EXPORTS
    double y2tickangle();
    /** Get the rotation angle of the second y tick labels on given axes

        @param ax Axes to read
        @return Angle in degrees, 0 when the labels are horizontal
    */
    MATPLOT_EXPORTS
    double y2tickangle(axes_handle ax);
    /** Get the rotation angle of the z tick labels on the current axes

        @return Angle in degrees, 0 when the labels are horizontal
    */
    MATPLOT_EXPORTS
    double ztickangle();
    /** Get the rotation angle of the z tick labels on given axes

        @param ax Axes to read
        @return Angle in degrees, 0 when the labels are horizontal
    */
    MATPLOT_EXPORTS
    double ztickangle(axes_handle ax);

    /** Show or hide the grid lines of given axes

        It turns the x, y and z grid lines on or off. Later scale changes
        do not change this choice.

        @param ax Axes to change
        @param v True to show the grid, false to hide it
    */
    MATPLOT_EXPORTS
    void grid(axes_handle ax, bool v);
    /** Show or hide the grid lines of the current axes

        It turns the x, y and z grid lines on or off. Later scale changes
        do not change this choice.

        @param v True to show the grid, false to hide it
    */
    MATPLOT_EXPORTS
    void grid(bool v);
    /** Show the minor grid lines of given axes, or hide them if they are shown

        @param ax Axes to change
        @param minor The `minor` keyword
    */
    MATPLOT_EXPORTS
    void grid(axes_handle ax, keyword_minor_type minor);
    /** Show the minor grid lines of the current axes, or hide them if they
        are shown

        @param minor The `minor` keyword
    */
    MATPLOT_EXPORTS
    void grid(keyword_minor_type minor);

    /** Get the current axes

        @note An axes is one subplot. The name comes from Matlab.
    */
    MATPLOT_EXPORTS
    axes_handle gca();

    /** Clear the current axes

        Removes all plotted objects and the legend, starts the color order
        over, sets all limits back to automatic and turns off the reversed
        y axis.
    */
    MATPLOT_EXPORTS
    void cla();
    /** Clear given axes

        Removes all plotted objects and the legend, starts the color order
        over, sets all limits back to automatic and turns off the reversed
        y axis.

        @param ax Axes to clear
    */
    MATPLOT_EXPORTS
    void cla(axes_handle ax);

    /** Set the legend names on given axes

        Creates the legend if the axes has none, or replaces the names of
        its entries.

        @param ax Axes that receive the legend
        @param names Legend entries in the order of the plotted objects
        @return Handle to the legend
    */
    MATPLOT_EXPORTS
    legend_handle legend(axes_handle ax, const std::vector<std::string> &names);
    /** Set the legend names on the current axes

        Creates the legend if the axes has none, or replaces the names of
        its entries.

        @param names Legend entries in the order of the plotted objects
        @return Handle to the legend
    */
    MATPLOT_EXPORTS
    legend_handle legend(const std::vector<std::string> &names);
    /** Set the legend names on given axes from a list

        With an empty list, as in `legend(ax, {})`, the entries use the
        display name of each object. Without this function, `{}` would be
        read as `false` and hide the legend.

        @param ax Axes that receive the legend
        @param names Legend entries in the order of the plotted objects
        @return Handle to the legend
    */
    MATPLOT_EXPORTS
    legend_handle legend(axes_handle ax,
                         std::initializer_list<std::string> names);
    /** Set the legend names on the current axes from a list

        With an empty list, as in `legend({})`, the entries use the display
        name of each object. Without this function, `{}` would be read as
        `false` and hide the legend.

        @param names Legend entries in the order of the plotted objects
        @return Handle to the legend
    */
    MATPLOT_EXPORTS
    legend_handle legend(std::initializer_list<std::string> names);

    /** Show or hide the legend of given axes

        When the axes has no legend, this creates one without names, which
        is hidden if `visible` is false.

        @param ax Axes with the legend
        @param visible True to show the legend, false to hide it
        @return Handle to the legend
    */
    MATPLOT_EXPORTS
    legend_handle legend(axes_handle ax, bool visible = true);
    /** Show or hide the legend of the current axes

        When the axes has no legend, this creates one without names, which
        is hidden if `visible` is false.

        @param visible True to show the legend, false to hide it
        @return Handle to the legend
    */
    MATPLOT_EXPORTS
    legend_handle legend(bool visible = true);

    /** Set the display names of objects and create a legend

        Only the first pairs of objects and names are used. The legend is
        created on the current axes.

        @param objs Objects whose display names are set
        @param names Display names in the same order as the objects
        @return Handle to the legend
    */
    MATPLOT_EXPORTS
    legend_handle legend(std::vector<axes_object_handle> objs,
                         const std::vector<std::string> &names);

    /** Set one legend name on given axes

        Without this function, a single name is read as `true`, which
        shows the legend without the name.

        @param ax Axes that receive the legend
        @param name Legend entry
        @return Handle to the legend
    */
    template <std::size_t N>
    legend_handle legend(axes_handle ax, const char (&name)[N]) {
        return legend(ax, std::vector<std::string>{name});
    }

    /** Set one legend name on the current axes

        @param name Legend entry
        @return Handle to the legend
    */
    template <std::size_t N> legend_handle legend(const char (&name)[N]) {
        return legend(std::vector<std::string>{name});
    }

    /** Set the legend names from texts in braces on given axes

        Without this function, a single name in braces is read as
        `true`.

        @param ax Axes that receive the legend
        @param names Legend entries in the order of the plotted objects
        @return Handle to the legend
    */
    template <typename T,
              typename = std::enable_if_t<std::is_same_v<T, const char *>>>
    legend_handle legend(axes_handle ax, std::initializer_list<T> names) {
        return legend(ax, std::vector<std::string>(names.begin(), names.end()));
    }

    /** Set the legend names from texts in braces on the current axes

        @param names Legend entries in the order of the plotted objects
        @return Handle to the legend
    */
    template <typename T,
              typename = std::enable_if_t<std::is_same_v<T, const char *>>>
    legend_handle legend(std::initializer_list<T> names) {
        return legend(gca(), names);
    }

    // Hackfix for a compiler bug in MSVC
    namespace {
        /** Set the legend names from text on given axes

            @param ax Axes that receive the legend
            @param name First legend entry
            @param next_name Other legend entries
            @return Handle to the legend
        */
        template <typename... Args>
        legend_handle legend(axes_handle ax, std::string_view name,
                             Args const &...next_name) {
            std::vector<std::string> legends = {std::string(name),
                                                std::string(next_name)...};
            return ::matplot::legend(ax, legends);
        }

        /** Set the legend names from text on the current axes

            @param name First legend entry
            @param next_name Other legend entries
            @return Handle to the legend
        */
        template <typename... Args>
        legend_handle legend(std::string_view name, Args const &...next_name) {
            return legend(gca(), name, next_name...);
        }
    } // namespace

    /** Set the colormap of given axes

        Each row of `map` is one color, with red, green and blue values
        from 0 to 1. It affects objects that use the colormap of the axes.

        @param ax Axes to change
        @param map Colors of the colormap, from the lowest to the highest
        value
    */
    MATPLOT_EXPORTS
    void colormap(axes_handle ax, const std::vector<std::vector<double>> &map);
    /** Set the colormap of the current axes

        Each row of `map` is one color, with red, green and blue values
        from 0 to 1. It affects objects that use the colormap of the axes.

        @param map Colors of the colormap, from the lowest to the highest
        value
    */
    MATPLOT_EXPORTS
    void colormap(const std::vector<std::vector<double>> &map);

    /** Get the colormap of given axes

        Each row is one color, with red, green and blue values from 0 to
        1.

        @param ax Axes to read
        @return Colors of the colormap, from the lowest to the highest
        value
    */
    MATPLOT_EXPORTS
    std::vector<std::vector<double>> colormap(axes_handle ax);
    /** Get the colormap of the current axes

        Each row is one color, with red, green and blue values from 0 to
        1.

        @return Colors of the colormap, from the lowest to the highest
        value
    */
    MATPLOT_EXPORTS
    std::vector<std::vector<double>> colormap();

    /** Set the colors for successive objects on given axes

        The colors cycle in order each time an object is added. Each color
        is a `matplot::color`, a color string or a vector of three values
        (red, green, blue) or four values (alpha, red, green, blue) from 0
        to 1.

        @param ax Axes to change
        @param order Colors in the order they are used
    */
    template <class T>
    void colororder(axes_handle ax, const std::vector<T> &order) {
        ax->colororder(order);
    }

    /** Set the colors for successive objects on the current axes

        The colors cycle in order each time an object is added. Each color
        is a `matplot::color`, a color string or a vector of three values
        (red, green, blue) or four values (alpha, red, green, blue) from 0
        to 1.

        @param order Colors in the order they are used
    */
    template <class T> void colororder(const std::vector<T> &order) {
        colororder(gca(), order);
    }

    /** Set the colors for successive objects on the current axes from a
        list

        The colors cycle in order each time an object is added. Each color
        is a `matplot::color`, a color string or a vector of three values
        (red, green, blue) or four values (alpha, red, green, blue) from 0
        to 1.

        @param order Colors in the order they are used
    */
    template <class T> void colororder(std::initializer_list<T> order) {
        colororder(gca(), std::vector<T>{order});
    }

    /** Set the x limits of the current axes

        The x axis stops scaling automatically to the data.

        @param range Lower and upper limits of the x axis
    */
    MATPLOT_EXPORTS
    void xrange(const std::array<double, 2> &range);
    /** Set the x limits of given axes

        The x axis stops scaling automatically to the data.

        @param ah Axes to change
        @param range Lower and upper limits of the x axis
    */
    MATPLOT_EXPORTS
    void xrange(axes_handle ah, const std::array<double, 2> &range);

    /** Set the y limits of the current axes

        The y axis stops scaling automatically to the data.

        @param range Lower and upper limits of the y axis
    */
    MATPLOT_EXPORTS
    void yrange(const std::array<double, 2> &range);
    /** Set the y limits of given axes

        The y axis stops scaling automatically to the data.

        @param ah Axes to change
        @param range Lower and upper limits of the y axis
    */
    MATPLOT_EXPORTS
    void yrange(axes_handle ah, const std::array<double, 2> &range);

    /** Show the color bar of the current axes

        @return Reference to the axis of the color bar, to change its
        ticks and labels
    */
    MATPLOT_EXPORTS
    axis_type &colorbar();
    /** Show the color bar of given axes

        @param ah Axes to change
        @return Reference to the axis of the color bar, to change its
        ticks and labels
    */
    MATPLOT_EXPORTS
    axis_type &colorbar(axes_handle ah);
    /** Show or hide the color bar of the current axes

        @param v True to show the color bar, false to hide it
        @return Reference to the axis of the color bar, to change its
        ticks and labels
    */
    MATPLOT_EXPORTS
    class axis_type &colorbar(bool v);
    /** Show or hide the color bar of given axes

        @param ah Axes to change
        @param v True to show the color bar, false to hide it
        @return Reference to the axis of the color bar, to change its
        ticks and labels
    */
    MATPLOT_EXPORTS
    class axis_type &colorbar(axes_handle ah, bool v);

    /** Set the x and y limits of the current axes

        Both axes stop scaling automatically to the data.

        @param limits_x_y X minimum, x maximum, y minimum and y maximum
    */
    MATPLOT_EXPORTS
    void axis(const std::array<double, 4> &limits_x_y);
    /** Set the x and y limits of given axes

        Both axes stop scaling automatically to the data.

        @param axes_handle Axes to change
        @param limits_x_y X minimum, x maximum, y minimum and y maximum
    */
    MATPLOT_EXPORTS
    void axis(axes_handle axes_handle, const std::array<double, 4> &limits_x_y);
    /** Set the x and y limits of several axes

        Each pair of axes stops scaling automatically to the data.

        @param axes_handles Axes to change
        @param limits_x_y X minimum, x maximum, y minimum and y maximum
    */
    MATPLOT_EXPORTS
    void axis(std::initializer_list<axes_handle> axes_handles,
              const std::array<double, 4> &limits_x_y);

    /** Show or hide the axes lines and tick marks of the current axes

        The title stays visible when the axes are hidden.

        @param v True to show the axes, false to hide them
    */
    MATPLOT_EXPORTS
    void axis(bool v);

    /** Make the limits of all axes scale automatically to the data

        @param automatic Keyword that turns automatic limits on
    */
    MATPLOT_EXPORTS
    void axis(keyword_automatic_type automatic);

    /** Stop the limits of all axes from scaling automatically to the data

        @param manual Keyword that turns automatic limits off
    */
    MATPLOT_EXPORTS
    void axis(keyword_manual_type manual);

    /** Reverse the y axis of the current axes

        The y axis then grows from top to bottom.

        @param ij Keyword that reverses the y axis
    */
    MATPLOT_EXPORTS
    void axis(keyword_ij_type ij);

    /** Give one unit on the x and y axes the same length

        The shorter range is expanded around the data so both axes have
        the same scale. It does nothing when the axes have no children.

        @param equal Keyword for equal axis scales
    */
    MATPLOT_EXPORTS
    void axis(keyword_equal_type equal);
    /** Give one unit on the x and y axes of given axes the same length

        The shorter range is expanded around the data so both axes have
        the same scale. It does nothing when the axes have no children.

        @param ax Axes to change
        @param equal Keyword for equal axis scales
    */
    MATPLOT_EXPORTS
    void axis(axes_handle ax, keyword_equal_type equal);

    /** Set the x and y limits of the current axes to the data range

        The limits go from the minimum to the maximum of the plotted
        objects. On 3D axes that are not maps, the z limits follow the
        data too. It does nothing when the axes have no children.

        @param tight Keyword for tight limits
    */
    MATPLOT_EXPORTS
    void axis(keyword_tight_type tight);
    /** Set the x and y limits of given axes to the data range

        The limits go from the minimum to the maximum of the plotted
        objects. On 3D axes that are not maps, the z limits follow the
        data too. It does nothing when the axes have no children.

        @param ax Axes to change
        @param tight Keyword for tight limits
    */
    MATPLOT_EXPORTS
    void axis(axes_handle ax, keyword_tight_type tight);

    /** Make the axes box square

        It shrinks the longer side of the axes so the width equals the
        height. The axes stays centered. The limits do not change, so one unit
        can have different lengths on x and y.

        @param square Keyword for a square axes box
    */
    MATPLOT_EXPORTS
    void axis(keyword_square_type square);
    /** Make the axes box of given axes square

        @param ax Axes to change
        @param square Keyword for a square axes box
    */
    MATPLOT_EXPORTS
    void axis(axes_handle ax, keyword_square_type square);
} // namespace matplot

#endif // MATPLOTPLUSPLUS_AXES_FUNCTIONS_H
