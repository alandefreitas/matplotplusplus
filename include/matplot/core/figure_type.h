#ifndef MATPLOTPLUSPLUS_FIGURE_TYPE_H
#define MATPLOTPLUSPLUS_FIGURE_TYPE_H

#include <array>
#include <fstream>
#include <iostream>
#include <matplot/backend/backend_registry.h>
#include <matplot/backend/gnuplot.h>
#include <matplot/util/colors.h>
#include <matplot/util/handle_types.h>
#include <matplot/util/popen.h>
#include <optional>
#include <matplot/detail/config.h>
#include <stdio.h>
#include <string>
#include <vector>

namespace matplot {
    class axes_type;

    /** Plot window that contains axes and figure properties

        From figures, we can create plot handles and multiplot handles that
        contain other plot handles. Figure objects have axis objects and axis
        objects have plot objects. When we plot any of these subobjects, they
        send the appropriate commands to the parent figure to draw them.

        If we create more figures, we create more plot windows, but it is
        better to use only the default figure for everything and use
        multiplots if more plots are needed.
    */
    class MATPLOT_EXPORTS figure_type {
      public:
        friend class axes_type;
        friend MATPLOT_EXPORTS void close(std::shared_ptr<figure_type> h);
        /** Deleted copy constructor

            Figures cannot be copied because users refer to them with a
            figure_handle, which can be copied and still refers to the same
            figure.
        */
        figure_type(figure_type const &) = delete;
        /** Deleted copy assignment operator

            Figures cannot be copied because users refer to them with a
            figure_handle, which can be copied and still refers to the same
            figure.
        */
        void operator=(figure_type const &) = delete;

        /** Create a figure window in quiet mode with number 1 */
        figure_type();

        /** Create a figure window with a given quiet mode and number 1

            @param quiet_mode True for quiet mode, false for reactive mode
        */
        explicit figure_type(bool quiet_mode);

        /** Create a figure window in quiet mode with a given number

            @param index Number of the figure, used in the window title
        */
        explicit figure_type(size_t index);

        /** Create a figure window with a given number and quiet mode

            On Windows, the default font is "Sans" instead of "Helvetica".

            @param index Number of the figure, used in the window title
            @param quiet_mode True for quiet mode, false for reactive mode
        */
        explicit figure_type(size_t index, bool quiet_mode);

        /** The destructor closes the pipe */
        virtual ~figure_type();

      public /* manage axes */:
        /** Create new axes in the figure at the default position

            The new axes becomes the current axes. If axes already occupy the
            default position and `replace_if_overlap` is false, those axes
            become the current ones and are returned instead.

            @param replace_if_overlap True to remove axes that overlap the new
            axes, including axes in the same position
            @return Handle to the new or existing axes

            @note An axes is one subplot. The name comes from Matlab.
        */
        axes_handle add_axes(bool replace_if_overlap = false);

        /** Create new axes at a position in the figure

            The position is {x, y, width, height} as fractions of the figure
            size, from 0 to 1. Axes in exactly the same position are
            replaced; axes that only overlap are kept.

            @param position Left, bottom, width and height of the axes, from
            0 to 1
            @return Handle to the new axes
        */
        axes_handle add_axes(std::array<float, 4> position);

        /** Put existing axes in the figure

            If axes already occupy the exact position, they are replaced when
            `replace_if_same_position` is true. Otherwise, they become the
            current axes and are returned. When `replace_if_overlap` is true,
            axes that overlap the new position are removed. The added axes
            becomes the current axes.

            @param ax Handle to the axes to add
            @param replace_if_overlap True to remove axes that overlap the new
            axes
            @param replace_if_same_position True to replace axes in the exact
            same position, false to return them
            @return Handle to the new axes or to existing axes in the same
            position
        */
        axes_handle add_axes(std::shared_ptr<class axes_type> ax,
                             bool replace_if_overlap,
                             bool replace_if_same_position);

