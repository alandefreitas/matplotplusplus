//
// Created by Alan Freitas on 2020-07-04.
//

#ifndef MATPLOTPLUSPLUS_SURFACE_H
#define MATPLOTPLUSPLUS_SURFACE_H

#include <array>
#include <matplot/core/axes_object.h>
#include <matplot/core/figure_type.h>
#include <matplot/core/line_spec.h>
#include <matplot/detail/config.h>
#include <matplot/util/common.h>
#include <matplot/util/concepts.h>
#include <matplot/util/handle_types.h>
#include <optional>

namespace matplot {
    class axes_type;

    /** Surface plot with lines, solid faces or contour lines

        A surface holds x, y and z grids and draws them as a mesh, a solid
        surface colored from a palette map, or lines along the rows or
        columns. Surfaces might include data for contours. If you only want
        contours, use contour(), contourf() or fcontour() to plot them in 2D.
    */
    class MATPLOT_EXPORTS surface : public axes_object {
      public:
        /** Create an empty surface

            The grids are empty until X_data(), Y_data() and Z_data() are
            set.

            @param parent Axes where the surface will be drawn
        */
        explicit surface(class axes_type *parent);

        /** Create a surface from grids of x, y, z and color values

            Each row of the grids is one isoline of the surface and each
            column is a point along it. The z range for zmin() and zmax() is
            found from Z.

            @param parent Axes where the surface will be drawn
            @param X X coordinates of the grid
            @param Y Y coordinates of the grid
            @param Z Z height at each grid point
            @param C Color data for each grid point; it colors the surface
            only when it has the same shape as Z, otherwise the surface is
            colored from the z values
            @param line_spec Line style string for the surface such as "r--"
            (default "")
        */
        surface(class axes_type *parent, const vector_2d &X, const vector_2d &Y,
                const vector_2d &Z, const vector_2d &C,
                std::string_view line_spec = "");

        /** Parametric surface */
        //        surface(class xlim* parent, const vector_1d& x, const
        //        vector_1d& y, const vector_1d& z, const vector_1d& c, const
        //        std::string& line_spec = "");

        /** Create a surface from an axes handle

            The handle is converted to a raw pointer because there is no
            ownership involved here.

            @param parent Axes handle where the surface will be drawn
            @param args Arguments forwarded to the constructor that takes
            an axes_type pointer
        */
        template <class... Args>
        surface(const axes_handle &parent, Args &&...args)
            : surface(parent.get(), std::forward<Args>(args)...) {}

        virtual ~surface() = default;

      public /* mandatory virtual functions */:
        /** Create the gnuplot commands to configure the surface

            The commands set the view map when surface_in_2d() is true, the
            pm3d options for a palette-mapped surface with lighting, depth
            order and hidden line removal, the face transparency style, the
            hidden3d option from hidden_3d(), the contour options and line
            types of the contour lines, and unset the surface when
            surface_visible() is false. When contour_values() has one value
            and the edge color was not set, the contour line style takes
            the next color from the axes.

            @return Gnuplot commands to run before the plot command
        */
        std::string set_variables_string() override;

        /** Create the gnuplot command to draw the surface

            When any of palette_map_at_bottom(), palette_map_at_surface()
            and palette_map_at_top() is true, the surface is drawn with
            pm3d at those planes, or with zerrorfill for fences. Otherwise
            the surface is drawn with lines colored from the colormap or
            from the edge color. Waterfall and fence plots use one element
            per row, ribbons one element per column, and other surfaces one
            element. Contour labels add a labels element.

            @return Gnuplot command with the elements of the surface,
            separated by commas
        */
        std::string plot_string() override;

        /** Create the gnuplot key entry for the surface

            @param title Legend text of the surface
            @return Gnuplot keyentry command with the line style and title
        */
        std::string legend_string(std::string_view title) override;

        /** Create the gnuplot inline data for the surface

            Ribbons write one block per column with two points per row;
            other surfaces write one block for the whole grid. When
            contour_text() is true, the grid data is written twice so the
            contour labels can use it.

            @return Inline data blocks for the gnuplot plot
        */
        std::string data_string() override;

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

        /** Get the category of the axes the surface belongs to

            @return axes_category::three_dimensional_map when
            surface_in_2d() is true, or axes_category::three_dimensional
            otherwise
        */
        enum axes_object::axes_category axes_category() override;

