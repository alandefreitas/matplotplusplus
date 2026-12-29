//
// Created by Alan Freitas on 09/07/20.
//

#ifndef MATPLOTPLUSPLUS_STAIR_H
#define MATPLOTPLUSPLUS_STAIR_H

#include <matplot/detail/config.h>
#include <matplot/axes_objects/line.h>

namespace matplot {
    class axes_type;

    /** Stairs plot through data points with steps between them

        Draws a line like line, but joins consecutive points with steps
        instead of a straight line. The shape of the steps comes from
        stair_style(). The data, line style and markers come from line.
    */
    class MATPLOT_EXPORTS stair : public line {
      public:
        /** Shape of the steps between consecutive points */
        enum class stair_style {
            /** Change in x first, then change in y, with gnuplot "steps" */
            trace_x_first,
            /** Change in y first, then change in x, with gnuplot
                "fsteps" */
            trace_y_first,
            /** Half change in x, then change in y, then half the change
                in x, with gnuplot "histeps" */
            histogram,
            /** Steps filled down to the baseline, with gnuplot
                "fillsteps" */
            fill
        };

      public:
        /** Create an empty stairs object without data

            @param parent Axes where the stairs will be drawn
        */
        explicit stair(class axes_type *parent);

        /** Create a stairs plot through y values at unit spaced x positions

            The x values are 1, 2, ..., y_data.size().

            @param parent Axes where the stairs will be drawn
            @param y_data Values along the y axis
            @param line_spec Gnuplot line style; empty uses the color
            order
        */
        stair(class axes_type *parent, const std::vector<double> &y_data,
              std::string_view line_spec = "");

        /** Create a stairs plot through x and y values

            @param parent Axes where the stairs will be drawn
            @param x_data Positions along the x axis
            @param y_data Values along the y axis
            @param line_spec Gnuplot line style; empty uses the color
            order
        */
        stair(class axes_type *parent, const std::vector<double> &x_data,
              const std::vector<double> &y_data,
              std::string_view line_spec = "");

        /** Create a stairs object from an axes handle

            The handle is converted to a raw pointer because the stairs
            object does not own the axes.

            @param parent Axes handle where the stairs will be drawn
            @param args Arguments forwarded to the constructor that takes
            an axes_type pointer
        */
        template <class... Args>
        stair(const axes_handle &parent, Args&&... args)
            : stair(parent.get(), std::forward<Args>(args)...) {}

      public /* override the plotting function for stair */:
        /** Create the gnuplot plot elements that draw the stairs

            One element per style in styles_to_plot(), separated by
            commas, each reading inline data from data_string(). A line
            element uses gnuplot steps, fsteps, histeps or fillsteps,
            depending on stair_style(). With fillsteps, the area under
            the steps is filled solid with density 0.25 in the line
            color. Marker elements are drawn as in line. Settings of
            line such as use_y2(), impulse() and variable marker sizes
            or colors are ignored.

            @return Gnuplot plot elements separated by commas
        */
        std::string plot_string() override;
        //        std::string data_string() override;
        /** Get the category of the axes the stairs belong to

            @return Always two_dimensional
        */
        enum axes_object::axes_category axes_category() override;

      public /* methods for stair only */:
        /** Get the shape of the steps between consecutive points

            @return Current stair style (default trace_x_first)
        */
        stair_style stair_style() const;
        /** Set the shape of the steps between consecutive points

            The figure is redrawn.

            @param stair_style Steps to draw between each pair of points
            @return Reference to this object, so calls can be chained
        */
        class stair &stair_style(enum stair_style stair_style);

        /** Check whether the area under the steps is filled

            @return True if the area is filled (default false)
        */
        bool fill() const;
        /** Set whether the area under the steps is filled

            The filled area is drawn as with stair_style::fill, whatever the
            current stair style is. The figure is redrawn.

            @param fill True to fill the area under the steps
            @return Reference to this object, so calls can be chained
        */
        class stair &fill(bool fill);

      protected:
        /** Get the styles to plot with the line split from the markers

            Calls line::styles_to_plot() and, when plot_line_and_marker
            is present, replaces it with plot_line_only and
            plot_marker_only. Gnuplot cannot draw a stairs line and its
            markers in one element. The result is sorted so the line
            comes before the markers.

            @return Styles to plot, one gnuplot element each
        */
        std::vector<line_spec::style_to_plot> styles_to_plot() override;

      protected:
        enum stair_style stair_style_ { stair_style::trace_x_first };
        bool fill_{false};
    };

} // namespace matplot

#endif // MATPLOTPLUSPLUS_STAIR_H
