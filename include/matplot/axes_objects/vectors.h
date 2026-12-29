//
// Created by Alan Freitas on 2020-07-04.
//

#ifndef MATPLOTPLUSPLUS_VECTORS_H
#define MATPLOTPLUSPLUS_VECTORS_H

#include <matplot/detail/config.h>
#include <matplot/core/figure_type.h>
#include <matplot/util/concepts.h>
#include <matplot/util/handle_types.h>
#include <matplot/core/axes_object.h>
#include <matplot/core/line_spec.h>
#include <array>

namespace matplot {
    class axes_type;
    /** Arrow plot with a start point and components for each vector

        Each vector starts at (x, y) or (x, y, z) and has components
        (u, v) or (u, v, w). Vectors can take colors from the colormap,
        be drawn in polar coordinates or be normalized to unit length.
        quiver, quiver3, compass, feather and arrow create vectors
        objects.
    */
    class MATPLOT_EXPORTS vectors : public axes_object {
      public:
        /** Create an empty vectors object without vectors

            @param parent Axes where the vectors will be drawn
        */
        explicit vectors(class axes_type *parent);

        /** Create 2D vertical vectors at x = 1, 2, ... from v values

            Vector i starts at (i + 1, 0) in 2D axes, or at (0, 0) in
            polar axes, and has components (0, v_data[i]). There is one
            vector per value in v_data.

            @param parent Axes where the vectors will be drawn
            @param v_data V component of each vector
            @param line_spec Gnuplot line style; empty uses the color
            order
        */
        vectors(class axes_type *parent, const std::vector<double> &v_data,
                std::string_view line_spec = "");

        /** Create 2D vectors at x = 1, 2, ... from u and v components

            Vector i starts at (i + 1, 0) in 2D axes, or at (0, 0) in
            polar axes, and has components (u_data[i], v_data[i]). There
            is one vector per value in v_data.

            @param parent Axes where the vectors will be drawn
            @param u_data U component of each vector
            @param v_data V component of each vector
            @param line_spec Gnuplot line style; empty uses the color
            order
        */
        vectors(class axes_type *parent, const std::vector<double> &u_data,
                const std::vector<double> &v_data,
                std::string_view line_spec = "");

        /** Create vectors at x = 1, 2, ... from u, v and w components

            Vector i starts at (i + 1, 0, 0) and has components (u_data[i],
            v_data[i], w_data[i]). The w components make the vectors
            three-dimensional.

            @param parent Axes where the vectors will be drawn
            @param u_data U component of each vector
            @param v_data V component of each vector
            @param w_data W component of each vector
            @param line_spec Gnuplot line style; empty uses the color
            order
        */
        vectors(class axes_type *parent, const std::vector<double> &u_data,
                const std::vector<double> &v_data,
                const std::vector<double> &w_data,
                std::string_view line_spec = "");

        /** Create 2D vectors from origins and u and v components

            Vector i starts at (x_data[i], y_data[i]) and has components
            (u_data[i], v_data[i]). There is one vector per value in
            v_data. Missing values in shorter vectors count as 0, except
            a missing x origin, which is i + 1 in 2D axes and 0 in polar
            axes.

            @param parent Axes where the vectors will be drawn
            @param x_data X coordinate of each vector origin
            @param y_data Y coordinate of each vector origin
            @param u_data U component of each vector
            @param v_data V component of each vector
            @param line_spec Gnuplot line style; empty uses the color
            order
        */
        vectors(class axes_type *parent, const std::vector<double> &x_data,
                const std::vector<double> &y_data,
                const std::vector<double> &u_data,
                const std::vector<double> &v_data,
                std::string_view line_spec = "");

        /** Create 2D vectors from origins, components and color values

            Vector i starts at (x_data[i], y_data[i]) and has components
            (u_data[i], v_data[i]) and color value c_data[i]. There is
            one vector per value in v_data. Missing values in shorter
            vectors count as 0, except a missing x origin, which is
            i + 1 in 2D axes and 0 in polar axes. With color values, the
            vectors take their colors from the colormap and the line
            color is ignored.

            @param parent Axes where the vectors will be drawn
            @param x_data X coordinate of each vector origin
            @param y_data Y coordinate of each vector origin
            @param u_data U component of each vector
            @param v_data V component of each vector
            @param c_data Color value of each vector in the colormap
            @param line_spec Gnuplot line style; empty uses the color
            order
        */
        vectors(class axes_type *parent, const std::vector<double> &x_data,
                const std::vector<double> &y_data,
                const std::vector<double> &u_data,
                const std::vector<double> &v_data,
                const std::vector<double> &c_data,
                std::string_view line_spec = "");