        /** Create new axes in one cell of a subplot grid

            Cells count from 0 at the top left, moving right and then down.
            Axes that overlap the new position are removed. When axes already
            occupy the cell, they become the current axes and are returned,
            unless `replace_if_same_position` is true. A grid with one row and one
            column and cell 0 creates axes at the default position.

            @param rows Number of subplot rows
            @param cols Number of subplot columns
            @param plot_id Cell of the subplot, counting from 0 at the top
            left; values past the last cell wrap by modulo `rows * cols`
            @param replace_if_same_position True to replace axes already in
            the cell, false to return them
            @return Handle to the axes in the cell
        */
        axes_handle add_subplot(size_t rows, size_t cols, size_t plot_id,
                                bool replace_if_same_position = false);

        /** Move existing axes to one cell of a subplot grid

            The position of the axes is set to the cell. When the axes is not
            yet in the figure, it is added and axes overlapping the cell are
            removed; when axes already occupy the cell, their handle is
            returned. An axes already in the figure becomes the current axes.

            @param rows Number of subplot rows
            @param cols Number of subplot columns
            @param plot_id Cell of the subplot, counting from 0 at the top
            left
            @param axes Existing axes to place in the cell
            @return Handle to the axes in the cell
        */
        axes_handle add_subplot(size_t rows, size_t cols, size_t plot_id,
                                axes_handle axes);

        /** Create new axes covering several cells of a subplot grid

            The axes covers the bounding box of the cells listed in `P`. It
            throws `std::invalid_argument` when a cell index is not smaller
            than `rows * cols`. When rows and cols are 1 and 1 and `P`
            contains only 1, it returns new axes at the default position
            without checking the cell index.

            @param rows Number of subplot rows
            @param cols Number of subplot columns
            @param P Cells covered by the axes, counting from 0 at the top
            left
            @param replace_if_same_position True to replace axes already in
            the position, false to return them
            @return Handle to the axes
        */
        axes_handle add_subplot(size_t rows, size_t cols,
                                std::initializer_list<size_t> P,
                                bool replace_if_same_position = false);

        /** Create new axes at a position in the figure

            The position is {x, y, width, height} as fractions of the figure
            size, from 0 to 1. Axes that overlap the new position are
            removed. When axes already occupy the exact position, they become
            the current axes and are returned, unless
            `replace_if_same_position` is true.

            @param position Left, bottom, width and height of the axes, from
            0 to 1
            @param replace_if_same_position True to replace axes in the same
            position, false to return them
            @return Handle to the axes in the position
        */
        axes_handle add_subplot(std::array<float, 4> position,
                                bool replace_if_same_position = false);

        /** Start a tiled layout with a grid of rows and columns

            The axes in the figure are removed and the next tile is the first
            position. When rows and cols are 1 and 1, the grid grows by a row
            or a column when all cells are full. In any other grid, the
            position wraps to the first cells when the grid is full.

            @param rows Number of tile rows (default 1)
            @param cols Number of tile columns (default 1)
        */
        void tiledlayout(size_t rows = 1, size_t cols = 1);

        /** Add the next tile to the tiled layout

            When the layout has one row and one column, the grid grows by a
            row or a column when all cells are full. In any other grid, the
            position wraps to the first cells, and the axes already there
            become the current ones and are returned.

            @return Handle to the axes of the tile
        */
        axes_handle nexttile();

        /** Add the tile at a given position in the tiled layout

            The axes of the tile, new or existing, become the current axes.

            @param index Position of the tile, counting from 0
            @return Handle to the axes of the tile
        */
        axes_handle nexttile(size_t index);

        /** Get the current axes, creating new axes if it does not exist

            @return Handle to the current axes

            @note An axes is one subplot. The name comes from Matlab.
        */
        std::shared_ptr<class axes_type> current_axes();

        /** Get the current axes

            @return Handle to the current axes, or nullptr when there is none
        */
        std::shared_ptr<class axes_type> current_axes() const;

        /** Set the current axes in the figure

            When the axes is in the figure, it is moved to the end of the
            vector of axes, so it is drawn last and on top of the other axes.

            @param current_axes Axes to make current
        */
        void current_axes(const std::shared_ptr<class axes_type> &current_axes);

        /** Axes in the figure

            @return Vector with all axes in the figure
        */
        const std::vector<std::shared_ptr<class axes_type>> &children() const;
        /** Replace the axes in the figure

            It does not change the parent figure of the axes or redraw.

            @param children Axes to store in the figure
        */
        void
        children(const std::vector<std::shared_ptr<class axes_type>> &children);