      public /* getters and setters */:
        /** Set the line style of the surface from a style string

            The string is read with line_spec::parse_string, so it can set
            the line style, markers and color, such as "r--".

            @param line_spec Line style string such as "r--"
            @return Reference to this object, so calls can be chained
        */
        class surface &line_style(std::string_view line_spec);

        /** Get the line style of the surface edges and lines

            @return Line style of the surface
        */
        const matplot::line_spec &line_spec() const;

        /** Get a reference to the line style of the surface edges and lines

            @return Reference to the line style of the surface
        */
        matplot::line_spec &line_spec();

        /** Set the line style of the surface edges and lines

            @param line_spec Line style for the surface
            @return Reference to this object, so calls can be chained
        */
        class surface &line_spec(const class line_spec &line_spec);

        /** Get the Y grid

            @return Y coordinates of the grid
        */
        const vector_2d &Y_data() const;

        /** Set the Y grid

            @param Y_data Y coordinates of the grid
            @return Reference to this object, so calls can be chained
        */
        class surface &Y_data(const vector_2d &Y_data);

        /** Get the X grid

            @return X coordinates of the grid
        */
        const vector_2d &X_data() const;

        /** Set the X grid

            @param X_data X coordinates of the grid
            @return Reference to this object, so calls can be chained
        */
        class surface &X_data(const vector_2d &X_data);

        /** Get the Z grid of heights

            @return Z height at each grid point
        */
        const vector_2d &Z_data() const;

        /** Set the Z grid of heights

            The z range from zmin() and zmax() is updated.

            @param Z_data Z height at each grid point
            @return Reference to this object, so calls can be chained
        */
        class surface &Z_data(const vector_2d &Z_data);

        /** Get the qnorm of the grid smoothing

            @deprecated The points of a surface are already a grid, so there
            is nothing to smooth.

            @return qnorm parameter (default 2)
        */
        [[deprecated("a surface has no smoothing")]] size_t norm() const;

        /** Set the qnorm of the grid smoothing

            @deprecated The points of a surface are already a grid, so there
            is nothing to smooth.

            @param norm qnorm parameter for the gnuplot dgrid3d command
            @return Reference to this object, so calls can be chained
        */
        [[deprecated("a surface has no smoothing")]] class surface &
        norm(size_t norm);

        /** Get the x grid

            Same as X_data().

            @return X coordinates of the grid
        */
        const vector_2d &x_data() const;

        /** Set the x grid

            Same as X_data().

            @param x_data X coordinates of the grid
            @return Reference to this object, so calls can be chained
        */
        class surface &x_data(const vector_2d &x_data);

        /** Get the y grid

            Same as Y_data().

            @return Y coordinates of the grid
        */
        const vector_2d &y_data() const;

        /** Set the y grid

            Same as Y_data().

            @param y_data Y coordinates of the grid
            @return Reference to this object, so calls can be chained
        */
        class surface &y_data(const vector_2d &y_data);

        /** Get the z grid of heights

            Same as Z_data().

            @return Z height at each grid point
        */
        const vector_2d &z_data() const;

        /** Set the z grid of heights

            Same as Z_data().

            @param z_data Z height at each grid point
            @return Reference to this object, so calls can be chained
        */
        class surface &z_data(const vector_2d &z_data);

        /** Check whether hidden lines are removed from the surface

            @return True if the gnuplot "set hidden3d" option is on
            (default false)
        */
        bool hidden_3d() const;

        /** Set whether hidden lines are removed from the surface

            When true, the gnuplot "set hidden3d" option hides the lines
            behind the surface.

            @param hidden_3_d True to remove hidden lines, false to show
            them

            @return Reference to this object, so calls can be chained
        */
        class surface &hidden_3d(bool hidden_3_d);

        /** Check whether the surface itself is drawn

            @return True if the surface is drawn (default true)
        */
        bool surface_visible() const;

        /** Set whether the surface itself is drawn

            When false, the gnuplot "unset surface" command is added.

            @param surface_visible True to draw the surface, false to hide it
            @return Reference to this object, so calls can be chained
        */
        class surface &surface_visible(bool surface_visible);

        /** Check whether the surface is viewed from the top as a 2D map

            @return True if the surface is drawn as a map (default false)
        */
        bool surface_in_2d() const;