        /** Create 3D vectors from origins and u, v and w components

            Vector i starts at (x_data[i], y_data[i], z_data[i]) and has
            components (u_data[i], v_data[i], w_data[i]). There is one
            vector per value in v_data. Missing values in shorter vectors
            count as 0, except a missing x origin, which is i + 1 in 2D
            axes and 0 in polar axes.

            @param parent Axes where the vectors will be drawn
            @param x_data X coordinate of each vector origin
            @param y_data Y coordinate of each vector origin
            @param z_data Z coordinate of each vector origin
            @param u_data U component of each vector
            @param v_data V component of each vector
            @param w_data W component of each vector
            @param line_spec Gnuplot line style; empty uses the color
            order
        */
        vectors(class axes_type *parent, const std::vector<double> &x_data,
                const std::vector<double> &y_data,
                const std::vector<double> &z_data,
                const std::vector<double> &u_data,
                const std::vector<double> &v_data,
                const std::vector<double> &w_data,
                std::string_view line_spec = "");

        /** Create 3D vectors from origins, components and color values

            Vector i starts at (x_data[i], y_data[i], z_data[i]) and has
            components (u_data[i], v_data[i], w_data[i]) and color value
            c_data[i]. There is one vector per value in v_data. Missing
            values in shorter vectors count as 0, except a missing x
            origin, which is i + 1 in 2D axes and 0 in polar axes. With
            color values, the vectors take their colors from the colormap
            and the line color is ignored.

            @param parent Axes where the vectors will be drawn
            @param x_data X coordinate of each vector origin
            @param y_data Y coordinate of each vector origin
            @param z_data Z coordinate of each vector origin
            @param u_data U component of each vector
            @param v_data V component of each vector
            @param w_data W component of each vector
            @param c_data Color value of each vector in the colormap
            @param line_spec Gnuplot line style; empty uses the color
            order
        */
        vectors(class axes_type *parent, const std::vector<double> &x_data,
                const std::vector<double> &y_data,
                const std::vector<double> &z_data,
                const std::vector<double> &u_data,
                const std::vector<double> &v_data,
                const std::vector<double> &w_data,
                const std::vector<double> &c_data,
                std::string_view line_spec = "");

        /** Create vectors from an axes handle

            The handle is converted to a raw pointer because the vectors
            object does not own the axes.

            @param parent Axes handle where the vectors will be drawn
            @param args Arguments forwarded to the constructor that takes
            an axes_type pointer
        */
        template <class... Args>
        vectors(const axes_handle &parent, Args &&...args)
            : vectors(parent.get(), std::forward<Args>(args)...) {}

        virtual ~vectors() = default;
      public /* mandatory virtual functions */:
        /** Create the gnuplot plot element that draws the vectors

            Assigns the next color of the color order first with
            maybe_update_line_spec(). With color values, the element uses
            "linecolor palette" with the line width and dash type of the
            line style. Otherwise it uses the line spec with the line
            only. With use_y2(), the element is drawn on the second y
            axis.

            @return Gnuplot plot element for the vectors
        */
        std::string plot_string() override;

        /** Create the gnuplot key entry for the vectors

            The entry uses the line spec with the line only and the
            escaped title.

            @param title Legend text of the vectors
            @return Gnuplot keyentry command for the vectors
        */
        std::string legend_string(std::string_view title) override;

        /** Create the gnuplot inline data for the vectors

            One line per value in v_data with the origin x and y, the
            origin z when the vectors are 3D or 0 when the parent axes are
            3D, the components u and v, the component w when the vectors
            are 3D or 0 when the parent axes are 3D, and the color value
            when the vectors have color values. Missing values
            in shorter vectors count as 0, except a missing x origin,
            which is i + 1 in 2D axes and 0 in polar axes. When
            normalize() is true, each component vector is divided by its
            magnitude and multiplied by scale() when scale() is not 0. A
            vector with a non-finite origin or component leaves a blank
            line. In polar axes, an extra zero vector at the maximum
            radius is added so the r axis spans the data. The data ends
            with a line with "e". When visible() is false, no vectors are
            written.

            @return Gnuplot inline data for the '-' plot element
        */
        std::string data_string() override;

