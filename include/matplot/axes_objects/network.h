//
// Created by Alan Freitas on 2020-07-04.
//

#ifndef MATPLOTPLUSPLUS_NETWORK_H
#define MATPLOTPLUSPLUS_NETWORK_H

#include <matplot/detail/config.h>
#include <matplot/core/figure_type.h>
#include <matplot/util/concepts.h>
#include <matplot/util/handle_types.h>
#include <matplot/core/axes_object.h>
#include <matplot/core/line_spec.h>
#include <matplot/util/common.h>
#include <array>

namespace matplot {
    class axes_type;
    /** Network graph of vertices and edges drawn in 2D or 3D axes

        Vertices are placed by a layout algorithm and the edges connect
        pairs of zero-based vertex indices. Edges are drawn as lines, or
        as vectors when directed() is true, and vertices are drawn as
        markers. Labels can be drawn on the vertices and on the edges.
        graph() hides the x and y axes of the parent axes.
    */
    class MATPLOT_EXPORTS network : public axes_object {
      public:
        /** Layout algorithm that places the vertices of the graph

            The automatic layout uses the kawai layout when there are
            fewer than 100 vertices and fewer than 1000 edges, and the
            force layout otherwise.
        */
        enum class layout {
            /** Kawai layout for fewer than 100 vertices and fewer than
                1000 edges, force layout otherwise */
            automatic,
            /** Fruchterman-Reingold force-directed layout */
            force,
            /** Vertices evenly spaced on a circle */
            circle,
            /** Kamada-Kawai layout, stopped when the vertex energy is
                below energy_threshold() */
            kawai,
            /** Random positions seeded from the system clock */
            random
        };

      public:
        /** Create an empty network with no edges

            @param parent Axes where the network will be drawn
        */
        explicit network(class axes_type *parent);
        /** Create a network graph with edges and filled vertex markers

            The line spec is read with parse_string and the marker face
            is filled by default.

            @param parent Axes where the network will be drawn
            @param edges Pair of zero-based vertex indices for each edge
            @param weights Weight of each edge; it has no effect on the
            plot yet
            @param n_vertices Number of vertices, or 0 to use the highest
            vertex index in edges plus one
            @param line_spec Gnuplot line style; empty gives a solid line
            and no marker
        */
        network(class axes_type *parent,
                const std::vector<std::pair<size_t, size_t>> &edges,
                const std::vector<double> &weights, size_t n_vertices,
                std::string_view line_spec = "");

        /** Create a network object from an axes handle

            The handle is converted to a raw pointer because the network
            does not own the axes.

            @param parent Axes handle where the network will be drawn
            @param args Arguments forwarded to the constructor that takes
            an axes_type pointer
        */
        template <class... Args>
        network(const axes_handle &parent, Args &&...args)
            : network(parent.get(), std::forward<Args>(args)...) {}

