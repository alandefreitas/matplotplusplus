// The headless backend draws the windows to files, and save() works as usual.

#include "recorder.h"
#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>

namespace fs = std::filesystem;

// The image, which is complete after the figure closes
bool is_svg(const fs::path &file) {
    std::ifstream stream(file);
    const std::string text{std::istreambuf_iterator<char>(stream), {}};
    return contains(text, "<svg") && contains(text, "</svg>");
}

int main() {
    using namespace matplot;
    // MATPLOT_HEADLESS_OUTPUT of this test is chart.svg in this directory
    const fs::path directory = "headless_figures";
    const fs::path saved = "headless_saved.svg";
    fs::remove_all(directory);
    fs::remove(saved);

    // a window that is drawn for each change, and show() does not wait
    plot({1, 5, 2, 4});
    title("Title");
    show();
    const auto f = gcf();
    check(!f->backend()->is_interactive(), "no window");
    check(f->should_close(), "should_close");

    // save() writes its own file, and the next draw goes back to the image
    const std::string window_file = f->backend()->output();
    check(f->save(saved.string()), "save");
    check(f->backend()->output() == window_file, "file after save",
          f->backend()->output());
    f->draw();
    close(f);
    check(is_svg(directory / "chart.svg"), "image of the window");
    check(is_svg(saved), "saved file");

    // the second figure of the program has its own file
    const auto second = figure(true);
    second->current_axes()->plot({1, 2});
    second->draw();
    close(second);
    check(is_svg(directory / "chart_2.svg"), "image of the second figure");

    // the extension is the format, and a name in the code is used as it is
    const auto text = figure_no_backend(true);
    text->backend(create_backend<backend::headless_gnuplot>(
        (directory / "text.txt").string()));
    check(text->backend()->output_format() == "dumb", "format of a text",
          text->backend()->output_format());

    // without a name, nothing is kept
    const auto discarded = figure_no_backend(true);
    discarded->backend(create_backend<backend::headless_gnuplot>(""));
    discarded->current_axes()->plot({1, 2});
    discarded->draw();
    close(discarded);
    check(!fs::exists(directory / "chart_4.svg"), "discarded image");

    try {
        create_backend<backend::headless_gnuplot>("chart.unknown");
        check(false, "extension without a format");
    } catch (const std::invalid_argument &) {
    }
    return failures;
}
