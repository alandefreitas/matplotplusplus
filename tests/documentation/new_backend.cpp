// The code of docs/src/contributor/how-to/new-backend.md
#include <cstdio>
#include <fstream>
#include <iostream>
#include <iterator>
#include <matplot/matplot.h>
#include <string>
#include <vector>

// --8<-- [start:backend]
/** Sends a figure as a telegram: one sentence for each line of data */
class telegram : public matplot::backend::backend_interface {
  public:
    bool output(const std::string &filename) override {
        // An empty name comes after a save, to clear the file
        if (!filename.empty() &&
            (filename.size() < 4 ||
             filename.compare(filename.size() - 4, 4, ".txt") != 0)) {
            return false;
        }
        filename_ = filename;
        return true;
    }

    bool new_frame() override {
        text_.clear();
        return true;
    }

    // The frame and the ticks of the axes are gray, and the data has a color
    void draw_path(const std::vector<double> &, const std::vector<double> &y,
                   const std::array<float, 4> &color) override {
        const bool gray = color[1] == color[2] && color[2] == color[3];
        if (y.size() < 2 || gray) {
            return;
        }
        // y counts from the bottom of the image
        text_ += y.back() > y.front() ? "LINE GOES UP STOP "
                                      : "LINE GOES DOWN STOP ";
    }

    // The library draws the plot area with this, and the telegram has no area
    void draw_rectangle(double, double, double, double,
                        const std::array<float, 4> &) override {}

    bool render_data() override {
        if (filename_.empty()) {
            return false;
        }
        std::ofstream file(filename_);
        file << (text_.empty() ? "NOTHING TO REPORT STOP " : text_) << "END\n";
        return file.good();
    }

  private:
    std::string filename_;
    std::string text_;
};
// --8<-- [end:backend]

// The contents of a file the backend wrote
std::string read(const std::string &filename) {
    std::ifstream file(filename);
    return std::string(std::istreambuf_iterator<char>(file),
                       std::istreambuf_iterator<char>());
}

void send_a_line() {
    // --8<-- [start:use]
    auto f = matplot::figure<telegram>(true);
    f->current_axes()->plot(std::vector<double>{3, 2, 4, 7});
    f->save("figure.txt");
    // --8<-- [end:use]
}

void send_bars() {
    // --8<-- [start:bar]
    auto f = matplot::figure<telegram>(true);
    f->current_axes()->bar(std::vector<double>{3, 2, 4, 7});
    f->save("bars.txt");
    // --8<-- [end:bar]
}

int main() {
    send_a_line();
    send_bars();
    const std::string line = read("figure.txt");
    const std::string bars = read("bars.txt");
    std::cout << line << bars;
    std::remove("figure.txt");
    std::remove("bars.txt");

    // A name the backend cannot write is not a save
    auto other = matplot::figure<telegram>(true);
    if (other->save("figure.png")) {
        return 1;
    }
    return line == "LINE GOES UP STOP END\n" &&
                   bars == "NOTHING TO REPORT STOP END\n"
               ? 0
               : 1;
}
