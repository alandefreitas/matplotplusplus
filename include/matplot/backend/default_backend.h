#ifndef MATPLOTPLUSPLUS_DEFAULT_BACKEND_H
#define MATPLOTPLUSPLUS_DEFAULT_BACKEND_H

#include <array>
#include <matplot/backend/backend_interface.h>
#include <matplot/detail/config.h>
#include <memory>
#include <string>
#include <vector>

namespace matplot::backend {
    /** Backend that routes to the one that the environment chooses

        The constructor asks create_default_backend() for the real backend, and
        each function calls the same function of it. The backend of a program is
        then a choice of the machine that runs it, and not of its build.
    */
    class MATPLOT_EXPORTS default_backend : public backend_interface {
      public:
        /** Choose the backend with create_default_backend() */
        default_backend();

        /** Get the backend that draws

            @return Backend that the environment chose
        */
        const std::shared_ptr<backend_interface> &target() const;

        /** Check whether the backend shows plots in a window

            @return Result of the chosen backend
        */
        bool is_interactive() override;

        /** Get the output file

            @return Path of the file of the chosen backend
        */
        const std::string &output() override;

        /** Get the output format

            @return Format of the chosen backend, such as a gnuplot terminal
        */
        const std::string &output_format() override;

        /** Set the output file from its extension

            @param filename Path of the output file
            @return True if the chosen backend can write the file
        */
        bool output(const std::string &filename) override;

        /** Set the output file and its format

            @param filename Path of the output file
            @param file_format Name of the file format
            @return True if the chosen backend can write the file
        */
        bool output(const std::string &filename,
                    const std::string &file_format) override;

        /** Get the width of the image

            @return Width in pixels
        */
        unsigned int width() override;

        /** Get the height of the image

            @return Height in pixels
        */
        unsigned int height() override;

        /** Set the width of the image

            @param new_width Width in pixels
        */
        void width(unsigned int new_width) override;

        /** Set the height of the image

            @param new_height Height in pixels
        */
        void height(unsigned int new_height) override;

        /** Get the horizontal position of the window

            @return Position in pixels
        */
        unsigned int position_x() override;

        /** Get the vertical position of the window

            @return Position in pixels
        */
        unsigned int position_y() override;

        /** Set the horizontal position of the window

            @param new_position_x Position in pixels
        */
        void position_x(unsigned int new_position_x) override;

        /** Set the vertical position of the window

            @param new_position_y Position in pixels
        */
        void position_y(unsigned int new_position_y) override;

        /** Set the window title

            @param title New window title
        */
        void window_title(const std::string &title) override;

        /** Get the window title

            @return Title of the chosen backend
        */
        std::string window_title() override;

        /** Start a new image

            @return True if the chosen backend accepts the image
        */
        bool new_frame() override;

        /** Finish the image

            @return True if the chosen backend drew the image
        */
        bool render_data() override;

        /** Show the figure and wait, if the chosen backend waits

            @param f Figure
        */
        void show(matplot::figure_type *f) override;

        /** Check whether the user closed the window

            @return Result of the chosen backend
        */
        bool should_close() override;

        /** Check whether the backend supports fonts

            @return Result of the chosen backend
        */
        bool supports_fonts() override;

        /** Draw the background

            @param color Color of the background
        */
        void draw_background(const std::array<float, 4> &color) override;

        /** Draw a rectangle

            @param x1 X coordinate of one corner
            @param x2 X coordinate of the opposite corner
            @param y1 Y coordinate of one corner
            @param y2 Y coordinate of the opposite corner
            @param color Color of the rectangle
        */
        void draw_rectangle(const double x1, const double x2, const double y1,
                            const double y2,
                            const std::array<float, 4> &color) override;

        /** Draw a path

            @param x X coordinates
            @param y Y coordinates
            @param color Color of the path
        */
        void draw_path(const std::vector<double> &x,
                       const std::vector<double> &y,
                       const std::array<float, 4> &color) override;

        /** Draw markers

            @param x X coordinates
            @param y Y coordinates
            @param z Z coordinates
        */
        void draw_markers(const std::vector<double> &x,
                          const std::vector<double> &y,
                          const std::vector<double> &z = {}) override;

        /** Draw text

            @param x X coordinates
            @param y Y coordinates
            @param z Z coordinates
        */
        void draw_text(const std::vector<double> &x,
                       const std::vector<double> &y,
                       const std::vector<double> &z = {}) override;

        /** Draw an image

            @param x X coordinates
            @param y Y coordinates
            @param z Values of the image
        */
        void
        draw_image(const std::vector<std::vector<double>> &x,
                   const std::vector<std::vector<double>> &y,
                   const std::vector<std::vector<double>> &z = {}) override;

        /** Draw a triangle

            @param x X coordinates
            @param y Y coordinates
            @param z Z coordinates
        */
        void draw_triangle(const std::vector<double> &x,
                           const std::vector<double> &y,
                           const std::vector<double> &z = {}) override;

        /** Check whether the backend takes gnuplot commands

            @return Result of the chosen backend
        */
        bool consumes_gnuplot_commands() override;

        /** Send a gnuplot command

            @param text Command
        */
        void run_command(const std::string &text) override;

        /** Add a comment to the gnuplot commands

            @param text Comment
        */
        void include_comment(const std::string &text) override;

      private:
        std::shared_ptr<backend_interface> target_;
    };
} // namespace matplot::backend

#endif // MATPLOTPLUSPLUS_DEFAULT_BACKEND_H