        /** Get the maximum x value of the vectors

            In 2D axes it is the largest x origin, or the number of vectors
            when there are no x origins. In polar axes, where y and v are
            radii, it is the largest radius at the ends of the vectors rounded
            for the r axis, or the range of the manual radius limits. Without
            data it is the default of axes_object, 10 in 2D axes or 1 in polar
            axes.

            @return Maximum x value
        */
        double xmax() override;

        /** Get the minimum x value of the vectors

            In 2D axes it is the smallest x origin, or 1 when there are no x
            origins. In polar axes, where y and v are radii, it is the negative
            of the largest radius at the ends of the vectors rounded for the r
            axis, or the negative of the range of the manual radius limits.
            Without data it is the default of axes_object, -10 in 2D axes or -1
            in polar axes.

            @return Minimum x value
        */
        double xmin() override;

        /** Get the maximum y value of the vectors

            In 2D axes it is the largest y origin. In polar axes, where y and v
            are radii, it is the largest radius at the ends of the vectors
            rounded for the r axis, or the range of the manual radius limits.
            Without data it is the default of axes_object, 10 in 2D axes or 1
            in polar axes.

            @return Maximum y value
        */
        double ymax() override;

        /** Get the minimum y value of the vectors

            In 2D axes it is the smallest y origin. In polar axes, where y and
            v are radii, it is the negative of the largest radius at the ends
            of the vectors rounded for the r axis, or the negative of the range
            of the manual radius limits. Without data it is the default of
            axes_object, -10 in 2D axes or -1 in polar axes.

            @return Minimum y value
        */
        double ymin() override;

        /** Get the maximum z value of the vectors

            @return Largest z origin, or the default of axes_object (10)
            when there are no z origins
        */
        double zmax() override;

        /** Get the minimum z value of the vectors

            @return Smallest z origin, or the default of axes_object (-10)
            when there are no z origins
        */
        double zmin() override;

        /** Get the category of the axes the vectors belong to

            @return three_dimensional when there are z origins or w components,
            polar when polar() is true and there are none, two_dimensional
            otherwise
        */
        enum axes_object::axes_category axes_category() override;

      public /* getters and setters */:
        /** Set the line style from a line spec string

            The string gives a line style such as "-" or "--", a marker
            such as "o" or "s", a color letter such as "r" or "b", and "f"
            to fill the markers. Parts not in the string keep their value.
            The figure is redrawn.

            @param line_spec Line spec string, for example "r--o"
            @return Reference to this object, so calls can be chained
        */
        class vectors &line_style(std::string_view line_spec);

        /** Get the line spec of the vectors as a read-only reference

            @return Line spec of the vectors with the line style, width,
            color, marker and marker face
        */
        const matplot::line_spec &line_spec() const;

        /** Get the line spec of the vectors as a mutable reference

            Changes through the reference apply to this vectors object.

            @return Reference to the line spec of the vectors
        */
        matplot::line_spec &line_spec();

        /** Set the line spec of the vectors

            The figure is redrawn.

            @param line_spec New line spec of the vectors
            @return Reference to this object, so calls can be chained
        */
        class vectors &line_spec(const class line_spec &line_spec);

        /** Get the y coordinates of the vector origins

            @return Y coordinates of the vector origins
        */
        const std::vector<double> &y_data() const;

        /** Set the y coordinates of the vector origins

            The figure is redrawn.

            @param y_data New y coordinates of the vector origins
            @return Reference to this object, so calls can be chained
        */
        class vectors &y_data(const std::vector<double> &y_data);

        /** Get the x coordinates of the vector origins

            @return X coordinates of the vector origins, or an empty
            vector when the vectors use positions 1, 2, ... or 0 in polar
            axes
        */
        const std::vector<double> &x_data() const;

