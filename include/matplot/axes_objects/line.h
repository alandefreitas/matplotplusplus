//
// Created by Alan Freitas on 2020-07-04.
//

#ifndef MATPLOTPLUSPLUS_LINE_H
#define MATPLOTPLUSPLUS_LINE_H

#include <matplot/detail/config.h>
#include <matplot/core/axes_object.h>
#include <matplot/core/figure_type.h>
#include <matplot/core/line_spec.h>
#include <matplot/util/concepts.h>
#include <matplot/util/handle_types.h>
#include <array>

namespace matplot {
    class axes_type;
    /** Line plot through data points with a line and optional markers

        The line style, width, color and markers come from a line_spec or
        from a line spec string such as "r--o". A line can also be drawn
        as impulses or a filled area, on the second y axis, or in polar
        coordinates. plot, scatter, stem and errorbar create line objects.
    */
    class MATPLOT_EXPORTS line : public axes_object {
      public:
        /** Create an empty line without data

            @param parent Axes where the line will be drawn
        */
        explicit line(class axes_type *parent);

        /** Create a line through y values at unit spaced x positions

            The x values are 1, 2, ..., y_data.size().

            @param parent Axes where the line will be drawn
            @param y_data Values along the y axis
            @param line_spec Gnuplot line style; empty uses the color
            order
        */
        line(class axes_type *parent, const std::vector<double> &y_data,
             std::string_view line_spec = "");

        /** Create a line through x and y values

            @param parent Axes where the line will be drawn
            @param x_data Positions along the x axis
            @param y_data Values along the y axis
            @param line_spec Gnuplot line style; empty uses the color
            order
        */
        line(class axes_type *parent, const std::vector<double> &x_data,
             const std::vector<double> &y_data,
             std::string_view line_spec = "");

        /** Create a line through x, y and z values in 3D

            @param parent Axes where the line will be drawn
            @param x_data Positions along the x axis
            @param y_data Values along the y axis
            @param z_data Values along the z axis
            @param line_spec Gnuplot line style; empty uses the color
            order
        */
        line(class axes_type *parent, const std::vector<double> &x_data,
             const std::vector<double> &y_data,
             const std::vector<double> &z_data,
             std::string_view line_spec = "");

        /** Create a line object from an axes handle

            The handle is converted to a raw pointer because the line
            does not own the axes.

            @param parent Axes handle where the line will be drawn
            @param args Arguments forwarded to the constructor that takes
            an axes_type pointer
        */
        template <class... Args>
        line(const axes_handle &parent, Args &&... args)
            : line(parent.get(), std::forward<Args>(args)...) {}

        virtual ~line() = default;

      public /* mandatory virtual functions */:
        /** Draw the line path on the parent axes with the backend

            Assigns the next color from the color order when the user did
            not set a color, then draws the x and y values as a path with
            the line color. A line with no x values is drawn at 1, 2, 3,
            and so on, and a hidden line is not drawn. Markers, fill,
            impulse and z values are not drawn by this function.
        */
        void run_draw_commands() override;

        /** Create the gnuplot plot elements that draw the line

            One element per style in styles_to_plot(), separated by
            commas, each reading inline data from data_string(). A line
            element is drawn with impulse when impulse() is true,
            otherwise as a filled curve when fill() is true. When a marker
            size vector or marker_colors() is set, the marker elements
            use a variable point size or the color palette. With use_y2()
            every element uses the second y axis.

            @return Gnuplot plot elements separated by commas
        */
        std::string plot_string() override;

        /** Create the gnuplot key entry for the line

            The entry uses the style of the line and marker, of the line
            only or of the marker only, depending on the line spec.

            @param title Legend text of the line
            @return Gnuplot keyentry command for the line
        */
        std::string legend_string(std::string_view title) override;

        /** Create the gnuplot inline data blocks for the line

            One block per style in styles_to_plot(), each ending with a line
            with "e". Each line gives x, y, z in 3D axes, then the marker size
            divided by 6, or by 10 for the marker face, and the marker color
            when a size vector or marker_colors() is set. A point with a
            non-finite x or y leaves a blank line. Marker-only styles with
            marker_indices() write only those points, and indices out of the
            data are skipped. When visible() is false, the blocks have no
            points.

            @return Gnuplot inline data for the '-' elements
        */
        std::string data_string() override;

