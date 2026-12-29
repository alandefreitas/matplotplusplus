//
// Created by Alan Freitas on 26/08/20.
//

#ifndef MATPLOTPLUSPLUS_BACKEND_INTERFACE_H
#define MATPLOTPLUSPLUS_BACKEND_INTERFACE_H

#include <matplot/detail/config.h>
#include <memory>
#include <string>
#include <vector>

namespace matplot {
    class figure_type;
    /** Programs that draw the figures, such as gnuplot (not a stable API)

        @warning Nothing in this namespace is a stable API. Its classes and
        functions can change or disappear in any release. They are documented
        only for reference.

        Code that only makes plots does not need this namespace. It is for
        people who want to read or write a backend.
    */
    namespace backend {
        /** Base class for backends that draw figures to a window or a file

            Inherit from this class to create a new backend. Interactive
            backends show plots in a window and non-interactive backends
            save plots to a file. The only backend with a concrete
            implementation is gnuplot pipes, which can be interactive or
            non-interactive depending on the terminal.

            Backends based on gnuplot terminals consume commands rather
            than vertices, so they need a different treatment. Backends
            that consume vertices, such as OpenGL or Agg, follow an
            interface inspired by ImGui and Matplotlib backends:
            https://github.com/matplotlib/matplotlib/blob/master/src/_backend_agg.h
            https://github.com/ocornut/imgui/tree/master/examples

            In a backend that consumes vertices, the functions for gnuplot
            pipes are ignored. In a backend based on gnuplot commands, the
            functions that receive vertices are ignored.

            The functions that receive vertices are placeholders with no
            concrete implementation yet. They are likely to change as the
            classes that inherit from axes_object start to generate
            vertices. The line object is a good place to start, since it
            is fundamental for most plots.
        */
        class MATPLOT_EXPORTS backend_interface {
          public:
            virtual ~backend_interface() noexcept = default;
            /** True if the backend shows plots in interactive mode

                Some backends might support both interactive and
                non-interactive mode. For instance, the gnuplot backend can
                support both modes by changing its terminal. An OpenGL backend
                can export its state as an image with glReadPixels and CImg,
                and libraries such as http://www.geuz.org/gl2ps/ can export
                vector graphics from OpenGL.

                @return True if the backend is interactive, false if it
                writes the plot to an output file
            */
            virtual bool is_interactive();

            /** Output file of a non-interactive backend

                @return Path of the file where the backend writes the plot,
                or an empty string in the default implementation
            */
            virtual const std::string &output();

            /** Output format of a non-interactive backend

                @return Name of the output format, such as the gnuplot
                terminal name, or an empty string in the default
                implementation
            */
            virtual const std::string &output_format();

            /** Set the output file from its extension

                The backend can use the file extension to set the output
                format automatically. The default implementation throws
                std::logic_error.

                @param filename Path of the output file
                @return True if the backend accepted the file and its
                format, false otherwise
            */
            virtual bool output(const std::string &filename);

            /** Set the output file and its format

                The default implementation throws std::logic_error.

                @param filename Path of the output file
                @param file_format Format of the output file
                @return True if the backend accepted the file and its
                format, false otherwise
            */
            virtual bool output(const std::string &filename,
                                const std::string &file_format);

            /** Current width of the image

                The user might change the width manually, so Matplot++ asks
                the backend for its current width.

                @return Width in pixels, 560 in the default implementation
            */
            virtual unsigned int width();

            /** Current height of the image

                @return Height in pixels, 420 in the default implementation
            */
            virtual unsigned int height();

            /** Set the width of the image

                The default implementation throws std::logic_error.

                @param new_width New width in pixels
            */
            virtual void width(unsigned int new_width);

            /** Set the height of the image

                The default implementation throws std::logic_error.

                @param new_height New height in pixels
            */
            virtual void height(unsigned int new_height);

            /** Horizontal position of the window for interactive backends

                The user might move the window manually, so Matplot++ asks
                the backend for its current position.

                @return Position in pixels along the x axis, 680 in the
                default implementation
            */
            virtual unsigned int position_x();

            /** Vertical position of the window for interactive backends

                @return Position in pixels along the y axis, 558 in the
                default implementation
            */
            virtual unsigned int position_y();

            /** Set the horizontal position of the window

                The default implementation does nothing.

                @param new_position_x New position in pixels along the x
                axis
            */
            virtual void position_x(unsigned int new_position_x);

            /** Set the vertical position of the window

                The default implementation does nothing.

                @param new_position_y New position in pixels along the y
                axis
            */
            virtual void position_y(unsigned int new_position_y);

            /** Set the window title

                The default implementation does nothing.

                @param title New window title
            */
            virtual void window_title(const std::string& title);

            /** Current window title

                @return Window title, or an empty string in the default
                implementation
            */
            virtual std::string window_title();

            /** Start a new image in the backend

                The backend might reject starting a new image. For instance,
                the user might have closed the window, and there is no point
                in feeding commands to the backend.

                @return True if the backend accepted the new frame, false
                if drawing should stop
            */
            virtual bool new_frame();

            /** Tell the backend this new image is over
                The backend is free to plot whatever it's been
                buffering
                @return True if everything is ok
            */
            virtual bool render_data();

            /** Show the figure and wait for user interaction

                The backend should block execution until the user is done,
                if possible. The default implementation draws the figure and
                calls wait().

                @param f Figure to show
            */
            virtual void show(matplot::figure_type *f);