        /** Set the x coordinates of the vector origins

            The figure is redrawn.

            @param x_data New x coordinates of the vector origins
            @return Reference to this object, so calls can be chained
        */
        class vectors &x_data(const std::vector<double> &x_data);

        /** Get the z coordinates of the vector origins

            @return Z coordinates of the vector origins, or an empty
            vector when the vectors are in 2D
        */
        const std::vector<double> &z_data() const;

        /** Set the z coordinates of the vector origins

            Vectors with z origins are drawn in 3D. The figure is
            redrawn.

            @param z_data New z coordinates of the vector origins
            @return Reference to this object, so calls can be chained
        */
        class vectors &z_data(const std::vector<double> &z_data);

        /** Get the positions where markers are drawn

            @return Zero-based indices stored for the markers; they have
            no effect on the plot yet
        */
        const std::vector<size_t> &marker_indices() const;

        /** Set the positions where markers are drawn

            The figure is redrawn. It has no effect on the plot yet.

            @param marker_indices Zero-based indices of the vectors that
            get markers
            @return Reference to this object, so calls can be chained
        */
        class vectors &
        marker_indices(const std::vector<size_t> &marker_indices);

        /** Check whether the vectors are drawn on the second y axis

            @return True if the vectors use the y2 axis (default false)
        */
        bool use_y2() const;

        /** Set whether the vectors are drawn on the second y axis

            When true, plot_string() adds "axes x1y2" to the element.
            Unlike line::use_y2(), it does not show the y2 axis or change
            the axis colors. The figure is redrawn.

            @param use_y_2 True to draw the vectors on the y2 axis
            @return Reference to this object, so calls can be chained
        */
        class vectors &use_y2(bool use_y_2);

        /** Check whether the vectors are drawn as impulses

            @return True if impulse was set to true (default false); the
            value has no effect on the plot yet
        */
        bool impulse() const;

        /** Set whether the vectors are drawn as impulses

            The figure is redrawn. It has no effect on the plot yet.

            @param impulse True to draw the vectors as impulses
            @return Reference to this object, so calls can be chained
        */
        class vectors &impulse(bool impulse);

        /** Check whether the vectors are drawn as a filled area

            @return True if fill was set to true (default false); the
            value has no effect on the plot yet
        */
        bool fill() const;

        /** Set whether the vectors are drawn as a filled area

            The figure is redrawn. It has no effect on the plot yet.

            @param fill True to draw the vectors as a filled area
            @return Reference to this object, so calls can be chained
        */
        class vectors &fill(bool fill);

        /** Check whether the vectors are drawn on the second y axis only

            Same as use_y2().

            @return True if the vectors use the y2 axis (default false)
        */
        bool use_y_2() const;

        /** Set whether the vectors are drawn on the second y axis only

            Sets the same value as use_y2(). The figure is redrawn.

            @param use_y_2 True to draw the vectors on the y2 axis
            @return Reference to this object, so calls can be chained
        */
        class vectors &use_y_2(bool use_y_2);

        /** Check whether the vectors are drawn in polar coordinates

            @return True if the vectors are drawn in polar axes (default
            false)
        */
        bool polar() const;

        /** Set whether the vectors are drawn in polar coordinates

            With no z origins or w components, the category becomes polar. In
            polar axes, a missing x origin is 0 instead of i + 1, the bounds
            use y and v as radii, and data_string() adds a zero vector at the
            maximum radius. The figure is redrawn.

            @param polar True to draw the vectors in polar axes
            @return Reference to this object, so calls can be chained
        */
        class vectors &polar(bool polar);

        /** Check whether the vectors are visible

            @return True if the vectors are visible (default true)
        */
        bool visible() const;

        /** Set whether the vectors are visible

            When false, data_string() writes no vectors, so the vectors
            draw nothing. The figure is redrawn.

            @param visible True to show the vectors, false to hide them
            @return Reference to this object, so calls can be chained
        */
        class vectors &visible(bool visible);

        /** Check whether the vectors are normalized

            @return True if the vectors are normalized (default false)
        */
        bool normalize() const;

        /** Set whether the vectors are normalized

            When true, data_string() divides each component vector by its
            magnitude before writing it and multiplies it by scale() when
            scale() is not 0. A vector of zero magnitude is left
            unchanged. The figure is redrawn.

            @param normalize True to normalize the vectors
            @return Reference to this object, so calls can be chained
        */
        class vectors &normalize(bool normalize);

