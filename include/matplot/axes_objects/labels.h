//
// Created by Alan Freitas on 16/07/20.
//

#ifndef MATPLOTPLUSPLUS_LABELS_H
#define MATPLOTPLUSPLUS_LABELS_H

#include <matplot/detail/config.h>
#include <matplot/core/figure_type.h>
#include <matplot/core/axes_object.h>
#include <matplot/core/axis_type.h>
#include <matplot/core/line_spec.h>
#include <matplot/util/concepts.h>
#include <matplot/util/handle_types.h>

namespace matplot {
    class axes_type;
    /** Text labels at given positions in a 2D axes

        Each index i gives one label at (x[i], y[i]). The colors vector
        takes the text color of each label from the colormap and the
        sizes vector sets the font size of each label. Rectangles can be
        drawn behind the words. The text, textarrow, textbox, wordcloud
        and pie functions create labels objects.
    */
    class MATPLOT_EXPORTS labels : public axes_object {
      public:
        /** Horizontal alignment of the labels with their positions

            All values except automatic add an alignment keyword to the
            gnuplot command.
        */
        enum alignment {
            /** Text starts at the position and extends to the right */
            left,
            /** Text ends at the position and extends to the left */
            right,
            /** Text is centered on the position */
            center,
            /** No alignment keyword is added to the gnuplot command */
            automatic
        };

      public:
        /** Width of one character in the rectangle behind a label

            The rectangle width is the rounded font size of the label
            times its number of characters times width_factor. wordcloud
            uses it to check whether labels overlap. The value is 0.04.
        */
        static constexpr double width_factor = 0.04;
        /** Height of the rectangle behind a label per point of font size

            The rectangle height is the rounded font size of the label
            times height_factor. wordcloud uses it to check whether labels
            overlap. The value is 0.08.
        */
        static constexpr double height_factor = 0.08;

      public:
        /** Create a labels object without any labels

            @param parent Axes where the labels will be drawn
        */
        explicit labels(class axes_type *parent);
        /** Create labels at the given positions

            Each index i gives one label at x[i] and y[i]. Labels without a
            position are not drawn. The labels, color and sizes vectors give
            the text, the colormap value and the font size of each label.

            @param parent Axes where the labels will be drawn
            @param x X coordinate of each label
            @param y Y coordinate of each label
            @param labels Text of each label
            @param color Colormap value of each label, or empty to use
            color() for all labels
            @param sizes Font size of each label, or empty to use
            font_size() for all labels
        */
        labels(class axes_type *parent, const std::vector<double> &x,
               const std::vector<double> &y,
               const std::vector<std::string> &labels = {},
               const std::vector<double> &color = {},
               const std::vector<double> &sizes = {});

        /** Create a labels object from an axes handle

            The handle is converted to a raw pointer because the labels
            object does not own the axes.

            @param parent Axes handle where the labels will be drawn
            @param args Arguments forwarded to the constructor that takes
            an axes_type pointer
        */
        template <class... Args>
        labels(const axes_handle &parent, Args&&... args)
            : labels(parent.get(), std::forward<Args>(args)...) {}

        virtual ~labels() = default;
      public /* mandatory virtual functions */:
        /** Create the gnuplot objects for the rectangles behind labels

            Each label gets a gnuplot object numbered from 1000, at the
            label position, with a size from the font size and the number
            of characters of the label and a fill from linetype 2. Returns
            an empty string when rectangles() is false.

            @return Gnuplot commands to run before the plot command
        */
        std::string set_variables_string() override;
        /** Create the gnuplot command to draw the labels

            The command is a '-' element with labels, the alignment when
            it is not automatic, the font name and size, and either the
            palette as text color when colors() is not empty or the color
            from color().

            @return Gnuplot plot command for the labels
        */
        std::string plot_string() override;
        // std::string legend_string(const std::string& title) override;
        /** Create the gnuplot inline data for the labels

            Each line gives the x and y position, the escaped text of one label
            and, when colors() is not empty, its colormap value. When sizes()
            is not empty, the text is wrapped in enhanced text with a
            subscript, because gnuplot centers the text as if it had the
            default font size. The sizes are divided by a factor from the x and
            y ranges of the axes when absolute_size() is false. A label without
            a size uses font_size(), and a label without a color value uses the
            first one. The data ends with a line with "e".

            @return Inline data of the labels, one line per label
        */
        std::string data_string() override;
        /** Create the gnuplot commands to unset the label rectangles

            The commands unset the gnuplot objects numbered from 1000
            when rectangles() is true. Returns an empty string otherwise.

            @return Gnuplot commands to run after the plot command
        */
        std::string unset_variables_string() override;
        /** Get the maximum x value of the labels

            @return Largest x plus 0.2 and 0.01 for each character of the
            label at that position, or 10 when there are no x values
        */
        double xmax() override;
        /** Get the minimum x value of the labels

            @return Smallest x minus 0.2, or -10 when there are no x
            values
        */
        double xmin() override;
        /** Get the maximum y value of the labels

            @return Largest y plus 0.2, or 10 when there are no y values
        */
        double ymax() override;
        /** Get the minimum y value of the labels

            @return Smallest y minus 0.2, or -10 when there are no y
            values
        */
        double ymin() override;
        /** Get the category of the axes the labels belong to

            @return Always axes_category::two_dimensional
        */
        enum axes_object::axes_category axes_category() override;

