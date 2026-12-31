//
// Created by Alan Freitas on 2020-07-04.
//

#ifndef MATPLOTPLUSPLUS_LEGEND_H
#define MATPLOTPLUSPLUS_LEGEND_H

#include <array>
#include <matplot/core/line_spec.h>
#include <matplot/util/handle_types.h>
#include <optional>
#include <string>
#include <vector>

namespace matplot {
    class axes_type;

    /** Legend that names the plot objects in an axes

        A legend holds one string for each plot object and the settings
        for the gnuplot key: position, layout, border, title and font.
    */
    class MATPLOT_EXPORTS legend {
      public:
        /** Horizontal alignment of the legend

            The value is passed to gnuplot as the left, center or right
            option of the `set key` command.
        */
        enum class horizontal_alignment {
            /** Legend is aligned to the left */
            left,
            /** Legend is centered horizontally */
            center,
            /** Legend is aligned to the right */
            right,
        };

        /** Vertical alignment of the legend

            The value is passed to gnuplot as the top, center or bottom
            option of the `set key` command.
        */
        enum class vertical_alignment {
            /** Legend is aligned to the top */
            top,
            /** Legend is centered vertically */
            center,
            /** Legend is aligned at the bottom */
            bottom,
        };

        /** Combined horizontal and vertical alignment of the legend

            Each value combines one horizontal_alignment value and one
            vertical_alignment value.
        */
        enum class general_alignment {
            /** Legend is aligned at the top left */
            topleft,
            /** Legend is aligned at the top center */
            top,
            /** Legend is aligned at the top right */
            topright,
            /** Legend is aligned at the left center */
            left,
            /** Legend is centered in the axes */
            center,
            /** Legend is aligned at the right center */
            right,
            /** Legend is aligned at the bottom left */
            bottomleft,
            /** Legend is aligned at the bottom center */
            bottom,
            /** Legend is aligned at the bottom right */
            bottomright,
        };

      public:
        /** Create a legend with no parent axes

            The legend is not attached to an axes, so functions that use
            the parent axes, such as touch(), are not safe to call on it.
        */
        legend() = default;
        /** Create a legend for an axes with the default names

            When the axes already has plot objects, each object gets the
            name "data1", "data2", ... in the order it was added.

            @param parent Axes where the legend is drawn
        */
        legend(class axes_type *parent);
        /** Create a legend from a list of names

            When the list is empty and the axes already has plot objects,
            each object gets the name "data1", "data2", ... in the order
            it was added.

            @param parent Axes where the legend is drawn
            @param names Legend text, one for each plot object
        */
        legend(class axes_type *parent,
               std::initializer_list<std::string> names);
        /** Create a legend from a vector of names

            When the vector is empty and the axes already has plot
            objects, each object gets the name "data1", "data2", ... in
            the order it was added.

            @param parent Axes where the legend is drawn
            @param names Legend text, one for each plot object
        */
        legend(class axes_type *parent, const std::vector<std::string> &names);

      public /* useful functions */:
        /** Tell the parent axes that the legend changed

            The parent axes tells its figure to redraw unless the figure
            is in quiet mode.
        */
        void touch();
        /** Get the legend text at a position

            The position must be less than size().

            @param index Position in the legend text
            @return Legend text at the position
        */
        const std::string &operator[](size_t index) const;
        /** Get a reference to the legend text at a position

            The position must be less than size().

            @param index Position in the legend text
            @return Reference to the legend text, which can be changed
        */
        std::string &operator[](size_t index);
        /** Check whether the legend has no text

            Plot objects with their own display_name still appear in the
            legend when the legend text is empty.

            @return True when the legend has no text; true by default
        */
        bool empty() const;
        /** Get the number of legend text strings

            Plot objects with their own display_name do not count.

            @return Number of strings in the legend
        */
        size_t size() const;
        /** Get an iterator to the first legend text

            The strings are in the order they were set.

            @return Iterator to the first string, or end() when the legend
            is empty
        */
        std::vector<std::string>::const_iterator begin() const;
        /** Get a mutable iterator to the first legend text

            @return Iterator that allows the legend strings to be changed
        */
        std::vector<std::string>::iterator begin();
        /** Get an iterator past the last legend text

            @return Iterator past the last string
        */
        std::vector<std::string>::const_iterator end() const;
        /** Get a mutable iterator past the last legend text

            @return Iterator past the last string, which allows the legend
            strings to be changed
        */
        std::vector<std::string>::iterator end();

      public /* getter and setters */:
        /** Get a reference to the legend text for each plot object

            @return Reference to the legend text, which can be changed
        */
        std::vector<std::string> &strings();
        /** Get the legend text for each plot object

            A plot object with its own display_name is named by that text
            instead of the legend text.

            @return Legend text, one string for each plot object
        */
        const std::vector<std::string> &strings() const;
        /** Set the legend text for each plot object

            @param strings Legend text, one string for each plot object
        */
        void strings(const std::vector<std::string> &strings);

