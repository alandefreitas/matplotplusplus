#include <iostream>
#include <matplot/matplot.h>
#include <set>
#include <thread>
#include <vector>

int main() {
    using namespace matplot;
    auto [x, y, z] = peaks();
    surf(x, y, z);
    colorbar().label("Elevation (ft in 1000s)");

    show();
    return 0;
}