//
// Created by Alan Freitas on 2020-07-06.
//

#ifndef MATPLOTPLUSPLUS_LINE_SPEC_H
#define MATPLOTPLUSPLUS_LINE_SPEC_H

#include <array>
#include <functional>
#include <matplot/util/colors.h>
#include <matplot/util/concepts.h>

namespace matplot {
    /** Line, marker and color style of a line in a plot

        Holds the line color, line style, line width, marker style, marker
        size, marker color and marker face color. A style string such as
        "r--o" or "b:+" sets these values through `parse_string`.

        Colors are `{alpha, red, green, blue}` arrays from 0 to 1, where
        alpha 0 is opaque and alpha 1 is fully transparent.
    */
    class MATPLOT_EXPORTS line_spec {
      public:
        /** Kind of line drawn between points

            @see parse_string
        */
        enum class line_style {
            /** No line */
            none,
            /** Solid line, "-" in the style string */
            solid_line,
            /** Dashed line, "--" in the style string */
            dashed_line,
            /** Dotted line, ":" in the style string */
            dotted_line,
            /** Dash-dot line, "-." in the style string */
            dash_dot_line,
        };

        /** Shape of the marker drawn at each point

            A marker character in a style string sets this value. Markers
            that have a filled gnuplot point type use it when the style
            includes a marker face.

            @see parse_string
        */
        enum class marker_style {
            /** No marker, gnuplot point type -1 */
            none,
            /** Plus sign, "+", gnuplot point type 1 */
            plus_sign,
            /** Circle, "o", gnuplot point type 6 */
            circle,
            /** Asterisk, "*", gnuplot point type 3 */
            asterisk,
            /** Small point, ".", gnuplot point type 7 */
            point,
            /** Cross, "x", gnuplot point type 2 */
            cross,
            /** Square, "s" or "square", gnuplot point type 4 */
            square,
            /** Diamond, "d" or "diamond", gnuplot point type 12 */
            diamond,
            /** Upward triangle, "^", gnuplot point type 8 */
            upward_pointing_triangle,
            /** Downward triangle, "v", gnuplot point type 10 */
            downward_pointing_triangle,
            /** Right triangle, ">" */
            right_pointing_triangle,
            /** Left triangle, "<" */
            left_pointing_triangle,
            /** Pentagram, "p" or "pentagram", gnuplot point type 14 */
            pentagram,
            /** Hexagram, "h" or "hexagram" */
            hexagram,
            /** Custom marker, the first character of `custom_marker` */
            custom,
        };

        /** Parts of the style to write in a gnuplot plot command

            @see plot_string
        */
        enum class style_to_plot {
            /** Line and markers together, with "linespoints" */
            plot_line_and_marker,
            /** Line only, with "line" */
            plot_line_only,
            /** Markers only, with "points" */
            plot_marker_only,
            /** Marker face only, with "points" at a smaller size */
            plot_marker_face_only
        };

      public:
        /** Style with no line, no marker and the default colors

            The line width is 0.5 and the marker size is 6. The line and
            marker colors are the default blue `{0, 0, 0.447, 0.741}`.
        */
        line_spec();

        /** Style read from a style string such as "r--o"

            The string is read with `parse_string`.

            @param expr Style string in gnuplot/MATLAB format
        */
        explicit line_spec(std::string_view expr);

        /** Style read from a style string, linked to its parent element

            Calls `touch` on the parent when the style changes, so the plot
            is redrawn.

            @tparam T Pointer type of the parent element
            @param parent Pointer to the parent element
            @param expr Style string in gnuplot/MATLAB format
        */
        template <class T>
        line_spec(Pointer<T> parent, std::string_view expr) : line_spec(expr) {
            owner_.touch = [parent]() { parent->touch(); };
        }

      public:
        /** Gnuplot style string for a line, its markers or both

            The result goes after the data in a gnuplot plot command, for
            example
            `linecolor rgb "red" dashtype 1 linewidth 0.5 pointsize 1 pointtype
           6`. The "linecolor" option uses the line color, the marker color or
           the marker face color, depending on `sty`. The dashtype and line
           width are added for `sty` values with a line, and the point size for
            `sty` values with markers. The point size is the marker size
            divided by 6, or by 10 for the marker face. The hexagram, the
            left and right triangles and custom markers use a character as the
            point type. A style without
            a marker has type -1.

            @param sty Parts of the style to write
            @param include_style True to start with the gnuplot style, such
            as " with linespoints", false to leave it out
            @return Parameters for a gnuplot plot command
        */
        std::string
        plot_string(style_to_plot sty = style_to_plot::plot_line_and_marker,
                    bool include_style = true);

