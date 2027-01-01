#ifndef MATPLOTPLUSPLUS_HEADLESS_GNUPLOT_H
#define MATPLOTPLUSPLUS_HEADLESS_GNUPLOT_H

#include <matplot/backend/gnuplot.h>
#include <matplot/detail/config.h>
#include <string>

namespace matplot::backend {
    /** Gnuplot backend that draws to files and never opens a window

        Gnuplot runs and draws every figure to an image instead of a window. A
        save() writes its file as usual, and a show() does not wait. Tests and
        CI jobs use it, because they have nobody to close a window.

        The environment variable MATPLOT_HEADLESS_OUTPUT is the file of the
        image, and its extension is the format. With "chart.png", the first
        figure of the program is chart.png, the second one is chart_2.png, and
        each draw replaces the image of its figure. Without the variable, the
        images are discarded.

        With the environment variable MATPLOT_BACKEND=headless_gnuplot, it is
        the default backend of a program.
    */
    class MATPLOT_EXPORTS headless_gnuplot : public gnuplot {
      public:
        /** Start gnuplot without a window

            The environment variable MATPLOT_HEADLESS_OUTPUT is the file of the
            image. Without it, the image is discarded.
        */
        headless_gnuplot();

        /** Start gnuplot without a window and keep the image

            Throws std::invalid_argument when gnuplot has no format for the
            extension.

            @param filename File of the image, such as "chart.png". Its
            directory is created when it does not exist. The second figure of
            the program has the file "chart_2.png". With an empty name, the
            image is discarded.
        */
        explicit headless_gnuplot(const std::string &filename);

        /** Check whether the backend shows plots in a window

            @return Always false
        */
        bool is_interactive() override;

        /** Get the file that gnuplot draws to

            @return File of the current save(), or the image that replaces the
            window
        */
        const std::string &output() override;

        /** Set the output file from its extension

            @param filename Path of the output file, or an empty text to go back
            to the image that replaces the window
            @return True if gnuplot can write the file
        */
        bool output(const std::string &filename) override;

        /** Set the output file and its gnuplot terminal

            @param filename Path of the output file, or an empty text to go back
            to the image that replaces the window
            @param file_format Name of the gnuplot terminal, such as pngcairo
            @return True if gnuplot can write the file
        */
        bool output(const std::string &filename,
                    const std::string &file_format) override;

        /** Draw the figure and return, without a wait

            @param f Figure
        */
        void show(matplot::figure_type *f) override;

        /** Check whether the window was closed

            @return Always true, so that loops that draw until the user closes
            the window end
        */
        bool should_close() override;

      private:
        // The image that replaces the window, and its gnuplot terminal
        std::string window_file_{};
        std::string window_format_{"svg"};
    };
} // namespace matplot::backend

#endif // MATPLOTPLUSPLUS_HEADLESS_GNUPLOT_H
