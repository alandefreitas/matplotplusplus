//
// Created by Alan Freitas on 09/07/20.
//

#ifndef MATPLOTPLUSPLUS_ERROR_BAR_H
#define MATPLOTPLUSPLUS_ERROR_BAR_H

#include <matplot/detail/config.h>
#include <matplot/axes_objects/line.h>

namespace matplot {
    class axes_type;

    /** Error bar plot with a line through x and y values

        Each point can have error bars along x, along y or along both axes.
        The line through the points is drawn over the error bars.
    */
    class MATPLOT_EXPORTS error_bar : public line {
      public:
        /** Direction of the error bars */
        enum class type {
            /** Error bars along y only */
            vertical,
            /** Error bars along x only */
            horizontal,
            /** Error bars along both x and y */
            both,
        };

      public:
        /** Create an empty error bar object

            @param parent Axes where the error bar will be drawn
        */
        explicit error_bar(class axes_type *parent);

        /** Create an error bar plot with an error for each direction

            Each delta is subtracted from or added to the matching value.

            @param parent Axes where the error bar will be drawn
            @param x Positions along the x axis
            @param y Values along the y axis
            @param y_neg_delta Error subtracted below each y value
            @param y_pos_delta Error added above each y value
            @param x_neg_delta Error subtracted left of each x value
            @param x_pos_delta Error added right of each x value
            @param line_spec Gnuplot line style; empty uses the color order
        */
        error_bar(class axes_type *parent, const std::vector<double> &x,
                  const std::vector<double> &y,
                  const std::vector<double> &y_neg_delta,
                  const std::vector<double> &y_pos_delta,
                  const std::vector<double> &x_neg_delta,
                  const std::vector<double> &x_pos_delta,
                  std::string_view line_spec = "");

        /** Create an error bar plot with the same error in both directions

            The error is subtracted and added around each value, and
            repeated on both sides of each value when type is both.

            @param parent Axes where the error bar will be drawn
            @param x_data Positions along the x axis
            @param y_data Values along the y axis
            @param error Error added and subtracted around each value
            @param type Direction of the error bars (default vertical)
            @param line_spec Gnuplot line style; empty uses the color order
        */
        error_bar(class axes_type *parent, const std::vector<double> &x_data,
                  const std::vector<double> &y_data,
                  const std::vector<double> &error,
                  error_bar::type type = error_bar::type::vertical,
                  std::string_view line_spec = "");

        /** Create an error bar object from an axes handle

            @param parent Axes handle where the error bar will be drawn
            @param args Arguments forwarded to the constructor that takes
            an axes_type pointer
        */
        template <class... Args>
        error_bar(const axes_handle &parent, Args&&... args)
            : error_bar(parent.get(), std::forward<Args>(args)...) {}

      public /* override the plotting function for error_bar */:
        /** Create the gnuplot command to set the error bar cap size

            @return `set bars` command with cap_size() divided by 3, or an
            empty string when cap_size() is 3
        */
        std::string set_variables_string() override;

        /** Create the gnuplot commands to draw the error bars and the line

            The error bars are drawn behind the line. With both x and y
            deltas the bars are drawn as xyerrorbars. With only y deltas
            they are drawn as yerrorbars, or as a filled curve when
            filled_curve() is true. With only x deltas they are drawn as
            xerrorbars.

            @return Gnuplot command with the error bars followed by the
            line command
        */
        std::string plot_string() override;

        /** Create the gnuplot inline data for the error bars and the line

            The error bar block has one line per point with x, y, the
            negative and positive delta for each axis that has error bars,
            then a line with "e". With filled_curve() the y error block has
            x, y plus the positive delta and y minus the negative delta.
            The line data comes after the error bar block.

            @return Gnuplot inline data with the error bars and the line
        */
        std::string data_string() override;

        /** Check whether the error bar needs a colormap

            @return True when the line has a color for each marker, false
            otherwise
        */
        bool requires_colormap() override;