        /** Set the style properties from a style string such as "r--o"

            The characters are read from left to right:
            - "-", "--", ":" and "-." set the line style
            - "+", "o", "*", ".", "x", "s" or "square", "d" or "diamond",
              "^", "v" or "V", ">", "<", "p" or "pentagram", "h" or
              "hexagram" set the marker style
            - "f" or "filled" sets a marker face, and also sets a circle
              marker and a solid line when neither is set
            - "b", "k", "r", "g", "y", "c", "m" and "w" set the line, marker
              and marker face colors from `char_to_color`, and mark them as
              chosen by the user

            A style with no line and no marker gets a solid line. Other
           characters are ignored.

            @param expr Style string in gnuplot/MATLAB format
        */
        void parse_string(std::string_view expr);

        /** True if the line and marker can be drawn by one plot command

            The line and marker can be drawn together with the gnuplot
            "linespoints" style when the style has a line and a marker, and
            the line color, marker color and marker face color
            are the same.

            @return True if one "linespoints" command can draw line and marker
        */
        bool can_plot_line_and_marker_together();

        /** True if the style includes a line

            @return True if the line style is not `line_style::none`
        */
        bool has_line();

        /** True if the style includes a non-custom marker

            @return True if the marker style is neither `marker_style::none`
            nor `marker_style::custom`
        */
        bool has_non_custom_marker();

        /** True if the style includes a marker

            @return True if the marker style is not `marker_style::none`. A
            custom marker also needs a text.
        */
        [[nodiscard]] bool has_marker() const;

        /** True if the style includes a marker face

            @return True if the style has a marker and a marker face
        */
        bool has_marker_face();

        /** True if the line, marker, and marker face have the same color

            @return True if the line, marker and marker face colors are equal
        */
        [[nodiscard]] bool line_and_marker_are_the_same_color() const;

        /** True if the marker and marker face have the same color

            @return True if the marker color and marker face color are equal
        */
        [[nodiscard]] bool marker_and_face_are_the_same_color() const;

        /** Touch the parent element */
        void touch();

        /** Color of the line as alpha, red, green and blue values

            The default is blue, `{0, 0, 0.447, 0.741}`.

            @return Color as `{alpha, red, green, blue}` from 0 to 1, where
            alpha 0 is opaque
        */
        [[nodiscard]] const std::array<float, 4> &color() const;

        /** Alpha of the line color

            0 is opaque and 1 is fully transparent.

            @return Alpha from 0 to 1
        */
        [[nodiscard]] float alpha() const;

        /** Set the line color from red, green and blue values

            The alpha is set to 0, so the color is opaque. The color is marked
            as chosen by the user. The marker and marker face also take this
            color, unless the user has set their colors.

            @param color Red, green and blue values from 0 to 1
        */
        void color(const std::array<float, 3> &color);

        /** Set the line color from alpha, red, green and blue values

            The color is marked as chosen by the user. The marker and marker
            face also take this color, unless the user has set their colors.

            @param color Color as `{alpha, red, green, blue}` from 0 to 1,
            where alpha 0 is opaque
        */
        void color(const std::array<float, 4> &color);

        /** Set the line color from a list of values

            A list of 3 values is red, green and blue, with alpha 0. A list of
            4 values is alpha, red, green and blue. Other sizes leave the color
            unchanged.

            @param color RGB or RGBA values from 0 to 1
        */
        void color(std::initializer_list<float> color);

        /** Set the line color from its name or a single-letter code

            The string is read with `to_array`, so it can be a single-letter
            color code, a color name, "none" or a hex string. The color is
            marked as chosen by the user, and the marker and marker face also
            take this color unless the user has set their colors.

            @param color Color name, single-letter code or hex string
        */
        void color(std::string_view color);

        /** Set the line color from a named color

            The color is marked as chosen by the user, and the marker and
            marker face also take this color unless the user has set their
            colors.

            @param marker_color Named color from `matplot::color`
        */
        void color(enum color marker_color);

        /** Set the alpha of the line color

            0 is opaque and 1 is fully transparent. It does not change the
            alpha of the marker or marker face color.

            @param alpha Alpha from 0 to 1
        */
        void alpha(float alpha);

        /** True if the user has chosen the line color

            When false, the plot picks the next color of the color cycle
            for the line.

            @return True if the line color was chosen by the user
        */
        [[nodiscard]] bool user_color() const;

        /** Set whether the user has chosen the line color

            When false, the plot picks the next color of the color cycle
            for the line.

            @param user_color True if the user has chosen the line color
        */
        void user_color(bool user_color);

        /** Style of the line between points

            The default is `line_style::none`.

            @return Line style of this style
        */
        [[nodiscard]] line_style line_style() const;

        /** Set the style of the line between points

            @param line_style Line style
        */
        void line_style(enum line_style line_style);