        virtual ~network() = default;
      public /* mandatory virtual functions */:
        /** Create the gnuplot plot elements for edges, vertices and labels

            Assigns the next color of the color order when no color was
            set, then computes the layout when the vertex positions are
            missing. The elements are the edges, drawn as lines or as
            vectors when directed() is true, and the vertex markers. When
            line_widths() is set and there are no z values, undirected
            edges are drawn with filledcurves. marker_sizes() switches the
            markers to a variable point size and marker_colors() to the
            color palette. When show_labels() is true or edge_labels() is
            not empty, a labels element is added. With use_y2() every
            element uses the second y axis.

            @return Gnuplot plot elements separated by commas
        */
        std::string plot_string() override;
        /** Create the gnuplot key entry for the network

            The entry uses the line and marker when both are in the line
            spec, the line only when there is no non-custom marker, and
            the marker only otherwise.

            @param title Legend text of the network
            @return Gnuplot keyentry command for the network
        */
        std::string legend_string(std::string_view title) override;
        /** Create the gnuplot inline data blocks for the network

            The first block has the edges and ends with a line "e". An
            undirected edge writes the x and y of its two endpoints, with two y
            values, y - width/2 and y + width/2, when line_widths() is set and
            there are no z values. A directed edge writes two vectors, from the
            first vertex to the middle and from the middle to the second
            vertex. Then a block has one line per vertex, or per vertex in
            marker_indices() when set, with x, y, the z value when there is one
            per vertex, the value of marker_sizes() and the value of
            marker_colors() when set. The last block, when show_labels() is
            true or edge_labels() is not empty, has the vertex labels, or the
            vertex index, at each vertex, and the edge labels at the middle of
            each edge.

            @return Gnuplot inline data for the '-' elements
        */
        std::string data_string() override;
        /** Get the maximum x value of the graph

            Computes the layout first when positions are missing. The
            result is the largest x value plus 10 percent of the x range.
            When there are no x positions, it is the number of y positions
            minus one when there are y positions, and the default of
            axes_object otherwise.

            @return Maximum x value
        */
        double xmax() override;
        /** Get the minimum x value of the graph

            Computes the layout first when positions are missing. The
            result is the smallest x value minus 10 percent of the x
            range. When there are no x positions, it is 0 when there are
            y positions, and the default of axes_object otherwise.

            @return Minimum x value
        */
        double xmin() override;
        /** Get the maximum y value of the graph

            Computes the layout first when positions are missing. The
            result is the largest y value plus 10 percent of the y range,
            or the default of axes_object when there are no y positions.

            @return Maximum y value
        */
        double ymax() override;
        /** Get the minimum y value of the graph

            Computes the layout first when positions are missing. The
            result is the smallest y value minus 10 percent of the y
            range, or the default of axes_object when there are no y
            positions.

            @return Minimum y value
        */
        double ymin() override;
        /** Get the category of the axes the network belongs to

            @return three_dimensional when there are z values,
            two_dimensional otherwise
        */
        enum axes_object::axes_category axes_category() override;

      public /* getters and setters */:
        /** Set the line style from a line spec string

            The parts not in the string keep their value. The figure is
            redrawn.

            @param line_spec Line spec string, for example "r--o"
            @return Reference to this object, so calls can be chained
        */
        class network &line_style(std::string_view line_spec);

        /** Get the line spec of the network as a read-only reference

            @return Line spec with the line style, width, color, marker
            and marker face
        */
        const matplot::line_spec &line_spec() const;
        /** Get the line spec of the network as a mutable reference

            Changes through the reference apply to this network.

            @return Reference to the line spec of the network
        */
        matplot::line_spec &line_spec();
        /** Set the line spec of the network

            The figure is redrawn.

            @param line_spec New line spec of the network
            @return Reference to this object, so calls can be chained
        */
        class network &line_spec(const class line_spec &line_spec);

        /** Get the y position of each vertex

            @return Y positions of the vertices, or an empty vector before
            the layout is computed
        */
        const std::vector<double> &y_data() const;
        /** Set the y position of each vertex

            When the vector is not empty and the parent axes has one object,
            the y axis limits become ymin() and ymax(). When there are no x
            positions yet, the layout gives the x positions only, as long as
            there is one y position per vertex. The figure is redrawn.

            @param y_data Y position of each vertex
            @return Reference to this object, so calls can be chained
        */
        class network &y_data(const std::vector<double> &y_data);

        /** Get the x position of each vertex

            @return X positions of the vertices, or an empty vector before
            the layout is computed
        */
        const std::vector<double> &x_data() const;
        /** Set the x position of each vertex

            When the vector is not empty and the parent axes has one
            object, the x axis limits become xmin() and xmax(). The figure
            is redrawn.

            @param x_data X position of each vertex
            @return Reference to this object, so calls can be chained
        */
        class network &x_data(const std::vector<double> &x_data);

        /** Get the z position of each vertex

            @return Z positions of the vertices, or an empty vector for a
            2D graph
        */
        const std::vector<double> &z_data() const;
        /** Set the z position of each vertex

            When the vector is not empty and the parent axes has one
            object, the z axis limits become the smallest and largest z
            values, with no padding. Vertices with z positions are drawn
            in 3D. The z positions are cleared when the layout is computed
            because there are no x positions. The figure is redrawn.

            @param z_data Z position of each vertex
            @return Reference to this object, so calls can be chained
        */
        class network &z_data(const std::vector<double> &z_data);

