//
// Created by Alan Freitas on 16/07/20.
//

#ifndef MATPLOTPLUSPLUS_CIRCLES_H
#define MATPLOTPLUSPLUS_CIRCLES_H

#include <matplot/detail/config.h>

#include <matplot/core/figure_type.h>

#include <matplot/core/axes_object.h>
#include <matplot/core/axis_type.h>
#include <matplot/core/line_spec.h>
#include <matplot/util/concepts.h>
#include <matplot/util/handle_types.h>

namespace matplot {
    class axes_type;
    /** Circles, arcs and pie slices in a 2D axes

        Each index i gives one circle centered at (x[i], y[i]). The start
        and end angles cut the circle into an arc, and the optional color
        value gives each circle its own color. Labels can be drawn around
        the circles. The pie and geobubble functions create circles
        objects.
    */
    class MATPLOT_EXPORTS circles : public axes_object {
      public:
        /** Create a circles object without any circles

            @param parent Axes where the circles will be drawn
        */
        explicit circles(class axes_type *parent);
        /** Create circles or arcs at the given positions

            The number of circles is the size of x. The radius, start
            angle, end angle and color vectors can be shorter than x:
            they repeat their first value for the remaining circles, and
            empty vectors use radius 1, start angle 0 and end angle 360
            degrees. An empty color vector gives all circles the color of
            the axes.

            @param parent Axes where the circles will be drawn
            @param x X coordinate of the center of each circle
            @param y Y coordinate of the center of each circle
            @param radius Radius of each circle (default 1)
            @param start_angle Start angle of each arc in degrees
            (default 0)
            @param end_angle End angle of each arc in degrees (default 360)
            @param color Colormap value of each circle, or empty for a
            color from the axes
        */
        circles(class axes_type *parent, const std::vector<double> &x,
                const std::vector<double> &y,
                const std::vector<double> &radius = {},
                const std::vector<double> &start_angle = {},
                const std::vector<double> &end_angle = {},
                const std::vector<double> &color = {});

        /** Create a circles object from an axes handle

            The handle is converted to a raw pointer because the circles
            object does not own the axes.

            @param parent Axes handle where the circles will be drawn
            @param args Arguments forwarded to the constructor that takes
            an axes_type pointer
        */
        template <class... Args>
        circles(const axes_handle &parent, Args&&... args)
            : circles(parent.get(), std::forward<Args>(args)...) {}

        virtual ~circles() = default;
      public /* mandatory virtual functions */:
        // std::string set_variables_string() override;
        /** Create the gnuplot command to draw the circles

            When color() is empty and the face color was not set by the
            user, a color is taken from the axes. When the circles have
            labels, the command also includes the labels command after a
            comma.

            @return Gnuplot command with the circles and, when present,
            their labels
        */
        std::string plot_string() override;
        /** Create the gnuplot key entry for the circles

            The entry is a circle with line width 4 and a black border,
            with the given title.

            @param title Legend text of the entry
            @return Gnuplot keyentry command with a sample circle and the
            escaped title
        */
        std::string legend_string(std::string_view title) override;
        /** Create the gnuplot inline data for the circles

            There is one circle for each x that has a y. Each line gives the
            center x, the center y, the radius, the start angle and the end
            angle of one circle. When color() is not empty, the colormap value
            is an extra column. The data ends with a line with "e", followed by
            the labels data when the circles have labels.

            @return Inline data of the circles, one line per circle
        */
        std::string data_string() override;
        // std::string unset_variables_string() override;
        /** Check whether the circles need a colormap

            @return Always true
        */
        bool requires_colormap() override;
        /** Get the maximum x value of the circles

            @return Largest sum of a center x and its radius, or the maximum x
            of the labels when it is larger. Returns 10 when there are no
            circles
        */
        double xmax() override;
        /** Get the minimum x value of the circles

            @return Smallest center x minus the radius of the circle, or the
            minimum x of the labels when it is smaller. Returns -10 when there
            are no circles
        */
        double xmin() override;
        /** Get the maximum y value of the circles

            @return Largest sum of a center y and its radius, or the maximum y
            of the labels when it is larger. Returns 10 when there are no
            circles
        */
        double ymax() override;
        /** Get the minimum y value of the circles

            @return Smallest center y minus the radius of the circle, or the
            minimum y of the labels when it is smaller. Returns -10 when there
            are no circles
        */
        double ymin() override;
        /** Get the category of the axes the circles belong to

            @return Always axes_category::two_dimensional
        */
        enum axes_object::axes_category axes_category() override;

      public /* getters and setters */:
        /** Get the x coordinate of the center of each circle

            @return X coordinate of the center of each circle
        */
        const std::vector<double> &x() const;