      protected:
        /** Position of a cell in a subplot grid

            The cell counts from 0 at the top left and wraps by modulo
            `rows * cols`. Cells at the outer edges use the figure margins
            rather than the subplot inset.

            @param rows Number of subplot rows
            @param cols Number of subplot columns
            @param plot_id Cell of the subplot, counting from 0 at the top
            left
            @return Left, bottom, width and height of the axes, from 0 to 1
        */
        static std::array<float, 4>
        calculate_subplot_position(size_t rows, size_t cols, size_t plot_id);

      public /* manage figure reactive mode */:
        /** Draw the figure now, updating or creating the plot window

            Used for figures in quiet or non-reactive mode. It does
            nothing when the figure is already being drawn or when the
            backend cannot start a new frame.
        */
        void draw();

        /** Draw the figure and wait for the user to continue

            This is useful to keep the figure open, usually by the end of a
            program. Never use this function inside a library meant to be
            used non-interactively.
        */
        void show();

        /** Draw the figure when it is not in quiet mode

            In some applications, we want the default behaviour where we
            update the plot whenever we change a figure property. This is
            usually what we want when tracking the behaviour of an algorithm
            or something like that. In some other applications, however, we
            just want to plot when we explicitly call the plot function. This
            is the case when producing plots for papers, etc. This is also
            the case in applications where we need performance.
        */
        void touch();

        /** True if the user asked the backend to close the window

            @return True if the user asked to close the window, false
            otherwise; false in the default backend implementation
        */
        bool should_close();

        /** True if the figure is in quiet mode

            In quiet mode, changes to figure and axes properties do not draw
            the figure until draw() or show() is called. Quiet mode is the
            opposite of reactive mode.

            @return True in quiet mode, false in reactive mode; true by
            default
        */
        bool quiet_mode() const;

        /** Set quiet mode

            @param quiet_mode True for quiet mode, false for reactive mode
        */
        void quiet_mode(bool quiet_mode);

        /** True if the figure is in reactive mode

            Reactive mode is the opposite of quiet mode. In reactive mode,
            every change to a figure property draws the figure.

            @return True in reactive mode, false in quiet mode; false by
            default
        */
        bool reactive_mode() const;

        /** Set reactive mode

            Turns quiet mode off when reactive_mode is true and on otherwise.

            @param reactive_mode True for reactive mode, false for quiet mode
        */
        void reactive_mode(bool reactive_mode);

        /** Turn on reactive mode (off quiet mode) */
        void ion();

        /** Turn off reactive mode (on quiet mode) */
        void ioff();

      public /* save figure */:
        /** Save the figure to a file in a given format

            Sets the backend output to `filename` and `format`, draws the
            figure when the backend accepts the output, then restores the
            previous output settings.

            @param filename Path of the file to write
            @param format Output format, as a gnuplot terminal name such as
            pngcairo or svg
            @return False if the backend does not accept the format, cannot
            write the file or cannot draw, such as without gnuplot
        */
        bool save(const std::string &filename, const std::string &format);
        /** Save the figure to a file, choosing the format from the extension

            Sets the backend output to `filename`, draws the figure when the
            backend accepts the output, then restores the previous output
            settings. The gnuplot backend chooses the terminal from the file
            extension. An unknown extension is an error, so nothing is drawn.

            @param filename Path of the file to write
            @return False if the backend does not accept the extension,
            cannot write the file or cannot draw, such as without gnuplot
        */
        bool save(const std::string &filename);

      public /* plot functions for figure */:
        /** Create a matrix of axes with scatter plots from X and Y

            Element j of X is the variable in column j and element i of Y is
            the variable in row i. Each cell draws a scatter plot of the
            column variable against the row variable. When
            histogram_on_diagonals is true, diagonal cells draw a histogram
            of the X variable instead; the histogram handle of variable i is
            at index i and the scatter handle on that cell is null. Tick
            labels are hidden on interior cells and the subplots are
            compacted to fill the figure margins. The figure is drawn once at
            the end when it is not in quiet mode.

            @param X Values of each column variable
            @param Y Values of each row variable
            @param line_spec Line style of the scatter plots (default "of")
            @param histogram_on_diagonals True to draw histograms on the
            diagonal cells instead of scatter plots
            @return Tuple of the scatter handle matrix, the histogram handles
            and the axes handle matrix
        */
        std::tuple<std::vector<std::vector<scatter_handle>>,
                   std::vector<histogram_handle>,
                   std::vector<std::vector<axes_handle>>>
        plotmatrix(const std::vector<std::vector<double>> &X,
                   const std::vector<std::vector<double>> &Y,
                   std::string_view line_spec = "of",
                   bool histogram_on_diagonals = false);