        /** Get the indices of the vertices that get markers

            @return Indices of the vertices with a marker; empty (the
            default) means all vertices
        */
        const std::vector<size_t> &marker_indices() const;
        /** Set the indices of the vertices that get markers

            The edges are still drawn to all vertices, but the vertices out
            of the list have no marker. Marker sizes and colors still have
            one value per vertex. The figure is redrawn.

            @param marker_indices Zero-based indices of the vertices that
            get markers; empty puts a marker on every vertex
            @return Reference to this object, so calls can be chained
        */
        class network &
        marker_indices(const std::vector<size_t> &marker_indices);

        /** Check whether the network is drawn on the second y axis

            @return True if the network uses the y2 axis (default false)
        */
        bool use_y2() const;
        /** Set whether the network is drawn on the second y axis

            Each gnuplot element gets " axes x1y2" when true. The figure
            is redrawn.

            @param use_y_2 True to draw the network on the y2 axis
            @return Reference to this object, so calls can be chained
        */
        class network &use_y2(bool use_y_2);

        /** Check whether the network is drawn on the second y axis

            Same as use_y2().

            @return True if the network uses the y2 axis (default false)
        */
        bool use_y_2() const;
        /** Set whether the network is drawn on the second y axis

            Same as use_y2().

            @param use_y_2 True to draw the network on the y2 axis
            @return Reference to this object, so calls can be chained
        */
        class network &use_y_2(bool use_y_2);

        /** Check whether labels are drawn at each vertex

            @return True if vertex labels are drawn (default true)
        */
        bool show_labels() const;
        /** Set whether labels are drawn at each vertex

            When true, data_string() writes a label at each vertex, using
            node_labels() or the vertex index when there are fewer labels.
            Edge labels are drawn regardless of this value. The figure is
            redrawn.

            @param show_labels True to draw the vertex labels
            @return Reference to this object, so calls can be chained
        */
        class network &show_labels(bool show_labels);

        /** Check whether the edges are drawn as directed vectors

            @return True if the edges are drawn as directed vectors
            (default false)
        */
        bool directed() const;
        /** Set whether the edges are drawn as directed vectors

            When true, each edge is drawn as two vectors, from the first
            vertex to the middle of the edge and from the middle to the
            second vertex. The figure is redrawn when the value changes.

            @param directed True to draw directed edges
            @return Reference to this object, so calls can be chained
        */
        class network &directed(bool directed);

        /** Get the labels of the edges

            @return Text of each edge label, or an empty vector when the
            edges have no labels
        */
        const std::vector<std::string> &edge_labels() const;
        /** Set the labels of the edges

            Each label is drawn at the middle of the edge with the same
            index in edges(). The figure is redrawn.

            @param edge_labels Text of each edge label, one per edge
            @return Reference to this object, so calls can be chained
        */
        class network &edge_labels(const std::vector<std::string> &edge_labels);

        /** Set the labels of the edges from an iterable of values

            Each value is wrapped in an italic gnuplot enhanced text block.
            A string gives one label per character. The figure is redrawn.

            @tparam C Type of the iterable of label values
            @param e_labels Values to write as edge labels, one per edge
            @return Reference to this object, so calls can be chained
        */
        template <class C>
        network &edge_labels(const Iterable<C> &e_labels) {
            std::vector<std::string> str_labels;
            std::stringstream ss;
            for (const auto &edge_label : e_labels) {
                ss << "{/:Italic " << edge_label << " }";
                str_labels.emplace_back(ss.str());
                ss.str("");
            }
            edge_labels(str_labels);
            return *this;
        }

        /** Get the labels of the vertices

            @return Text of each vertex label, or an empty vector when the
            vertices have no labels
        */
        const std::vector<std::string> &node_labels() const;
        /** Set the labels of the vertices

            Each label is written at the vertex with the same index. The
            figure is redrawn.

            @param node_labels Text of each vertex label, one per vertex
            @return Reference to this object, so calls can be chained
        */
        class network &node_labels(const std::vector<std::string> &node_labels);