      public /* getters and setters */:
        /** Check whether rectangles are drawn behind the labels

            @return True if rectangles are drawn behind the labels
            (default false)
        */
        bool rectangles() const;
        /** Set whether rectangles are drawn behind the labels

            The rectangles use the sizes in sizes(), or the font size of
            the parent axes when sizes() is empty.

            @param rectangles True to draw rectangles behind the labels
            @return Reference to this object, so calls can be chained
        */
        class labels &rectangles(bool rectangles);

        /** Check whether the label font sizes are absolute

            @return True if the font sizes are absolute (default true)
        */
        bool absolute_size() const;
        /** Set whether the label font sizes are absolute

            When sizes() is not empty and this value is false, each
            label size is divided by a factor that grows with the x and y
            ranges of the axes, so the labels keep their size relative to
            the data. When it is true, the label sizes are used as they
            are.

            @param absolute_size True to use the font sizes as they are
            @return Reference to this object, so calls can be chained
        */
        class labels &absolute_size(bool absolute_size);

        /** Get the alignment of the labels with their positions

            @return Alignment of the labels (default
            alignment::automatic)
        */
        enum alignment alignment() const;
        /** Set the alignment of the labels with their positions

            @param alignment Alignment of the labels
            @return Reference to this object, so calls can be chained
        */
        class labels &alignment(enum alignment alignment);

        /** Get the x coordinate of each label

            @return X coordinate of each label
        */
        const std::vector<double> &x() const;
        /** Set the x coordinate of each label

            @param x X coordinate of each label
            @return Reference to this object, so calls can be chained
        */
        class labels &x(const std::vector<double> &x);

        /** Get the y coordinate of each label

            @return Y coordinate of each label
        */
        const std::vector<double> &y() const;
        /** Set the y coordinate of each label

            @param y Y coordinate of each label
            @return Reference to this object, so calls can be chained
        */
        class labels &y(const std::vector<double> &y);

        /** Get the text of each label

            @return Text of each label
        */
        const std::vector<std::string> &label_values() const;
        /** Set the text of each label

            @param labels Text of each label
            @return Reference to this object, so calls can be chained
        */
        class labels &label_values(const std::vector<std::string> &labels);

        /** Get the colormap value of each label

            @return Colormap value of each label, or an empty vector when
            all labels use color()
        */
        const std::vector<double> &colors() const;
        /** Set the colormap value of each label

            When the vector is not empty, each label takes its text color
            from the colormap of the axes. When it is empty, all labels
            use color(). The vector should have one value per label.

            @param colors Colormap value of each label
            @return Reference to this object, so calls can be chained
        */
        class labels &colors(const std::vector<double> &colors);

        /** Get the font size of each label

            @return Font size of each label, or an empty vector when all
            labels use font_size()
        */
        const std::vector<double> &sizes() const;
        /** Set the font size of each label

            Each label is drawn in its own font size, and the rectangle
            behind it uses the same size when rectangles() is true. The
            vector should have one value per label.

            @param sizes Font size of each label
            @return Reference to this object, so calls can be chained
        */
        class labels &sizes(const std::vector<double> &sizes);

        /** Check whether the labels are visible

            @return True if the labels are visible (default true)
        */
        bool visible() const;
        /** Set whether the labels are visible

            It has no effect on the plot yet.

            @param visible True to show the labels, false to hide them
            @return Reference to this object, so calls can be chained
        */
        class labels &visible(bool visible);

        /** Get the text color of the labels when colors() is empty

            @return Text color as an array of alpha, red, green and blue
            values (default opaque black)
        */
        const color_array &color() const;
        /** Set the text color of the labels when colors() is empty

            @param color Text color as an array of alpha, red, green and
            blue values
            @return Reference to this object, so calls can be chained
        */
        class labels &color(const color_array &color);
        /** Set the text color of the labels from a color value

            The value is converted to an array of alpha, red, green and
            blue values.

            @param c Color as an array of three or four values, a color
            name, a hexadecimal string or a color enum value
            @return Reference to this object, so calls can be chained
        */
        template <class T> labels &color(T c) {
            color(to_array(c));
            return *this;
        }

        /** Get the font of the labels

            @return Font name as a string (default "Helvetica")
        */
        const std::string &font() const;
        /** Set the font of the labels

            @param font Font name
            @return Reference to this object, so calls can be chained
        */
        class labels &font(std::string_view font);

        /** Get the font size of the labels

            @return Font size of the labels (default 10)
        */
        float font_size() const;
        /** Set the font size of the labels

            The plot command truncates the font size to an unsigned
            integer.

            @param font_size Font size of the labels (default 10)
            @return Reference to this object, so calls can be chained
        */
        class labels &font_size(float font_size);

      public /* getters and setters bypassing the line_spec */:
      protected:
        /** Number of labels that have a position

            @return Number of labels that are drawn
        */
        size_t n_labels() const;

        class line_spec line_spec_;
        std::vector<double> x_{};           // x position
        std::vector<double> y_{};           // y position
        std::vector<std::string> labels_{}; // 1
        std::vector<double> colors_{};      // colormap
        std::vector<double> sizes_{};       // colormap
        bool rectangles_{false};            // plot rectangles behind the words
        bool absolute_size_{true};          // reduce font size for
        bool visible_{true};
        enum alignment alignment_ { alignment::automatic };
        std::string font_{"Helvetica"};
        float font_size_{10};
        color_array color_{0, 0, 0, 0};
    };
} // namespace matplot

#endif // MATPLOTPLUSPLUS_LABELS_H
