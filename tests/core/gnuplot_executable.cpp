#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>
#include <matplot/matplot.h>
#include <memory>
#include <string>
#include <unistd.h>
#include <vector>

static int failures = 0;

static void check(bool ok, const std::string &what) {
    if (!ok) {
        std::cerr << what << "\n";
        ++failures;
    }
}

static bool saves(const std::string &file) {
    std::remove(file.c_str());
    {
        // figure() would keep the figure, and its gnuplot, until the end
        const auto f = std::make_shared<matplot::figure_type>();
        f->current_axes()->plot(std::vector<double>{1, 3, 2});
        f->save(file);
    }
    std::ifstream in(file);
    const std::string content{std::istreambuf_iterator<char>(in), {}};
    std::remove(file.c_str());
    return content.find("</svg>") != std::string::npos;
}

// The gnuplot of a program can be out of the PATH, and its path can have the
// characters that split the words of a command
int main() {
    using matplot::backend::gnuplot;
    const std::string real = std::getenv("GNUPLOT_REAL");
    const std::string link = "my gnuplot's link";
    std::remove(link.c_str());
    check(symlink(real.c_str(), link.c_str()) == 0, "cannot create the link");

    gnuplot::executable("./" + link);
    check(gnuplot::executable() == "./" + link, "path of the executable");
    check(saves("gnuplot_executable.svg"), "plot with a chosen gnuplot");

    // What is known about one gnuplot does not apply to another
    gnuplot::executable("/nonexistent/gnuplot");
    check(!gnuplot::terminal_is_available("svg"),
          "gnuplot that does not exist");
    gnuplot::executable(real);
    check(gnuplot::terminal_is_available("svg"), "back to a gnuplot that runs");
    check(saves("gnuplot_executable.svg"), "plot after another change");

    std::remove(link.c_str());
    return failures;
}