        /** Set whether the surface is viewed from the top as a 2D map

            When true, the gnuplot "set view map" command is added and
            axes_category() returns three_dimensional_map.

            @param surface_in_2d True to draw the surface as a map from the
            top

            @return Reference to this object, so calls can be chained
        */
        class surface &surface_in_2d(bool surface_in_2d);

        /** Check whether the palette-mapped surface is drawn at the bottom

            @return True if the surface uses "pm3d at b" (default false)
        */
        bool palette_map_at_bottom() const;

        /** Set whether the palette-mapped surface is drawn at the bottom

            When any palette map position is true, the surface is drawn as
            a solid surface with pm3d at the planes that are true.

            @param palette_map_at_bottom True to draw the palette-mapped
            surface at the bottom plane

            @return Reference to this object, so calls can be chained
        */
        class surface &palette_map_at_bottom(bool palette_map_at_bottom);

        /** Check whether the palette-mapped surface is drawn on the surface

            @return True if the surface uses "pm3d at s" (default true)
        */
        bool palette_map_at_surface() const;

        /** Set whether the palette-mapped surface is drawn on the surface

            @param palette_map_at_surface True to draw the palette-mapped
            surface on the surface itself

            @return Reference to this object, so calls can be chained
        */
        class surface &palette_map_at_surface(bool palette_map_at_surface);

        /** Check whether the palette-mapped surface is drawn at the top

            @return True if the surface uses "pm3d at t" (default false)
        */
        bool palette_map_at_top() const;

        /** Set whether the palette-mapped surface is drawn at the top

            @param palette_map_at_top True to draw the palette-mapped
            surface at the top plane

            @return Reference to this object, so calls can be chained
        */
        class surface &palette_map_at_top(bool palette_map_at_top);

        /** Check whether contour lines are drawn on the base plane

            @return True if the surface uses "set contour base"
            (default false)
        */
        bool contour_base() const;

        /** Set whether contour lines are drawn on the base plane

            Setting this to true also enables hidden_3d(). When
            contour_surface() is also true, the contours are drawn with
            "set contour both".

            @param contour_base True to draw contour lines on the base
            plane, false to hide them

            @return Reference to this object, so calls can be chained
        */
        class surface &contour_base(bool contour_base);

        /** Check whether contour lines are drawn on the surface

            @return True if the surface uses "set contour surface"
            (default false)
        */
        bool contour_surface() const;

        /** Set whether contour lines are drawn on the surface

            Setting this to true also enables hidden_3d().

            @param contour_surface True to draw contour lines on the
            surface, false to hide them

            @return Reference to this object, so calls can be chained
        */
        class surface &contour_surface(bool contour_surface);

        /** Get the number of contour levels

            The number is used when contour_values() is empty.

            @return Number of contour levels (default 9)
        */
        size_t contour_levels() const;

        /** Set the number of contour levels

            The number is ignored when contour_values() is not empty. A
            value of 0 leaves the number of levels to gnuplot.

            @param contour_levels Number of contour levels
            @return Reference to this object, so calls can be chained
        */
        class surface &contour_levels(size_t contour_levels);

        /** Get the contour levels to draw

            @return Height of each contour level, empty when the levels are
            chosen automatically
        */
        const std::vector<double> &contour_values() const;

        /** Set the contour levels to draw

            When the list is not empty, the levels are passed to gnuplot
            with "set cntrparam levels discrete" and the color of each
            contour line is interpolated from the axes colormap between the
            lowest and highest level. A color set by the user in
            contour_line_spec() is used for all contour lines instead. When
            the list has one value, contours are enabled and the surface has
            no edge color, the contour line style takes the next color from
            the axes.

            @param contour_values Height of each contour level, or an empty
            list to use contour_levels()

            @return Reference to this object, so calls can be chained
        */
        class surface &
        contour_values(const std::vector<double> &contour_values);

        /** Check whether the contour levels are labelled on the lines

            @return True if the level value is written on the contour lines
            (default false)
        */
        bool contour_text() const;

        /** Set whether the contour levels are labelled on the lines

            The labels use font(), font_size(), font_weight() and
            font_color().

            @param contour_text True to write the level value on the
            contour lines, false to hide the labels

            @return Reference to this object, so calls can be chained
        */
        class surface &contour_text(bool contour_text);