        /** Create a matrix of scatter plots from X against itself

            Same as the plotmatrix overload with X and Y, with X used for
            both row and column variables.

            @param X Values of each variable
            @param line_spec Line style of the scatter plots (default "of")
            @param histogram_on_diagonals True to draw histograms on the
            diagonal cells instead of scatter plots
            @return Tuple of the scatter handle matrix, the histogram handles
            and the axes handle matrix
        */
        std::tuple<std::vector<std::vector<scatter_handle>>,
                std::vector<histogram_handle>,
                std::vector<std::vector<axes_handle>>>
        plotmatrix(const std::vector<std::vector<double>> &X,
                        std::string_view line_spec = "of",
                        bool histogram_on_diagonals = false) {
            return this->plotmatrix(X, X, line_spec, histogram_on_diagonals);
        }

      public /* figure properties */:
        /** Backend that draws the figure

            The pointer is null until backend() sets one, or until the figure
            creates the default backend in draw(), show() or save().

            @return Shared pointer to the backend
        */
        const std::shared_ptr<backend::backend_interface> &backend() const;
        /** Set the backend that draws the figure

            It does not redraw the figure. It receives the position and size
            set while the figure had no backend; values never set stay as
            the backend has them.

            @param new_backend Shared pointer to the backend, or nullptr to
            let draw() create the default backend
        */
        void
        backend(const std::shared_ptr<backend::backend_interface> &new_backend);

        /** Set the name of the figure

            @param name Name shown in the window title
        */
        void name(std::string_view name);
        /** Name of the figure

            The window title contains the name after the figure number when
            number_title() is true, or alone otherwise.

            @return Name of the figure; empty by default
        */
        std::string name() const;

        /** Number of the figure

            The window title starts with "Figure " and this number when
            number_title() is true.

            @return Figure number; 1 by default
        */
        size_t number() const;

        /** Set the figure background from an RGBA color array

            Marks the color as custom. The gnuplot backend draws a custom
            color in windows and in saved files, under the figure title.

            @param c Background color as {alpha, red, green, blue}, each from
            0 to 1, where alpha 0 is opaque
        */
        void color(const color_array &c);
        /** Set the figure background color from red, green and blue values

            The color is opaque and marked as custom, as in the RGBA overload.

            @param c Background color as {red, green, blue}, each from 0 to 1
        */
        void color(const std::array<float, 3> &c);
        /** Set the figure background color from a color name or code

            Marks the color as custom. A one-letter code such as "b", a name
            such as "blue" and a code such as "#FF8800" are accepted.

            @param c Color name, single-letter color code or hexadecimal code
            @throws std::invalid_argument If the text is not a color
        */
        void color(std::string_view c);
        /** Set the figure background color from a named color

            Marks the color as custom.

            @param c Named color
        */
        void color(const enum color &c);
        /** Figure background color

            @return Color as {alpha, red, green, blue}, each from 0 to 1,
            where alpha 0 is opaque; opaque light gray by default
        */
        color_array color() const;

        /** True if the user set the figure color

            Every overload of color() that takes a color sets the flag.

            @return True if the color was set by the user; false by default
        */
        bool custom_color() const;
        /** Set whether the user set the figure color

            The gnuplot backend draws the background of 3D plots when the
            color is custom, even without support for the wall option.

            @param custom_color True to treat the color as set by the user
        */
        void custom_color(bool custom_color);

