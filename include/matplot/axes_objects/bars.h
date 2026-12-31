//
// Created by Alan Freitas on 2020-07-04.
//

#ifndef MATPLOTPLUSPLUS_BARS_H
#define MATPLOTPLUSPLUS_BARS_H

#include <matplot/detail/config.h>

#include <array>
#include <cmath>
#include <map>
#include <matplot/core/figure_type.h>
#include <matplot/util/concepts.h>
#include <matplot/util/handle_types.h>

#include <matplot/core/axes_object.h>
#include <matplot/core/line_spec.h>
#include <matplot/util/common.h>

namespace matplot {
    class axes_type;
    /** Bar plot with one or more groups of vertical bars

        Each bar group has one color and one bar at each x position. The bars
        of different groups at the same position are drawn side by side.
    */
    class MATPLOT_EXPORTS bars : public axes_object {
      public:
        /** Create an empty bars object

            @param parent Axes where the bars will be drawn
        */
        explicit bars(class axes_type *parent);

        /** Create a bar plot with automatic x positions

            The bars are placed at x = 1, 2, ..., n. If the axes has no
            other objects, the x limits and ticks are set from the number
            of bars. If all values are positive and the y axis is in auto
            mode, the y axis starts at 0.

            @param parent Axes where the bars will be drawn
            @param y Height of each bar
        */
        bars(class axes_type *parent, const std::vector<double> &y);

        /** Create a bar plot with several bar groups and automatic x positions

            Each row of Y is one bar group, with one bar at each x position, and
            each column is one x position. If the axes has no other
            objects, the x limits and ticks are set from the number of
            columns. If all values are positive and the y axis is in auto
            mode, the y axis starts at 0.

            @param parent Axes where the bars will be drawn
            @param Y Heights of the bars, one row per bar group
        */
        bars(class axes_type *parent,
             const std::vector<std::vector<double>> &Y);

        /** Create a bar plot at the given x positions

            @param parent Axes where the bars will be drawn
            @param x Position of each bar along the x axis
            @param y Height of each bar
        */
        bars(class axes_type *parent, const std::vector<double> &x,
             const std::vector<double> &y);

        /** Create a bar plot with several groups of bars at given x positions

            Each row of Y is one bar group, with one bar at each x position, and
            each column is one x position. If the axes has no other
            objects, the x limits and ticks are set from x. If all values
            are positive and the y axis is in auto mode, the y axis starts
            at 0.

            @param parent Axes where the bars will be drawn
            @param x Positions along the x axis, one for each column of Y
            @param Y Heights of the bars, one row per bar group
        */
        bars(class axes_type *parent, const std::vector<double> &x,
             const std::vector<std::vector<double>> &Y);

        /** Create a bars object from an axes handle

            @param parent Axes handle where the bars will be drawn
            @param args Arguments forwarded to the constructor that takes
            an axes_type pointer
        */
        template <class... Args>
        bars(const axes_handle &parent, Args &&...args)
            : bars(parent.get(), std::forward<Args>(args)...) {}

        virtual ~bars() = default;

      public /* xlim object virtual functions */:
        // std::string set_variables_string() override;
        /** Create the gnuplot command to draw the bars

            When manual_face_color() is false, the face colors are taken
            from the axes before the command is built.

            @return Gnuplot command with one box plot for each bar group,
            separated by commas
        */
        std::string plot_string() override;

        /** Create the gnuplot key entries for the bars

            @param title Legend text used for each bar group
            @return Gnuplot key entries, one for each bar group, separated
            by commas
        */
        std::string legend_string(std::string_view title) override;

        /** Create the gnuplot inline data for the bars

            @return For each bar group, one line per bar with the center x,
            the height and the width of its box, then a line with "e"
        */
        std::string data_string() override;
        // std::string unset_variables_string() override;

        /** Check whether the bars need a colormap

            @return Always false
        */
        bool requires_colormap() override;

        /** Get the maximum x value of the bars

            @return Largest value in x, or the number of bars plus one when
            no x values were given
        */
        double xmax() override;

