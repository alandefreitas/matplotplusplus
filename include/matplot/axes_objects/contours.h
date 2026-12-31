//
// Created by Alan Freitas on 2020-07-04.
//

#ifndef MATPLOTPLUSPLUS_CONTOURS_H
#define MATPLOTPLUSPLUS_CONTOURS_H

#include <matplot/detail/config.h>

#include <array>
#include <matplot/util/common.h>
#include <matplot/util/concepts.h>
#include <matplot/util/contourc.h>
#include <matplot/util/handle_types.h>

#include <matplot/core/figure_type.h>

#include <matplot/core/axes_object.h>
#include <matplot/core/line_spec.h>

namespace matplot {
    class axes_type;

    /** Contour plot with lines or filled regions at several heights

        The contour lines are calculated before drawing from the height
        grid, with levels chosen automatically or set by the user. Filled
        contours draw a polygon for each region between two levels.
    */
    class MATPLOT_EXPORTS contours : public axes_object {
      public:
        /** Create a contour plot from x, y and z grids

            Every X column has the same value for all rows, and this value
            increases in the next column. Every Y row has the same value
            for all columns, and this value increases in the next row.
            Higher indices are drawn on top:

            (X[3][0], Y[3][0]) (X[3][1], Y[3][1]) (X[3][2], Y[3][2])
            (X[2][0], Y[2][0]) (X[2][1], Y[2][1]) (X[2][2], Y[2][2])
            (X[1][0], Y[1][0]) (X[1][1], Y[1][1]) (X[1][2], Y[1][2])
            (X[0][0], Y[0][0]) (X[0][1], Y[0][1]) (X[0][2], Y[0][2])

            @param parent Axes where the contours will be drawn
            @param X X grid with one value for each column of Z
            @param Y Y grid with one value for each row of Z
            @param Z Z heights
            @param line_spec Line style string for the contour lines such
            as "r--" (default "")
        */
        contours(class axes_type *parent, const vector_2d &X,
                 const vector_2d &Y, const vector_2d &Z,
                 std::string_view line_spec = "");

        /** Create a contour plot from a z grid with x and y at 1, 2, ...

            The x positions are 1 to the number of columns and the y
            positions are 1 to the number of rows, as a meshgrid.

            @param parent Axes where the contours will be drawn
            @param Z Z heights, one row for each y position
            @param line_spec Line style string for the contour lines such
            as "r--" (default "")
        */
        contours(class axes_type *parent, const vector_2d &Z,
                 std::string_view line_spec = "");

        /** Create contours from an axes handle

            The handle is converted to a raw pointer because there is no
            ownership involved here.

            @param parent Axes handle where the contours will be drawn
            @param args Arguments forwarded to the constructor that takes
            an axes_type pointer
        */
        template <class... Args>
        contours(const axes_handle &parent, Args &&...args)
            : contours(parent.get(), std::forward<Args>(args)...) {}

        virtual ~contours() = default;

      public /* mandatory virtual functions */:
        /** Create the gnuplot command for the style of contour labels

            @return Gnuplot command that sets a filled text box with
            margins 0.5, 0.5, no border and line width 1.0
        */
        std::string set_variables_string() override;

        /** Create the gnuplot command to draw the contours

            Filled contours draw one filled curve for each polygon, with
            the color interpolated from the axes colormap. Without a manual
            color, contour lines take their color from the colormap, except
            in filled contours when colormap_line_when_filled() is false,
            where they are drawn in black. When contour_text() is true, one
            label plot is added for each contour line.

            @return Gnuplot command with one plot for each filled region,
            contour line and set of labels, separated by commas
        */
        std::string plot_string() override;

        /** Create the gnuplot key entries for the contour lines

            Without a manual color, each key entry takes a color from the
            axes colormap.

            @param title Legend text used for each contour line
            @return Gnuplot key entries, one for each contour line,
            separated by commas
        */
        std::string legend_string(std::string_view title) override;

        /** Create the gnuplot inline data for the contours

            Filled contours write a block for each parent polygon and each
            hole, plus blocks that hide groups of rows or columns without
            finite values. Contour lines write a block for each line, with
            empty lines between segments. When contour_text() is true, one
            block of label positions and angles is added for each contour
            line.

            @return Inline data blocks for the gnuplot plot
        */
        std::string data_string() override;

        /** Check whether the contours need a colormap

            @return Always true
        */
        bool requires_colormap() override;

