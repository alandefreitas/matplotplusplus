//
// Created by Alan Freitas on 2020-07-03.
//

#ifndef MATPLOTPLUSPLUS_AXIS_TYPE_H
#define MATPLOTPLUSPLUS_AXIS_TYPE_H

#include <array>
#include <matplot/detail/config.h>
#include <matplot/util/colors.h>
#include <matplot/util/handle_types.h>
#include <matplot/util/keywords.h>
#include <optional>
#include <string>
#include <vector>

namespace matplot {
    class axes_type;

    /** A two dimensional axis

        An axis is one line with ticks and labels, such as the x axis. An
        axes is a whole subplot, see axes_type.
    */
    class MATPLOT_EXPORTS axis_type {
      public:
        /** Scale of the axis values

            A logarithmic scale also turns on grid lines along the axis when
            the user did not set the grid.
        */
        enum class axis_scale {
            /** Values are placed at their linear position */
            linear,
            /** Values are placed at the logarithm of their position */
            log,
        };

      public:
        friend axes_type;
        /** Create an axis with no parent axes and infinite limits

            The axis has no parent axes, so functions that use the parent
            axes, such as touch() and limits(), are not safe to call on it.
        */
        axis_type();
        /** Create an axis attached to a parent axes with infinite limits

            @param parent Axes that owns the axis and redraws when it changes
        */
        explicit axis_type(class axes_type *parent);
        /** Create an axis attached to a parent axes with chosen visibility

            The limits start as infinity in automatic limits mode.

            @param parent Axes that owns the axis and redraws when it changes
            @param visible True to draw the axis, false to hide it
        */
        explicit axis_type(class axes_type *parent, bool visible);
        /** Create a visible axis attached to a parent axes with fixed limits

            The axis starts in automatic limits mode, so min and max take
            effect only after switching to manual limits.

            @param parent Axes that owns the axis and redraws when it changes
            @param min Lowest value of the axis range
            @param max Highest value of the axis range
        */
        axis_type(class axes_type *parent, double min, double max);
        /** Create an axis with fixed limits and visibility on a parent axes

            The axis starts in automatic limits mode, so min and max take
            effect only after switching to manual limits.

            @param parent Axes that owns the axis and redraws when it changes
            @param min Lowest value of the axis range
            @param max Highest value of the axis range
            @param visible True to draw the axis, false to hide it
        */
        axis_type(class axes_type *parent, double min, double max,
                  bool visible);

      public:
        /** Tell the parent axes that the axis changed

            The parent axes tells its figure to redraw unless the figure is in
            quiet mode. Every setter on the axis calls this. It does nothing
            for an axis without a parent.
        */
        void touch();

      public:
        /** Get the limits of the axis

            Backends that consume gnuplot commands, and an axis without a
            parent, get the stored limits, which may be infinite in automatic
            limits mode. Other backends get `{-10, 10}` when either limit is
            not finite.

            @return Minimum and maximum values of the axis
        */
        std::array<double, 2> limits() const;
        /** Set the limits of the axis

            Switches the axis to manual limits.

            @param limits Minimum and maximum values as `{min, max}`
            @return Reference to this object, so calls can be chained
        */
        class axis_type &limits(const std::array<double, 2> &limits);

        /** Check whether the axis calculates its limits automatically

            True when the automatic limits flag is set, or when neither of the
            stored limits is finite.

            @return True when the limits are automatic; true by default
        */
        bool limits_mode_auto() const;
        /** Check whether the axis uses manual limits

            Returns the opposite of the stored automatic limits flag. Unlike
            limits_mode_auto(), it ignores whether the stored limits are
            finite.

            @return True when the automatic limits flag is off; false by
            default
        */
        bool limits_mode_manual() const;
        /** Set whether the axis calculates its limits automatically

            @param limits_mode_auto True for automatic limits, false for manual
            limits
            @return Reference to this object, so calls can be chained
        */
        class axis_type &limits_mode_auto(bool limits_mode_auto);
        /** Set whether the axis uses manual limits

            Takes the opposite of the automatic limits flag.

            @param limits_mode_manual True for manual limits, false for
            automatic limits
            @return Reference to this object, so calls can be chained
        */
        class axis_type &limits_mode_manual(bool limits_mode_manual);
        /** Build the gnuplot range string for the axis

            The string is `[min:max] noreverse`, or `[max:min] reverse` when
            the axis is reversed. A limit is left out when the axis is in
            automatic limits mode or when the stored limit is not finite, so
            `[:] noreverse` lets gnuplot choose both limits.

            @return Gnuplot range such as `[0.000000:2.000000] noreverse`
        */
        std::string range_string() const;

