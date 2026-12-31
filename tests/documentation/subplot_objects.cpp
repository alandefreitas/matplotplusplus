// The code of docs/src/user/subplots/subplot-objects.md
#include <matplot/matplot.h>
#include <string>
#include <vector>

using namespace matplot;
using std::vector;

static const vector<double> x = {1, 2, 3, 4};
static const vector<double> y = {1, 4, 9, 16};

void change_the_axes() {
    // --8<-- [start:current]
    plot(x, y);
    auto ax = gca(); // the subplot where plot() drew
    ax->title("Squares");
    ax->xlabel("n");
    ax->ylabel("n^2");
    // --8<-- [end:current]
}

void box_off() {
    // --8<-- [start:box]
    plot(x, y);
    box(off); // only the left and bottom borders
    // --8<-- [end:box]
}

void clear_the_axes() {
    // --8<-- [start:cla]
    cla(); // removes the plots and the legend, keeps the title and labels
    // --8<-- [end:cla]
}

// Not called by main: needs gnuplot
void save_pictures(const std::string &dir) {
    auto f = figure(true);
    f->size(900, 420);
    subplot(1, 2, 0);
    plot(x, y);
    title("box(on)");
    subplot(1, 2, 1);
    box_off();
    title("box(off)");
    f->save(dir + "/box.svg");
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    change_the_axes();
    clear_the_axes();
    if (!gca()->children().empty() || gca()->title() != "Squares") {
        std::cerr << "cla() should remove the plots and keep the title"
                  << std::endl;
        return 1;
    }
}