        /** Get the font size of the contour labels

            @return Font size of the contour labels, or the axes font size
            when not set
        */
        float font_size() const;

        /** Set the font size of the contour labels

            @param font_size Font size of the contour labels
            @return Reference to this object, so calls can be chained
        */
        class surface &font_size(const float &font_size);

        /** Get the font of the contour labels

            @return Font of the contour labels, or the axes font when not
            set
        */
        const std::string font() const;

        /** Set the font of the contour labels

            @param font Font name of the contour labels
            @return Reference to this object, so calls can be chained
        */
        class surface &font(std::string_view font);

        /** Get the font weight of the contour labels

            @return Font weight of the contour labels (default "normal")
        */
        const std::string &font_weight() const;

        /** Set the font weight of the contour labels

            "bold" writes the level values in bold. With "normal", the
            labels are boxed when only contours are drawn.

            @param font_weight Font weight of the contour labels
            @return Reference to this object, so calls can be chained
        */
        class surface &font_weight(std::string_view font_weight);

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
        class surface &font_color(const color_array &font_color);

        /** Set the contour label color from a color name

            The string is read with to_array, so it can be a color name
            such as "red", a single-letter code such as "r", or a hex
            string.

            @param font_color Color name, single-letter code or hex string
            @return Reference to this object, so calls can be chained
        */
        class surface &font_color(std::string_view font_color);

        /** Check whether the palette-mapped surface uses depth sorting

            @return True if the pm3d command uses "depthorder base"
            (default false)
        */
        bool depthorder() const;

        /** Set whether the palette-mapped surface uses depth sorting

            When true, the "depthorder base" option is added to the pm3d
            command.

            @param depthorder True to sort the surface by depth, false to
            draw it without sorting

            @return Reference to this object, so calls can be chained
        */
        class surface &depthorder(bool depthorder);

        /** Get the alpha of the surface faces

            @return Alpha of the surface faces from 0 to 1, where 0 is
            fully transparent and 1 is opaque (default 0.95)
        */
        float face_alpha() const;

        /** Set the alpha of the surface faces

            When the value is not 1, gnuplot draws the faces with "set
            style fill transparent solid" and this value.

            @param face_alpha Alpha of the surface faces from 0 to 1, where
            0 is fully transparent and 1 is opaque

            @return Reference to this object, so calls can be chained
        */
        class surface &face_alpha(float face_alpha);

        /** Check whether the palette-mapped surface is lit

            @return True if the pm3d command uses "lighting" (default false)
        */
        bool lighting() const;

        /** Set whether the palette-mapped surface is lit

            When true, the "lighting" option is added to the pm3d command
            and primary() and specular() are used when they are not
            negative.

            @param lighting True to light the surface, false to draw it
            without lighting

            @return Reference to this object, so calls can be chained
        */
        class surface &lighting(bool lighting);

        /** Get the primary lighting of the palette-mapped surface

            @return Primary lighting amount from 0 to 1, or a negative
            value when not set (default -1)
        */
        float primary() const;

        /** Set the primary lighting of the palette-mapped surface

            The value is clamped to the range from 0 to 1 and written after
            "primary" in the pm3d command. The option is left out when the
            value is negative or lighting() is false.

            @param amount Primary lighting amount from 0 to 1, or a
            negative value to leave it out

            @return Reference to this object, so calls can be chained
        */
        class surface &primary(float amount);

        /** Get the specular lighting of the palette-mapped surface

            @return Specular lighting amount from 0 to 1, or a negative
            value when not set (default -1)
        */
        float specular() const;

        /** Set the specular lighting of the palette-mapped surface

            The value is clamped to the range from 0 to 1 and written after
            "specular" in the pm3d command. The option is left out when the
            value is negative or lighting() is false.

            @param amount Specular lighting amount from 0 to 1, or a
            negative value to leave it out

            @return Reference to this object, so calls can be chained
        */
        class surface &specular(float amount);

        /** Get the line style of the contour lines

            @return Line style of the contour lines
        */
        const class line_spec &contour_line_spec() const;

        /** Get a reference to the line style of the contour lines

            @return Reference to the line style of the contour lines
        */
        class line_spec &contour_line_spec();

