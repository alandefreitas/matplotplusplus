#ifndef MATPLOTPLUSPLUS_AXES_OBJECTS_INTERNAL_H
#define MATPLOTPLUSPLUS_AXES_OBJECTS_INTERNAL_H

#include <algorithm>
#include <cmath>
#include <matplot/core/axes_type.h>
#include <matplot/core/axis_type.h>
#include <matplot/core/figure_type.h>
#include <matplot/core/line_spec.h>
#include <matplot/util/common.h>
#include <sstream>
#include <stdexcept>
#include <string>

namespace matplot::internal {
    /** Whether the first row of a matrix has values to plot

        The first row is the one that defines the columns of a grid.

        @param m Matrix
        @return True when the first row of the matrix has values
    */
    inline bool has_values(const vector_2d &m) {
        return !m.empty() && !m[0].empty();
    }

    /** Whether any row of a matrix has values to plot

        The rows of a matrix are independent series, so an empty row does not
        mean that there is nothing to plot.

        @param m Matrix
        @return True when a row of the matrix has values
    */
    inline bool has_any_values(const vector_2d &m) {
        return std::any_of(m.begin(), m.end(),
                           [](const auto &row) { return !row.empty(); });
    }

    /** The smallest value of a matrix, or the default value when it has none

        The first value is the start, so a matrix whose first value is NaN has
        no smallest value, as with std::min_element.

        @param m Matrix
        @param default_value Value of a matrix without any value
        @return The smallest value of the matrix
    */
    // Whether an object is the first one of its plot, and chooses the x axis
    inline bool is_new_plot(const axes_type &ax) {
        return ax.children().empty() ||
               (ax.next_plot_replace() && ax.x_axis().limits_mode_auto() &&
                ax.x_axis().tick_values_automatic());
    }

    // Positions of a horizontal box for "with boxxyerror"
    inline std::string horizontal_box(double center, double value, double width,
                                      double base) {
        std::stringstream ss;
        ss.precision(15);
        ss << "    " << base << " " << center << " " << std::min(base, value)
           << " " << std::max(base, value) << " " << center - width / 2 << " "
           << center + width / 2 << "\n";
        return ss.str();
    }

    // Side of the horizontal boxes at the axis. There is no zero in a log axis.
    inline double horizontal_base(const axes_type &ax,
                                  const std::vector<double> &values) {
        if (ax.x_axis().scale() != axis_type::axis_scale::log) {
            return 0.;
        }
        double smallest = inf;
        for (double v : values) {
            if (v > 0.) {
                smallest = std::min(smallest, v);
            }
        }
        return std::isfinite(smallest) ? smallest / 10 : 1.;
    }

    // Exchange the settings of the x and y axes that bars and histograms
    // choose, when an object changes its orientation
    void swap_x_y_axes(axes_type &ax);

    inline double matrix_min(const vector_2d &m, double default_value) {
        bool first = true;
        double result = default_value;
        for (const auto &row : m) {
            for (const double value : row) {
                result = first ? value : std::min(result, value);
                first = false;
            }
        }
        return result;
    }

    /** The largest value of a matrix, or the default value when it has none

        The first value is the start, so a matrix whose first value is NaN has
        no largest value, as with std::max_element.

        @param m Matrix
        @param default_value Value of a matrix without any value
        @return The largest value of the matrix
    */
    inline double matrix_max(const vector_2d &m, double default_value) {
        bool first = true;
        double result = default_value;
        for (const auto &row : m) {
            for (const double value : row) {
                result = first ? value : std::max(result, value);
                first = false;
            }
        }
        return result;
    }

    /** The gnuplot fill style of a shape with a color

        gnuplot takes the transparency from the color in SVG files and from
        the fill style in the other files, so the command has both.

        @param color Fill color as {alpha, red, green, blue}
        @return Fill style option
    */
    inline std::string fill_style(const color_array &color) {
        return " fillstyle transparent solid " +
               num2str(std::round(std::clamp(1. - color[0], 0., 1.) * 1000.) /
                       1000.) +
               " ";
    }

    /** The gnuplot dash type of the edges of a box

        @param style Line style of the edges
        @return Dash type option, or an empty text for a solid line
    */
    inline std::string edge_dashtype(const line_spec &style) {
        switch (style.line_style()) {
        case line_spec::line_style::dashed_line:
            return " dashtype '--'";
        case line_spec::line_style::dotted_line:
            return " dashtype '.'";
        case line_spec::line_style::dash_dot_line:
            return " dashtype '-.'";
        default:
            return "";
        }
    }

    /** Check that all rows of a matrix have the same number of values

        Throws std::invalid_argument when they do not.

        @param m Matrix
        @param name Name of the matrix in the message
    */
    inline void require_equal_rows(const vector_2d &m,
                                   const std::string &name) {
        for (size_t i = 1; i < m.size(); ++i) {
            if (m[i].size() != m[0].size()) {
                throw std::invalid_argument(
                    "all rows of " + name +
                    " need the same number of values: the first one has " +
                    std::to_string(m[0].size()) + " and row " +
                    std::to_string(i + 1) + " has " +
                    std::to_string(m[i].size()));
            }
        }
    }
} // namespace matplot::internal

#endif // MATPLOTPLUSPLUS_AXES_OBJECTS_INTERNAL_H
