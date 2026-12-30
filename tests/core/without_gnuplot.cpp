#include <csignal>
#include <iostream>
#include <matplot/matplot.h>
#include <sstream>

// The test runs without gnuplot in the PATH. The program has to say so and go
// on, instead of ending with SIGPIPE.
int main() {
    using namespace matplot;
    // then the exit status of a command is unknown
    std::signal(SIGCHLD, SIG_IGN);
    std::ostringstream errors;
    std::streambuf *cerr_buffer = std::cerr.rdbuf(errors.rdbuf());
    {
        auto f = figure(true);
        f->current_axes()->plot(std::vector<double>{1, 2, 3});
        f->draw();
    }
    std::cerr.rdbuf(cerr_buffer);
    const bool has_message =
        errors.str().find("Please install gnuplot") != std::string::npos;
    if (!has_message) {
        std::cerr << "no message about gnuplot: " << errors.str() << "\n";
    }
    return has_message ? 0 : 1;
}
