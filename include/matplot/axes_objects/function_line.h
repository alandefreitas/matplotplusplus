//
// Created by Alan Freitas on 2020-07-06.
//

#ifndef MATPLOTPLUSPLUS_FUNCTION_LINE_H
#define MATPLOTPLUSPLUS_FUNCTION_LINE_H

#include <matplot/detail/config.h>
#include <matplot/axes_objects/line.h>
#include <matplot/core/line_spec.h>
#include <matplot/util/handle_types.h>
#include <string>

namespace matplot {
    /** Line plot of a function of one variable or of a parametric curve

        The function is sampled at evenly spaced values in the t range,
        500 by default, or mesh_density() values when automatic mesh
        density is off. The sampled points are joined by a line in the
        line style of this object.
    */
    class MATPLOT_EXPORTS function_line : public line {
      public:
        /** Function of one variable used as y = f(x) or as x, y or z = f(t) */
        using function_type = std::function<double(double)>;

      public:
        /** Create an empty function line with no function

            No function is set, so there are no points. Setting fn() draws y =
            f(x) over the t range, which is {-5, 5} by default.

            @param parent Axes where the line will be drawn
        */
        explicit function_line(class axes_type *parent);

        /** Create a function line of y = f(x) over an x range

            The x values are evenly spaced in x_range and y is the value
            of equation at each x value. The x limits are the ends of the
            x range unless the line is polar.

            @param parent Axes where the line will be drawn
            @param equation Function `y = f(x)`
            @param x_range Minimum and maximum x values (default {-5, 5})
            @param line_spec Gnuplot line style; empty uses the color order
        */
        function_line(class axes_type *parent, const function_type &equation,
                      std::array<double, 2> x_range = {-5, 5},
                      std::string_view line_spec = "");

        /** Create a parametric line x = f(t), y = g(t) over a t range

            @param parent Axes where the line will be drawn
            @param function_x Function `x = f(t)`
            @param function_y Function `y = g(t)`
            @param t_range Minimum and maximum t values (default {-5, 5})
            @param line_spec Gnuplot line style; empty uses the color order
        */
        function_line(class axes_type *parent, const function_type &function_x,
                      const function_type &function_y,
                      std::array<double, 2> t_range = {-5, 5},
                      std::string_view line_spec = "");

        /** Create a 3D parametric line x = f(t), y = g(t), z = h(t)

            The line belongs to three-dimensional axes.

            @param parent Axes where the line will be drawn
            @param function_x Function `x = f(t)`
            @param function_y Function `y = g(t)`
            @param function_z Function `z = h(t)`
            @param t_range Minimum and maximum t values (default {-5, 5})
            @param line_spec Gnuplot line style; empty uses the color order
        */
        function_line(class axes_type *parent, const function_type &function_x,
                      const function_type &function_y,
                      const function_type &function_z,
                      std::array<double, 2> t_range = {-5, 5},
                      std::string_view line_spec = "");

        /** Create a function line from an axes handle

            @param parent Axes handle where the line will be drawn
            @param args Arguments forwarded to the constructor that takes
            an axes_type pointer
        */
        template <class... Args>
        function_line(const axes_handle &parent, Args&&... args)
            : function_line(parent.get(), std::forward<Args>(args)...) {}

      public:
        /** Create the gnuplot command to draw the function line

            The function is sampled into x, y and z data before the line
            command is built.

            @return Gnuplot draw command for the line
        */
        std::string plot_string() override;

        /** Draw the function line on the parent axes with the backend

            The function is sampled into x, y and z data before the line
            path is drawn.
        */
        void run_draw_commands() override;

        /** Get the maximum x value of the line

            For a non-polar line y = f(x), the result is the upper end of
            the t range. Otherwise the function is sampled first, and the
            result is the maximum x data value. For a polar line, it is
            the rounded maximum absolute y value (1 when y data is
            empty). With no data, the result is 10.

            @return Maximum x value
        */
        double xmax() override;

        /** Get the minimum x value of the line

            For a non-polar line y = f(x), the result is the lower end of
            the t range. Otherwise the function is sampled first, and the
            result is the minimum x data value. For a polar line, it is
            minus the rounded maximum absolute y value (-1 when y data is
            empty). With no data, the result is -10.

            @return Minimum x value
        */
        double xmin() override;