            /** True if the user requested to close the window

                The backend sends a signal indicating the user asked to
                close the window.

                @return True if the user asked to close the window, false
                otherwise; the default implementation returns false
            */
            virtual bool should_close();

            /** True if the backend supports fonts

                Matplot++ can skip font commands when the backend does not
                support fonts.

                @return True if the backend supports fonts, false otherwise;
                the default implementation returns false
            */
            virtual bool supports_fonts();

            /** Public functions you need to override to create a new
                backend based on vertices, such as OpenGL, Agg, etc...
                These functions are likely to change as we come up
                with concrete implementations based on vertices.
                @see
                https://github.com/matplotlib/matplotlib/blob/master/src/_backend_agg.h
                @see https://github.com/ocornut/imgui/tree/master/examples
            */
          public:
            /** Draw the background of the image

                The default implementation does nothing.

                @param color Background color as {alpha, red, green, blue},
                each from 0 to 1, where alpha 0 is opaque
            */
            virtual void draw_background(const std::array<float, 4> &color);

            /** Draw a rectangle on the image

                The default implementation throws std::logic_error.

                @param x1 X coordinate of one corner
                @param x2 X coordinate of the opposite corner
                @param y1 Y coordinate of one corner
                @param y2 Y coordinate of the opposite corner
                @param color Rectangle color as {alpha, red, green, blue},
                each from 0 to 1, where alpha 0 is opaque
            */
            virtual void draw_rectangle(const double x1, const double x2,
                                        const double y1, const double y2,
                                        const std::array<float, 4> &color);

            /** Draw a path on the image

                Many backends require the path as floats, but Matplot++ works
                with doubles, so each backend converts the coordinates in the
                way it finds more efficient. The default implementation throws
                std::logic_error.

                @param x X coordinates of the path vertices
                @param y Y coordinates of the path vertices
                @param color Path color as {alpha, red, green, blue}, each
                from 0 to 1, where alpha 0 is opaque
            */
            virtual void draw_path(const std::vector<double> &x,
                                   const std::vector<double> &y,
                                   const std::array<float, 4> &color);

            /** Draw markers on the image

                The default implementation throws std::logic_error.

                @param x X coordinates of the markers
                @param y Y coordinates of the markers
                @param z Z coordinates of the markers, empty for 2D plots
            */
            virtual void draw_markers(const std::vector<double> &x,
                                      const std::vector<double> &y,
                                      const std::vector<double> &z = {});

            /** Draw text on the image

                The default implementation throws std::logic_error.

                @param x X coordinates of the text positions
                @param y Y coordinates of the text positions
                @param z Z coordinates of the text positions, empty for 2D
                plots
            */
            virtual void draw_text(const std::vector<double> &x,
                                   const std::vector<double> &y,
                                   const std::vector<double> &z = {});

            /** Draw an image matrix on the image

                The default implementation throws std::logic_error.

                @param x X coordinates of the image points
                @param y Y coordinates of the image points
                @param z Z coordinates of the image points, empty for 2D
                images
            */
            virtual void
            draw_image(const std::vector<std::vector<double>> &x,
                       const std::vector<std::vector<double>> &y,
                       const std::vector<std::vector<double>> &z = {});

            /** Draw a triangle on the image

                The default implementation throws std::logic_error.

                @param x X coordinates of the triangle vertices
                @param y Y coordinates of the triangle vertices
                @param z Z coordinates of the triangle vertices, empty for
                2D points
            */
            virtual void draw_triangle(const std::vector<double> &x,
                                       const std::vector<double> &y,
                                       const std::vector<double> &z = {});

            /** We can certainly include more functions here, such as
                draw_mesh, draw_rectangle, etc...
                However, these functions should have a default implementation
                that would recur to more primitive functions.
                For instance, draw_rectangle should have a default
                implementation to draw a rectangle based on two calls to
                draw_triangle (for filled rectangles) or an implementation based
                on draw_path (for unfilled rectangles). Otherwise, it would be
                very expensive to start a new backend. These function should be
                complementary functions that would be used to improve
                performance on existing backends.
            */

            /** Public functions you need to override only if your backend
                is based on gnuplot
                If not, just leave it as it is and the default implementations
                should do just fine.
            */
          public:
            /** True if the backend consumes gnuplot commands

                Most functions that receive vertices are ignored. The figure
                object sends gnuplot commands to this backend instead of
                vertices.

                @return True if the backend works with gnuplot commands,
                false if it consumes vertices; the default implementation
                returns false
            */
            virtual bool consumes_gnuplot_commands();

            /** Send a line to the gnuplot pipe and flush it

                The line ends with a newline. The backend can buffer the
                lines until the end of the data is sent. The default
                implementation throws std::logic_error.

                @param text Line to send to gnuplot
            */
            virtual void run_command(const std::string &text);

            /** Add a comment to the gnuplot code

                Comments help trace the gnuplot commands and generate a
                readable gnuplot file. The gnuplot backend writes comments
                only when they are enabled. The default implementation throws
                std::logic_error.

                @param text Comment text, without the leading #
            */
            virtual void include_comment(const std::string &text);
        }; // class backend_interface
    } // namespace backend

} // namespace matplot

#endif // MATPLOTPLUSPLUS_BACKEND_INTERFACE_H