        /** Get the maximum x value of the grid

            @return Largest value in the X grid
        */
        double xmax() override;

        /** Get the minimum x value of the grid

            @return Smallest value in the X grid
        */
        double xmin() override;

        /** Get the maximum y value of the grid

            @return Largest value in the Y grid
        */
        double ymax() override;

        /** Get the minimum y value of the grid

            @return Smallest value in the Y grid
        */
        double ymin() override;

        /** Get the category of the axes the contours belong to

            @return Always axes_category::two_dimensional
        */
        enum axes_object::axes_category axes_category() override;

      public /* getters and setters */:
        /** Set the line style of the contour lines from a plot string

            @param line_spec Line style string such as "r--"
            @return Reference to this object, so calls can be chained
        */
        class contours &line_style(std::string_view line_spec);

        /** Get the line style of the contour lines

            @return Line style of the contour lines
        */
        const matplot::line_spec &line_spec() const;

        /** Get a reference to the line style of the contour lines

            @return Reference to the line style of the contour lines
        */
        matplot::line_spec &line_spec();

        /** Set the line style of the contour lines

            @param line_spec Line style for the contour lines
            @return Reference to this object, so calls can be chained
        */
        class contours &line_spec(const class line_spec &line_spec);

        /** Get the Y grid

            @return Y grid with one value for each row of Z
        */
        const vector_2d &Y_data() const;

        /** Set the Y grid

            The contours are calculated again. If X, Y and Z have different
            shapes for a while, as when they are replaced one by one, the
            previous grid is drawn until the shapes match.

            @param Y_data Y grid with one value for each row of Z
            @return Reference to this object, so calls can be chained
        */
        class contours &Y_data(const vector_2d &Y_data);

        /** Get the X grid

            @return X grid with one value for each column of Z
        */
        const vector_2d &X_data() const;

        /** Set the X grid

            The contours are calculated again. If X, Y and Z have different
            shapes for a while, as when they are replaced one by one, the
            previous grid is drawn until the shapes match.

            @param X_data X grid with one value for each column of Z
            @return Reference to this object, so calls can be chained
        */
        class contours &X_data(const vector_2d &X_data);

        /** Get the Z grid of heights

            @return Z heights, one row for each y position
        */
        const vector_2d &Z_data() const;

        /** Set the Z grid of heights

            The contours are calculated again. If X, Y and Z have different
            shapes for a while, as when they are replaced one by one, the
            previous grid is drawn until the shapes match.

            @param Z_data Z heights, one row for each y position
            @return Reference to this object, so calls can be chained
        */
        class contours &Z_data(const vector_2d &Z_data);

        /** Get the x grid

            Same as X_data().

            @return X grid with one value for each column of Z
        */
        const vector_2d &x_data() const;

        /** Set the x grid

            Same as X_data(const vector_2d &).

            @param x_data X grid with one value for each column of Z
            @return Reference to this object, so calls can be chained
        */
        class contours &x_data(const vector_2d &x_data);

        /** Get the y grid

            Same as Y_data().

            @return Y grid with one value for each row of Z
        */
        const vector_2d &y_data() const;

        /** Set the y grid

            Same as Y_data(const vector_2d &).

            @param y_data Y grid with one value for each row of Z
            @return Reference to this object, so calls can be chained
        */
        class contours &y_data(const vector_2d &y_data);

        /** Get the z grid of heights

            Same as Z_data().

            @return Z heights, one row for each y position
        */
        const vector_2d &z_data() const;

        /** Set the z grid of heights

            Same as Z_data(const vector_2d &).

            @param z_data Z heights, one row for each y position
            @return Reference to this object, so calls can be chained
        */
        class contours &z_data(const vector_2d &z_data);

        /** Check whether the contour levels are labelled on the lines

            @return True if the level value is written on the contour lines
            (default false)
        */
        bool contour_text() const;

        /** Set whether the contour levels are labelled on the lines

            @param contour_text True to write the level value on the contour
            lines, false to hide the labels

            @return Reference to this object, so calls can be chained
        */
        class contours &contour_text(bool contour_text);

        /** Get the font size of the contour labels

            @return Font size of the contour labels, or the axes font size
            when not set
        */
        float font_size() const;

        /** Set the font size of the contour labels

            @param font_size Font size of the contour labels
            @return Reference to this object, so calls can be chained
        */
        class contours &font_size(const float &font_size);

        /** Get the font of the contour labels

            @return Font of the contour labels, or the axes font when not
            set
        */
        const std::string font() const;

