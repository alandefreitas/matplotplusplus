#include <fstream>
#include <iostream>
#include <iterator>
#include <matplot/matplot.h>
#include <string>
#include <sys/resource.h>
#include <vector>

// A program can draw more figures than it can have open files, if it closes
// each one. The file is complete after that.
int main() {
    rlimit limit{};
    getrlimit(RLIMIT_NOFILE, &limit);
    limit.rlim_cur = 32;
    setrlimit(RLIMIT_NOFILE, &limit);

    const std::string file = "many_figures.svg";
    for (int i = 0; i < 40; ++i) {
        const auto f = matplot::figure(true);
        f->current_axes()->plot(std::vector<double>{1, 3, 2});
        const bool saved = f->save(file);
        matplot::close(f);
        std::ifstream in(file);
        const std::string content{std::istreambuf_iterator<char>(in), {}};
        if (!saved || content.find("</svg>") == std::string::npos) {
            std::cerr << "figure " << i << " was not saved\n";
            return 1;
        }
    }
    return 0;
}