        /** Get the scale of normalized vectors

            @return Scale applied to normalized vectors (default 1)
        */
        double scale() const;

        /** Set the scale of normalized vectors

            The scale is used only when normalize() is true: normalized
            vectors are multiplied by it when it is not 0, and stay unit
            length when it is 0. It has no effect when normalize() is
            false. The figure is redrawn.

            @param scale Scale applied to normalized vectors
            @return Reference to this object, so calls can be chained
        */
        class vectors &scale(double scale);

      public /* getters and setters bypassing the line_spec */:
        /** Get the width of the vector lines

            @return Width of the lines (default 0.5)
        */
        float line_width() const;

        /** Set the width of the vector lines

            The value is the gnuplot linewidth of the vector element. The
            figure is redrawn.

            @param line_width Width of the lines (default 0.5)
            @return Reference to this object, so calls can be chained
        */
        class vectors &line_width(float line_width);

        /** Get the marker style of the vectors

            @return Marker style of the vectors (default
            line_spec::marker_style::none)
        */
        enum line_spec::marker_style marker_style() const;

        /** Set the marker style of the vectors

            Accepts a line_spec::marker_style value or a string whose
            first character names the marker, such as "+", "o", "s" or
            "^". An unknown string leaves the marker without change. The
            style is stored in the line spec, where plot_string() uses it
            as the gnuplot linetype of the element when there are no
            color values. The figure is redrawn.

            @param marker_style Marker style or marker string
            @return Reference to this object, so calls can be chained
        */
        template <class T> vectors &marker_style(T marker_style) {
            line_spec_.marker_style(marker_style);
            return *this;
        }

        /** Get the marker style of the vectors

            Same as marker_style().

            @return Marker style of the vectors (default
            line_spec::marker_style::none)
        */
        enum line_spec::marker_style marker() const;

        /** Set the marker style of the vectors

            Same as marker_style(), with the style as a
            line_spec::marker_style value or a marker string.

            @param marker Marker style or marker string
            @return Reference to this object, so calls can be chained
        */
        template <class T> vectors &marker(T marker) {
            line_spec_.marker(marker);
            return *this;
        }

        /** Get the size of the markers

            @return Marker size in the line spec (default 6)
        */
        float marker_size() const;

        /** Set the size of the markers in the line spec

            plot_string() does not write a point size for vectors, so the
            size has no effect on the plot yet. The figure is redrawn.

            @param size Marker size (default 6)
            @return Reference to this object, so calls can be chained
        */
        class vectors &marker_size(float size);

        /** Set a separate size for each marker

            The sizes are stored and the figure is redrawn. They have no
            effect on the plot yet.

            @param size_vector Marker size of each vector
            @return Reference to this object, so calls can be chained
        */
        class vectors &marker_size(const std::vector<float> &size_vector);

        /** Set a separate size for each marker from double values

            The values are converted to float and passed to the
            vector<float> overload. They have no effect on the plot yet.

            @param size_vector Marker size of each vector
            @return Reference to this object, so calls can be chained
        */
        class vectors &marker_size(const std::vector<double> &size_vector);

        /** Check whether the markers are filled

            @return True if the marker face is set (default false)
        */
        bool marker_face() const;

        /** Set whether the markers are filled

            The flag is stored in the line spec. With the marker style,
            plot_string() maps it to the gnuplot linetype of the element
            when there are no color values. The figure is redrawn.

            @param size True to fill the markers
            @return Reference to this object, so calls can be chained
        */
        class vectors &marker_face(bool size);

        /** Get the color of the vectors

            @return Color as `{alpha, red, green, blue}` from 0 to 1
            (default {0, 0, 0.447, 0.741}, replaced by the next color of
            the color order when the vectors are drawn without a user
            color and without color values)
        */
        const std::array<float, 4> &color() const;