        /** Get the minimum x value of the bars

            @return Smallest value in x, or 0 when no x values were given
        */
        double xmin() override;

        /** Get the maximum y value of the bars

            @return Largest value in Y
        */
        double ymax() override;

        /** Get the minimum y value of the bars

            @return Smallest value in Y, or 0 when all values are positive
        */
        double ymin() override;

        /** Get the category of the axes the bars belong to

            @return Always axes_category::two_dimensional
        */
        enum axes_object::axes_category axes_category() override;

      public /* useful functions for bars */:
        /** Get the smallest difference between consecutive x values

            @return Smallest difference between consecutive x values, or 1
            when there is only one x value or none
        */
        double x_minimum_difference();

        /** Get the center x of one bar in a bar group

            The bars of all groups at one position are side by side, centered on
            the x value of that position. Without x values, the positions are
            1, 2, ..., n.

            @param cluster_index Index of the bar group, from 0
            @param index Index of the bar along the x axis, from 0
            @return X coordinate of the center of the bar
        */
        double x_end_point(size_t cluster_index, size_t index);

        /** Get the width of a cluster of bar groups along the x axis

            @return range_for_cluster() times 0.8 when
            there are several bar groups, or range_for_cluster() when there
            is one
        */
        double cluster_width();

        /** Get the width along x assigned to each bar group

            @return bar_width() divided by the number of bar groups
        */
        double range_for_cluster();

      public /* getters and setters */:
        /** Get the face color of the first bar group

            @return Face color of the first bar group
        */
        const color_array &face_color() const;

        /** Set the face color of the first bar group

            The color is marked as set manually, so the axes does not
            replace it.

            @param face_color Color as an array of alpha, red, green and
            blue values

            @return Reference to this object, so calls can be chained
        */
        class bars &face_color(const color_array &face_color);

        /** Set the face color of the first group from red, green and blue

            The color is opaque and marked as set manually.

            @param face_color Red, green and blue values
            @return Reference to this object, so calls can be chained
        */
        class bars &face_color(const std::array<float, 3> &face_color);

        /** Set the face color of the first bar group from a list of values

            Three values are red, green and blue of an opaque color. Four values
            are alpha, red, green and blue. The color is marked as set
            manually.

            @param face_color Three values (red, green, blue) or four
            values (alpha, red, green, blue)

            @return Reference to this object, so calls can be chained
        */
        class bars &face_color(std::initializer_list<float> face_color);

        /** Set the face color of the first bar group from a color name

            The string can be a color name such as "red", a single color
            character such as "r", or a hexadecimal color string. The color
            is marked as set manually.

            @param color Color name, single character or hex string
            @return Reference to this object, so calls can be chained
        */
        class bars &face_color(std::string_view color);

        /** Get the face colors of all bar groups

            @return Face color of each bar group
        */
        const std::vector<color_array> &face_colors() const;

        /** Get a reference to the face colors of all bar groups

            @return Reference to the face color of each bar group
        */
        std::vector<color_array> &face_colors();

        /** Set the face colors of all bar groups

            This does not mark the face colors as manual, so the axes can
            replace them on the next plot.

            @param face_colors Face color of each bar group
            @return Reference to this object, so calls can be chained
        */
        class bars &face_colors(const std::vector<color_array> &face_colors);

        /** Check whether the face colors were set by the user

            @return True if the face colors are manual, false if they are
            taken from the axes
        */
        bool manual_face_color() const;

        /** Set whether the face colors are set by the user

            When false, the next plot takes a color from the axes for each
            bar group.

            @param manual_face_color True to keep the face colors, false to
            take them from the axes

            @return Reference to this object, so calls can be chained
        */
        class bars &manual_face_color(bool manual_face_color);

        /** Get the edge color of the bars

            @return Edge color of the bars
        */
        const color_array &edge_color() const;

        /** Set the edge color of the bars

            @param edge_color Color as an array of alpha, red, green and
            blue values

            @return Reference to this object, so calls can be chained
        */
        class bars &edge_color(const color_array &edge_color);