        /** Width of the line

            The default is 0.5. The value is the gnuplot "linewidth"
            parameter.

            @return Line width
        */
        [[nodiscard]] float line_width() const;

        /** Set the width of the line

            The value is the gnuplot "linewidth" parameter.

            @param line_width Line width
        */
        void line_width(float line_width);

        /** Shape of the marker drawn at each point

            The default is `marker_style::none`.

            @return Marker style of this style
        */
        [[nodiscard]] enum marker_style marker_style() const;

        /** Set the shape of the marker from a marker style value

            @param marker_style Marker style
        */
        void marker_style(enum marker_style marker_style);

        /** Set the shape of the marker from a marker character

            The first character chooses the style:
            - "+" for plus signs, "o" or "O" for circles, "*" for asterisks,
              "." for points, "x" or "X" for crosses, "s" or "S" for
              squares, "d" or "D" for diamonds, "^" for upward triangles,
              "v" or "V" for downward triangles, ">" for right triangles, "<"
              for left triangles, "p" or "P" for pentagrams and "h" or "H"
              for hexagrams

            Other strings, and empty ones, leave the marker unchanged. Full
            words such as "square" are not read.

            @param marker_style String with a marker character
        */
        void marker_style(std::string_view marker_style);

        /** Shape of the marker drawn at each point

            Same as `marker_style()`.

            @return Marker style of this style
        */
        [[nodiscard]] enum marker_style marker() const;

        /** Set the shape of the marker from a style value or character

            Calls `marker_style` with the value, so the argument can be a
            `marker_style` value or a string with a marker character such as
            "o".

            @tparam T Type of the marker style or marker string
            @param marker Marker style or string with a marker character
        */
        template <class T> void marker(T marker) { marker_style(marker); }

        /** Text of the custom marker

            @return Text of the custom marker, empty by default
        */
        [[nodiscard]] const std::string &custom_marker() const;

        /** Set the text of the custom marker

            With `marker_style::custom`, the plot draws the first character of
            the text at each point.

            @param custom_marker Character to draw for a custom marker
        */
        void custom_marker(std::string_view custom_marker);

        /** Size of the markers

            The default is 6. `plot_string` divides the size by 6 to get
            the gnuplot point size, or by 10 for the marker face.

            @return Marker size
        */
        [[nodiscard]] float marker_size() const;

        /** Set the size of the markers

            The default is 6. `plot_string` divides the size by 6 to get
            the gnuplot point size, or by 10 for the marker face.

            @param marker_size Marker size
        */
        void marker_size(float marker_size);

        /** Color of the markers as alpha, red, green and blue values

            The default is blue, `{0, 0, 0.447, 0.741}`. The marker takes
            the line color when the user sets a line color, until the user
            sets a marker color.

            @return Color as `{alpha, red, green, blue}` from 0 to 1, where
            alpha 0 is opaque
        */
        const std::array<float, 4> &marker_color() const;

        /** Alpha of the marker color

            0 is opaque and 1 is fully transparent.

            @return Alpha from 0 to 1
        */
        float marker_alpha() const;

        /** Set the marker color from red, green and blue values

            The alpha is set to 0, so the color is opaque. The color is
            marked as chosen by the user, and the marker face also takes
            this color unless the user has set a marker face color.

            @param color Red, green and blue values from 0 to 1
        */
        void marker_color(const std::array<float, 3> &color);

        /** Set the marker color from alpha, red, green and blue values

            The color is marked as chosen by the user, and the marker face
            also takes this color unless the user has set a marker face
            color. It does not change the line color.

            @param color Color as `{alpha, red, green, blue}` from 0 to 1,
            where alpha 0 is opaque
        */
        void marker_color(const std::array<float, 4> &color);

        /** Set the marker color from a list of values

            A list of 3 values is red, green and blue, with alpha 0. A list
            of 4 values is alpha, red, green and blue. Other sizes leave the
            color unchanged.

            @param color RGB or RGBA values from 0 to 1
        */
        void marker_color(std::initializer_list<float> color);

        /** Set the marker color from its name or a single-letter code

            The string is read with `to_array`, so it can be a single-letter
            color code, a color name, "none" or a hex string. The color is
            marked as chosen by the user, and the marker face also takes this
            color unless the user has set a marker face color.

            @param color Color name, single-letter code or hex string
        */
        void marker_color(std::string_view color);

        /** Set the marker color from a named color

            The color is marked as chosen by the user, and the marker face also
            takes this color unless the user has set a marker face color.

            @param marker_color Named color from `matplot::color`
        */
        void marker_color(enum color marker_color);

        /** Set the alpha of the marker color

            0 is opaque and 1 is fully transparent.

            @param alpha Alpha from 0 to 1
        */
        void marker_alpha(float alpha);