        /** Set the font of the contour labels

            @param font Font name of the contour labels
            @return Reference to this object, so calls can be chained
        */
        class contours &font(std::string_view font);

        /** Get the font weight of the contour labels

            @return Font weight of the contour labels (default "normal")
        */
        const std::string &font_weight() const;

        /** Set the font weight of the contour labels

            "bold" writes the level values in bold. "normal" puts the level
            values in a box when the contours are not filled.

            @param font_weight Font weight of the contour labels
            @return Reference to this object, so calls can be chained
        */
        class contours &font_weight(std::string_view font_weight);

        /** Get the color of the contour labels

            @return Color of the contour labels as alpha, red, green and
            blue values (default opaque black)
        */
        const color_array &font_color() const;

        /** Set the color of the contour labels

            @param font_color Color as an array of alpha, red, green and
            blue values

            @return Reference to this object, so calls can be chained
        */
        class contours &font_color(const color_array &font_color);

        /** Set the contour label color from a color name

            The string can be a color name such as "red", a single color
            character such as "r", or a hexadecimal color string.

            @param font_color Color name, single character or hex string
            @return Reference to this object, so calls can be chained
        */
        class contours &font_color(std::string_view font_color);

        /** Check whether the contours are visible

            @return True if the contours are visible (default true)
        */
        bool visible() const override;

        /** Set whether the contours are visible

            The figure is redrawn.

            @param visible True to show the contours, false to hide them
            @return Reference to this object, so calls can be chained
        */
        class contours &visible(bool visible);

        /** Get the number of contour levels

            @return Number of contour levels, or 0 when the number is
            chosen automatically (default 0)
        */
        size_t n_levels() const;

        /** Set the number of contour levels

            The contour levels are calculated again from the data. A value
            of 0 restores the automatic number of levels: 7 for line
            contours and 10 for filled contours.

            @param n_levels Number of contour levels, or 0 to choose
            automatically

            @return Reference to this object, so calls can be chained
        */
        class contours &n_levels(size_t n_levels);

        /** Get the contour levels

            @return Height of each contour level
        */
        const std::vector<double> &levels() const;

        /** Set the contour levels

            The values are sorted and duplicates are removed. When the list
            is empty, the levels are chosen automatically from the data.

            @param levels Height of each contour level
            @return Reference to this object, so calls can be chained
        */
        class contours &levels(const std::vector<double> &levels);

        /** Check whether the contours are filled

            @return True if the regions between levels are filled (default
            false)
        */
        bool filled() const;

        /** Set whether the contours are filled

            Filled contours draw a colored polygon between each pair of
            neighboring levels and need at least 2 levels.

            @param filled True to fill the regions between levels, false to
            draw contour lines only

            @return Reference to this object, so calls can be chained
        */
        class contours &filled(bool filled);

        /** Check whether filled contours color their lines from the colormap

            @return True if the contour lines of filled contours take their
            color from the colormap (default false)
        */
        bool colormap_line_when_filled() const;

        /** Set whether filled contours color their lines from the colormap

            When false and no color was set, the contour lines of filled
            contours are drawn in black.

            @param colormap_line_when_filled True to color the contour
            lines from the colormap, false to draw them in black

            @return Reference to this object, so calls can be chained
        */
        class contours &
        colormap_line_when_filled(bool colormap_line_when_filled);

      public /* getters and setters bypassing the line_spec */:
        /** Get the line width of the contour lines

            @return Line width of the contour lines
        */
        float line_width() const;

        /** Set the line width of the contour lines

            @param line_width Line width of the contour lines
            @return Reference to this object, so calls can be chained
        */
        class contours &line_width(float line_width);

        /** Get the color of the contour lines

            @return Color of the contour lines as alpha, red, green and
            blue values
        */
        const std::array<float, 4> &color() const;

        /** Set the color of the contour lines

            @param c Color as an array of three or four values, a color
            name, a hexadecimal string or a color enum value

            @return Reference to this object, so calls can be chained
        */
        template <class T> contours &color(T c) {
            line_spec().color(c);
            return *this;
        }

        /** Set the color of the contour lines from a list of values

            Three values are red, green and blue of an opaque color. Four
            values are alpha, red, green and blue.

            @param c Three values (red, green, blue) or four values (alpha,
            red, green, blue)

            @return Reference to this object, so calls can be chained
        */
        inline class contours &color(std::initializer_list<float> c) {
            line_spec().color(c);
            return *this;
        }

