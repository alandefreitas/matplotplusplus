// The code of docs/src/contributor/how-to/new-colormap.md
#include <iostream>
#include <matplot/matplot.h>
#include <vector>

#include "pictures.h"

using namespace matplot;

// --8<-- [start:colormap]
std::vector<std::vector<double>> sad_beige(size_t n = 64) {
    // Beige, and the same beige on a Monday
    const std::vector<std::vector<double>> ends = {{0.91, 0.84, 0.70},
                                                   {0.69, 0.62, 0.51}};
    std::vector<std::vector<double>> map;
    for (size_t i = 0; i < n; ++i) {
        const color_array c = colormap_interpolation(
            static_cast<double>(i), 0., static_cast<double>(n - 1), ends);
        map.push_back({c[1], c[2], c[3]});
    }
    return map;
}
// --8<-- [end:colormap]

void use_the_colormap() {
    // --8<-- [start:use]
    auto [X, Y, Z] = peaks();
    contourf(X, Y, Z);
    colormap(sad_beige());
    colorbar();
    // --8<-- [end:use]
}

// Not called by main: it writes the picture of the page
void save_pictures(const std::string &dir) {
    auto f = figure(true);
    f->size(600, 420);
    use_the_colormap();
    page_pictures::readable();
    f->save(dir + "/sad-beige.svg");
}

int main() {
    auto f = figure_no_backend(true);
    use_the_colormap();
    const auto map = sad_beige();
    // 64 colors by default, another size on demand, and the last one is the
    // darker beige
    if (map.size() != 64 || sad_beige(3).size() != 3 || map.front().size() != 3 ||
        !(map.back()[0] < map.front()[0]) ||
        f->current_axes()->colormap() != map) {
        std::cerr << "The colormap should go from beige to a darker beige"
                  << std::endl;
        return 1;
    }
    return 0;
}