        /** Set whether the legend is drawn inside the axes

            When false, the legend is drawn outside the plot border.

            @param inside True to draw the legend inside the axes, false
            to draw it outside
        */
        void inside(bool inside);
        /** Check whether the legend is drawn inside the axes

            @return True when the legend is inside the axes; true by
            default
        */
        bool inside() const;

        /** Check whether the legend label is drawn after its sample

            @return True when the sample is drawn before the label; true
            by default
        */
        bool label_after_sample() const;
        /** Set whether the legend label is drawn after its sample

            When false, the label is drawn before the line sample.

            @param label_after_sample True to draw the sample first, false
            to draw the label first
        */
        void label_after_sample(bool label_after_sample);

        /** Check whether the legend border is drawn

            @return True when the border is drawn; true by default
        */
        bool box() const;
        /** Set whether the legend border is drawn

            The border is drawn only when box_line() has a line.

            @param box True to draw the border around the legend, false to
            hide it
        */
        void box(bool box);

        /** Get the line style of the legend border

            The default is a black solid line.

            @return Line style of the legend border
        */
        const line_spec &box_line() const;
        /** Get a reference to the line style of the legend border

            @return Reference to the line style, which can be changed
        */
        line_spec &box_line();
        /** Set the line style of the legend border

            The border is drawn only when box() is true and the style has
            a line.

            @param box_line Line style of the legend border
        */
        void box_line(const line_spec &box_line);

        /** Check whether the legend entries are stacked vertically

            @return True when the entries are stacked vertically; true by
            default
        */
        bool vertical() const;
        /** Set whether the legend entries are stacked vertically

            When false, the entries are laid out in a horizontal row.

            @param vertical True to stack the entries vertically, false to
            lay them out horizontally
        */
        void vertical(bool vertical);

        /** Check whether the legend entries are laid out horizontally

            @return True when the entries are laid out horizontally; false
            by default
        */
        bool horizontal() const;
        /** Set whether the legend entries are laid out horizontally

            This is the opposite of vertical().

            @param horizontal True to lay the entries out horizontally,
            false to stack them vertically
        */
        void horizontal(bool horizontal);

        /** Get the horizontal and vertical alignment of the legend

            The result combines horizontal_location() and
            vertical_location().

            @return Combined alignment of the legend; top right by default
        */
        general_alignment location() const;
        /** Set the horizontal and vertical alignment of the legend

            Sets horizontal_location() and vertical_location() from one
            combined value.

            @param alignment Combined alignment of the legend
        */
        void location(general_alignment alignment);

        /** Get the horizontal alignment of the legend

            @return Horizontal alignment of the legend; right by default
        */
        horizontal_alignment horizontal_location() const;
        /** Set the horizontal alignment of the legend

            The figure is redrawn.

            @param horizontal_location Horizontal alignment of the legend
        */
        void horizontal_location(horizontal_alignment horizontal_location);

        /** Get the vertical alignment of the legend

            @return Vertical alignment of the legend; top by default
        */
        vertical_alignment vertical_location() const;
        /** Set the vertical alignment of the legend

            The figure is redrawn.

            @param vertical_location Vertical alignment of the legend
        */
        void vertical_location(vertical_alignment vertical_location);

        /** Check whether the legend position is set manually

            @return True when the legend uses position(); false by default
        */
        bool manual_position() const;
        /** Set whether the legend position is set manually

            When true, the legend is placed at the position from
            position().

            @param manual_position True to place the legend manually,
            false to place it with the location alignment
        */
        void manual_position(bool manual_position);

        /** Get the position of the legend

            The position is used when manual_position() is true.

            @return Position as `{x, y}`; `{0, 0}` by default
        */
        const std::array<float, 2> &position() const;
        /** Set the position of the legend

            Switches manual_position() to true. The values are passed to
            gnuplot as the `at` position of the key.

            @param position Position as `{x, y}`
        */
        void position(const std::array<float, 2> &position);

        /** Check whether the legend entries are listed in reverse order

            @return True when the entries are listed in reverse order;
            false by default
        */
        bool invert() const;
        /** Set whether the legend entries are listed in reverse order

            @param invert True to list the legend entries in reverse
            order, false to list them in their normal order
        */
        void invert(bool invert);

        /** Get the number of columns in the legend layout

            0 means the number of columns is not set.

            @return Number of columns in the legend layout; 0 by default
        */
        size_t num_columns() const;
        /** Set the number of columns in the legend layout

            Setting the number of columns resets num_rows() to 0. The axes
            divides the number of legend entries by this value, rounds up,
            and passes the result to gnuplot as the maximum number of rows.

            @param num_columns Number of columns; 0 clears the layout
        */
        void num_columns(size_t num_columns);