      protected:
        /** Calculate the contour levels and lines when they are missing */
        void make_sure_data_is_preprocessed();

        /** Remove the levels, layers and lines calculated from the data

            Manual contour levels and a manual number of levels are kept.
        */
        void clear_preprocessed_data();

        /** Check whether a filled contour segment is a lower level

            Compares the Z values on both sides of the segment to find
            whether higher values are on the left, which makes it a lower
            level.

            @param line_index Index into the filled contour lines
            @param segment_begin Index of the first point of the segment
            @param segment_end Index after the last point of the segment
            @return True for a lower level, false for an upper level or
            when the segment is outside the grid
        */
        bool is_lower_level(size_t line_index, size_t segment_begin,
                            size_t segment_end);

        /** Check whether a hole of a filled polygon stays empty

            The region below the first level has no color when the user sets
            the levels.

            @param line_index Index into the filled contour lines
            @param is_lower True when the values in the hole are lower than
            the values around it

            @return True when the hole has the color of the axes
        */
        bool is_empty_region(size_t line_index, bool is_lower) const;

        /** Generate border points to close a filled polygon across borders

            When a filled polygon starts and ends on different borders of
            the plot, the polygon is completed by going around the corners
            of the plot border.

            @param start_x X of the first point of the segment
            @param start_y Y of the first point of the segment
            @param end_x X of the last point of the segment
            @param end_y Y of the last point of the segment
            @param x_min Left border of the plot
            @param x_max Right border of the plot
            @param y_min Bottom border of the plot
            @param y_max Top border of the plot
            @param is_parent True for a parent polygon, false for a hole;
            parents go anticlockwise and holes go clockwise

            @return Pair of x and y coordinates of the border corners, empty
            when a point is not on a border or both points are on the same
            border
        */
        std::pair<vector_1d, vector_1d>
        fill_border_jump(double start_x, double start_y, double end_x,
                         double end_y, double x_min, double x_max, double y_min,
                         double y_max, bool is_parent);

      public:
        /** Levels added outside the data range for filled contours

            Filled contours need the region below the lowest level and the
            region above the highest level, so a level can be added below
            the minimum, above the maximum, both or neither.
        */
        enum class extend_option {
            /** No level outside the data range */
            neither,
            /** Add a level below the minimum of the data */
            min,
            /** Add a level above the maximum of the data */
            max,
            /** Add a level below the minimum and above the maximum */
            both,
        };

        /** Calculate automatic contour levels between z_min and z_max

            Similar to the algorithm for automatic histogram edges, but the
            levels outside [z_min, z_max] are removed. Zero is added when it
            falls in the range. The lowest level is removed for
            extend_option::min or extend_option::both, and the highest
            level for extend_option::max or extend_option::both, because
            extended levels are added later.

            @param z_min Smallest height of the data
            @param z_max Largest height of the data
            @param n_levels_ Target number of contour levels
            @param ext End that will be extended later (default neither)
            @return Contour levels in increasing order
        */
        static std::vector<double>
        determine_contour_levels(double z_min, double z_max, size_t n_levels_,
                                 extend_option ext = extend_option::neither);

        /** Calculate automatic contour levels from a grid of heights

            @param Z Grid of heights, one row for each y position
            @param n_levels_ Target number of contour levels
            @param ext End that will be extended later (default neither)
            @return Contour levels in increasing order
        */
        static std::vector<double>
        determine_contour_levels(const vector_2d &Z, size_t n_levels_,
                                 extend_option ext = extend_option::neither);

        /** Return ``(lowers, uppers)`` levels for filled contours. */
        std::pair<vector_1d, vector_1d> get_lowers_and_uppers();

        /** Set the contour levels and layers for the current data

            When levels() is empty, calculates the levels from the data with
            n_levels() levels. Throws std::logic_error when the levels are
            not increasing or when filled contours have fewer than 2 levels.
            Copies the levels with the extended levels and, for filled
            contours, sets each layer to the middle value between two
            levels.
        */
        void process_contour_levels();

        /** Set the default grids, check their shapes and find zmin and zmax

            When the X or Y grid is empty, sets both with initialize_x_y().
            Otherwise checks the shapes with check_xyz(). Then finds the
            minimum and maximum value in Z.
        */
        void initialize_preprocessed_data();

        /** Read the grid again if a setter replaced X, Y or Z

            While the shapes of X, Y and Z do not match, the previous grid
            is kept.
        */
        void maybe_update_grid();

