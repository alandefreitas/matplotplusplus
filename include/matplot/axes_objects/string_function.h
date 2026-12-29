//
// Created by Alan Freitas on 2020-07-06.
//

#ifndef MATPLOTPLUSPLUS_STRING_FUNCTION_H
#define MATPLOTPLUSPLUS_STRING_FUNCTION_H

#include <matplot/detail/config.h>
#include <matplot/axes_objects/line.h>
#include <matplot/core/line_spec.h>
#include <matplot/util/handle_types.h>
#include <string>

namespace matplot {
    /** Line plot of a function given as a gnuplot expression string

        Gnuplot evaluates the expression, such as "sin(x)" or "x**2",
        when it draws the curve, so the object stores no data points.
        The x and y limits are -10 and 10, or -2 and 2 in polar axes.
    */
    class MATPLOT_EXPORTS string_function : public line {
      public:
        /** Create a string function with equation "x"

            The curve is the identity y = x. The color comes from the
            color order of the axes.

            @param parent Axes where the function will be drawn
        */
        explicit string_function(class axes_type *parent);

        /** Create a string function from a gnuplot expression

            Gnuplot evaluates the expression as a function of x, such as
            "sin(x)" or "x**2". When polar() is true, the expression is
            the radius as a function of the angle.

            @param parent Axes where the function will be drawn
            @param equation Gnuplot expression in x, such as "sin(x)"
            @param line_spec Gnuplot line style; empty uses the color
            order
        */
        string_function(class axes_type *parent, std::string_view equation,
                        std::string_view line_spec = "");

        /** Create a string function from an axes handle

            The handle is converted to a raw pointer because the object
            does not own the axes.

            @param parent Axes handle where the function will be drawn
            @param args Arguments forwarded to the constructor that takes
            an axes_type pointer
        */
        template <class... Args>
        string_function(const axes_handle &parent, Args&&... args)
            : string_function(parent.get(), std::forward<Args>(args)...) {}

      public:
        /** Create the gnuplot plot elements that draw the function

            The function is evaluated by gnuplot, so each element is the
            equation string followed by the line style, with no inline
            data. There is one element per style in styles_to_plot(),
            separated by commas. The color comes from the color order of
            the axes when none was set.

            @return Gnuplot plot elements separated by commas
        */
        std::string plot_string() override;

        /** Create the gnuplot inline data of the function

            The function has no inline data because gnuplot evaluates
            the equation string itself, so the result is always empty.

            @return Always an empty string
        */
        std::string data_string() override;

        /** Get the maximum x value of the function

            The function is evaluated by gnuplot, so there is no data to
            measure. In polar axes the result is 2, otherwise the default
            of axes_object, 10.

            @return Maximum x value (2 in polar axes, 10 otherwise)
        */
        double xmax() override;

        /** Get the minimum x value of the function

            The function is evaluated by gnuplot, so there is no data to
            measure. In polar axes the result is -2, otherwise the
            default of axes_object, -10.

            @return Minimum x value (-2 in polar axes, -10 otherwise)
        */
        double xmin() override;

        /** Get the maximum y value of the function

            The function is evaluated by gnuplot, so there is no data to
            measure. In polar axes the result is 2, otherwise the default
            of axes_object, 10.

            @return Maximum y value (2 in polar axes, 10 otherwise)
        */
        double ymax() override;

        /** Get the minimum y value of the function

            The function is evaluated by gnuplot, so there is no data to
            measure. In polar axes the result is -2, otherwise the
            default of axes_object, -10.

            @return Minimum y value (-2 in polar axes, -10 otherwise)
        */
        double ymin() override;

        /** Get the category of the axes the function belongs to

            @return axes_category::polar when polar() is true,
            axes_category::two_dimensional otherwise
        */
        enum axes_object::axes_category axes_category() override;

      public:
        /** Get the gnuplot expression of the function

            @return Expression string, such as "sin(x)"
        */
        const std::string &equation() const;

        /** Set the gnuplot expression of the function

            The figure is redrawn.

            @param equation Gnuplot expression in x, such as "sin(x)"
            @return Reference to this object, so calls can be chained
        */
        class string_function &equation(std::string_view equation);

      private:
        std::string equation_;
    };
} // namespace matplot

#endif // MATPLOTPLUSPLUS_STRING_FUNCTION_H
