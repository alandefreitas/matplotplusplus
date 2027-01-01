//
// Created by Alan Freitas on 16/07/20.
//

#ifndef MATPLOTPLUSPLUS_MATRIX_H
#define MATPLOTPLUSPLUS_MATRIX_H

#include <matplot/detail/config.h>
#include <matplot/core/figure_type.h>
#include <matplot/core/axes_object.h>
#include <matplot/core/axis_type.h>
#include <matplot/core/line_spec.h>
#include <matplot/util/common.h>
#include <matplot/util/concepts.h>
#include <matplot/util/handle_types.h>

namespace matplot {
    class axes_type;

    /** Heatmap or image drawn from a matrix of values or color channels

        A matrix with one channel draws a heatmap or grayscale image whose
        colors come from the axes colormap. Three channels draw an RGB image
        and four channels draw an RGBA image. A row of the matrix is one y
        position and a column is one x position. The constructors reverse
        the y axis, so the first row is drawn at the top.
    */
    class MATPLOT_EXPORTS matrix : public axes_object {
      public:
        /** Normalization of the values of a single matrix before coloring */
        enum class color_normalization {
            /** Values are used as they are */
            none,
            /** Each row is scaled to the range 0 to 1 by its minimum and
                maximum
            */
            rows,
            /** Each column is scaled to the range 0 to 1 by its minimum and
                maximum
            */
            columns
        };

      public:
        explicit matrix(class axes_type *parent);

        /** Create a heatmap from a matrix of values

            The values can be any double. The y axis is reversed, so the
            first row is drawn at the top. Numeric labels are drawn in each
            cell when the cells are large enough to read them.

            @param parent Axes where the matrix is drawn
            @param matrix Values with one row for each y position and one
            column for each x position
        */
        matrix(class axes_type *parent,
               const std::vector<std::vector<double>> &matrix);

        /** Create an image from red, green and blue value matrices

            When the alpha matrix is empty, the image has three channels.

            @param parent Axes where the image is drawn
            @param red_channel Red value of each pixel
            @param green_channel Green value of each pixel
            @param blue_channel Blue value of each pixel
            @param alpha_channel Alpha value of each pixel (default empty
            for an image without alpha)
        */
        matrix(class axes_type *parent,
               const std::vector<std::vector<double>> &red_channel,
               const std::vector<std::vector<double>> &green_channel,
               const std::vector<std::vector<double>> &blue_channel,
               const std::vector<std::vector<double>> &alpha_channel = {});

        /** Create a grayscale image from a channel of pixel values

            The y axis is reversed, so the first row of pixels is drawn at
            the top. Numeric labels are hidden.

            @param parent Axes where the image is drawn
            @param gray_image Gray value of each pixel from 0 to 255, one
            row for each row of pixels
        */
        matrix(class axes_type *parent, const image_channel_t &gray_image);

        /** Create an image from red, green and blue channels of pixels

            When the alpha channel is empty, the image has three channels.
            The y axis is reversed, so the first row of pixels is drawn at
            the top. Numeric labels are hidden.

            @param parent Axes where the image is drawn
            @param red_channel Red value of each pixel from 0 to 255
            @param green_channel Green value of each pixel from 0 to 255
            @param blue_channel Blue value of each pixel from 0 to 255
            @param alpha_channel Alpha value of each pixel from 0 to 255
            (default empty for an image without alpha)
        */
        matrix(class axes_type *parent, const image_channel_t &red_channel,
               const image_channel_t &green_channel,
               const image_channel_t &blue_channel,
               const image_channel_t &alpha_channel = {});

        /** Create an image from a list with one channel per color

            The list can hold one channel for a grayscale image, three
            channels for an RGB image or four channels for an RGBA image.
            The y axis is reversed, so the first row of pixels is drawn at
            the top. Numeric labels are hidden.

            @param parent Axes where the image is drawn
            @param rgb_image One matrix of unsigned char pixel values per
            channel
        */
        matrix(class axes_type *parent, const image_channels_t &rgb_image);

        /** Create a matrix from an axes handle

            The handle is converted to a raw pointer because there is no
            ownership involved here.

            @param parent Axes handle where the matrix is drawn
            @param args Arguments forwarded to the constructor that takes
            an axes_type pointer
        */
        template <class... Args>
        matrix(const axes_handle &parent, Args &&... args)
            : matrix(parent.get(), std::forward<Args>(args)...) {}

        virtual ~matrix() = default;

