// The code of docs/src/contributor/how-to/new-gallery-example.md
#include <matplot/matplot.h>
#include <string>
#include <vector>

using namespace matplot;

void office_lunch() {
    // --8<-- [start:program]
    std::vector<double> slices = {11, 6, 4, 2};
    std::vector<double> explode = {0, 0, 0, 1};
    std::vector<std::string> names = {"Pepperoni", "Margherita", "Mushroom",
                                      "Pineapple"};
    pie(slices, explode, names);
    title("Office lunch");
    // --8<-- [end:program]
}

// Not called by main: it writes the picture of the page
void save_pictures(const std::string &dir) {
    auto f = figure(true);
    f->size(600, 420);
    office_lunch();
    f->save(dir + "/office-lunch.svg");
}

int main() {
    auto f = figure_no_backend(true);
    office_lunch();
    return f->current_axes()->children().size() == 1 ? 0 : 1;
}
