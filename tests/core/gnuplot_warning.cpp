#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <matplot/matplot.h>
#include <sstream>
#include <string>
#include <thread>
#include <tuple>
#include <vector>

// The test runs with a gnuplot that prints warnings before its output, as a
// shell does when the locale of the environment is not installed. One of the
// warnings holds the word gnuplot. A gnuplot that works must not count as
// missing, and its version must still be read.
namespace {

int failures = 0;

void check(bool ok, const std::string &name, const std::string &result) {
    if (!ok) {
        ++failures;
        std::cerr << name << ": " << result << "\n";
    }
}

std::string as_text(const std::tuple<int, int, int> &version) {
    return std::to_string(std::get<0>(version)) + "." +
           std::to_string(std::get<1>(version)) + " patchlevel " +
           std::to_string(std::get<2>(version));
}

// The version the real gnuplot reports, read without the warning
std::tuple<int, int, int> real_gnuplot_version() {
    const char *path = std::getenv("GNUPLOT_REAL");
    const std::string output = matplot::run_and_get_output(
        std::string{path != nullptr ? path : "gnuplot"} + " --version 2>&1");
    int major = 0;
    int minor = 0;
    int patch = 0;
    if (const size_t at = output.find("gnuplot "); at != std::string::npos) {
        std::sscanf(output.c_str() + at, "gnuplot %d.%d patchlevel %d", &major,
                    &minor, &patch);
    }
    return {major, minor, patch};
}

// The program does not wait for the file of the figure, which gnuplot writes
// while it runs, so the test waits for it
bool saved(const std::string &file, int seconds = 5) {
    for (int i = 0; i < seconds * 50; ++i) {
        std::ifstream drawn(file);
        if (drawn.good() && drawn.peek() != std::ifstream::traits_type::eof()) {
            return true;
        }
        drawn.close();
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
    return false;
}

} // namespace

int main() {
    using namespace matplot;
    const std::string file = "gnuplot_warning.svg";
    std::remove(file.c_str());

    std::ostringstream errors;
    std::streambuf *cerr_buffer = std::cerr.rdbuf(errors.rdbuf());
    {
        auto f = figure(true);
        f->current_axes()->plot(std::vector<double>{1, 2, 3});
        f->title("a warning before the version");
        f->save(file);
    }
    std::cerr.rdbuf(cerr_buffer);

    const bool missing =
        errors.str().find("cannot run gnuplot") != std::string::npos;
    check(!missing, "a warning does not hide a gnuplot that works", errors.str());

    const bool drawn = saved(file);
    check(drawn, "the figure is drawn", file + " is empty or missing");
    std::remove(file.c_str());

    const auto version = backend::gnuplot::gnuplot_version();
    const auto expected = real_gnuplot_version();
    check(version == expected, "the warning does not hide the version",
          as_text(version) + " instead of " + as_text(expected));

    return failures;
}
