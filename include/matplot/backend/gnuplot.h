//
// Created by Alan Freitas on 26/08/20.
//

#ifndef MATPLOTPLUSPLUS_BACKEND_GNUPLOT_H
#define MATPLOTPLUSPLUS_BACKEND_GNUPLOT_H

#include <array>
#include <chrono>
#include <map>
#include <matplot/backend/backend_interface.h>
#include <matplot/detail/config.h>
#include <matplot/util/popen.h>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>

namespace matplot::backend {
    /** Backend that draws figures with gnuplot commands sent through a pipe

        On construction, the backend picks a terminal from the GNUTERM
        environment variable, or wxt on Windows, qt, or the default
        terminal type of gnuplot, and opens a pipe to a gnuplot process.
        It is interactive while no output file is set. Setting an output
        file with output() writes the plot to that file with the gnuplot
        terminal that matches the file format.

        The backend consumes gnuplot commands instead of vertices, so the
        functions that receive vertices are inherited from
        backend_interface.
    */
    class MATPLOT_EXPORTS gnuplot : public backend_interface {
      public:
        gnuplot();
        virtual ~gnuplot();
        /** True if the backend shows plots in an interactive window

            @return True while no output file is set, false when the plot
            is written to a file
        */
        bool is_interactive() override;
        /** Path of the output file

            @return Path of the output file, or an empty string when the
            backend is interactive
        */
        const std::string &output() override;
        /** Gnuplot terminal that defines the output format

            @return Name of the gnuplot terminal, such as qt or pngcairo
        */
        const std::string &output_format() override;
        /** Set the output file from its extension

            An empty filename makes the backend interactive and sets the
            terminal to the default terminal type. Otherwise, the
            function finds the first terminal in extension_terminal() with
            the same extension as the file. When there is no terminal for
            the extension, it prints a warning to std::cerr and sets the
            format to dumb.

            @param filename Path of the output file
            @return True if filename is empty, or if its extension has a
            terminal, gnuplot is running and the file can be written
        */
        bool output(const std::string &filename) override;
        /** Set the output file and its gnuplot terminal

            An empty filename makes the backend interactive and uses
            file_format as the terminal. Otherwise, the format must
            appear in extension_terminal(). It creates the parent
            directories of the file when they do not exist. When the
            filename has no extension, it appends the extension of the
            format.

            @param filename Path of the output file
            @param file_format Name of the gnuplot terminal, such as
            pngcairo
            @return True if the filename is empty, or if the format exists,
            gnuplot is running and the file can be written
        */
        bool output(const std::string &filename,
                    const std::string &file_format) override;
        /** Current width of the plot window

            @return Width in pixels, 560 by default
        */
        unsigned int width() override;
        /** Current height of the plot window

            @return Height in pixels, 420 by default
        */
        unsigned int height() override;
        /** Current horizontal position of the plot window

            @return Position in pixels along the x axis, 680 by default
        */
        unsigned int position_x() override;
        /** Current vertical position of the plot window

            @return Position in pixels along the y axis, 558 by default
        */
        unsigned int position_y() override;
        /** Set the horizontal position of the plot window

            Sends the new position to gnuplot when the terminal has a
            position option, and the window size when the terminal has a
            size option.

            @param new_position_x New position in pixels along the x axis
        */
        void position_x(unsigned int new_position_x) override;
        /** Set the vertical position of the plot window

            Sends the new position to gnuplot when the terminal has a
            position option, and the window size when the terminal has a
            size option.

            @param new_position_y New position in pixels along the y axis
        */
        void position_y(unsigned int new_position_y) override;
        /** Set the width of the plot window

            Sends the window position when the terminal has a position
            option, and the new size to gnuplot when the terminal has a
            size option. For the dumb terminal, it sends the width and
            height to set terminal dumb.

            @param new_width New width in pixels
        */
        void width(unsigned int new_width) override;
        /** Set the height of the plot window

            Sends the window position when the terminal has a position
            option, and the new size to gnuplot when the terminal has a
            size option. For the dumb terminal, it sends the width and
            height to set terminal dumb.

            @param new_height New height in pixels
        */
        void height(unsigned int new_height) override;
        /** Start a new frame

            @return Always true, because the backend accepts any new frame
        */
        bool new_frame() override;
        /** Draw the buffered commands

            Flushes the commands to the gnuplot process.

            @return The result of flush_commands(), which is
            false when gnuplot is not running
        */
        bool render_data() override;
        /** True if the current terminal supports fonts

            @return True if the terminal accepts a font option, false
            otherwise
        */
        bool supports_fonts() override;

      public:
        /** True because the backend works with gnuplot commands

            @return Always true
        */
        bool consumes_gnuplot_commands() override;
        /** Send a line to the gnuplot process

            Writes the command and a newline to the pipe. If the pipe is
            not open, the function returns without writing anything. When
            the buffered commands would exceed the pipe capacity, it
            flushes them first. When trace_commands is true, it prints the
            command to std::cout.

            @param command Line to send to gnuplot, without the newline
        */
        void run_command(const std::string &command) override;
        /** Add a comment to the gnuplot commands

            Writes a line that starts with # only when comments are
            enabled, which is the default when trace_commands is true.

            @param comment Comment text, without the leading #
        */
        void include_comment(const std::string &comment) override;