        /** Set the labels of the vertices from an iterable of values

            Each value is written as text with a stringstream. A string
            gives one label per character. The figure is redrawn.

            @tparam C Type of the iterable of label values
            @param e_labels Values to write as vertex labels, one per
            vertex
            @return Reference to this object, so calls can be chained
        */
        template <class C>
        network &node_labels(const Iterable<C> &e_labels) {
            std::vector<std::string> str_labels;
            std::stringstream ss;
            for (const auto &edge_label : e_labels) {
                ss << edge_label;
                str_labels.emplace_back(ss.str());
                ss.str("");
            }
            node_labels(str_labels);
            return *this;
        }

        /** Get the width of each edge

            @return Width of each edge, or an empty vector when all edges
            use the line width
        */
        const std::vector<double> &line_widths() const;
        /** Set a separate width for each edge

            When the vector is not empty, the graph has no z values and
            the edges are undirected, the edge element is drawn with
            filledcurves and each endpoint is written with two y values,
            its y minus half the edge width and its y plus half the edge
            width. The figure is redrawn.

            @param line_widths Width of each edge, one per edge
            @return Reference to this object, so calls can be chained
        */
        class network &line_widths(const std::vector<double> &line_widths);

        /** Get the edges of the graph

            @return Pair of zero-based vertex indices for each edge
        */
        const std::vector<std::pair<size_t, size_t>> &edges() const;
        /** Set the edges of the graph

            The number of vertices and the computed vertex positions are
            not changed. The figure is redrawn.

            @param edges Pair of zero-based vertex indices for each edge
            @return Reference to this object, so calls can be chained
        */
        class network &
        edges(const std::vector<std::pair<size_t, size_t>> &edges);

        /** Set the number of vertices

            The computed vertex positions are not cleared. The figure is
            redrawn.

            @param n_vertices Number of vertices in the graph
            @return Reference to this object, so calls can be chained
        */
        class network &n_vertices(size_t n_vertices);

        /** Get the weight of each edge

            @return Weight of each edge
        */
        const vector_1d &weights() const;
        /** Set the weight of each edge

            The values are stored but have no effect on the plot yet. The
            figure is redrawn.

            @param weights Weight of each edge
            @return Reference to this object, so calls can be chained
        */
        class network &weights(const vector_1d &weights);

        /** Get the algorithm that places the vertices

            @return Algorithm used to compute the vertex positions
            (default automatic)
        */
        layout layout_algorithm() const;
        /** Set the algorithm that places the vertices

            Changing the algorithm clears the computed vertex positions
            and the figure is redrawn.

            @param layout_algorithm Layout algorithm (default automatic)
            @return Reference to this object, so calls can be chained
        */
        class network &layout_algorithm(layout layout_algorithm);

        /** Get the value of k passed to the layout algorithm

            @return Value of k, or -1 when the algorithm uses its default
            (default -1)
        */
        double layout_k() const;
        /** Set the value of k passed to the layout algorithm

            A value of -1 uses 15 for the force layout and 300 for the
            kawai layout. The circle layout always uses 15. Changing the
            value clears the computed vertex positions and the figure is
            redrawn.

            @param layout_k Value of k, or -1 for the default
            @return Reference to this object, so calls can be chained
        */
        class network &layout_k(double layout_k);

        /** Get the number of force iterations

            @return Number of iterations, or -1 when the force layout
            uses its default (default -1)
        */
        int layout_iterations() const;
        /** Set the number of force iterations

            A value of -1 uses 300 iterations. The circle layout always
            uses 0 iterations. Changing the value clears the computed
            vertex positions and the figure is redrawn.

            @param layout_iterations Number of iterations, or -1 for the
            default
            @return Reference to this object, so calls can be chained
        */
        class network &layout_iterations(int layout_iterations);

        /** Get the threshold of energy that stops the kawai layout

            @return Energy threshold of the kawai layout (default 1e-2)
        */
        double energy_threshold() const;
        /** Set the threshold of energy that stops the kawai layout

            The layout moves vertices until the energy of every vertex is
            at most this value. Changing the value clears the computed
            vertex positions and the figure is redrawn.

            @param energy_threshold Energy threshold of the kawai layout
            (default 1e-2)
            @return Reference to this object, so calls can be chained
        */
        class network &energy_threshold(double energy_threshold);