        /** Check whether the axis direction is reversed

            Reversing the color box axis inverts the color bar.

            @return True when the axis is reversed; false by default
        */
        bool reverse() const;
        /** Reverse the direction of the axis

            The range is drawn from the maximum to the minimum. On the color
            box axis, it inverts the color bar.

            @param reverse True to reverse the axis
            @return Reference to this object, so calls can be chained
        */
        class axis_type &reverse(bool reverse);

        /** Get the color of the axis line and tick labels

            @return Color as `{alpha, red, green, blue}` from 0 to 1; opaque
            dark gray by default
        */
        const color_array &color() const;
        /** Set the color of the axis line and tick labels

            @param color Color as `{alpha, red, green, blue}` from 0 to 1,
            where alpha 0 is opaque
            @return Reference to this object, so calls can be chained
        */
        class axis_type &color(const color_array &color);
        /** Set the color of the axis line and tick labels from a name or code

            Accepts a gnuplot color letter such as `r` or `k`, or a name such
            as `red` or `black`. Other strings give black.

            @param color Color name or single character
            @return Reference to this object, so calls can be chained
        */
        class axis_type &color(std::string_view color);
        /** Set the color of the axis line and tick labels from a named color

            @param color Named color constant
            @return Reference to this object, so calls can be chained
        */
        class axis_type &color(const enum color &color);

        /** Get the text of the axis label

            @return Text of the label; empty by default
        */
        const std::string &label() const;
        /** Set the text of the axis label

            @param label Text of the label
            @return Reference to this object, so calls can be chained
        */
        class axis_type &label(std::string_view label);

        /** Get the format used to write the tick labels

            @return Gnuplot format string such as `"%g"`
        */
        const std::string &tick_label_format() const;
        /** Set the format used to write the tick labels

            `usd` sets `"$%.2f"`, `degrees` sets `"%g°"`, `percentage` sets
            `"%g%%"` and `auto` sets `"%g"`. Any other string is stored as a
            gnuplot format string.

            @param tick_label_format Gnuplot format string, or `usd`,
            `degrees`, `percentage` or `auto`
            @return Reference to this object, so calls can be chained
        */
        class axis_type &tick_label_format(std::string_view tick_label_format);

        /** Check whether the tick values are calculated automatically

            @return True when the tick values are automatic; true by default
        */
        bool tick_values_automatic() const;
        /** Set whether the tick values are calculated automatically

            When automatic, gnuplot chooses the tick values, and the OpenGL
            backend calculates them from the axis limits when drawing.

            @param tick_values_automatic True for automatic tick values
            @return Reference to this object, so calls can be chained
        */
        class axis_type &tick_values_automatic(bool tick_values_automatic);

        /** Check whether the axis uses manual tick values

            @return True when tick values are manual; false by default
        */
        bool tick_values_manual() const;
        /** Set whether the axis uses manual tick values

            Manual tick values come from tick_values().

            @param tick_values_manual True for manual tick values, false for
            automatic tick values
            @return Reference to this object, so calls can be chained
        */
        class axis_type &tick_values_manual(bool tick_values_manual);

        /** Get the positions along the axis where ticks are drawn

            The stored values start at 0, 0.2, ..., 2. In automatic tick
            values mode the drawn ticks are calculated from the limits instead
            of being read from here.

            @return Positions along the axis where ticks are drawn
        */
        const std::vector<double> &tick_values() const;
        /** Set the positions along the axis where ticks are drawn

            Switches the axis to manual tick values.

            @param tick_values Positions along the axis where ticks are drawn
            @return Reference to this object, so calls can be chained
        */
        class axis_type &tick_values(const std::vector<double> &tick_values);

        /** Get the text of the tick labels

            A tick uses its label from this list when ticklabels_mode() is true
            and the list has an entry for it. Other ticks are written with the
            tick label format.

            @return Text of each tick label; empty by default
        */
        const std::vector<std::string> &ticklabels() const;
        /** Set the text of the tick labels

            An empty list also clears the tick values and switches the axis to
            manual tick values.

            The labels go to the tick_values() in order. With automatic tick
            values, a bar chart uses one label for each bar, and other plots
            do not use the labels.

            @param ticklabels Text of each tick label
            @return Reference to this object, so calls can be chained
        */
        class axis_type &ticklabels(const std::vector<std::string> &ticklabels);

