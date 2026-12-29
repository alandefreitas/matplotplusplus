//
// Created by Alan Freitas on 2020-07-04.
//

#ifndef MATPLOTPLUSPLUS_BOX_CHART_H
#define MATPLOTPLUSPLUS_BOX_CHART_H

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
    /** Box plot with one box and whiskers for each group of data

        Each value belongs to a group, and each unique group value draws
        one box at that x position. When no groups are given, all values
        draw one box at x = 1.
    */
    class MATPLOT_EXPORTS box_chart : public axes_object {
      public:
        /** Style of the boxes in a box chart */
        enum class box_style_option {
            /** Unfilled boxes */
            outline,
            /** Filled boxes */
            filled,
            /** Violin showing the data distribution

                The box is drawn unfilled, like outline, and no violin
                shape is drawn yet. Setting this style sets the whisker
                markers to circles, as filled does.
            */
            violin,
        };

      public:
        /** Create an empty box chart

            @param parent Axes where the boxes will be drawn
        */
        explicit box_chart(class axes_type *parent);

        /** Create a box chart with one box for each unique group value

            Each value in y_data belongs to the group at the same index
            in groups. Every unique group value draws one box at that x
            position. When groups is empty, all values draw one box at
            x = 1.

            @param parent Axes where the boxes will be drawn
            @param y_data Values drawn in the boxes
            @param groups Group value for each value, or an empty vector
            for one box at x = 1 (default empty)
        */
        box_chart(class axes_type *parent, const std::vector<double> &y_data,
                  const std::vector<double> &groups = {});
        //        box_chart(class xlim* parent, const std::vector<double>& data,
        //        const std::vector<double>& edges, enum
        //        box_chart::normalization normalization_alg =
        //        box_chart::normalization::count); box_chart(class xlim*
        //        parent, const std::vector<double>& data, binning_algorithm
        //        algorithm = binning_algorithm::automatic,
        //        box_chart::normalization normalization_alg =
        //        box_chart::normalization::count);

        /** Create a box chart from an axes handle

            If we receive an axes_handle, we can convert it to a raw
            pointer because there is no ownership involved here.

            @param parent Axes handle where the boxes will be drawn
            @param args Arguments forwarded to the constructor that
            takes an axes_type pointer
        */
        template <class... Args>
        box_chart(const axes_handle &parent, Args&&... args)
            : box_chart(parent.get(), std::forward<Args>(args)...) {}

        virtual ~box_chart() = default;
      public /* xlim object virtual functions */:
        /** Create the gnuplot commands for the box chart settings

            Sets the gnuplot bars width to cap_size() divided by 3 when
            cap_size() is not 3, and adds set jitter when
            jitter_outliers() is true.

            @return Gnuplot commands, each ending with a newline, or an
            empty string when neither setting applies
        */
        std::string set_variables_string() override;

        /** Create the gnuplot command to draw the boxes

            Boxes without a manual face color take a color from the
            axes before the command is built. The command has one box
            plot for each unique group value, separated by commas, with
            the edge color, fill color, edge width, whisker size,
            whisker style and box style.

            @return Gnuplot command with one box plot for each group of
            data
        */
        std::string plot_string() override;
        // std::string legend_string(const std::string& title) override;

        /** Create the gnuplot inline data for the boxes

            Each value is written in its group, so one block of lines
            comes out for each unique group value. When no groups were
            given, the group of each value is set to 1, so all values
            go in one box at x = 1.

            @return For each group, one line per value with the group x,
            the value and the box width, then a line with "e"
        */
        std::string data_string() override;

        /** Create the gnuplot commands to undo the box chart settings

            The width of the whisker caps goes back to the gnuplot default when
            cap_size() changed it, and jitter is turned off when
            jitter_outliers() is true.

            @return Gnuplot commands to run after the plot command
        */
        std::string unset_variables_string() override;

        /** Check whether the box chart needs a colormap

            @return Always false
        */
        bool requires_colormap() override;
        // double xmax() override;
        // double xmin() override;
        // double ymax() override;
        // double ymin() override;

        /** Get the category of the axes the box chart belongs to

            @return Always axes_category::two_dimensional
        */
        enum axes_object::axes_category axes_category() override;

      public /* useful functions for box_charts */:
      public /* getters and setters */:
        /** Get the values drawn in the boxes

            @return Values drawn in the boxes
        */
        const std::vector<double> &y_data() const;

        /** Set the values drawn in the boxes

            The groups in x_data() are not changed. When there are more values
            than groups, the values without a group go to group 1 when the box
            chart is drawn.

            @param y_data Values drawn in the boxes
            @return Reference to this object, so calls can be chained
        */
        class box_chart &y_data(const std::vector<double> &y_data);

        /** Get the group value of each value drawn in the boxes

            Each unique group value draws one box at that x position.

            @return Group value for each value, or an empty vector when
            no groups were given
        */
        const std::vector<double> &x_data() const;

        /** Set the group value of each value drawn in the boxes

            Each unique group value draws one box at that x position.

            @param x_data Group value for each value, or an empty vector
            to draw all values in one box at x = 1

            @return Reference to this object, so calls can be chained
        */
        class box_chart &x_data(const std::vector<double> &x_data);

        /** Get the fill color of the boxes

            @return Fill color of the boxes
        */
        const color_array &face_color() const;

        /** Set the fill color of the boxes

            The color is kept as set by the user, so manual_face_color()
            becomes true.

            @param face_color Color as an array of alpha, red, green and
            blue values

            @return Reference to this object, so calls can be chained
        */
        class box_chart &face_color(const color_array &face_color);

        /** Check whether the box colors are kept as set by the user

            @return True if the face color is kept, false if the next plot
            takes it from the axes
        */
        bool manual_face_color() const;

        /** Set whether the box colors are kept as set by the user

            When false, the next plot takes the face color from the axes and
            sets its alpha to 0.6 plus 0.4 times the axes color alpha. Unless
            the user has set an edge color, it becomes the same color with
            alpha, red, green and blue halved. The value then becomes true, so
            later plots keep these colors.

            @param manual_face_color True to keep the face color, false to take
            it from the axes

            @return Reference to this object, so calls can be chained
        */
        class box_chart &manual_face_color(bool manual_face_color);

        /** Get the color of the box borders

            @return Color of the box borders
        */
        const color_array &edge_color() const;

        /** Set the color of the box borders

            The plot keeps this color, even when it takes the face color from
            the axes.

            @param edge_color Color as an array of alpha, red, green and
            blue values

            @return Reference to this object, so calls can be chained
        */
        class box_chart &edge_color(const color_array &edge_color);

        /** Get the line width of the box borders

            @return Line width of the box borders (default 0.5)
        */
        float edge_width() const;

        /** Set the line width of the box borders

            @param edge_width Line width of the box borders (default
            0.5)

            @return Reference to this object, so calls can be chained
        */
        class box_chart &edge_width(float edge_width);

        /** Get the marker style of the whiskers

            @return Marker style of the whiskers (default
            line_spec::marker_style::circle)
        */
        enum line_spec::marker_style whisker_style() const;

        /** Set the marker style of the whiskers

            The style selects the gnuplot point type: plus sign 1,
            circle 6 or 7, asterisk 3, point 7, cross 2, square 4 or 5,
            diamond 12 or 13, upward triangle 8 or 9, downward triangle
            10 or 11, and pentagram 14 or 15. The second point type in
            each pair is used when whisker_face() is true. Other styles
            use pointtype -1.

            @param whisker_style Marker style of the whiskers
            @return Reference to this object, so calls can be chained
        */
        class box_chart &
        whisker_style(enum line_spec::marker_style whisker_style);

        /** Get the size of the whisker markers

            @return Gnuplot point size of the whisker markers (default
            1)
        */
        float whisker_size() const;

        /** Set the size of the whisker markers

            @param whisker_size Gnuplot point size of the whisker
            markers (default 1)

            @return Reference to this object, so calls can be chained
        */
        class box_chart &whisker_size(float whisker_size);

        /** Check whether the whisker markers are filled

            @return True if the whisker markers are filled (default
            false)
        */
        bool whisker_face() const;

        /** Set whether the whisker markers are filled

            Only circle, square, diamond, triangle and pentagram
            markers change their point type with this value.

            @param whisker_face True for filled markers, false for empty
            markers

            @return Reference to this object, so calls can be chained
        */
        class box_chart &whisker_face(bool whisker_face);

        /** Check whether outliers are jittered

            @return True if the plot adds set jitter (default false)
        */
        bool jitter_outliers() const;

        /** Set whether outliers are jittered

            When true, the plot adds the gnuplot command set jitter.

            @param jitter_outliers True to add set jitter, false to
            leave it out (default false)

            @return Reference to this object, so calls can be chained
        */
        class box_chart &jitter_outliers(bool jitter_outliers);

        /** Get the width of each box

            @return Box width written in the third data column for
            gnuplot (default 0.5)
        */
        float box_width() const;

        /** Set the width of each box

            @param box_width Box width written in the third data column
            for gnuplot (default 0.5)

            @return Reference to this object, so calls can be chained
        */
        class box_chart &box_width(float box_width);

        /** Get the size of the caps at the ends of the whiskers

            @return Cap size of the whiskers (default 3)
        */
        float cap_size() const;

        /** Set the size of the caps at the ends of the whiskers

            The plot adds the gnuplot command set bars with this value
            divided by 3 when the value is not 3.

            @param cap_size Size of the whisker caps (default 3)
            @return Reference to this object, so calls can be chained
        */
        class box_chart &cap_size(float cap_size);

      public /* getters and setters bypassing the line_spec */:
        /** Get the style of the boxes

            @return Style of the boxes (default
            box_style_option::filled)
        */
        box_style_option box_style() const;

        /** Set the style of the boxes

            When the style changes, outline sets the whisker marker
            style to plus signs, and filled and violin set it to
            circles.

            @param box_style Style of the boxes
            @return Reference to this object, so calls can be chained
        */
        class box_chart &box_style(box_style_option box_style);

      private /* helper functions to generate the plot */:
        void maybe_update_face_color();

      protected:
        /** Put the values without a group in group 1 */
        void maybe_complete_groups();

        // sample data
        std::vector<double> y_data_;

        // sample groups (same length as y_data_)
        // this describes the groups and the positions at the same time
        std::vector<double> x_data_;

        // color and style
        color_array face_color_{{0.4f, 0, 0, 0}};
        bool manual_face_color_{false};
        color_array edge_color_{0, 0, 0, 0};
        bool manual_edge_color_{false};
        float edge_width_{0.5};
        enum line_spec::marker_style whisker_style_{
            line_spec::marker_style::circle};
        float whisker_size_{1.};
        bool whisker_face_{false};
        bool jitter_outliers_{false};
        float box_width_{0.5};
        box_style_option box_style_{box_style_option::filled};
        float cap_size_{3.};
    };

} // namespace matplot

#endif // MATPLOTPLUSPLUS_BOX_CHART_H
