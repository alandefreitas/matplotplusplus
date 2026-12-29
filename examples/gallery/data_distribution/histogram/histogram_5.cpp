#include <cmath>
#include <matplot/matplot.h>
#include <random>

int main() {
    using namespace matplot;

    std::vector<double> x = randn(1000, 0, 1);

    auto h = hist(x);
    title(num2str(h->num_bins()) + " bins");

    h->num_bins(50);
    title(num2str(h->num_bins()) + " bins");

    show();
    return 0;
}