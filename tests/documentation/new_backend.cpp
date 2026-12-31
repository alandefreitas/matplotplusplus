// The code of docs/src/contributor/common-scenarios/new-backend.md
#include <algorithm>
#include <array>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <matplot/matplot.h>
#include <set>
#include <string>
#include <vector>

// --8<-- [start:backend]
/** Draws figures to an SVG file, from the paths the axes send it */
class svg_backend : public matplot::backend::backend_interface {
  public:
    // The library restores the name of the file after a save, and an empty name
    // clears it, so the draw that follows writes nothing.
    bool output(const std::string &filename) override {
        if (!filename.empty() &&
            (filename.size() < 4 ||
             filename.compare(filename.size() - 4, 4, ".svg") != 0)) {
            return false;
        }
        filename_ = filename;
        return true;
    }

    unsigned int width() override { return width_; }
    unsigned int height() override { return height_; }
    void width(unsigned int w) override { width_ = w; }
    void height(unsigned int h) override { height_ = h; }

    void draw_background(const std::array<float, 4> &color) override {
        background_ = color;
    }

    void draw_rectangle(double x1, double x2, double y1, double y2,
                        const std::array<float, 4> &color) override {
        body_ += "<rect x=\"" + matplot::num2str(x1) + "\" y=\"" +
                 matplot::num2str(flip(y2)) + "\" width=\"" +
                 matplot::num2str(x2 - x1) + "\" height=\"" +
                 matplot::num2str(flip(y1) - flip(y2)) + "\" fill=\"" +
                 hex(color) + "\"/>\n";
    }

    void draw_path(const std::vector<double> &x,
                   const std::vector<double> &y,
                   const std::array<float, 4> &color) override {
        std::string points;
        for (size_t i = 0; i < x.size(); ++i) {
            points +=
                matplot::num2str(x[i]) + "," + matplot::num2str(flip(y[i]));
            if (i + 1 != x.size()) {
                points += " ";
            }
        }
        body_ += "<polyline points=\"" + points + "\" fill=\"none\" stroke=\"" +
                 hex(color) + "\" stroke-width=\"1\"/>\n";
    }

    bool new_frame() override {
        body_.clear();
        return true;
    }

    bool render_data() override {
        if (filename_.empty()) {
            return false;
        }
        std::ofstream file(filename_);
        file << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << width_
             << "\" height=\"" << height_ << "\">\n"
             << "<rect width=\"100%\" height=\"100%\" fill=\""
             << hex(background_) << "\"/>\n"
             << body_ << "</svg>\n";
        return file.good();
    }

  private:
    // The axes count y from the bottom of the image, an SVG file from the top
    double flip(double value) const {
        return static_cast<double>(height_) - value;
    }

    static std::string hex(const std::array<float, 4> &color) {
        char buffer[8];
        std::snprintf(buffer, sizeof(buffer), "#%02x%02x%02x",
                      static_cast<int>(color[1] * 255.f + 0.5f),
                      static_cast<int>(color[2] * 255.f + 0.5f),
                      static_cast<int>(color[3] * 255.f + 0.5f));
        return buffer;
    }

    std::string filename_;
    std::string body_;
    unsigned int width_{560};
    unsigned int height_{420};
    std::array<float, 4> background_{0.f, 1.f, 1.f, 1.f};
};
// --8<-- [end:backend]

// The contents of a file the backend wrote
std::string read(const std::string &filename) {
    std::ifstream file(filename);
    return std::string(std::istreambuf_iterator<char>(file),
                       std::istreambuf_iterator<char>());
}

// The colors of the paths of a file the backend wrote
std::set<std::string> strokes(const std::string &svg) {
    std::set<std::string> colors;
    const std::string key = "stroke=\"";
    for (auto at = svg.find(key); at != std::string::npos;
         at = svg.find(key, at + key.size())) {
        const auto start = at + key.size();
        colors.insert(svg.substr(start, svg.find('"', start) - start));
    }
    return colors;
}

bool use_the_backend() {
    // --8<-- [start:use]
    auto f = matplot::figure<svg_backend>(true);
    f->size(600, 400);

    std::vector<double> x = {1, 2, 3, 4, 5};
    std::vector<double> y = {3, 7, 2, 8, 5};
    f->current_axes()->plot(x, y);
    f->save("line.svg");
    // --8<-- [end:use]

    // save() accepts the name, and the file holds the path of the line
    const std::string file = read("line.svg");
    return f->save("line.svg") && file.find("<polyline") != std::string::npos;
}

void other_plot_types() {
    // --8<-- [start:bar]
    auto f = matplot::figure<svg_backend>(true);
    f->size(600, 400);

    std::vector<double> y = {3, 7, 2, 8, 5};
    f->current_axes()->bar(y);
    f->save("bars.svg");
    // --8<-- [end:bar]
}

// Not called by main: it writes the two pictures of the page
void save_pictures(const std::string &dir) {
    {
        auto f = matplot::figure<svg_backend>(true);
        f->size(600, 400);

        std::vector<double> x = {1, 2, 3, 4, 5};
        std::vector<double> y = {3, 7, 2, 8, 5};
        f->current_axes()->plot(x, y);
        f->save(dir + "/svg-backend.svg");
    }
    {
        auto f = matplot::figure<svg_backend>(true);
        f->size(600, 400);

        std::vector<double> y = {3, 7, 2, 8, 5};
        f->current_axes()->bar(y);
        f->save(dir + "/svg-backend-bars.svg");
    }
}

int main() {
    if (!use_the_backend()) {
        return 1;
    }
    other_plot_types();

    // The bars reach no path of their own: the colors of the paths of the bars
    // are the colors of the axes, which the file of the line holds too, and the
    // color of the line is in the file of the line alone
    const std::set<std::string> line = strokes(read("line.svg"));
    const std::set<std::string> bars = strokes(read("bars.svg"));
    if (bars.empty() ||
        !std::includes(line.begin(), line.end(), bars.begin(), bars.end()) ||
        bars.size() >= line.size()) {
        return 1;
    }

    // A name the backend cannot write is not a save
    auto other = matplot::figure<svg_backend>(true);
    if (other->save("check.png")) {
        return 1;
    }

    std::remove("line.svg");
    std::remove("bars.svg");
    return 0;
}