        /** Get the maximum y value of the line

            The function is sampled first when the data is not ready. For
            a polar line, the result is the rounded maximum absolute y
            value (1 when y data is empty). Without y data, the result is
            10.

            @return Maximum y value
        */
        double ymax() override;

        /** Get the minimum y value of the line

            The function is sampled first when the data is not ready. For
            a polar line, the result is minus the rounded maximum
            absolute y value (-1 when y data is empty). Without y data,
            the result is -10.

            @return Minimum y value
        */
        double ymin() override;

        /** Get the maximum z value of the line

            The function is sampled first when the data is not ready.

            @return Maximum z value (10 when there is no z data)
        */
        double zmax() override;

        /** Get the minimum z value of the line

            The function is sampled first when the data is not ready.

            @return Minimum z value (-10 when there is no z data)
        */
        double zmin() override;

        /** Get the category of the axes the line belongs to

            @return axes_category::polar for a polar line,
            axes_category::two_dimensional when no z function is set, or
            axes_category::three_dimensional otherwise
        */
        enum axes_object::axes_category axes_category() override;

      public:
        /** Get the function of x used for y = f(x) or x = f(t)

            @return Function of x, or an empty function when none is set
        */
        const function_type &fn() const;

        /** Set the function of x used for y = f(x) or x = f(t)

            The y and z functions of a parametric line are not changed. The
            points are calculated again on the next plot.

            @param fn Function `y = f(x)` or `x = f(t)`
            @return Reference to this object, so calls can be chained
        */
        class function_line &fn(const function_type &fn);

        /** Set the lower end of the t range

            The data is sampled again in the new range on the next plot.

            @param x Lower end of the t range
            @return Reference to this object, so calls can be chained
        */
        class function_line &tmin(double x);

        /** Set the upper end of the t range

            The data is sampled again in the new range on the next plot.

            @param x Upper end of the t range
            @return Reference to this object, so calls can be chained
        */
        class function_line &tmax(double x);

        /** Get the lower end of the t range

            @return Lower end of the t range
        */
        double tmin();

        /** Get the upper end of the t range

            @return Upper end of the t range
        */
        double tmax();

        /** Get the minimum and maximum values of the t variable

            @return Minimum and maximum t values; {-5, 5} unless changed
        */
        const std::array<double, 2> &t_range() const;

        /** Set the minimum and maximum values of the t variable

            @param t_range Minimum and maximum t values
            @return Reference to this object, so calls can be chained
        */
        class function_line &t_range(const std::array<double, 2> &t_range);

        /** Set the t range from a lower and an upper value

            @param t_min Lower end of the t range
            @param t_max Upper end of the t range
            @return Reference to this object, so calls can be chained
        */
        class function_line &t_range(double t_min, double t_max);

        /** Get the number of points sampled in the t range

            The value is used when automatic mesh density is off.

            @return Number of points sampled in the t range (default 30)
        */
        size_t mesh_density() const;

        /** Set the number of points sampled in the t range

            Setting a value also turns automatic mesh density off, so the
            function is sampled at this number of points on the next plot.

            @param mesh_density Number of points sampled in the t range
            @return Reference to this object, so calls can be chained
        */
        class function_line &mesh_density(size_t mesh_density);

        /** Check whether the number of sampled points is chosen automatically

            @return True for 500 points in the t range, false for
            mesh_density() points (default true)
        */
        bool automatic_mesh_density() const;

        /** Set whether the number of sampled points is chosen automatically

            When true, 500 points are sampled in the t range. When false,
            mesh_density() points are sampled.

            @param automatic_mesh_density True to choose the number of
            points automatically, false to use mesh_density()
            @return Reference to this object, so calls can be chained
        */
        class function_line &
        automatic_mesh_density(bool automatic_mesh_density);

      private:
        void make_sure_data_is_preprocessed();

      private:
        std::array<double, 2> t_range_{-5., 5.};
        std::vector<double> t_data_{};
        size_t mesh_density_{30};
        bool automatic_mesh_density_{true};
        function_type fn_x_{nullptr};
        function_type fn_y_{nullptr};
        function_type fn_z_{nullptr};
    };
} // namespace matplot

#endif // MATPLOTPLUSPLUS_FUNCTION_LINE_H
