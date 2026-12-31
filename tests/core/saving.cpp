#include "recorder.h"
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <thread>
#include <vector>

namespace fs = std::filesystem;

// The file, when it has the text. gnuplot writes it after save() returns.
std::string content(const fs::path &file, const std::string &text) {
    std::string result;
    for (int i = 0; i < 100 && !contains(result, text); ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        std::ifstream stream(file, std::ios::binary);
        result.assign(std::istreambuf_iterator<char>(stream), {});
    }
    return result;
}

int main() {
    using namespace matplot;
    const fs::path directory =
        fs::temp_directory_path() / "matplot_saving_test";
    std::error_code error;
    fs::remove_all(directory, error);

    auto f = figure(true);
    f->size(600, 300);
    auto ax = f->current_axes();
    ax->plot(std::vector<double>{1, 3, 2});

    if (backend::gnuplot::terminal_is_available("svg")) {
        // The directories of the file do not exist yet
        const fs::path svg = directory / "new" / "plot.svg";
        check(f->save(svg.string()), "a file in a new directory");
        check(contains(content(svg, "<svg"), "<svg"), "the file has the plot",
              svg.string());

        // The path is a directory, so no file can have it
        fs::create_directories(directory / "taken.svg");
        check(!f->save((directory / "taken.svg").string()),
              "a file that cannot be written");
        check(f->save(svg.string()), "a good file after a bad one");
    }

    if (backend::gnuplot::terminal_is_available("pdfcairo")) {
        const fs::path pdf = directory / "plot.pdf";
        check(f->save(pdf.string()), "a PDF file");
        check(contains(content(pdf, "%%EOF"), "%PDF"), "the PDF has data");
    }
    if (backend::gnuplot::terminal_is_available("epscairo")) {
        const fs::path eps = directory / "plot.eps";
        check(f->save(eps.string()), "an EPS file");
        // 600 by 300 pixels at 72 points for each inch
        check(contains(content(eps, "%%EOF"), "%%BoundingBox: 0 0 600 300"),
              "an EPS with the size of the figure", eps.string());
        check(!contains(content(eps, "%%EOF"), "Orientation: Landscape"),
              "an EPS that is not a rotated page", eps.string());
    }
    check(!backend::gnuplot::terminal_is_available("no_such_terminal"),
          "a terminal that does not exist");

    // An object that cannot be drawn gives no file
    ax->hist(std::vector<double>{1, 2}, std::vector<double>{1});
    check(!f->save((directory / "one_edge.svg").string()), "one bin edge");

    fs::remove_all(directory, error);
    return failures;
}