        /** Get the maximum x value of the line

            In 2D axes it is the largest x value, or the last position
            y_data().size() when there are no x values. In polar axes, where y
            is the radius, it is the maximum absolute y value rounded for the r
            axis, or the range of the manual radius limits. Without data it is
            the default of axes_object, 10 in 2D axes or 1 in polar axes.

            @return Maximum x value
        */
        double xmax() override;

        /** Get the minimum x value of the line

            In 2D axes it is the smallest x value, or 1 when there are no x
            values. In polar axes, where y is the radius, it is the negative of
            the maximum absolute y value rounded for the r axis, or the
            negative of the range of the manual radius limits. Without data it
            is the default of axes_object, -10 in 2D axes or -1 in polar axes.

            @return Minimum x value
        */
        double xmin() override;

        /** Get the maximum y value of the line

            In 2D axes it is the largest y value. In polar axes, where y
            is the radius, it is the maximum absolute y value rounded for
            the r axis, or the range of the manual radius limits. Without
            data it is the default of axes_object, 10 in 2D axes or 1 in
            polar axes.

            @return Maximum y value
        */
        double ymax() override;

        /** Get the minimum y value of the line

            In 2D axes it is the smallest y value. In polar axes, where y
            is the radius, it is the negative of the maximum absolute y
            value rounded for the r axis, or the negative of the range of
            the manual radius limits. Without data it is the default of
            axes_object, -10 in 2D axes or -1 in polar axes.

            @return Minimum y value
        */
        double ymin() override;

        /** Get the maximum z value of the line

            @return Largest z value, or the default of axes_object (10)
            when there are no z values
        */
        double zmax() override;

        /** Get the minimum z value of the line

            @return Smallest z value, or the default of axes_object (-10)
            when there are no z values
        */
        double zmin() override;

        /** Get the category of the axes the line belongs to

            @return three_dimensional when there are z values, polar when
            polar() is true and there are no z values, two_dimensional
            otherwise
        */
        enum axes_object::axes_category axes_category() override;

        /** Check whether the line needs a colormap for its marker colors

            @return True when marker_colors() is not empty
        */
        bool requires_colormap() override;

      public /* getters and setters */:
        /** Set the line style from a line spec string

            The string gives a line style such as "-" or "--", a marker
            such as "o" or "s", a color letter such as "r" or "b", and "f"
            to fill the markers. Parts not in the string keep their value.
            The figure is redrawn.

            @param line_spec Line spec string, for example "r--o"
            @return Reference to this object, so calls can be chained
        */
        class line &line_style(std::string_view line_spec);

        /** Get the line spec of the line as a read-only reference

            @return Line spec of the line with the line style, width,
            color, marker and marker face
        */
        const matplot::line_spec &line_spec() const;

        /** Get the line spec of the line as a mutable reference

            Changes through the reference apply to this line.

            @return Reference to the line spec of the line
        */
        matplot::line_spec &line_spec();

        /** Set the line spec of the line

            The figure is redrawn.

            @param line_spec New line spec of the line
            @return Reference to this object, so calls can be chained
        */
        class line &line_spec(const class line_spec &line_spec);

        /** Get the y values of the line

            @return Y values of the line
        */
        const std::vector<double> &y_data() const;

        /** Set the y values of the line

            The figure is redrawn.

            @param y_data New y values of the line
            @return Reference to this object, so calls can be chained
        */
        class line &y_data(const std::vector<double> &y_data);

        /** Get the x values of the line

            @return X values of the line, or an empty vector when the
            line uses positions 1, 2, ... for x
        */
        const std::vector<double> &x_data() const;

        /** Set the x values of the line

            The figure is redrawn.

            @param x_data New x values of the line
            @return Reference to this object, so calls can be chained
        */
        class line &x_data(const std::vector<double> &x_data);

        /** Get the z values of the line

            @return Z values of the line, or an empty vector when the
            line is in 2D
        */
        const std::vector<double> &z_data() const;