        /** Check that the X, Y and Z grids have matching shapes

            Throws std::invalid_argument when Z has fewer than 2 rows or 2
            columns, when X does not have the same number of rows as Z, when
            X has more columns than Z, and the same for Y.
        */
        void check_xyz();

        /** Set the X and Y grids from 1 to the number of columns and rows

            The x positions are 1 to the number of columns of Z and the y
            positions are 1 to the number of rows, as a meshgrid.
        */
        void initialize_x_y();

        /** Calculate all contour lines and filled polygons

            For filled contours, calculates a filled line for each pair of
            neighboring levels, splits it into parent polygons with holes
            and sorts the parents by bounding rectangle area, with ties
            broken by polygon area. Then calculates one contour line for
            each level.
        */
        void process_all_segs_and_all_kinds();

        /** Get the minimum Z value of the data

            @return Smallest value in Z
        */
        double zmin() override;

        /** Get the maximum Z value of the data

            @return Largest value in Z
        */
        double zmax() override;

      protected:
        /** Pre-processed contour lines */
        std::vector<QuadContourGenerator::vertices_list_type> lines_;

        /** Pre-processed contour lines for filled plots
            This uses another algorithm for pairs of levels
            We generate the lines twice for filled plots because
            the closed polygons of filled plots are not good enough
            to represent everything.
            Also, this makes it much easier to label the unfilled lines.
        */
        std::vector<QuadContourGenerator::vertices_list_type> filled_lines_;

        /** These codes indicate what's happening in a filled line
            Starting a polygon, closing a polygon, or middle of a polygon
        */
        std::vector<QuadContourGenerator::codes_list_type> codes_;

        /** Object with the algorithm to generate contour lines */
        QuadContourGenerator contour_generator_;

        /** True if X and Y are the column and row indices of Z */
        bool automatic_xy_{false};
        /** True if a setter changed the grid after contour_generator_ */
        bool grid_changed_{false};

        /** Index of a filled contour line */
        using level_index_type = size_t;

        /** Index of the first point of a filled contour segment */
        using begin_index_type = size_t;

        /** Index after the last point of a filled contour segment */
        using end_index_type = size_t;

        /** Area of the bounding rectangle of a parent filled segment */
        using area_type = double;

        /** Filled contour segment as a line index and a range of points */
        using line_segment_type =
            std::tuple<level_index_type, begin_index_type, end_index_type>;

        /** Parent filled segment with its holes and bounding rectangle area */
        using parent_and_children_type =
            std::tuple<line_segment_type, std::vector<line_segment_type>,
                       area_type>;
        std::vector<parent_and_children_type> line_segments_;

      protected:
        /** Line style */
        class line_spec line_spec_;

        /** Data in the xlim */
        vector_2d X_data_{};
        vector_2d Y_data_{};
        vector_2d Z_data_{};

        /** Parameters */
        size_t n_levels_{0};
        bool manual_n_levels_{false};
        std::vector<double> levels_{};
        bool manual_levels_{false};
        /** Contour levels with extended levels for drawing

            Same as levels() plus a level far below the minimum when the
            minimum is extended and a level far above the maximum when the
            maximum is extended.
        */
        std::vector<double> _levels{};
        std::vector<double> layers_ = {};

        /** Style */
        bool filled_{false};
        vector_1d linewidths_ = {};
        bool antialiased_ = false;
        /** Corner mask passed to the contour generator, always false

            When true, a grid cell with exactly one masked corner is cut
            along the diagonal. No mask is passed to the generator and this
            value is never changed.
        */
        bool _corner_mask = false;
        bool colormap_line_when_filled_ = false;

        /** Pre-processed data */
        std::vector<class line_spec> linestyles_{};
        vector_1d extent_ = {};
        std::vector<color_array> cmap_ = {};
        std::vector<color_array> colors_ = {};
        double norm_ = NaN;
        double vmin_ = NaN;
        double vmax_ = NaN;
        extend_option extend_ = extend_option::neither;
        size_t nchunk_ = 0;
        double zmin_{NaN};
        double zmax_{NaN};

        /** Text around the lines */
        bool contour_text_{false};
        std::optional<float> font_size_{std::nullopt};
        std::optional<std::string> font_{std::nullopt};
        std::string font_weight_{"normal"};
        color_array font_color_{0, 0, 0, 0};

        /** True if visible */
        bool visible_{true};
    };

} // namespace matplot

#endif // MATPLOTPLUSPLUS_CONTOURS_H
