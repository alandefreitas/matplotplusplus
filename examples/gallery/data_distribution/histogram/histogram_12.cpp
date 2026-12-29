#include <cmath>
#include <matplot/matplot.h>
#include <random>
#include <thread>

int main() {
    using namespace matplot;

    std::vector<double> x = randn(1000, 0, 1);

    auto h = hist(x);
    title(num2str(h->num_bins()) + " bins");

    for (size_t n_bins : {40, 20, 10, 5}) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        h->num_bins(n_bins);
        title(num2str(h->num_bins()) + " bins");
    }

    show();
    return 0;
}