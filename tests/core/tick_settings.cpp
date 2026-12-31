#include <algorithm>
#include <matplot/matplot.h>
#include <memory>
#include <string>
#include <vector>

#include "recorder.h"

std::vector<std::string> command_lines(const std::string &commands) {
    std::vector<std::string> lines;
    size_t begin = 0;
    while (begin < commands.size()) {
        size_t end = commands.find('\n', begin);
        lines.emplace_back(commands.substr(begin, end - begin));
        begin = end + 1;
    }
    return lines;
}

// Each tick setting with a text color closes the quote of the color before the
// rest of the settings, even in files whose terminal has no font option
void check_tick_settings(bool fonts) {
    const std::string name =
        fonts ? "with fonts" : "without fonts";
    auto f = matplot::figure(true);
    auto backend = std::make_shared<recorder>(fonts);
    f->backend(backend);
    auto ax = f->current_axes();
    ax->plot(std::vector<double>{1, 2, 3}, std::vector<double>{1, 4, 9});
    f->draw();

    size_t n_tick_settings = 0;
    for (const std::string &line : command_lines(backend->commands)) {
        if (!contains(line, "tics textcolor")) {
            continue;
        }
        ++n_tick_settings;
        check(contains(line, "\" nomirror in scale"),
              name + ": the color is quoted", line);
        check(std::count(line.begin(), line.end(), '"') % 2 == 0,
              name + ": the quotes are closed", line);
        check(contains(line, " font \"") == fonts,
              name + ": the font option", line);
    }
    check(n_tick_settings == 2, name + ": tick settings",
          std::to_string(n_tick_settings));
}

int main() {
    check_tick_settings(false);
    check_tick_settings(true);
    return failures;
}
