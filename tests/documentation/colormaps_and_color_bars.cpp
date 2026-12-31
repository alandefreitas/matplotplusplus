// The code of docs/src/user/appearance/colormaps-and-color-bars.md
#include <algorithm>
#include <matplot/matplot.h>
#include <regex>
#include <string>
#include <utility>
#include <vector>

#include "pictures.h"

using namespace matplot;
using std::vector;

void pick_a_colormap() {
    // --8<-- [start:pick]
    auto [X, Y, Z] = peaks();
    contourf(X, Y, Z);
    colormap(palette::viridis());
    colorbar();
    // --8<-- [end:pick]
}

void reversed() {
    // --8<-- [start:reversed]
    auto map = palette::viridis();
    std::reverse(map.begin(), map.end());
    colormap(map);
    // --8<-- [end:reversed]
}

void own_colormap() {
    // --8<-- [start:custom]
    colormap({{0.0, 0.0, 0.5},   // dark blue
              {1.0, 1.0, 1.0},   // white
              {0.7, 0.0, 0.0}}); // dark red
    // --8<-- [end:custom]
}

void color_range() {
    // --8<-- [start:range]
    caxis({-4, 4});
    colorbar().label("Height");
    // --8<-- [end:range]
}

using named_maps = vector<std::pair<std::string, vector<vector<double>>>>;

// One strip of colors for each colormap
static void save_maps(const named_maps &maps, bool smooth,
                      const std::string &path) {
    auto f = figure(true);
    f->size(700, static_cast<unsigned>(40 + 24 * maps.size()));
    hold(on);
    for (size_t i = 0; i < maps.size(); ++i) {
        const auto &[name, map] = maps[i];
        const double row = static_cast<double>(maps.size() - i);
        const size_t n = smooth ? 24 : map.size();
        for (size_t j = 0; j < n; ++j) {
            const double width = 1. / static_cast<double>(n);
            color_array c = {0.f, static_cast<float>(map[j % map.size()][0]),
                             static_cast<float>(map[j % map.size()][1]),
                             static_cast<float>(map[j % map.size()][2])};
            if (smooth) {
                c = colormap_interpolation(static_cast<double>(j), 0.,
                                           static_cast<double>(n - 1), map);
            }
            rectangle(width * static_cast<double>(j), row, width * 1.02, 0.8)
                ->fill(true)
                .color(c);
        }
        // An underscore is markup, so it needs backslashes
        text(-0.02, row + 0.4,
             std::regex_replace(name, std::regex("_"), "\\\\_"))
            ->alignment(labels::alignment::right);
    }
    xlim({-0.3, 1.02});
    ylim({0.8, static_cast<double>(maps.size()) + 1});
    gca()->visible(false);
    xticks({});
    yticks({});
    gca()->box(false);
    f->save(path);
}

// Not called by main: needs gnuplot
void save_pictures(const std::string &dir) {
    using namespace palette;
    save_maps({{"viridis", viridis()},
               {"inferno", inferno()},
               {"magma", magma()},
               {"plasma", plasma()},
               {"parula", parula()},
               {"default_map", default_map()},
               {"gray", gray()},
               {"bone", bone()},
               {"copper", copper()},
               {"pink", pink()},
               {"sand", sand()},
               {"hot", hot()},
               {"cool", cool()},
               {"spring", spring()},
               {"summer", summer()},
               {"autumn", autumn()},
               {"winter", winter()}},
              true, dir + "/colormaps-smooth.svg");
    save_maps({{"blues", blues()},     {"greens", greens()},
               {"greys", greys()},     {"oranges", oranges()},
               {"purples", purples()}, {"reds", reds()},
               {"bugn", bugn()},       {"bupu", bupu()},
               {"gnbu", gnbu()},       {"orrd", orrd()},
               {"pubu", pubu()},       {"pubugn", pubugn()},
               {"purd", purd()},       {"rdpu", rdpu()},
               {"ylgn", ylgn()},       {"ylgnbu", ylgnbu()},
               {"ylorbr", ylorbr()},   {"ylorrd", ylorrd()},
               {"ylrd", ylrd()},       {"whylrd", whylrd()},
               {"chromajs", chromajs()}},
              true, dir + "/colormaps-sequential.svg");
    save_maps({{"brbg", brbg()},
               {"gnpu", gnpu()},
               {"piyg", piyg()},
               {"prgn", prgn()},
               {"puor", puor()},
               {"rdbu", rdbu()},
               {"rdgy", rdgy()},
               {"rdylbu", rdylbu()},
               {"rdylgn", rdylgn()},
               {"spectral", spectral()}},
              true, dir + "/colormaps-diverging.svg");
    save_maps({{"accent", accent()},
               {"dark2", dark2()},
               {"paired", paired()},
               {"pastel1", pastel1()},
               {"pastel2", pastel2()},
               {"set1", set1()},
               {"set2", set2()},
               {"set3", set3()},
               {"default_colors_map", default_colors_map()},
               {"lines", palette::lines(14)},
               {"prism", prism(12)},
               {"flag", flag(12)},
               {"colorcube", colorcube()}},
              false, dir + "/colormaps-qualitative.svg");
    save_maps({{"hsv", hsv()}, {"jet", jet()}, {"turbo", turbo()}}, true,
              dir + "/colormaps-other.svg");

    // A coarse mesh: the surfaces below are pictures of colors, not of a shape
    const auto [X, Y, Z] = peaks(20);
    const auto map = palette::viridis();

    // The contour of the first example of the page, with the colormap that
    // was picked and its color bar
    auto picked = figure(true);
    picked->size(560, 420);
    pick_a_colormap();
    page_pictures::readable();
    picked->save(dir + "/colormap-pick.svg");

    // The same surface with the colors of the low and the high values swapped
    auto swapped = figure(true);
    swapped->size(640, 420);
    subplot(1, 2, 0);
    surf(X, Y, Z);
    colormap(map);
    gca()->font_size(13);
    subplot(1, 2, 1);
    surf(X, Y, Z);
    reversed();
    gca()->font_size(13);
    page_pictures::axes_top(.94f);
    swapped->save(dir + "/colormap-reversed.png");

    // The surface with the three colors that the page gives
    auto own = figure(true);
    own->size(560, 420);
    surf(X, Y, Z);
    own_colormap();
    colorbar();
    gca()->font_size(13);
    own->save(dir + "/colormap-custom.png");

    // The color bar of the whole range of the values, and of the range that
    // was set
    auto ranges = figure(true);
    ranges->size(640, 420);
    subplot(1, 2, 0);
    surf(X, Y, Z);
    colormap(map);
    colorbar();
    gca()->font_size(13);
    subplot(1, 2, 1);
    surf(X, Y, Z);
    colormap(map);
    // gnuplot draws the label of a color bar over its numbers, so the picture
    // leaves the label out and the page keeps it
    caxis({-4, 4});
    colorbar();
    gca()->font_size(13);
    page_pictures::axes_top(.94f);
    ranges->save(dir + "/color-range.png");
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    pick_a_colormap();
    reversed();
    own_colormap();
    color_range();
}