        /** Set the x coordinate of the center of each circle

            @param x X coordinate of the center of each circle
            @return Reference to this object, so calls can be chained
        */
        class circles &x(const std::vector<double> &x);

        /** Get the y coordinate of the center of each circle

            @return Y coordinate of the center of each circle
        */
        const std::vector<double> &y() const;

        /** Set the y coordinate of the center of each circle

            @param y Y coordinate of the center of each circle
            @return Reference to this object, so calls can be chained
        */
        class circles &y(const std::vector<double> &y);

        /** Get the radius of each circle

            @return Radius of each circle, or an empty vector for the
            default radius of 1
        */
        const std::vector<double> &radius() const;

        /** Set the radius of each circle

            When the vector is empty, the circles use a radius of 1.

            @param radius Radius of each circle
            @return Reference to this object, so calls can be chained
        */
        class circles &radius(const std::vector<double> &radius);

        /** Get the start angle of each arc

            @return Start angle of each arc in degrees, or an empty vector
            for the default of 0
        */
        const std::vector<double> &start_angle() const;

        /** Set the start angle of each arc

            @param start_angle Start angle of each arc in degrees
            (default 0)

            @return Reference to this object, so calls can be chained
        */
        class circles &start_angle(const std::vector<double> &start_angle);

        /** Get the end angle of each arc

            @return End angle of each arc in degrees, or an empty vector
            for the default of 360
        */
        const std::vector<double> &end_angle() const;

        /** Set the end angle of each arc

            @param end_angle End angle of each arc in degrees (default 360)
            @return Reference to this object, so calls can be chained
        */
        class circles &end_angle(const std::vector<double> &end_angle);

        /** Get the colormap value of each circle

            @return Colormap value of each circle, or an empty vector when
            all circles use one color
        */
        const std::vector<double> &color() const;

        /** Set the colormap value of each circle

            When the vector is not empty, each circle uses its value as
            line color. When it is empty, all circles use face_color().

            @param color Colormap value of each circle
            @return Reference to this object, so calls can be chained
        */
        class circles &color(const std::vector<double> &color);

        /** Get the labels drawn around the circles

            @return Handle to the labels around the circles, or an empty
            handle when there are no labels
        */
        const labels_handle &labels() const;

        /** Set the labels drawn around the circles

            The labels are added to the plot command, to the inline data
            and to the limits of the circles.

            @param labels Handle to the labels around the circles
            @return Reference to this object, so calls can be chained
        */
        class circles &labels(const labels_handle &labels);

        /** Get the color of the circles when color() is empty

            @return Color as an array of alpha, red, green and blue
            values
        */
        const color_array &face_color() const;

        /** Set the color of the circles when color() is empty

            The fill of the circles is transparent, so the color is used
            as the line color of the circles. The color is marked as set
            by the user, so the next plot does not take a color from the
            axes.

            @param face_color Color as an array of alpha, red, green and
            blue values

            @return Reference to this object, so calls can be chained
        */
        class circles &face_color(const color_array &face_color);

        /** Get the line width of the circle border

            @return Line width of the circle border (default 2)
        */
        float line_width() const;

        /** Set the line width of the circle border

            @param line_width Line width of the circle border (default 2)
            @return Reference to this object, so calls can be chained
        */
        class circles &line_width(float line_width);

        /** Get the line color of the circle border

            @return Line color as an array of alpha, red, green and blue
            values (default opaque black)
        */
        const color_array &line_color() const;

        /** Set the line color of the circle border

            @param line_color Color as an array of alpha, red, green and
            blue values

            @return Reference to this object, so calls can be chained
        */
        class circles &line_color(const color_array &line_color);

        /** Check whether the circles are visible

            @return True if the circles are visible (default true)
        */
        bool visible() const;

        /** Set whether the circles are visible

            It has no effect on the plot yet.

            @param visible True to show the circles, false to hide them
            @return Reference to this object, so calls can be chained
        */
        class circles &visible(bool visible);

      public /* getters and setters bypassing the line_spec */:
      protected:
        void maybe_update_circles_color();

      protected:
        std::vector<double> x_{};           // x position
        std::vector<double> y_{};           // y position
        std::vector<double> radius_{};      // 1
        std::vector<double> start_angle_{}; // 0
        std::vector<double> end_angle_{};   // 360
        std::vector<double> color_{};       // colormap

        // Labels around circles
        labels_handle labels_;

        // Style
        color_array face_color_;
        bool user_face_color_{false};
        float line_width_{2.};
        color_array line_color_{0., 0., 0., 0.};

        bool visible_{true};
    };
} // namespace matplot

#endif // MATPLOTPLUSPLUS_CIRCLES_H