        /** Set the z values of the line

            A line with z values is drawn in 3D. The figure is redrawn.

            @param z_data New z values of the line
            @return Reference to this object, so calls can be chained
        */
        class line &z_data(const std::vector<double> &z_data);

        /** Get the positions where markers are drawn

            @return Zero-based indices of the x and y values that get
            markers, or an empty vector when all points get markers
        */
        const std::vector<size_t> &marker_indices() const;

        /** Set the positions where markers are drawn

            An empty vector draws markers at every point. The figure is
            redrawn.

            @param marker_indices Zero-based indices of the x and y
            values that get markers
            @return Reference to this object, so calls can be chained
        */
        class line &marker_indices(const std::vector<size_t> &marker_indices);

        /** Check whether the line is drawn on the second y axis

            @return True if the line uses the y2 axis (default false)
        */
        bool use_y2() const;

        /** Set whether the line is drawn on the second y axis

            The plot adds "axes x1y2" to the elements of the line. When
            the y2 axis of the parent axes is not visible, this also shows
            the y2 axis and sets the color of the y axis and the y2 axis
            to the first two colors of the color order. The figure is
            redrawn.

            @param use_y_2 True to draw the line on the y2 axis
            @return Reference to this object, so calls can be chained
        */
        class line &use_y2(bool use_y_2);

        /** Check whether the line is drawn as impulses

            @return True if the line is drawn as impulses (default false)
        */
        bool impulse() const;

        /** Set whether the line is drawn as impulses

            The line element is drawn with impulse, as vertical lines from
            zero to each point. When the line and markers are otherwise
            drawn together, they become separate elements. The figure is
            redrawn.

            @param impulse True to draw the line as impulses
            @return Reference to this object, so calls can be chained
        */
        class line &impulse(bool impulse);

        /** Check whether the line is drawn as a filled area

            @return True if the line is drawn as a filled area (default
            false)
        */
        bool fill() const;

        /** Set whether the line is drawn as a filled area

            The line element is drawn with filledcurves and the fillstyle
            transparent solid 1.0 noborder. When the line and markers are
            otherwise drawn together, they become separate elements.
            impulse() takes precedence over this value. The figure is
            redrawn.

            @param fill True to draw the line as a filled area
            @return Reference to this object, so calls can be chained
        */
        class line &fill(bool fill);

        /** Check whether the line is drawn on the second y axis only

            Same as use_y2().

            @return True if the line uses the y2 axis (default false)
        */
        bool use_y_2() const;

        /** Set whether the line is drawn on the second y axis only

            It sets the same value as use_y2() but does not make the y2
            axis visible or change the axis colors. The figure is redrawn.

            @param use_y_2 True to draw the line on the y2 axis
            @return Reference to this object, so calls can be chained
        */
        class line &use_y_2(bool use_y_2);

        /** Check whether the line is drawn in polar coordinates

            @return True if the line is drawn in polar axes (default
            false)
        */
        bool polar() const;

        /** Set whether the line is drawn in polar coordinates

            The category of the line becomes polar only when it has no z
            values. The figure is redrawn.

            @param polar True to draw the line in polar axes
            @return Reference to this object, so calls can be chained
        */
        class line &polar(bool polar);

        /** Check whether the line is visible

            @return True if the line is visible (default true)
        */
        bool visible() const;

        /** Set whether the line is visible

            When false, data_string() writes no points, so the line draws
            nothing. The figure is redrawn.

            @param visible True to show the line, false to hide it
            @return Reference to this object, so calls can be chained
        */
        class line &visible(bool visible);

      public /* getters and setters bypassing the line_spec */:
        /** Get the width of the line

            @return Width of the line (default 0.5)
        */
        float line_width() const;

        /** Set the width of the line

            The value is the gnuplot linewidth of the line element. The
            figure is redrawn.

            @param line_width Width of the line (default 0.5)
            @return Reference to this object, so calls can be chained
        */
        class line &line_width(float line_width);

        /** Get the marker style of the line

            @return Marker style of the line (default
            line_spec::marker_style::none)
        */
        enum line_spec::marker_style marker_style() const;

