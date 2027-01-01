#ifndef MATPLOTPLUSPLUS_NOOP_H
#define MATPLOTPLUSPLUS_NOOP_H

#include <matplot/backend/backend_interface.h>
#include <matplot/detail/config.h>
#include <string>

namespace matplot::backend {
    /** Backend that draws nothing

        The figure prepares its plots as for gnuplot, and this backend ignores
        the result. It opens no window, writes no file and does not need
        gnuplot, so the tests of a program that makes plots can run in a machine
        without gnuplot.

        With the environment variable MATPLOT_BACKEND=noop, it is the default
        backend of a program.
    */
    class MATPLOT_EXPORTS noop : public backend_interface {
      public:
        /** Check whether the backend takes gnuplot commands

            @return Always true, so that the figures prepare all plot types
        */
        bool consumes_gnuplot_commands() override;

        /** Check whether the backend shows plots in a window

            @return Always false
        */
        bool is_interactive() override;

        /** Get the width of the figure

            @return Width in pixels (default 560)
        */
        unsigned int width() override;
        /** Set the width of the figure

            @param new_width Width in pixels
        */
        void width(unsigned int new_width) override;

        /** Get the height of the figure

            @return Height in pixels (default 420)
        */
        unsigned int height() override;
        /** Set the height of the figure

            @param new_height Height in pixels
        */
        void height(unsigned int new_height) override;

        /** Ignore the plots of a figure

            @return Always true
        */
        bool render_data() override;

        /** Draw the figure and return, without a window and without a wait

            @param f Figure
        */
        void show(matplot::figure_type *f) override;

        /** Check whether the window was closed

            @return Always true, so that loops that draw until the user closes
            the window end
        */
        bool should_close() override;

        /** Ignore a gnuplot command

            @param text Command
        */
        void run_command(const std::string &text) override;

        /** Ignore a comment between gnuplot commands

            @param text Comment
        */
        void include_comment(const std::string &text) override;

      private:
        // save() gives the file to any backend, and this one ignores it
        bool output(const std::string &filename) override;
        bool output(const std::string &filename,
                    const std::string &file_format) override;

        unsigned int width_{560};
        unsigned int height_{420};
    };
} // namespace matplot::backend

#endif // MATPLOTPLUSPLUS_NOOP_H