      public /* mandatory virtual functions */:
        // std::string set_variables_string() override;
        /** Create the gnuplot style to draw the matrix

            The style is "image" for a matrix with fewer than three
            channels and no alpha, "rgbimage" for three channels without
            alpha and "rgbalpha" when the matrix has alpha. When the numeric
            labels are drawn, a black label style and a white label style
            are added.

            @return Gnuplot plot style for the matrix, with the label styles
            when the labels are drawn
        */
        std::string plot_string() override;
        // std::string legend_string(const std::string& title) override;
        /** Create the gnuplot inline data for the matrix

            With more than one channel, writes one line for each pixel with
            its position and channel values. With a single channel, writes
            one line for each cell with its position and value, or its color
            from the axes colormap and alpha value when alpha() is not 0. A
            single channel also writes two blocks of label positions when
            the numeric labels are drawn, one for values up to 70% of the
            range and one for the rest.

            @return Inline data blocks for the gnuplot plot
        */
        std::string data_string() override;
        // std::string unset_variables_string() override;
        /** Get the maximum x value of the matrix

            @return X position of the last column plus half the space
            between columns
        */
        double xmax() override;
        /** Get the minimum x value of the matrix

            @return X position of the first column minus half the space
            between columns
        */
        double xmin() override;
        /** Get the maximum y value of the matrix

            @return Y position of the last row plus half the space between
            rows
        */
        double ymax() override;
        /** Get the minimum y value of the matrix

            @return Y position of the first row minus half the space between
            rows
        */
        double ymin() override;
        /** Get the category of the axes the matrix belongs to

            @return Always axes_object::axes_category::two_dimensional
        */
        enum axes_object::axes_category axes_category() override;

      public /* getters and setters */:
        /** Get the normalization of the matrix values before coloring

            @return Normalization of the matrix values (default
            color_normalization::none)
        */
        color_normalization normalization() const;
        /** Set the normalization of the matrix values before coloring

            The normalization only applies to a matrix with a single channel.
            Images with color channels are not normalized. A row or column
            where all values are equal becomes 0.

            @param normalization Normalization of the matrix values
            @return Reference to this object, so calls can be chained
        */
        class matrix &normalization(color_normalization normalization);

        /** Get the first matrix, which is the red channel of an image

            For a heatmap, which has a single matrix, this is the matrix of
            values.

            @return Matrix of values with one row for each y position and
            one column for each x position
        */
        const std::vector<std::vector<double>> &matrix_r() const;
        /** Set the first matrix, which is the red channel of an image

            For a heatmap, which has a single matrix, this sets the matrix
            of values.

            @param matrix_r Matrix of values with one row for each y
            position and one column for each x position
            @return Reference to this object, so calls can be chained
        */
        class matrix &
        matrix_r(const std::vector<std::vector<double>> &matrix_r);

        /** Get the green channel matrix

            A matrix with fewer than two channels gives an empty matrix.

            @return Matrix of green values with one row for each y position
            and one column for each x position
        */
        const std::vector<std::vector<double>> &matrix_g() const;
        /** Set the green channel matrix

            The matrix is resized to two channels when it has fewer.

            @param matrix_g Matrix of green values with one row for each y
            position and one column for each x position
            @return Reference to this object, so calls can be chained
        */
        class matrix &
        matrix_g(const std::vector<std::vector<double>> &matrix_g);

        /** Get the blue channel matrix

            A matrix with fewer than three channels gives an empty matrix.

            @return Matrix of blue values with one row for each y position
            and one column for each x position
        */
        const std::vector<std::vector<double>> &matrix_b() const;
        /** Set the blue channel matrix

            The matrix is resized to three channels when it has fewer.

            @param matrix_b Matrix of blue values with one row for each y
            position and one column for each x position
            @return Reference to this object, so calls can be chained
        */
        class matrix &
        matrix_b(const std::vector<std::vector<double>> &matrix_b);

        /** Get the alpha channel matrix

            A matrix with fewer than four channels gives an empty matrix.

            @return Matrix of alpha values with one row for each y position
            and one column for each x position
        */
        const std::vector<std::vector<double>> &matrix_a() const;
        /** Set the alpha channel matrix

            The matrix is resized to four channels when it has fewer.

            @param matrix_a Matrix of alpha values with one row for each y
            position and one column for each x position
            @return Reference to this object, so calls can be chained
        */
        class matrix &
        matrix_a(const std::vector<std::vector<double>> &matrix_a);

        /** Check whether the numeric labels are always hidden

            @return True if labels are hidden even when they fit in the cells
            (default false)
        */
        bool always_hide_labels() const;
        /** Set whether the numeric labels are always hidden

            Labels are drawn in each cell of a single matrix when the cells
            are large enough to read them, or when label_font_size() is set.
            When true, they are hidden even in these cases, and
            always_show_labels() becomes false.

            @param always_hide_labels True to never draw numeric labels
            @return Reference to this object, so calls can be chained
        */
        class matrix &always_hide_labels(bool always_hide_labels);

        /** Check whether the numeric labels are always drawn

            @return True if labels are drawn even when they are too small to
            read (default false)
        */
        bool always_show_labels() const;
        /** Set whether the numeric labels are always drawn

            Labels that do not fit in the cells have a smaller font, and they
            are hidden when it is too small to read. When true, they are drawn
            in that small font, and always_hide_labels() becomes false. A
            matrix with the channels of an image has no labels.

            @param always_show_labels True to draw the labels in cells of any
            size
            @return Reference to this object, so calls can be chained
        */
        class matrix &always_show_labels(bool always_show_labels);