        /** Check whether explicit tick labels are used

            When false, every tick label is written with the tick label
            format.

            @return True when explicit tick labels are used; true by default
        */
        bool ticklabels_mode() const;
        /** Set whether explicit tick labels are used

            The `automatic` keyword of `xticklabels` sets it to false.

            @param ticklabels_mode True to use the labels in ticklabels(),
            false to write every label with the tick label format
            @return Reference to this object, so calls can be chained
        */
        class axis_type &ticklabels_mode(bool ticklabels_mode);

        /** Get the rotation of the tick labels in degrees

            @return Rotation in degrees; 0 means no rotation
        */
        float tickangle() const;
        /** Set the rotation of the tick labels in degrees

            0 removes the rotation. Other values are passed to gnuplot as
            `rotate by <angle> right`.

            @param tickangle Rotation in degrees; 0 means no rotation
            @return Reference to this object, so calls can be chained
        */
        class axis_type &tickangle(float tickangle);

        /** Get the scale of the axis values

            @return `axis_scale::linear` or `axis_scale::log`; linear by
            default
        */
        axis_scale scale() const;
        /** Set the scale of the axis values

            A logarithmic scale also turns on the grid and minor grid along
            the axis when the user did not set the grid.

            @param scale `axis_scale::linear` or `axis_scale::log`
            @return Reference to this object, so calls can be chained
        */
        class axis_type &scale(axis_scale scale);

        /** Get the length of the tick marks

            In the gnuplot backend the value scales the default tick length.
            In the OpenGL backend the length is this value times 1.5% of the
            larger viewport range.

            @return Scale factor of the tick length; 0.75 by default
        */
        float tick_length() const;
        /** Set the length of the tick marks

            A value of 1 is the default tick length and 0 hides the ticks.

            @param tick_length Scale factor of the tick length
            @return Reference to this object, so calls can be chained
        */
        class axis_type &tick_length(float tick_length);

        /** Check whether a line is drawn at zero along the axis

            On the x axis this is the horizontal line at y = 0. Bars and stem
            plots turn it on for the x axis.

            @return True when the zero line is drawn; false by default
        */
        bool zero_axis() const;
        /** Set whether a line is drawn at zero along the axis

            @param zero_axis True to draw the zero line along the axis
            @return Reference to this object, so calls can be chained
        */
        class axis_type &zero_axis(bool zero_axis);

        /** Check whether the tick labels use geographic coordinates

            Geographic ticks are written as degrees, minutes and seconds. The
            `geoplot` function turns it on for the x and y axes.

            @return True when the tick labels are geographic; false by default
        */
        bool geographic() const;
        /** Set whether the tick labels use geographic coordinates

            @param geographic True to write the tick labels as geographic
            coordinates
            @return Reference to this object, so calls can be chained
        */
        class axis_type &geographic(bool geographic);

        /** Check whether the ticks are drawn along the axis

            When off, the ticks are drawn at the border of the plot.

            @return True when the ticks are drawn along the axis; false by
            default
        */
        bool on_axis() const;
        /** Set whether the ticks are drawn along the axis

            @param on_axis True to draw the ticks along the axis, false to
            draw them at the border
            @return Reference to this object, so calls can be chained
        */
        class axis_type &on_axis(bool on_axis);

        /** Get the text weight of the axis label

            @return Text weight string such as `normal`, `bold` or `italic`;
            `normal` by default
        */
        const std::string &label_weight() const;
        /** Set the text weight of the axis label

            `bold` and `italic` wrap the label in the matching gnuplot markup.
            Other values draw the label in normal weight.

            @param label_weight Text weight, such as `normal`, `bold` or
            `italic`
            @return Reference to this object, so calls can be chained
        */
        class axis_type &label_weight(std::string_view label_weight);

        /** Get the font size of the axis label

            The font size of the x axis also sets the space kept below the
            axes for each line break in its label. The size is truncated to a
            whole number, and only backends that support fonts draw the label
            at this size.

            @return Font size in points; by default, 1.1 times the font size
            of the axes, which is 11
        */
        float label_font_size() const;
        /** Set the font size of the axis label

            @param label_font_size Font size in points
            @return Reference to this object, so calls can be chained
        */
        class axis_type &label_font_size(float label_font_size);

        /** Get the color of the axis label

            Only backends that support fonts draw the label in this color.

            @return Color as `{alpha, red, green, blue}` from 0 to 1; opaque
            black by default
        */
        const color_array &label_color() const;
        /** Set the color of the axis label

            @param label_color Color as `{alpha, red, green, blue}` from 0 to
            1, where alpha 0 is opaque
            @return Reference to this object, so calls can be chained
        */
        class axis_type &label_color(const color_array &label_color);
        /** Set the color of the axis label from values accepted by `to_array`

            Accepts a `matplot::color`, a color name such as `"red"`, or a
            vector of 1, 3 or 4 channel values.

            @param c Color converted with `to_array`
            @return Reference to this object, so calls can be chained
        */
        template <class T> axis_type &label_color(T c) {
            label_color(to_array(c));
            return *this;
        }