        /** Set the marker style of the line

            Accepts a line_spec::marker_style value or a string whose
            first character names the marker, such as "+", "o", "s" or
            "^". An unknown string leaves the marker without change. The
            figure is redrawn.

            @param marker_style Marker style or marker string
            @return Reference to this object, so calls can be chained
        */
        template <class T> line &marker_style(T marker_style) {
            line_spec_.marker_style(marker_style);
            return *this;
        }

        /** Get the marker style of the line

            Same as marker_style().

            @return Marker style of the line (default
            line_spec::marker_style::none)
        */
        enum line_spec::marker_style marker() const;

        /** Set the marker style of the line

            Same as marker_style(), with the style as a
            line_spec::marker_style value or a marker string.

            @param marker Marker style or marker string
            @return Reference to this object, so calls can be chained
        */
        template <class T> line &marker(T marker) {
            line_spec_.marker(marker);
            return *this;
        }

        /** Get the size of all markers

            @return Marker size (default 6)
        */
        float marker_size() const;

        /** Set the size of all markers

            The size is divided by 6 in the gnuplot pointsize of the
            markers, and by 10 for the marker face. A per-point size
            vector, when set, takes precedence. The figure is redrawn.

            @param size Marker size (default 6)
            @return Reference to this object, so calls can be chained
        */
        class line &marker_size(float size);

        /** Set a separate size for each marker

            The markers are drawn with variable point size. The sizes are
            written with the points, divided by 6, or by 10 for the marker
            face. The vector has one value per point or, when only the points
            in marker_indices() have markers, it can have one value per marker.
            Missing values use the first one. The figure is redrawn.

            @param size_vector Marker size of each point
            @return Reference to this object, so calls can be chained
        */
        class line &marker_size(const std::vector<float> &size_vector);

        /** Set a separate size for each marker from double values

            The values are converted to float and passed to the
            vector<float> overload.

            @param size_vector Marker size of each point
            @return Reference to this object, so calls can be chained
        */
        class line &marker_size(const std::vector<double> &size_vector);

        /** Check whether the markers are filled

            @return True if the markers are filled (default false)
        */
        bool marker_face() const;

        /** Set whether the markers are filled

            Filled markers use the filled gnuplot point types. The figure
            is redrawn.

            @param size True to fill the markers
            @return Reference to this object, so calls can be chained
        */
        class line &marker_face(bool size);

        /** Get the color of the line

            @return Color of the line as alpha, red, green and blue
            values from 0 to 1 (default {0, 0, 0.447, 0.741}, replaced by
            the color order when the line is drawn without a user color)
        */
        const std::array<float, 4> &color() const;

        /** Set the color of the line from a color value

            The value can be an array of three or four values, a color
            name, a hexadecimal string or a matplot::color value. The
            marker and the marker face take the same color unless they
            have a color of their own. The figure is redrawn.

            @param c Color as an array, a color name, a hexadecimal
            string or a color enum value
            @return Reference to this object, so calls can be chained
        */
        template <class T> line &color(T c) {
            line_spec().color(c);
            return *this;
        }

        /** Set the color of the line from a list of values

            A list of three values is red, green and blue and the line is
            opaque. A list of four values is alpha, red, green and blue.
            The marker and the marker face take the same color unless they
            have a color of their own. The figure is redrawn.

            @param c Color as three red, green and blue values or four
            alpha, red, green and blue values, from 0 to 1
            @return Reference to this object, so calls can be chained
        */
        inline class line &color(std::initializer_list<float> c) {
            line_spec().color(c);
            return *this;
        }

        /** Get the color of the markers

            @return Color of the markers as alpha, red, green and blue
            values from 0 to 1 (default {0, 0, 0.447, 0.741})
        */
        const std::array<float, 4> &marker_color() const;

        /** Set the color of the markers from a color value

            The value can be an array of three or four values, a color
            name, a hexadecimal string or a matplot::color value. The
            marker face takes the same color unless it has a color of its
            own. The figure is redrawn.

            @param c Marker color as an array, a color name, a hexadecimal
            string or a color enum value
            @return Reference to this object, so calls can be chained
        */
        template <class T> line &marker_color(T c) {
            line_spec().marker_color(c);
            return *this;
        }