        /** Set the edge color from red, green and blue values

            The color is opaque.

            @param edge_color Red, green and blue values
            @return Reference to this object, so calls can be chained
        */
        class bars &edge_color(const std::array<float, 3> &edge_color);

        /** Set the edge color from a list of values

            Three values are red, green and blue of an opaque color. Four values
            are alpha, red, green and blue.

            @param face_color Three values (red, green, blue) or four
            values (alpha, red, green, blue)

            @return Reference to this object, so calls can be chained
        */
        class bars &edge_color(std::initializer_list<float> face_color);

        /** Set the edge color from a color name

            The string can be a color name such as "red", a single color
            character such as "r", or a hexadecimal color string.

            @param edge_color Color name, single character or hex string
            @return Reference to this object, so calls can be chained
        */
        class bars &edge_color(std::string_view edge_color);

        /** Get the line style of the bar edges

            @return Line style of the bar edges
        */
        const line_spec &edge_style() const;

        /** Set the line style of the bar edges

            Dashed, dotted and dash-dot edges change the plot. The color and
            the width of the edges have their own functions.

            @param edge_style Line style for the edges of the bars
            @return Reference to this object, so calls can be chained
        */
        class bars &edge_style(const line_spec &edge_style);

        /** Get the line width of the bar edges

            @return Line width of the bar edges (default 0.5)
        */
        float line_width() const;

        /** Set the line width of the bar edges

            @param line_width Line width of the bar edges (default 0.5)
            @return Reference to this object, so calls can be chained
        */
        class bars &line_width(float line_width);

        /** Check whether the bars are drawn vertically

            @return True if the bars are vertical
        */
        bool vertical_orientation() const;

        /** Set whether the bars are drawn vertically

            Horizontal bars grow along the x axis. The limits, the tick
            values and the zero line of the x and y axes change places, so
            set the ones of your own after this function. The figure is
            redrawn.

            @param vertical_orientation True for vertical bars, false for
            horizontal bars
            @return Reference to this object, so calls can be chained
        */
        class bars &vertical_orientation(bool vertical_orientation);

        /** Check whether the bars are visible

            @return True if the bars are visible (default true)
        */
        bool visible() const override;

        /** Set whether the bars are visible

            @param visible True to show the bars, false to hide them
            @return Reference to this object, so calls can be chained
        */
        class bars &visible(bool visible);

        /** Get the bar width as a fraction of the x spacing

            One bar group uses this fraction of the minimum difference
            between adjacent x values. Several bar groups split this
            fraction between them and use 0.8 of it.

            @return Bar width as a fraction of the minimum difference
            between adjacent x values (default 0.8)
        */
        float bar_width() const;

        /** Set the bar width as a fraction of the x spacing

            One bar group uses this fraction of the minimum difference
            between adjacent x values. Several bar groups split this
            fraction between them and use 0.8 of it.

            @param bar_width Fraction of the minimum difference between
            adjacent x values (default 0.8)

            @return Reference to this object, so calls can be chained
        */
        class bars &bar_width(float bar_width);

      public /* getters and setters bypassing the bars_spec */:
      private:
        // Reads the positions of the bars for their labels
        friend class axes_type;

        // Positions of the bars, or of the groups of bars
        std::vector<double> positions() const;

        // Limits along the axis with the bars and along the axis with their
        // values, which are x and y when the bars are vertical
        double position_max();
        double position_min();
        double value_max();
        double value_min();

        /** If the user has not set the face color,
            we get a color from the xlim
        */
        void maybe_update_face_colors();

      protected:
        // original data
        std::vector<double> x_;
        std::vector<std::vector<double>> ys_;

        // color and style
        std::vector<color_array> face_colors_{{0.4f, 0, 0, 0}};
        bool manual_face_color_{false};
        color_array edge_color_{0, 0, 0, 0};
        line_spec edge_style_{"-"};
        float line_width_{0.5};
        bool vertical_orientation_{true};
        float bar_width_{0.8f};
        float cluster_width_{0.8f};

        // True if visible
        bool visible_{true};
    };
} // namespace matplot

#endif // MATPLOTPLUSPLUS_BARS_H