        /** Get the size of each vertex marker

            @return Size of each marker, or an empty vector when all
            markers use the marker size of the line spec
        */
        const std::vector<float> &marker_sizes() const;
        /** Set a separate size for each vertex marker

            When the vector is not empty, the markers are drawn with
            variable point size and each vertex data includes its size.
            The vector should have one value per vertex. The figure is
            redrawn.

            @param marker_sizes Size of each marker, one per vertex
            @return Reference to this object, so calls can be chained
        */
        class network &marker_sizes(const std::vector<float> &marker_sizes);

        /** Get the colormap value of each vertex marker

            @return Colormap value of each marker, or an empty vector
            when the markers all use the marker color of the line spec
        */
        const std::vector<double> &marker_colors() const;

        /** Check whether the network is visible

            @return True if the network is visible (default true)
        */
        bool visible() const;
        /** Set whether the network is visible

            The value is stored but has no effect on the plot yet. The
            figure is redrawn.

            @param visible True to show the network, false to hide it
            @return Reference to this object, so calls can be chained
        */
        class network &visible(bool visible);

      public /* getters and setters bypassing the line_spec */:
        /** Get the width of the edge lines

            @return Line width from the line spec (default 0.5)
        */
        float line_width() const;
        /** Set the width of the edge lines

            The value is the gnuplot linewidth of the line element. The
            figure is redrawn.

            @param line_width Line width (default 0.5)
            @return Reference to this object, so calls can be chained
        */
        class network &line_width(float line_width);

        /** Get the marker style of the vertices

            Same as marker().

            @return Marker style of the vertices (default
            line_spec::marker_style::none)
        */
        enum line_spec::marker_style marker_style() const;
        /** Set the marker style of the vertices

            Accepts a line_spec::marker_style value or a string whose
            first character names the marker. The figure is redrawn.

            @param marker_style Marker style or marker string
            @return Reference to this object, so calls can be chained
        */
        template <class T> network &marker_style(T marker_style) {
            line_spec_.marker_style(marker_style);
            return *this;
        }

        /** Get the marker style of the vertices

            Same as marker_style().

            @return Marker style of the vertices (default
            line_spec::marker_style::none)
        */
        enum line_spec::marker_style marker() const;
        /** Set the marker style of the vertices

            Same as marker_style(), with the style as a
            line_spec::marker_style value or a marker string.

            @param marker Marker style or marker string
            @return Reference to this object, so calls can be chained
        */
        template <class T> network &marker(T marker) {
            line_spec_.marker(marker);
            return *this;
        }

        /** Get the size of the vertex markers

            @return Marker size from the line spec (default 6)
        */
        float marker_size() const;
        /** Set the size of all vertex markers

            The line spec divides the value by 6 for the gnuplot point
            size. A per-vertex size vector takes precedence. The figure is
            redrawn.

            @param size Marker size (default 6)
            @return Reference to this object, so calls can be chained
        */
        class network &marker_size(float size);
        /** Set a separate size for each vertex marker

            Same as marker_sizes(), so the markers are drawn with variable
            point size. The figure is redrawn.

            @param size_vector Marker size of each vertex, one per vertex
            @return Reference to this object, so calls can be chained
        */
        class network &marker_size(const std::vector<float> &size_vector);
        /** Set a separate size for each vertex marker from double values

            The values are converted to float and passed to the
            vector<float> overload.

            @param size_vector Marker size of each vertex, one per vertex
            @return Reference to this object, so calls can be chained
        */
        class network &marker_size(const std::vector<double> &size_vector);

        /** Check whether the vertex markers are filled

            The constructor with edges fills them by default.

            @return True if the markers are filled
        */
        bool marker_face() const;
        /** Set whether the vertex markers are filled

            Filled markers use the filled gnuplot point types. The figure
            is redrawn.

            @param size True to fill the markers
            @return Reference to this object, so calls can be chained
        */
        class network &marker_face(bool size);

