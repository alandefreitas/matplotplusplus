#include <matplot/matplot.h>

int main() {
    using namespace matplot;

    std::vector<double> open = {100, 104, 103, 107, 106, 102, 101, 105,
                                109, 108, 112, 110, 111, 115, 113};
    std::vector<double> high = {105, 106, 108, 109, 107, 104, 106, 110,
                                111, 113, 114, 113, 116, 117, 115};
    std::vector<double> low = {99,  102, 101, 105, 101, 99,  100, 104,
                               106, 107, 109, 108, 110, 112, 109};
    std::vector<double> close = {104, 103, 107, 106, 102, 101, 105, 109,
                                 108, 112, 110, 111, 115, 113, 110};

    // Two weekends without prices
    std::vector<double> day = {1,  2,  3,  4,  5,  8,  9, 10,
                               11, 12, 15, 16, 17, 18, 19};

    auto h = candle(day, open, high, low, close);
    h->rising_color("w");
    h->falling_color("b");
    h->edge_color("b");

    show();
    return 0;
}