        /** Check whether the tick values are formatted as timestamps

            When true, each tick value is read as `time_t` seconds and written
            in local time with the tick label format as an `strftime` format.

            @return True when tick values are timestamps; false by default
        */
        bool is_timestamp() const;
        /** Set whether the tick values are formatted as timestamps

            When true, each tick value is read as `time_t` seconds and written
            in local time with the tick label format as an `strftime` format.

            @param is_timestamp True to format tick values as timestamps
            @return Reference to this object, so calls can be chained
        */
        class axis_type &is_timestamp(bool is_timestamp);

        /** Check whether the axis is drawn

            A hidden axis also loses its tick marks. Without a box, a hidden x
            or y axis also loses that side of the border. Hiding the color box
            axis hides the color bar.

            @return True when the axis is drawn; true by default
        */
        bool visible() const;
        /** Show or hide the axis

            @param visible True to draw the axis, false to hide it
            @return Reference to this object, so calls can be chained
        */
        class axis_type &visible(bool visible);

      public:
        /** Build the gnuplot text and style for the axis label

            The result holds a quoted copy of the label, wrapped in
            `{/:Bold ...}` or `{/:Italic ...}` for a bold or italic label
            weight. When the backend supports fonts, it also sets the parent
            font, the label font size truncated to a whole number and the
            label color.

            @return Gnuplot arguments to append to `set xlabel` and similar
            commands, such as ` "x" font "Helvetica,11" textcolor "black"`
        */
        std::string label_string() const;
        /** Build the gnuplot tick list for the tick values

            Each tick value is paired with a label. The label comes from
            ticklabels() when ticklabels_mode() is true and the list has an
            entry for the tick; otherwise the value is formatted with
            tick_label_format(), as a local time when is_timestamp() is true.
            When minor_ticks is true, a minor tick is added halfway between
            each pair of tick values.

            @param minor_ticks True to add minor ticks between the tick values
            @return Gnuplot tick list such as `( "0" 0, "0.2" 0.2 )`
        */
        std::string tick_values_string(bool minor_ticks = false) const;
        /** Build the gnuplot rotation options for the tick labels

            @return ` norotate` when tickangle() is 0, or
            ` rotate by <angle> right` otherwise
        */
        std::string tick_rotate_string() const;

      private:
        // range
        std::array<double, 2> limits_{0, 2};
        bool limits_mode_auto_{true};
        bool reverse_{false};
        axis_scale scale_{axis_scale::linear};
        float exponent{0};
        bool geographic_{false};

        // tics
        std::vector<double> tick_values_{0,      0.2000, 0.4000, 0.6000,
                                         0.8000, 1,      1.2000, 1.4000,
                                         1.6000, 1.8000, 2};
        std::string tick_label_format_{"%g"};
        bool tick_values_automatic_{true};
        float tickangle_{0};
        std::vector<std::string> ticklabels_;
        bool ticklabels_mode_{true};
        std::array<float, 4> color_{0, 0.15f, 0.15f, 0.15f};
        float tick_length_{0.75};

        // minor tics
        bool minor_tick_{false};
        std::vector<double> minor_tick_values_{
            0.0500, 0.1000, 0.1500, 0.2500, 0.3000, 0.3500, 0.4500, 0.5000,
            0.5500, 0.6500, 0.7000, 0.7500, 0.8500, 0.9000, 0.9500, 1.0500,
            1.1000, 1.1500, 1.2500, 1.3000, 1.3500, 1.4500, 1.5000, 1.5500,
            1.6500, 1.7000, 1.7500, 1.8500, 1.9000, 1.9500};

        // font
        std::string font_{"Helvetica"};
        float font_size_{10};
        std::string font_weight_{"normal"};

        // label
        std::string label_{""};
        std::string label_weight_{"normal"};
        std::optional<float> label_font_size_{};
        color_array label_color_{0, 0, 0, 0};

        bool is_timestamp_{false};

        // line
        float line_width_{0.5};

        // draw zero axis
        bool zero_axis_{false};

        // Draw the tics on the axis
        bool on_axis_{false};

        bool visible_{true};

        // parent xlim
        friend class axes_type;
        class axes_type *parent_;
    };

} // namespace matplot

#endif // MATPLOTPLUSPLUS_AXIS_TYPE_H