        /** Set the line style of the contour lines

            The figure is not redrawn.

            @param contour_line_spec Line style for the contour lines
            @return Reference to this object, so calls can be chained
        */
        class surface &
        contour_line_spec(const class line_spec &contour_line_spec);

        /** Check whether the surface is closed by a curtain

            @return True if the surface has a curtain down to zmin()
            (default false)
        */
        bool curtain() const;

        /** Set whether the surface is closed by a curtain

            A curtain adds lines from the edges of the surface down to the
            minimum z value, so the surface looks closed.

            @param curtain True to draw the curtain, false to leave it out
            @return Reference to this object, so calls can be chained
        */
        class surface &curtain(bool curtain);

        /** Check whether the surface is drawn as a waterfall

            @return True if each row of the grid is drawn as a separate
            line down to zmin() (default false)
        */
        bool waterfall() const;

        /** Set whether the surface is drawn as a waterfall

            Each row of the grid is plotted as a separate line with its
            ends connected down to the minimum z value.

            @param waterfall True to draw a waterfall plot, false to draw a
            plain surface

            @return Reference to this object, so calls can be chained
        */
        class surface &waterfall(bool waterfall);

        /** Check whether each row of the grid is drawn as a fence

            @return True if each row is drawn as a filled fence from zmin()
            to the data (default false)
        */
        bool fences() const;

        /** Set whether each row of the grid is drawn as a fence

            Each row of the grid is drawn as a filled area from the minimum z
            value to the data with "zerrorfill". Turning fences on also sets
            palette_map_at_surface() and depthorder() to true.

            @param fences True to draw fences, false to draw a plain surface
            @return Reference to this object, so calls can be chained
        */
        class surface &fences(bool fences);

        /** Check whether each column of the grid is drawn as a ribbon

            @return True if each column is drawn as a ribbon (default false)
        */
        bool ribbons() const;

        /** Set whether each column of the grid is drawn as a ribbon

            Each column of the grid is drawn as a ribbon with the width
            from ribbon_width().

            @param ribbons True to draw ribbons, false to draw a plain
            surface

            @return Reference to this object, so calls can be chained
        */
        class surface &ribbons(bool ribbons);

        /** Get the ribbon width as a fraction of the x spacing

            Each ribbon is centered at its x value and extends half of this
            width on each side.

            @return Ribbon width as a fraction of the difference between
            the first two x values of the first row (default 0.75)
        */
        double ribbon_width() const;

        /** Set the ribbon width as a fraction of the x spacing

            Each ribbon is centered at its x value and extends half of this
            width on each side. The figure is redrawn only when the value
            changes.

            @param ribbon_width Ribbon width as a fraction of the difference
            between the first two x values of the first row (default 0.75)

            @return Reference to this object, so calls can be chained
        */
        class surface &ribbon_width(double ribbon_width);

        /** Check whether the surface is visible

            @return True if the surface is visible (default true)
        */
        bool visible() const override;

        /** Set whether the surface is visible

            The contours of a hidden surface are not drawn either. To hide only
           the surface, use surface_visible(). The figure is redrawn.

            @param visible True to show the surface, false to hide it
            @return Reference to this object, so calls can be chained
        */
        class surface &visible(bool visible);

      public /* getters and setters bypassing the line_spec */:
        /** Get the line width of the surface edges

            @return Line width of the surface edges (default 0.5)
        */
        float line_width() const;

        /** Set the line width of the surface edges

            The width is the line width of the surface line style. It
            affects the edges of a solid surface only when its edge color
            was set by the user.

            @param line_width Line width of the surface edges (default 0.5)
            @return Reference to this object, so calls can be chained
        */
        class surface &line_width(float line_width);

        /** Get the edge color of the surface

            @return Edge color of the surface as alpha, red, green and blue
            values (default blue)
        */
        const std::array<float, 4> &edge_color() const;

        /** Set the edge color of the surface

            The color is passed to the line style of the surface. It can be
            a color array, a named color or a string with a color name such
            as "red", a single-letter code such as "r", or a hex string.
            Three red, green and blue values do not mark the color as set by
            the user, so the surface ignores them.

            @param c Color as an array of alpha, red, green and blue values,
            a named color or a string

            @return Reference to this object, so calls can be chained
        */
        template <class T> surface &edge_color(T c) {
            line_spec().color(c);
            touch();
            return *this;
        }