        /** Get the color of the edge lines

            @return Color of the line as alpha, red, green and blue values
            from 0 to 1 (default {0, 0, 0.447, 0.741}, replaced by the
            color order when the network is drawn without a user color)
        */
        const std::array<float, 4> &color() const;
        /** Set the color of the edge lines from a color value

            The value can be an array of three or four values, a color
            name, a hexadecimal string or a matplot::color value. The
            marker and the marker face take the same color unless they
            have a color of their own. The figure is redrawn.

            @param c Color as an array, a color name, a hexadecimal string
            or a color enum value
            @return Reference to this object, so calls can be chained
        */
        template <class T> network &color(T c) {
            line_spec().color(c);
            return *this;
        }
        /** Set the color of the edge lines from a list of values

            A list of three values is red, green and blue and the line is
            opaque. A list of four values is alpha, red, green and blue.
            The marker and the marker face take the same color unless they
            have a color of their own. The figure is redrawn.

            @param c Color as three red, green and blue values or four
            alpha, red, green and blue values, from 0 to 1
            @return Reference to this object, so calls can be chained
        */
        inline class network &color(std::initializer_list<float> c) {
            line_spec().color(c);
            return *this;
        }

        /** Get the color of the vertex markers

            @return Color of the markers as alpha, red, green and blue
            values from 0 to 1 (default {0, 0, 0.447, 0.741})
        */
        const std::array<float, 4> &marker_color() const;

        /** Set the color of the vertex markers from a color value

            The value can be an array of three or four values, a color
            name, a hexadecimal string or a matplot::color value. The
            marker face takes the same color unless it has a color of its
            own. The figure is redrawn.

            @param c Marker color as an array, a color name, a hexadecimal
            string or a color enum value
            @return Reference to this object, so calls can be chained
        */
        template <class T> network &marker_color(T c) {
            line_spec().marker_color(c);
            return *this;
        }

        /** Set the color of the vertices from a color value

            Same as marker_color(), so it sets the marker color.

            @param c Node color as an array, a color name, a hexadecimal
            string or a color enum value
            @return Reference to this object, so calls can be chained
        */
        template <class T> network &node_color(T c) {
            marker_color(c);
            return *this;
        }

        /** Set the color of the vertex markers from a list of values

            A list of three values is red, green and blue and the markers
            are opaque. A list of four values is alpha, red, green and
            blue. The marker face takes the same color unless it has a
            color of its own. The figure is redrawn.

            @param c Marker color as three red, green and blue values or
            four alpha, red, green and blue values, from 0 to 1
            @return Reference to this object, so calls can be chained
        */
        inline class network &marker_color(std::initializer_list<float> c) {
            line_spec().marker_color(c);
            return *this;
        }

        /** Set a colormap value for each vertex marker

            When the vector is not empty, the marker element takes its
            color from the colormap of the axes with these values as
            palette positions, and the data of each vertex includes its
            value. The vector should have one value per vertex. The
            figure is redrawn.

            @param cs Colormap value of each marker, one per vertex
            @return Reference to this object, so calls can be chained
        */
        inline class network &marker_colors(const std::vector<double> &cs) {
            marker_colors_ = cs;
            touch();
            return *this;
        }

        /** Get the color of the vertex marker faces

            @return Color of the marker faces as alpha, red, green and
            blue values from 0 to 1 (default {0, 0.84, 1, 1})
        */
        const std::array<float, 4> &marker_face_color() const;

        /** Set the color of the vertex marker faces from a color value

            The value can be an array of three or four values, a color
            name, a hexadecimal string or a matplot::color value. This
            also fills the markers. The figure is redrawn.

            @param c Marker face color as an array, a color name, a
            hexadecimal string or a color enum value
            @return Reference to this object, so calls can be chained
        */
        template <class T> network &marker_face_color(T c) {
            line_spec().marker_face_color(c);
            return *this;
        }

        /** Set the color of the vertex marker faces from a list of values

            A list of three values is red, green and blue and the faces
            are opaque. A longer list copies all values into the three
            color values, which writes past the end of the array. This
            also fills the markers. The figure is redrawn.

            @param c Marker face color as three red, green and blue
            values, from 0 to 1
            @return Reference to this object, so calls can be chained
        */
        inline class network &
        marker_face_color(std::initializer_list<float> c) {
            line_spec().marker_face_color(c);
            return *this;
        }