        /** True if the user has chosen the marker color

            When false, the marker takes the line color when the user sets
            the line color.

            @return True if the marker color was chosen by the user
        */
        bool marker_user_color() const;

        /** Set whether the user has chosen the marker color

            It does not redraw the plot.

            @param user_color True if the user has chosen the marker color
        */
        void marker_user_color(bool user_color);

        /** Color of the marker face as alpha, red, green and blue values

            The default is `{0, 0.84, 1, 1}`. The marker face takes the
            line color and the marker color when the user sets them, until
            the user sets a marker face color.

            @return Color as `{alpha, red, green, blue}` from 0 to 1, where
            alpha 0 is opaque
        */
        const std::array<float, 4> &marker_face_color() const;

        /** Alpha of the marker face color

            0 is opaque and 1 is fully transparent.

            @return Alpha from 0 to 1
        */
        float marker_face_alpha() const;

        /** Set the marker face color from red, green and blue values

            The alpha is set to 0, so the color is opaque. This sets a
            marker face, marks the face color as chosen by the user and
            redraws the plot.

            @param color Red, green and blue values from 0 to 1
        */
        void marker_face_color(const std::array<float, 3> &color);

        /** Set the marker face color from alpha, red, green and blue values

            This sets a marker face, marks the face color as chosen by the
            user and redraws the plot. It does not change the line color or
            the marker color.

            @param color Color as `{alpha, red, green, blue}` from 0 to 1,
            where alpha 0 is opaque
        */
        void marker_face_color(const std::array<float, 4> &color);

        /** Set the marker face color from a list of values

            A list of 3 values is red, green and blue, with alpha 0. A list of
            4 values is alpha, red, green and blue. Other sizes leave the color
            unchanged.

            @param color RGB or RGBA values from 0 to 1
        */
        void marker_face_color(std::initializer_list<float> color);

        /** Set the marker face color from a color name or string

            The string is read with `to_array`, so it can be a single-letter
            color code, a color name, "none" or a hex string. This sets a
            marker face, marks the face color as chosen by the user and
            redraws the plot.

            @param color Color name, single-letter code or hex string
        */
        void marker_face_color(std::string_view color);

        /** Set the marker face color from a named color

            This sets a marker face, marks the face color as chosen by the
            user and redraws the plot.

            @param marker_face_color Named color from `matplot::color`
        */
        void marker_face_color(enum color marker_face_color);

        /** Set the alpha of the marker face color

            0 is opaque and 1 is fully transparent. The plot is redrawn.

            @param alpha Alpha from 0 to 1
        */
        void marker_face_alpha(float alpha);

        /** True if the user has chosen the marker face color

            When false, the marker face takes the line color or the marker
            color when the user sets them.

            @return True if the marker face color was chosen by the user
        */
        bool marker_face_user_color() const;

        /** Set whether the user has chosen the marker face color

            It does not redraw the plot.

            @param user_color True if the user has chosen the face color
        */
        void marker_face_user_color(bool user_color);

        /** True if the marker is filled with a marker face color

            A filled marker uses the filled variant of its gnuplot point
            type. When the marker face color differs from the marker color,
            the fill is drawn on top of the marker. The default is false.

            @return True if the marker has a filled face
        */
        bool marker_face() const;

        /** Set whether the marker is filled with a marker face color

            @param marker_face True to fill the marker face
        */
        void marker_face(bool marker_face);

      private:
        // Function that redraws the owner of the line specification. A copy
        // has no owner, and an assignment keeps the owner it has.
        struct owner_callback {
            owner_callback() = default;
            owner_callback(const owner_callback &) {}
            owner_callback &operator=(const owner_callback &) { return *this; }
            std::function<void()> touch;
        };

        // Line
        std::array<float, 4> color_{0, 0, 0.447f, 0.741f};
        // Did the user provide a color or is the color just a placeholder
        bool user_color_{false};
        enum line_style line_style_ { line_style::none };
        // Did the user provide a line style or is it the default
        bool user_line_style_{false};

        // The axes give a style to the lines without a style of their own
        friend class axes_type;
        void use_default_style(std::string_view expr);
        float line_width_{0.5000};

        // Marker
        enum marker_style marker_style_ { marker_style::none };
        std::array<float, 4> marker_color_{0, 0, 0.447f, 0.741f};
        bool marker_user_color_{false};
        std::string custom_marker_{""};
        float marker_size_{6};

        // Marker face
        std::array<float, 4> marker_face_color_{0, 0.84f, 1., 1.};
        bool marker_face_user_color_{false};
        bool marker_face_ = false;

        // Function to touch the parent element
        owner_callback owner_;
    };

} // namespace matplot

#endif // MATPLOTPLUSPLUS_LINE_SPEC_H