        /** Get the format of the numeric labels

            @return Format of the labels, as in printf (default "%.4g")
        */
        const std::string &label_format() const;
        /** Set the format of the numeric labels

            For instance, "%.2f" draws the value 0.6114 as 0.61, and "%.0f%%"
            draws the value 61 as 61%.

            @param label_format Format as in printf, with one conversion for a
            double, such as %f, %e or %g
            @return Reference to this object, so calls can be chained
        */
        class matrix &label_format(std::string_view label_format);

        /** Get the font size of the numeric labels

            @return Font size of the labels, or 0 when it depends on the size
            of the cells (default 0)
        */
        float label_font_size() const;
        /** Set the font size of the numeric labels

            With 0, the labels have the font size of the axes, or a smaller one
            that fits in the cells, and they are hidden when they would be too
            small to read. Any other size is used as it is, and the labels are
            always drawn.

            @param label_font_size Font size of the labels, or 0 to fit the
            cells
            @return Reference to this object, so calls can be chained
        */
        class matrix &label_font_size(float label_font_size);

        /** Get the x position of the first column

            @return X position of the first column (default 1)
        */
        double x() const;
        /** Set the x position of the first column

            @param x X position of the first column
            @return Reference to this object, so calls can be chained
        */
        class matrix &x(double x);

        /** Get the y position of the first row

            @return Y position of the first row (default 1)
        */
        double y() const;
        /** Set the y position of the first row

            @param y Y position of the first row
            @return Reference to this object, so calls can be chained
        */
        class matrix &y(double y);

        /** Get the width of the matrix in x

            The columns are spread from x() at the first column to
            x() + w() - 1 at the last column.

            @return Width of the matrix in x (default the number of columns)
        */
        double w() const;
        /** Set the width of the matrix in x

            The columns are spread from x() at the first column to
            x() + w() - 1 at the last column.

            @param w Width of the matrix in x
            @return Reference to this object, so calls can be chained
        */
        class matrix &w(double w);

        /** Get the height of the matrix in y

            The rows are spread from y() at the first row to y() + h() - 1
            at the last row.

            @return Height of the matrix in y (default the number of rows)
        */
        double h() const;
        /** Set the height of the matrix in y

            The rows are spread from y() at the first row to y() + h() - 1
            at the last row.

            @param h Height of the matrix in y
            @return Reference to this object, so calls can be chained
        */
        class matrix &h(double h);

        /** Get the transparency of the matrix

            @return Transparency from 0 to 1, where 0 is opaque (default 0)
        */
        double alpha() const;
        /** Set the transparency of the matrix

            A non-zero value adds an alpha component when the matrix is
            drawn, even when the matrix has a single channel.

            @param alpha Transparency from 0 to 1, where 0 is opaque
            @return Reference to this object, so calls can be chained
        */
        class matrix &alpha(double alpha);

      public /* functions for matrixes */:
        /** Check whether the matrix has three channels

            @return True if the matrix has exactly three channels
        */
        bool is_rgb() const;

        /** Check whether the matrix has four channels

            @return True if the matrix has exactly four channels
        */
        bool is_rgba() const;

        /** Check whether the matrix has an alpha component

            The matrix has an alpha component when it has four channels or
            when alpha() is not 0. In both cases it is drawn as rgbalpha,
            even when it has a single channel.

            @return True if the matrix has four channels or alpha() is not 0
        */
        bool has_alpha() const;

      private:
        bool should_plot_labels();

        // The font size of the labels, which fits them in the cells when
        // label_font_size() is 0
        float drawn_label_font_size();
        std::string matrix_data_string();
        std::string image_data_string();

        /** True when there is at least one value to draw */
        bool has_values() const {
            return !matrices_.empty() && !matrices_[0].empty() &&
                   !matrices_[0][0].empty();
        }

        /** Distance between columns; a single column has width 1 */
        inline double x_width() {
            const size_t n = matrices_[0][0].size();
            return n > 1 ? (w_ - 1) / static_cast<double>(n - 1) : 1.;
        }

        /** Distance between rows; a single row has height 1 */
        inline double y_width() {
            const size_t n = matrices_[0].size();
            return n > 1 ? (h_ - 1) / static_cast<double>(n - 1) : 1.;
        }

      protected:
        // Main matrix
        std::vector<std::vector<std::vector<double>>> matrices_{};

        // For heatmaps or 1 matrix
        color_normalization normalization_{color_normalization::none};

        // Matrix placement
        double x_{1};
        double y_{1};
        double w_{0.};
        double h_{0.};

        // Style
        bool always_hide_labels_{false};
        bool always_show_labels_{false};
        std::string label_format_{"%.4g"};
        // 0 fits the size of the cells
        float label_font_size_{0.f};
        labels_handle labels_;
        double alpha_ = 0.0;

        bool visible_{true};
    };
} // namespace matplot

#endif // MATPLOTPLUSPLUS_MATRIX_H
