#include <csignal>
#include <iostream>
#include <matplot/matplot.h>
#include <sstream>

// A program without gnuplot has to say so and go on, instead of ending with
// SIGPIPE.
int main() {
    using namespace matplot;
    // then the exit status of a command is unknown
    std::signal(SIGCHLD, SIG_IGN);
    // The machine can have a gnuplot out of the PATH, which the library finds
    backend::gnuplot::executable("/nonexistent/gnuplot");
    std::ostringstream errors;
    std::streambuf *cerr_buffer = std::cerr.rdbuf(errors.rdbuf());
    {
        auto f = figure(true);
        f->current_axes()->plot(std::vector<double>{1, 2, 3});
        f->draw();
    }
    std::cerr.rdbuf(cerr_buffer);
    const bool has_message =
        errors.str().find("cannot run /nonexistent/gnuplot") !=
            std::string::npos &&
        errors.str().find("Please install gnuplot") != std::string::npos;
    if (!has_message) {
        std::cerr << "no message about gnuplot: " << errors.str() << "\n";
    }
    return has_message ? 0 : 1;
}