      public /* gnuplot pipe functions */:
        /** Send the buffered commands to gnuplot

            Flushes the pipe to the gnuplot process. When
            dont_let_it_close_too_fast is true, it also records the time
            of the flush. When trace_commands is true, it prints blank
            lines to std::cout.

            @return True if gnuplot is running
        */
        bool flush_commands();

        /** Gnuplot executable that new figures run

            By default, it is `gnuplot`, from the directories of the `PATH`.
            When it is not there, on Linux and macOS, the library looks in
            the directories of Homebrew and MacPorts: `/opt/homebrew/bin`,
            `/usr/local/bin` and `/opt/local/bin`.

            @return Name or path of the executable
        */
        static const std::string &executable();

        /** Set the gnuplot executable that new figures run

            Call it before you create a figure. The figures that exist keep
            the gnuplot they started with. The path can have spaces. There
            is no search when gnuplot does not run from this path, so the
            next figure prints an error to std::cerr.

            @code
            matplot::backend::gnuplot::executable("/opt/gnuplot/bin/gnuplot");
            matplot::plot({1, 3, 2});
            @endcode

            @param path Path of the executable, or an empty string for the
            default one
        */
        static void executable(const std::string &path);

        /** Default terminal type of the gnuplot installation

            Runs gnuplot to read its default terminal type and caches the
            result for each executable(). It returns qt when gnuplot does
            not report a terminal type.

            @return Name of the default gnuplot terminal, such as qt
        */
        static std::string default_terminal_type();
        /** True if gnuplot can use a terminal

            Runs gnuplot with the command set terminal <term> and checks
            whether gnuplot reports an error.

            @param term Name of the gnuplot terminal
            @return True if gnuplot accepts the terminal, false otherwise
        */
        static bool terminal_is_available(std::string_view term);

        /** Version of the gnuplot installation

            Runs gnuplot --version, parses the major, minor and patch
            level, and caches the result for each executable(). When the
            version cannot be read, it returns {5, 2, 6}.

            @return Major, minor and patch level of the gnuplot version
        */
        static std::tuple<int, int, int> gnuplot_version();

        /** True if gnuplot can include legends for the plotted objects

            Matplot++ uses the keyentry option in the plot command to add
            legend entries, and this needs gnuplot 5.2.6 or later.

            @return True if gnuplot_version() is at least {5, 2, 6}
        */
        static bool gnuplot_includes_legends();

        /** True if gnuplot supports the wall option

            The wall option sets the background color of the axes in 3D
            plots.

            @return True if gnuplot_version() is at least {5, 5, 0}
        */
        static bool gnuplot_has_wall_option();

        /** True if gnuplot supports the keyentry option

            The keyentry option in the plot command adds a legend entry
            without drawing data.

            @return True if gnuplot_version() is at least {5, 2, 6}
        */
        static bool gnuplot_supports_keyentry();

        /** True if a gnuplot terminal accepts a title option

            Uses a fixed list of terminals: qt, aqua, caca, canvas,
            windows, wxt and x11.

            @param t Name of the gnuplot terminal
            @return True if the terminal accepts a title option, false
            otherwise
        */
        static bool terminal_has_title_option(const std::string &t);

        /** True if a gnuplot terminal accepts a width and height option

            Uses a fixed list of terminals such as qt, pngcairo and svg.
            Terminals where size crops or scales the plot are not in the
            list.

            @param t Name of the gnuplot terminal
            @return True if the terminal accepts a size option with a
            width and height, false otherwise
        */
        static bool terminal_has_size_option(const std::string &t);

        /** True if a gnuplot terminal accepts a position option

            Only qt, windows and wxt are in the list.

            @param t Name of the gnuplot terminal
            @return True if the terminal accepts a position option, false
            otherwise
        */
        static bool terminal_has_position_option(const std::string &t);

        /** True if a gnuplot terminal accepts the enhanced option

            Uses a fixed list of terminals that accept the enhanced
            option, which the backend adds to the set terminal command.

            @param t Name of the gnuplot terminal
            @return True if the terminal accepts the enhanced option,
            false otherwise
        */
        static bool terminal_has_enhanced_option(const std::string &t);

        /** True if a gnuplot terminal accepts the color option

            Uses a fixed list of terminals that accept the color option,
            which the backend adds to the set terminal command.

            @param t Name of the gnuplot terminal
            @return True if the terminal accepts the color option, false
            otherwise
        */
        static bool terminal_has_color_option(const std::string &t);

        /** True if a gnuplot terminal can receive a font option

            Uses a blacklist of terminals that have no font option or
            should use only the default fonts, such as dumb, png and
            epslatex. Terminals not in the list receive the font option.

            @param t Name of the gnuplot terminal
            @return True if the terminal can receive a font option, false
            otherwise
        */
        static bool terminal_has_font_option(const std::string &t);

