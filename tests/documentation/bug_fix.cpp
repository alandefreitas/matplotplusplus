// The code of docs/src/contributor/common-scenarios/bug-fix.md
#include <matplot/matplot.h>
#include <memory>
#include <string>
#include <vector>

#include "../core/recorder.h"

// Not called by main: it opens a window
void report() {
    // --8<-- [start:report]
    auto f = matplot::figure(true);
    f->current_axes()->title("one\ntwo");
    f->current_axes()->plot(std::vector<double>{1, 2, 3});
    f->show();
    // --8<-- [end:report]
}

// --8<-- [start:test]
int main() {
    // A figure with no backend opens no window and needs no gnuplot
    auto f = matplot::figure_no_backend(true);
    // The recorder of tests/core/recorder.h keeps the commands of the figure
    auto r = std::make_shared<recorder>();
    f->backend(r);

    f->current_axes()->title("one\ntwo");
    f->draw();

    // The test fails while the title does not put each line in its own group
    return r->commands.find("{/:Bold one}\\n{/:Bold two}") == std::string::npos;
}
// --8<-- [end:test]

// Not called by main: it writes the picture of the title after the fix
void save_pictures(const std::string &dir) {
    auto f = matplot::figure(true);
    f->current_axes()->title("one\ntwo");
    f->current_axes()->plot(std::vector<double>{1, 2, 3});
    f->save(dir + "/title-line-break-after.svg");
}