        /** Get the number of rows in the legend layout

            0 means the number of rows is not set.

            @return Number of rows in the legend layout; 0 by default
        */
        size_t num_rows() const;
        /** Set the number of rows in the legend layout

            Setting the number of rows resets num_columns() to 0. The
            value is passed to gnuplot as the maximum number of rows.

            @param num_rows Number of rows; 0 clears the layout
        */
        void num_rows(size_t num_rows);

        /** Check whether the legend is drawn

            @return True when the legend is drawn; true by default
        */
        bool visible() const;
        /** Set whether the legend is drawn

            When a legend without text becomes visible again, the plot objects
            in the axes get the names "data1", "data2", ... in the order they
            were added. A hidden legend is not drawn.

            @param visible True to draw the legend, false to hide it
        */
        void visible(bool visible);

        /** Get the title of the legend

            @return Title of the legend; empty by default
        */
        const std::string &title() const;
        /** Set the title of the legend

            An empty title removes the title. When font_weight() is
            "bold", the title is drawn in bold.

            @param title Title drawn at the top of the legend
        */
        void title(std::string_view title);

        /** Get the font family of the legend text and title

            Only backends that support fonts use the font family.

            @return Font family name; the font of the axes by default
        */
        const std::string &font_name() const;
        /** Set the font family of the legend text and title

            Only backends that support fonts use the font family.

            @param font_name Font family name
        */
        void font_name(std::string_view font_name);

        /** Get the font size of the legend text and title

            Only backends that support fonts use the font size. The title
            font size is truncated to a whole number.

            @return Font size in points; by default, 1.1 times the font size
            of the axes, which is 11
        */
        float font_size() const;
        /** Set the font size of the legend text and title

            Only backends that support fonts use the font size.

            @param font_size Font size in points
        */
        void font_size(float font_size);

        /** Get the font angle of the legend text

            @return Font angle; "normal" by default
        */
        const std::string &font_angle() const;
        /** Set the font angle of the legend text

            It is the angle of the title and of the entries: "normal" or
            "italic".

            @param font_angle Font angle string
        */
        void font_angle(std::string_view font_angle);

        /** Get the font weight of the legend title

            @return Font weight of the legend title; "bold" by default
        */
        const std::string &font_weight() const;
        /** Set the font weight of the legend title

            Only "bold" (case-insensitive) changes the drawing: the
            legend title is drawn in bold. The legend entries keep the
            normal font weight.

            @param font_weight Font weight string
        */
        void font_weight(std::string_view font_weight);

        /** Get the text color of the legend

            Only backends that support fonts use the text color.

            @return Text color as alpha, red, green and blue values from 0
            to 1; opaque black by default
        */
        const color_array &text_color() const;
        /** Set the text color of the legend

            The color applies to the legend entries and the title. Only
            backends that support fonts use the text color.

            @param text_color Color as `{alpha, red, green, blue}` from 0
            to 1, where alpha 0 is opaque
        */
        void text_color(const color_array &text_color);
        /** Set the text color of the legend from a color value

            Accepts a `matplot::color`, a color name such as `"red"`, or a
            vector of 1, 3 or 4 channel values.

            @param c Color converted with `to_array`
        */
        template <class T> void text_color(T c) { text_color(to_array(c)); }

        /** Check whether the legend hides the plot behind it

            @return True when the legend is opaque; true by default
        */
        bool opaque() const;
        /** Set whether the legend hides the plot behind it

            An opaque legend covers the plot lines behind the legend. When
            false, the lines show through. The figure is redrawn.

            @param opaque True to make the legend opaque, false to make it
            transparent
        */
        void opaque(bool opaque);

      private:
        // The keys
        std::vector<std::string> strings_{};
        std::string title_{""};

        // Positioning
        bool inside_{true};
        bool manual_position_{false};
        std::array<float, 2> position_{0.0, 0.0};
        horizontal_alignment horizontal_location_{horizontal_alignment::right};
        vertical_alignment vertical_location_{vertical_alignment::top};

        // Font
        std::optional<std::string> font_name_{};
        std::optional<float> font_size_{};
        std::string font_angle_{"normal"};
        std::string font_weight_{"bold"};
        color_array text_color_{0., 0, 0, 0};

        // Style
        bool box_{true};
        line_spec box_line_{"k-"};
        // color_array color_{0., 1, 1, 1};
        bool vertical_{true};
        bool label_after_sample_{true};
        bool invert_{false};
        bool visible_{true};
        bool opaque_{true};

        size_t num_columns_{0};
        size_t num_rows_{0};

        // Parent xlim
        friend class axes_type;
        class axes_type *parent_{nullptr};
    };
} // namespace matplot

#endif // MATPLOTPLUSPLUS_LEGEND_H