      public: /* gnuplot pipe constexprs */
        /** True if gnuplot windows persist after the program closes

            When true, the backend starts gnuplot with the --persist
            option. Change the constant and rebuild to use it, or run the
            gnuplot command set terminal "name" persist. False by default.
        */
        static constexpr bool windows_should_persist_by_default = false;

        /** True if the backend waits before closing gnuplot

            When true, flush_commands() records the time of the last
            flush, and the destructor waits until 5 seconds have passed
            since then before it closes the gnuplot process. False by
            default.
        */
        static constexpr bool dont_let_it_close_too_fast = false;

        /** True if the user can use the mouse in the gnuplot window

            When false, the backend sends the gnuplot command unset mouse
            before the first frame. True by default.
        */
        static constexpr bool allow_using_mouse = true;

#if defined(MATPLOT_TRACE_GNUPLOT_COMMANDS) &&                                 \
    !defined(MATPLOT_BUILD_FOR_DOCUMENTATION_IMAGES)
        /** True if gnuplot commands are printed to standard output

            When true, run_command() prints each command to std::cout,
            flush_commands() prints blank lines between frames, and
            include_comment() writes comments. It is true when the project
            is built with the MATPLOT_TRACE_GNUPLOT_COMMANDS option and
            not for documentation images.
        */
        static constexpr bool trace_commands = true;
#else
        /** True if gnuplot commands are printed to standard output

            When true, run_command() prints each command to std::cout,
            flush_commands() prints blank lines between frames, and
            include_comment() writes comments. It is true when the project
            is built with the MATPLOT_TRACE_GNUPLOT_COMMANDS option and
            not for documentation images.
        */
        static constexpr bool trace_commands = false;
#endif

        /** Buffer size assumed for the gnuplot pipe when not known

            The backend flushes the pipe when the buffered commands would
            exceed the pipe capacity. When the C library does not report
            the size of the pipe buffer, it uses this value, which equals
            BUFSIZ.
        */
        static constexpr size_t pipe_capacity_worst_case = BUFSIZ;
        /** Map of file extensions to gnuplot terminal names

            Each pair has a file extension such as .png or .pdf and a
            gnuplot terminal such as pngcairo or pdf. Some extensions
            appear more than once with different terminals, and the first
            match in the array is used.

            @return Array of 33 pairs of file extension and terminal name
        */
        static constexpr std::array<
            std::pair<std::string_view, std::string_view>, 33>
        extension_terminal() {
            return std::array<std::pair<std::string_view, std::string_view>,
                              33>{
                std::pair{".html", "canvas"}, std::pair{".cgm", "cgm"},
                std::pair{".txt", "dumb"}, std::pair{".md", "dumb"},
                std::pair{".dxf", "dxf"}, std::pair{".emf", "emf"},
                // std::pair{".emtex", "emtex"},
                std::pair{".eps", "epscairo"}, std::pair{".eps", "postscript"},
                std::pair{".eps", "epslatex"}, std::pair{".gif", "gif"},
                std::pair{".hpgl", "hpgl"}, std::pair{".jpeg", "jpeg"},
                std::pair{".jpg", "jpeg"}, std::pair{".tex", "epslatex"},
                std::pair{".mf", "mf"}, std::pair{".mp", "mp"},
                std::pair{".pcl5", "pcl5"}, std::pair{".pdf", "pdf"},
                std::pair{".pdf", "pdfcairo"}, std::pair{".png", "pngcairo"},
                std::pair{".png", "png"}, std::pair{".tex", "pslatex"},
                std::pair{".tex", "context"}, std::pair{".tex", "texdraw"},
                std::pair{".tex", "tikz"},
                // std::pair{".tex", "eepic"},
                // std::pair{".tex", "tpic"},
                std::pair{".pstex", "pstex"},
                std::pair{".pstricks", "pstricks"},
                // std::pair{".qms", "qms"},
                std::pair{".sixel", "sixelgd"}, std::pair{".svg", "svg"},
                std::pair{".tek40xx", "tek40xx"},
                std::pair{".tek410x", "tek410x"},
                // std::pair{".tgif", "tgif"},
                std::pair{".tkcanvas", "tkcanvas"},
                // std::pair{".tpic", "tpic"},
                std::pair{".vttek", "vttek"}};
        }

      private:
        // Whether the command defines a datablock that gnuplot already has. A
        // new datablock is remembered for the next time.
        bool has_datablock(std::string_view command);

        // Process pipe to gnuplot
        opipe pipe_;

        // How many bytes we put in the pipe
        size_t bytes_in_pipe_{0};

        // Current gnuplot terminal we should
        std::string terminal_{"qt"};

        // Position and size
        std::array<unsigned, 4> position_{680, 558, 560, 420};

        // Time we last flush, to avoid flushing results too fast
        std::chrono::high_resolution_clock::time_point last_flush_;

        // File output, if non-interactive
        std::string output_{};

        // Whether we should include comments in the commands
        bool include_comments_ = trace_commands;

        // Size and hash of the last command that defined each datablock
        std::map<std::string, std::pair<size_t, size_t>> datablocks_{};
    };
} // namespace matplot::backend

#endif // MATPLOTPLUSPLUS_BACKEND_GNUPLOT_H