        /** Get the alpha of the vertex marker faces

            @return Alpha of the marker faces from 0 to 1 (default 0,
            opaque)
        */
        inline float marker_face_alpha() {
            return line_spec().marker_face_alpha();
        }

        /** Set the alpha of the vertex marker faces

            The alpha replaces the first value of the marker face color.
            Alpha 0 is opaque and alpha 1 is fully transparent. The figure
            is not redrawn.

            @param a Alpha of the marker faces from 0 to 1
            @return Reference to this object, so calls can be chained
        */
        inline class network &marker_face_alpha(float a) {
            line_spec().marker_face_alpha(a);
            return *this;
        }

        /** Get the number of vertices in the graph

            When the number is 0, it is inferred from the edges as the
            highest vertex index plus one and stored.

            @return Number of vertices, 0 when there are no edges either
        */
        size_t n_vertices();

      protected:
        /** List the gnuplot elements needed to draw the network

            The edges and the vertices are always separate elements: a
            line-only element for the edges and a marker-only element for
            the vertices.

            @return Styles to plot, one gnuplot element each
        */
        virtual std::vector<line_spec::style_to_plot> styles_to_plot();
        /** Assign the next color of the color order when no color is set

            The line takes the next color when it is drawn and its color
            was not set by the user. Otherwise a non-custom marker takes
            the next color when neither the line color nor the marker
            color was set. Each assignment advances the color order of
            the parent axes.
        */
        void maybe_update_line_spec();
        /** Compute the vertex positions when they are missing

            The layout_algorithm() chooses the layout. The automatic
            layout uses the kawai layout when there are fewer than 100
            vertices and fewer than 1000 edges, and the force layout
            otherwise. Each layout replaces the x, y and z positions.
        */
        void maybe_update_graph_layout();
        /** Set the number of vertices from the highest index in the edges

            The number of vertices becomes the highest vertex index in edges()
            plus one, or 0 when there are no edges.
        */
        void infer_n_vertices();
        /** Place the vertices at random positions

            Replaces the x, y and z positions with random values in the
            width and height of the axes area, which are the axes
            fractions times the figure width and height. The generator is
            seeded from the system clock.
        */
        void process_random_layout();
        /** Place the vertices with the Fruchterman-Reingold force layout

            Replaces the x, y and z positions with positions from the
            force layout in the width and height of the axes area. The
            layout uses layout_k() (default 15) and layout_iterations()
            (default 300), starting from positions on a circle.
        */
        void process_force_layout();
        /** Place the vertices evenly on a circle

            Runs the force layout with 0 iterations and k = 15, which
            keeps the initial circle positions scaled to the axes area.
            The layout_k() and layout_iterations() values of the network
            are restored afterwards.
        */
        void process_circle_layout();
        /** Place the vertices with the Kamada-Kawai layout

            Replaces the x, y and z positions with positions from the
            Kamada-Kawai layout in the width and height of the axes area.
            The layout uses layout_k() (default 300) and energy_threshold()
            (default 1e-2), starting from positions on a circle.
        */
        void process_kawai_layout();

      protected:
        /** Line style */
        class line_spec line_spec_;

        /** Original graph */
        std::vector<std::pair<size_t, size_t>> edges_{};
        /** The number of number is declared by the user or infered from the
            edges
        */
        size_t n_vertices_{0};
        /** Weight for each edge */
        vector_1d weights_{0};

        /** True for directed graphs */
        bool directed_{false};

        /** Data in the xlim */
        layout layout_algorithm_{layout::automatic};
        double layout_k_ = -1.;
        int layout_iterations_ = -1;
        double energy_threshold_ = 1e-2;
        std::vector<double> x_data_{};
        std::vector<double> y_data_{};
        std::vector<double> z_data_{};

        /** Style */
        std::vector<size_t> marker_indices_{};
        std::vector<float> marker_sizes_{};
        std::vector<double> marker_colors_{};
        bool show_labels_{true};
        std::vector<std::string> edge_labels_{};
        std::vector<std::string> node_labels_{};
        std::vector<double> line_widths_{};

        /** Use the y2 xlim */
        bool use_y2_{false};

        /** True if visible */
        bool visible_{true};
    };
} // namespace matplot

#endif // MATPLOTPLUSPLUS_NETWORK_H