        /** Set the color of the markers from a list of values

            A list of three values is red, green and blue and the markers
            are opaque. A list of four values is alpha, red, green and
            blue. The marker face takes the same color unless it has a
            color of its own. The figure is redrawn.

            @param c Marker color as three red, green and blue values or
            four alpha, red, green and blue values, from 0 to 1
            @return Reference to this object, so calls can be chained
        */
        inline class line &marker_color(std::initializer_list<float> c) {
            line_spec().marker_color(c);
            return *this;
        }

        /** Set a colormap color for each marker

            When the vector is not empty, the marker elements take their
            color from the colormap of the axes with these values as
            palette positions, and the axes sends its colormap to the
            backend. The data of each marker includes its value. The line
            color is not changed. The figure is redrawn.

            @param cs Colormap value of each marker, one per point or one per
            value in marker_indices()
            @return Reference to this object, so calls can be chained
        */
        inline class line &marker_colors(const std::vector<double> &cs) {
            marker_colors_ = cs;
            touch();
            return *this;
        }

        /** Get the color of the marker faces

            @return Color of the marker faces as alpha, red, green and
            blue values from 0 to 1 (default {0, 0.84, 1, 1})
        */
        const std::array<float, 4> &marker_face_color() const;

        /** Set the color of the marker faces from a color value

            The value can be an array of three or four values, a color
            name, a hexadecimal string or a matplot::color value. This
            also fills the markers. The figure is redrawn.

            @param c Marker face color as an array, a color name, a
            hexadecimal string or a color enum value
            @return Reference to this object, so calls can be chained
        */
        template <class T> line &marker_face_color(T c) {
            line_spec().marker_face_color(c);
            return *this;
        }

        /** Set the color of the marker faces from a list of values

            Only the first three values are used: they are red, green
            and blue and the faces are opaque. This also fills the
            markers. The figure is redrawn.

            @param c Marker face color as three red, green and blue
            values, from 0 to 1
            @return Reference to this object, so calls can be chained
        */
        inline class line &marker_face_color(std::initializer_list<float> c) {
            line_spec().marker_face_color(c);
            return *this;
        }

        /** Get the alpha of the marker faces

            @return Alpha of the marker faces from 0 to 1 (default 0,
            opaque)
        */
        inline float marker_face_alpha() {
            return line_spec().marker_face_alpha();
        }

        /** Set the alpha of the marker faces

            The alpha replaces the first value of the marker face color.
            Alpha 0 is opaque and alpha 1 is fully transparent. The figure
            is not redrawn.

            @param a Alpha of the marker faces from 0 to 1
            @return Reference to this object, so calls can be chained
        */
        inline class line &marker_face_alpha(float a) {
            line_spec().marker_face_alpha(a);
            return *this;
        }

      protected:
        /** List the gnuplot elements needed to draw the line style

            A line and a non-custom marker are drawn together when they
            have the same color and markers are at all points. Otherwise
            they are separate elements. When marker_face() is true and the
            face color differs from the marker color, it adds an element
            for the face. When the style has neither a line nor a
            non-custom marker, it falls back to a solid line. With
            impulse() or fill() the combined element is split into
            separate line and marker elements.

            @return Styles to plot, one gnuplot element each
        */
        virtual std::vector<line_spec::style_to_plot> styles_to_plot();

        /** Assign the next color of the color order when no color is set

            A line takes the next color when its color was not set, and a
            marker takes it when neither a line color nor a marker color
            was set. Each assignment advances the color order of the
            parent axes and marks the color as set.
        */
        void maybe_update_line_spec();

      protected:
        /** Line style */
        matplot::line_spec line_spec_;

        /** Data in the xlim */
        std::vector<double> y_data_{};
        std::vector<double> x_data_{};
        std::vector<double> z_data_{};

        /** Positions at which we want markers to appear */
        std::vector<size_t> marker_indices_{};
        std::vector<float> marker_sizes_{};
        std::vector<double> marker_colors_{};

        /** Draw line as impulse */
        bool impulse_{false};

        /** Draw line as filled area */
        bool fill_{false};

        /** Use the y2 xlim */
        bool use_y2_{false};

        /** This line is meant for a polar plot */
        bool polar_{false};

        /** True if visible */
        bool visible_{true};
    };
} // namespace matplot

#endif // MATPLOTPLUSPLUS_LINE_H