        /** Set the window position and size from an array

            @param c Position and size as {x, y, width, height} in pixels
        */
        void position(const std::array<unsigned, 4> &c);
        /** Set the window position and size

            @param x Horizontal position in pixels
            @param y Vertical position in pixels
            @param w Width in pixels
            @param h Height in pixels
        */
        void position(unsigned x, unsigned y, unsigned w, unsigned h);
        /** Set the window position

            @param x Horizontal position in pixels
            @param y Vertical position in pixels
        */
        void position(unsigned x, unsigned y);
        /** Set the window size

            @param w Width in pixels
            @param h Height in pixels
        */
        void size(unsigned w, unsigned h);
        /** Window position and size

            @return Position and size as {x, y, width, height} in pixels
        */
        std::array<unsigned, 4> position() const;

        /** Horizontal position of the window

            Matplot++ asks the backend because the user might have moved the
            window manually. Without a backend, it is the value
            set before, or the default.

            @return Position in pixels along the x axis; 680 in the default
            gnuplot backend
        */
        unsigned x_position() const;
        /** Set the horizontal position of the window

            @param x New position in pixels along the x axis
        */
        void x_position(unsigned x);
        /** Vertical position of the window

            Matplot++ asks the backend because the user might have moved the
            window manually. Without a backend, it is the value
            set before, or the default.

            @return Position in pixels along the y axis; 558 in the default
            gnuplot backend
        */
        unsigned y_position() const;
        /** Set the vertical position of the window

            @param y New position in pixels along the y axis
        */
        void y_position(unsigned y);
        /** Width of the window

            Matplot++ asks the backend because the user might have changed
            the width manually. Without a backend, it is the value
            set before, or the default.

            @return Width in pixels; 560 in the default gnuplot backend
        */
        unsigned width() const;
        /** Set the width of the window

            @param w New width in pixels
        */
        void width(unsigned w);
        /** Height of the window

            Matplot++ asks the backend because the user might have changed
            the height manually. Without a backend, it is the value
            set before, or the default.

            @return Height in pixels; 420 in the default gnuplot backend
        */
        unsigned height() const;
        /** Set the height of the window

            @param h New height in pixels
        */
        void height(unsigned h);

        /** Include or hide the figure number in the window title

            @param number_title True to start the window title with
            "Figure N", false to use only the figure name
        */
        void number_title(bool number_title);
        /** True if the window title starts with the figure number

            When true, the window title is "Figure N" followed by ": name"
            when the figure has a name. When false, the title is only the
            figure name.

            @return True if the figure number is in the window title; true
            by default
        */
        bool number_title() const;

        /** Font name used for the plot text

            The gnuplot backend uses it for the terminal font and the figure
            title. New axes copy it as their font.

            @return Font name; "Helvetica" by default, or "Sans" on Windows
        */
        const std::string &font() const;
        /** Set the font name used for the plot text

            @param font Font name, such as "Helvetica"
        */
        void font(std::string_view font);

        /** Base font size of the figure

            The gnuplot backend uses it for the terminal font and scales it
            by title_font_size_multiplier() for the title. Axes use it when
            they have no font size of their own.

            @return Font size in points; 10 by default
        */
        float font_size() const;
        /** Set the base font size of the figure

            @param font_size Font size in points
        */
        void font_size(float font_size);

        /** Title shown at the top of the figure

            The gnuplot backend writes the title at the top of a multiplot in
            bold. While the title is not empty, the backend does not draw the
            default background color. A color set with color() is drawn under
            the title.

            @return Title text; empty by default
        */
        const std::string &title() const;
        /** Set the title shown at the top of the figure

            @param title Title text; an empty string removes the title
        */
        void title(std::string_view title);

        /** Color of the figure title

            The gnuplot backend uses it for the multiplot title.

            @return Color as {alpha, red, green, blue}, each from 0 to 1,
            where alpha 0 is opaque; opaque black by default
        */
        const color_array &title_color() const;
        /** Set the color of the figure title

            @param title_color Color as {alpha, red, green, blue}, each from
            0 to 1, where alpha 0 is opaque
        */
        void title_color(const color_array &title_color);

        /** Multiplier of the figure font size for the title

            The gnuplot backend multiplies font_size() by this value to get
            the size of the multiplot title font.

            @return Factor applied to the figure font size; 1.4 by default
        */
        float title_font_size_multiplier() const;
        /** Set the multiplier of the figure font size for the title

            @param title_font_size_multiplier Factor applied to the figure
            font size to get the title font size
        */
        void title_font_size_multiplier(float title_font_size_multiplier);

