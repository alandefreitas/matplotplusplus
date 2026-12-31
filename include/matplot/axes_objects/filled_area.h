//
// Created by Alan Freitas on 09/07/20.
//

#ifndef MATPLOTPLUSPLUS_FILLED_AREA_H
#define MATPLOTPLUSPLUS_FILLED_AREA_H

#include <matplot/axes_objects/line.h>
#include <matplot/detail/config.h>

namespace matplot {
    class axes_type;

    /** Filled area plot between a line and a base line

        The curve between the line through x and y and the base line is
        filled with the face color, and the line is drawn over the fill
        with the line style. The fill color comes from face_color() or,
        when it is not set, from the next color in the axes color order.
    */
    class MATPLOT_EXPORTS filled_area : public line {
      public:
        /** Kind of filled area

            @deprecated No function takes these values.
        */
        enum class [[deprecated("no function uses it")]] type {
            /** Vertical direction */
            vertical,
            /** Horizontal direction */
            horizontal,
            /** Both vertical and horizontal directions */
            both,
        };

      public:
        /** Create an empty filled area object

            @param parent Axes where the filled area will be drawn
        */
        explicit filled_area(class axes_type *parent);

        /** Create a filled area plot between y and the base values

            The area is filled from each base value to y. With stacked()
            true, the top of the filled curve adds the y values of the
            filled areas that come after this one in the axes.

            @param parent Axes where the filled area will be drawn
            @param x Positions along the x axis
            @param y Values along the y axis
            @param base_values Y value where the area starts; one value
            for all points or one per point (default {0})
            @param stacked True to stack the area on the other areas
            (default true)
            @param line_spec Gnuplot line style; `"k-"` by default
        */
        filled_area(class axes_type *parent, const std::vector<double> &x,
                    const std::vector<double> &y,
                    const std::vector<double> &base_values = {0.},
                    bool stacked = true, std::string_view line_spec = "k-");

        /** Create a filled area object from an axes handle

            The handle is converted to a raw pointer because there is no
            ownership of the axes.

            @param parent Axes handle where the filled area will be drawn
            @param args Arguments forwarded to the constructor that takes
            an axes_type pointer
        */
        template <class... Args>
        filled_area(const axes_handle &parent, Args &&...args)
            : filled_area(parent.get(), std::forward<Args>(args)...) {}

      public /* override the plotting function for filled_area */:
        /** Create the gnuplot command to draw the filled area

            The command draws the filled curve without border, then the
            base line without markers when plot_base_line() is true and the
            line spec has a line, then the line and markers from the line
            spec.

            When fill_user_color() is false, the first call takes the next
            color from the axes color order as the face color and halves its
            opacity when stacked() is false.

            @return Gnuplot command with the filled curve, the optional
            base line and the line, separated by commas
        */
        std::string plot_string() override;

        /** Create the gnuplot command to draw the area in the legend

            The entry is a box with the face color of the area. Its border
            has the color of the line, and there is no border when the line
            spec has no line.

            @param title Text of the legend entry
            @return Gnuplot command for the entry in the legend
        */
        std::string legend_string(std::string_view title) override;

        /** Create the gnuplot inline data for the filled area

            The data has a block with x, base value and y for the filled curve,
            a block with x and the base value when plot_string() draws the base
            line, and the line data. With stacked() true, the filled curve adds
            the y values of the filled areas that come after this one in the
            axes, and the line data uses these stacked values. Points without a
            finite y value leave an empty line when not stacked, and points
            without finite x and base values leave an empty line in the base
            line block.

            @return Inline data blocks ending with "e"
        */
        std::string data_string() override;

        /** Get the category of the axes the filled area belongs to

            @return Always axes_category::two_dimensional
        */
        enum axes_object::axes_category axes_category() override;

      public /* methods for filled_area only */:
        /** Check whether the area is stacked on the other areas

            @return True if the area is stacked (default true)
        */
        bool stacked() const;

        /** Set whether the area is stacked on the other areas

            With stacking, the top of the filled curve adds the y values
            of the filled areas that come after this one in the axes.

            @param stacked True to stack the area on the other areas
            @return Reference to this object, so calls can be chained
        */
        class filled_area &stacked(bool stacked);

        /** Get the y values where the area starts

            @return Y value where the area starts, one value for all
            points or one per point (default {0})
        */
        const std::vector<double> &base_data() const;

        /** Set the y values where the area starts

            An empty vector starts the area at 0.

            @param base_data One value for all points or one per point; missing
            values are 0
            @return Reference to this object, so calls can be chained
        */
        class filled_area &base_data(const std::vector<double> &base_data);

        /** Check whether the base line is drawn

            @return True if the base line is drawn (default true)
        */
        bool plot_base_line() const;

        /** Set whether the base line is drawn

            The base line is only drawn when the line spec has a line.

            @param plot_base_line True to draw the base line
            @return Reference to this object, so calls can be chained
        */
        class filled_area &plot_base_line(bool plot_base_line);

        /** Get the face color of the area

            Before the first plot without a user face color, the color is
            `{0, 0, 0, 0}`, an opaque black.

            @return Face color as `{alpha, red, green, blue}` from 0 to 1
        */
        const color_array &face_color() const;

        /** Set the face color of the area

            The color is marked as set manually, so the axes does not
            replace it on the next plot.

            @param face_color Color as `{alpha, red, green, blue}` from 0
            to 1
            @return Reference to this object, so calls can be chained
        */
        class filled_area &face_color(const color_array &face_color);

        /** Check whether the face color is not taken from the axes

            The value becomes true also after the first plot, when the
            color was taken from the axes color order.

            @return True if the face color is kept as is
        */
        bool fill_user_color() const;

        /** Set whether the face color is taken from the axes

            When false, the next plot takes the next color from the axes
            color order as the face color.

            @param fill_user_color True to keep the face color, false to
            take it from the axes
            @return Reference to this object, so calls can be chained
        */
        class filled_area &fill_user_color(bool fill_user_color);

      private:
        void maybe_update_face_color();

      protected:
        bool stacked_{true};

        std::vector<double> base_data_{0.};
        bool plot_base_line_{true};

        color_array face_color_{0, 0, 0, 0};
        bool fill_user_color_{false};
    };

} // namespace matplot

#endif // MATPLOTPLUSPLUS_FILLED_AREA_H