        /** Set the color of the vectors from a color value

            The value can be an array of three or four values, a color
            name, a hexadecimal string or a matplot::color value. An
            array of four values, a color name, a hexadecimal string or
            an enum value marks the color as chosen by the user and sets
            the marker and marker face color too, unless they have a
            color of their own. An array of three values is opaque and
            is replaced by the next color of the color order. With color
            values, plot_string() uses the colormap instead. The figure
            is redrawn.

            @param c Color as an array, a color name, a hexadecimal
            string or a color enum value
            @return Reference to this object, so calls can be chained
        */
        template <class T> vectors &color(T c) {
            line_spec().color(c);
            return *this;
        }

        /** Set the color of the vectors from a list of values

            A list of 4 values is alpha, red, green and blue and marks
            the color as chosen by the user; the marker and the marker
            face take the same color unless they have a color of their
            own. Any other list is red, green and blue with missing
            values set to 0 and alpha 0, and is replaced by the next
            color of the color order. With color values, plot_string()
            uses the colormap instead. The figure is redrawn.

            @param c Color as three red, green and blue values or four
            alpha, red, green and blue values, from 0 to 1
            @return Reference to this object, so calls can be chained
        */
        inline class vectors &color(std::initializer_list<float> c) {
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
            marker face takes the same color unless it has a color of
            its own. A color name, hexadecimal string or enum value does
            not mark the color as chosen by the user and does not change
            the marker face color. The figure is redrawn.

            @param c Marker color as an array, a color name, a
            hexadecimal string or a color enum value
            @return Reference to this object, so calls can be chained
        */
        template <class T> vectors &marker_color(T c) {
            line_spec().marker_color(c);
            return *this;
        }

        /** Set the color of the markers from a list of values

            A list of 3 values is red, green and blue with alpha 0, so
            the color is opaque. A list of 4 values is alpha, red, green
            and blue. Other sizes leave the color unchanged. The marker
            face takes the same color unless it has a color of its own.
            The figure is redrawn.

            @param c Marker color as three red, green and blue values or
            four alpha, red, green and blue values, from 0 to 1
            @return Reference to this object, so calls can be chained
        */
        inline class vectors &marker_color(std::initializer_list<float> c) {
            line_spec().marker_color(c);
            return *this;
        }

        /** Set a colormap color for each marker

            The values are stored and the figure is redrawn. They have no
            effect on the plot yet; the color values of the constructor
            overloads set the colors of the vectors.

            @param cs Colormap value of each marker, one per vector
            @return Reference to this object, so calls can be chained
        */
        inline class vectors &marker_colors(const std::vector<double> &cs) {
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
        template <class T> vectors &marker_face_color(T c) {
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
        inline class vectors &
        marker_face_color(std::initializer_list<float> c) {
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
            Alpha 0 is opaque and alpha 1 is fully transparent. The
            figure is not redrawn.

            @param a Alpha of the marker faces from 0 to 1
            @return Reference to this object, so calls can be chained
        */
        inline class vectors &marker_face_alpha(float a) {
            line_spec().marker_face_alpha(a);
            return *this;
        }

      protected:
        /** Assign the next color of the color order when no color is set

            When there are no color values and no user line color, the
            line takes the next color of the color order of the parent
            axes. Otherwise, when the vectors have color values, the line
            spec has a non-custom marker and neither the line color nor
            the marker color was chosen by the user, the marker takes the
            next color instead. Each assignment advances the color order
            of the parent axes.
        */
        void maybe_update_line_spec();

      protected:
        /** Radius of a circle with all vectors, rounded to a nice value

            @return Rounded radius, or 1 if all vectors have length zero at
            the origin
        */
        double polar_radius() const;

        /** Line style */
        class line_spec line_spec_;

        /** Vector origins */
        std::vector<double> y_data_{};
        std::vector<double> x_data_{};
        std::vector<double> z_data_{};

        /** Vector components */
        std::vector<double> u_data_{};
        std::vector<double> v_data_{};
        std::vector<double> w_data_{};

        /** Vector color mapping values */
        std::vector<double> c_data_{};

        /** Positions at which we want markers to appear */
        std::vector<size_t> marker_indices_{};
        std::vector<float> marker_sizes_{};
        std::vector<double> marker_colors_{};

        /** Scale of vectors */
        double scale_{1};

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

        /** True if vectors are normalized */
        bool normalize_{false};
    };
} // namespace matplot

#endif // MATPLOTPLUSPLUS_VECTORS_H