        /** Set the edge color of the surface from a list of values

            Four values are alpha, red, green and blue and mark the color as
            set by the user. Three values are red, green and blue of an
            opaque color and do not mark the color as set by the user, so
            the surface ignores them.

            @param c Three values (red, green, blue) or four values (alpha,
            red, green, blue)

            @return Reference to this object, so calls can be chained
        */
        inline class surface &edge_color(std::initializer_list<float> c) {
            line_spec().color(c);
            touch();
            return *this;
        }

        /** Get the minimum z value of the surface

            The value is found from the Z grid when the surface is created or
            Z_data() changes.

            @return Smallest value in the Z grid, or NaN for an empty
            surface
        */
        double zmin() override;

        /** Get the maximum z value of the surface

            The value is found from the Z grid when the surface is created or
            Z_data() changes.

            @return Largest value in the Z grid, or NaN for an empty
            surface
        */
        double zmax() override;

      protected:
        /** Update the contour line style before drawing

            When the surface has no edge color, contours are enabled and
            contour_values() has one value, the contour line style takes
            the next color from the axes.
        */
        void maybe_update_line_spec();

        /** Create the inline data for a surface drawn as a grid

            Each row of the grid is one isoline, written from the last row
            to the first. Every point has its x, y and z values, followed by
            a color value when the surface has color data or is drawn with
            lines without an edge color set by the user. Fence rows add the
            minimum z value and the z value again after z. Curtains add
            points at the minimum z value around the edges of the surface,
            and waterfalls add them at the ends of each row. Waterfall and
            fence rows end with "e", and other isolines are separated by an
            empty line. When contour_text() is true, the data is written
            twice for the contour labels.

            @return Inline data blocks for the gnuplot plot
        */
        std::string grid_data_string();

        /** Create the inline data for a surface drawn as ribbons

            Each column of the grid is one ribbon, written as two points
            per row with the same y, z and color values, one point on each
            side of the ribbon at half of its width from x. An empty line
            separates the rows and a line with "e" ends each ribbon.

            @return Inline data blocks, one for each ribbon
        */
        std::string ribbon_data_string();

        /** Get the index of the surface in its parent axes

            The index is not used when drawing yet. An error is printed to
            std::cerr when the surface is not a child of the parent axes.

            @return 100 times the position of the surface in the children
            of the parent axes, starting at 100, or 100 when it is not found
        */
        [[deprecated("no function uses it")]] size_t create_line_index();

      protected:
        /** Check if the plot has one element for each row

            @return True for waterfalls and fences
        */
        bool has_row_plots() const;

        /** Set the z limits to the range of the Z data */
        void update_z_limits();

        /** Data in the xlim */
        vector_2d X_data_{};
        vector_2d Y_data_{};
        vector_2d Z_data_{};
        vector_2d C_data_{};

        /** Interpret data as a flat array of parametrics values
            If false, data needs to represent a grid
            If true, data represents a free form
        */
        bool is_parametric_{false};

        /** Preprocess zmin / zmax */
        double zmin_{NaN};
        double zmax_{NaN};

        /** Style */
        size_t norm_{2};
        bool hidden3d_{false};
        bool depthorder_{false};
        float face_alpha_{.95f};
        class line_spec line_spec_;
        bool lighting_{false};
        float primary_{-1.};
        float specular_{-1.};
        bool curtain_{false};
        bool waterfall_{false};
        bool fences_{false};
        bool ribbons_{false};
        double ribbon_width_{0.75};

        // Line surface
        bool surface_visible_{true};
        bool surface_in_2d_{false};

        // Solid surface
        bool palette_map_at_bottom_{false};
        bool palette_map_at_surface_{true};
        bool palette_map_at_top_{false};

        class line_spec contour_line_spec_;
        bool contour_base_{false};
        bool contour_surface_{false};
        size_t contour_levels_{9};
        std::vector<double> contour_values_{};

        bool contour_text_{false};
        std::optional<float> font_size_{std::nullopt};
        std::optional<std::string> font_{std::nullopt};
        std::string font_weight_{"normal"};
        color_array font_color_{0, 0, 0, 0};

        /** True if visible */
        bool visible_{true};
    };
} // namespace matplot

#endif // MATPLOTPLUSPLUS_SURFACE_H