        /** Create the gnuplot command to reset the error bar cap size

            @return `unset bars` command when cap_size() is not 3, or an
            empty string when cap_size() is 3
        */
        std::string unset_variables_string() override;

        /** Get the category of the axes the error bar belongs to

            @return Always axes_object::axes_category::two_dimensional
        */
        enum axes_object::axes_category axes_category() override;

      public /* methods for error_bar only */:
        /** Get the error subtracted from each x value

            @return Error subtracted left of each x value, or an empty
            vector when there are no x error bars
        */
        const std::vector<double> &x_negative_delta() const;

        /** Set the error subtracted from each x value

            @param x_negative_delta Error subtracted left of each x value
            @return Reference to this object, so calls can be chained
        */
        class error_bar &
        x_negative_delta(const std::vector<double> &x_negative_delta);

        /** Get the error added to each x value

            @return Error added right of each x value, or an empty vector
            when there are no x error bars
        */
        const std::vector<double> &x_positive_delta() const;

        /** Set the error added to each x value

            @param x_positive_delta Error added right of each x value
            @return Reference to this object, so calls can be chained
        */
        class error_bar &
        x_positive_delta(const std::vector<double> &x_positive_delta);

        /** Get the error subtracted from each y value

            @return Error subtracted below each y value, or an empty vector
            when there are no y error bars
        */
        const std::vector<double> &y_negative_delta() const;

        /** Set the error subtracted from each y value

            @param y_negative_delta Error subtracted below each y value
            @return Reference to this object, so calls can be chained
        */
        class error_bar &
        y_negative_delta(const std::vector<double> &y_negative_delta);

        /** Get the error added to each y value

            @return Error added above each y value, or an empty vector when
            there are no y error bars
        */
        const std::vector<double> &y_positive_delta() const;

        /** Set the error added to each y value

            @param y_positive_delta Error added above each y value
            @return Reference to this object, so calls can be chained
        */
        class error_bar &
        y_positive_delta(const std::vector<double> &y_positive_delta);

        /** Get the alpha of the filled curve

            @return Alpha of the filled curve (default 0.9)
        */
        float filled_curve_alpha() const;

        /** Set the alpha of the filled curve

            The alpha replaces the alpha of the error bar color when
            filled_curve() is true. Alpha 0 is opaque and alpha 1 is fully
            transparent.

            @param filled_curve_alpha Alpha of the filled curve from 0 to 1
            (default 0.9)

            @return Reference to this object, so calls can be chained
        */
        class error_bar &filled_curve_alpha(float filled_curve_alpha);

        /** Check whether the vertical error bars are drawn as a filled curve

            @return True if the vertical error bars are drawn as a filled
            curve (default false)
        */
        bool filled_curve() const;

        /** Set whether the vertical error bars are drawn as a filled curve

            When true and there are only y error bars, the area from y
            minus y_negative_delta() to y plus y_positive_delta() is filled
            instead of drawing error bars. It has no effect with x error
            bars or with both x and y error bars.

            @param filled_curve True to draw the vertical error bars as a
            filled curve, false to draw error bars

            @return Reference to this object, so calls can be chained
        */
        class error_bar &filled_curve(bool filled_curve);

        /** Get the size of the caps at the ends of the error bars

            @return Cap size of the error bars (default 3)
        */
        float cap_size() const;

        /** Set the size of the caps at the ends of the error bars

            The plot adds the gnuplot command set bars with this value
            divided by 3 when the value is not 3.

            @param cap_size Size of the error bar caps (default 3)
            @return Reference to this object, so calls can be chained
        */
        class error_bar &cap_size(float cap_size);

      protected:
        std::vector<double> x_negative_delta_{};
        std::vector<double> x_positive_delta_{};
        std::vector<double> y_negative_delta_{};
        std::vector<double> y_positive_delta_{};

        bool filled_curve_{false};
        float filled_curve_alpha_{0.9f};

        float cap_size_{3.};
    };

} // namespace matplot

#endif // MATPLOTPLUSPLUS_ERROR_BAR_H
