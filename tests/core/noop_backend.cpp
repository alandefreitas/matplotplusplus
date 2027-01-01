// MATPLOT_BACKEND=noop draws nothing. This program runs without gnuplot.

#include <filesystem>
#include <iostream>
#include <matplot/matplot.h>
#include <stdexcept>
#include <string>

// The name of a backend that does not exist is an error
int check_unknown_backend() {
    try {
        matplot::figure();
    } catch (const std::invalid_argument &error) {
        const std::string message = error.what();
        return message.find("\"missing\"") != std::string::npos ? 0 : 1;
    }
    return 1;
}

int main(int argc, char **) {
    if (argc > 1) {
        return check_unknown_backend();
    }
    using namespace matplot;
    const std::string file = "noop_backend.png";
    std::filesystem::remove(file);

    // a window that is drawn for each change
    plot({1, 5, 2, 4});
    title("Title");
    subplot(2, 1, 0);
    heatmap(vector_2d{{1, 2}, {3, 4}});
    show();
    gcf()->size(300, 200);

    int failures = 0;
    const auto check = [&failures](bool ok, const char *name) {
        if (!ok) {
            ++failures;
            std::cerr << name << "\n";
        }
    };
    // a figure of figure(), and one of its own that creates its backend later
    const auto is_noop = [](figure_type &f) {
        const auto chosen =
            std::dynamic_pointer_cast<backend::default_backend>(f.backend());
        return chosen && std::dynamic_pointer_cast<backend::noop>(
                             chosen->target()) != nullptr;
    };
    check(is_noop(*gcf()), "default backend");
    figure_type own(true);
    own.draw();
    check(is_noop(own), "default backend of a figure without one");
    check(gcf()->width() == 300 && gcf()->height() == 200, "size");
    check(gcf()->should_close(), "should_close");
    check(save(file), "save");
    check(!std::filesystem::exists(file), "no file");
    check(gcf()->backend()->output().empty(), "no output");

    const auto f = figure<backend::noop>(true);
    f->current_axes()->plot({1, 2});
    f->draw();
    check(f->backend() != nullptr, "backend of one figure");
    return failures;
}