        /** True if the figure has a backend

            A figure gets a backend from backend(), or gets the default one
            in draw(), show() or save().

            @return True if the backend pointer is not null
        */
        explicit operator bool() const;

      protected:
        /** Draw the figure with a backend that consumes vertices

            Sets the window title and background color, then runs the draw
            commands of each child axes.
        */
        void send_draw_commands();
        /** Draw the figure with a backend that reads gnuplot commands

            Sets the figure properties and the window background, then runs
            the commands of each child axes inside a multiplot. An empty
            figure draws an empty plot.
        */
        void send_gnuplot_draw_commands();

      protected /* run commands on a gnuplot pipe if that's our backend */:
        /** Send a line of gnuplot commands to the backend

            The backend adds the newline. The gnuplot backend can buffer the
            lines until the end of the data is sent.

            @param text Line of gnuplot commands, without newline
        */
        void run_command(const std::string &text);

        /** Add a comment to the gnuplot commands

            This is useful when tracing the gnuplot commands and when
            generating a gnuplot file. The gnuplot backend writes the comment
            only when comments are enabled.

            @param text Comment text, without the leading #
        */
        void include_comment(const std::string &text);

        /** Send commands to gnuplots */
        void flush_commands();

        /** Plots an empty plot command */
        void plot_empty_plot();

        /** Reset gnuplot and set the terminal and window properties

            Sends `reset` and the `set terminal` command. When the figure
            has no axes, it also removes the border and tics and sets the
            background color.
        */
        void run_figure_properties_command();
        /** Set the gnuplot output terminal and its options

            Sends a `set terminal` command with the output format as the
            terminal name. It adds the options the terminal supports: window
            title, size, enhanced text, color, and font with font size. When
            the figure has an output file, it also sets the output.
        */
        void run_terminal_init_command();
        /** Set the gnuplot background color

            Sends a rectangle command behind the plot. A custom color also
            sends the figure title as a label, so the title is over the
            rectangle. The default color is skipped when it is white, when
            the figure has a title, and in 3D plots that are not 3D maps
            unless gnuplot supports the wall option.
        */
        void run_window_color_command();
        /** Remove the gnuplot background color rectangle

            Sends `unset object 1` so the background does not repeat on the
            other subplots. It is skipped when the color is white or when the
            first axes is 3D and not a 3D map, unless the color is custom.
            A figure with one subplot sends nothing, so the background stays
            when that subplot is plotted again.
        */
        void run_unset_window_color_command();
        /** Start a gnuplot multiplot with the figure title

            Sends `set multiplot`. When the figure has a title and no custom
            color, it adds the title in bold with the figure font, the title
            font size multiplier and the title color.
        */
        void run_multiplot_command();

      private:
        [[nodiscard]] std::string generate_window_title() const;
        void require_backend();
        void forget_plot_commands();
        // Gives the position and size set without a backend to the backend
        void apply_geometry();

      private:
        // The default backend for this figure
        std::shared_ptr<backend::backend_interface> backend_{nullptr};
        // x, y, width and height set while there is no backend
        std::array<std::optional<unsigned>, 4> geometry_{};

        // Figure properties
        bool quiet_mode_ = true;
        bool is_plotting_{false};
        std::string name_;
        std::string title_;
        color_array title_color_{0, 0, 0, 0};
        float title_font_size_multiplier_{1.4f};
        size_t number_{1};
        bool number_title_{true};
        // ARGB
        color_array color_{0., 0.94f, 0.94f, 0.94f};
        bool custom_color_{false}; // was this color defined by the user
        std::string font_{"Helvetica"};
        float font_size_{10.};

        // Axes
        std::vector<std::shared_ptr<class axes_type>> children_;
        std::shared_ptr<class axes_type> current_axes_;

        // Axes tiles
        size_t current_tile_index_ = 0;
        size_t tiledlayout_rows_ = 1;
        size_t tiledlayout_cols_ = 1;
        bool tiledlayout_flow_ = true;
    };

} // namespace matplot

#endif // MATPLOTPLUSPLUS_FIGURE_TYPE_H
