// A live view of a benchmark of two sorting algorithms. Page:
// docs/src/user/common-scenarios/benchmarks.md
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <matplot/matplot.h>
#include <random>
#include <string>
#include <thread>
#include <vector>

// --8<-- [start:algorithms]
// Version 1: put each value in its place among the ones before it
void insertion_sort(int *first, int *last) {
    for (int *i = first + 1; i < last; ++i) {
        const int value = *i;
        int *j = i;
        while (j > first && *(j - 1) > value) {
            *j = *(j - 1);
            --j;
        }
        *j = value;
    }
}

// Version 2: sort each half, then merge the two
void merge_sort(int *first, int *last, int *buffer) {
    if (last - first < 2) {
        return;
    }
    int *middle = first + (last - first) / 2;
    merge_sort(first, middle, buffer);
    merge_sort(middle, last, buffer);
    std::merge(first, middle, middle, last, buffer);
    std::copy(buffer, buffer + (last - first), first);
}
// --8<-- [end:algorithms]

// --8<-- [start:measure]
// Microseconds that one sort of n values takes, over a batch of many sorts
template <class Sort>
double time_sort(Sort sort, const std::vector<int> &values, size_t n) {
    std::vector<int> work = values;
    const size_t count = values.size() / n;
    const auto begin = std::chrono::steady_clock::now();
    for (size_t i = 0; i < count; ++i) {
        sort(work.data() + i * n, work.data() + (i + 1) * n);
    }
    const auto end = std::chrono::steady_clock::now();
    // Use a result, so that the compiler keeps the work
    volatile int result = work[n / 2];
    (void)result;
    return std::chrono::duration<double, std::micro>(end - begin).count() /
           static_cast<double>(count);
}
// --8<-- [end:measure]

double median_of(std::vector<double> values) {
    std::sort(values.begin(), values.end());
    return values[values.size() / 2];
}

int main() {
    using namespace matplot;

    std::mt19937 random(1);
    std::vector<int> values(1 << 16);
    for (int &v : values) {
        v = static_cast<int>(random() % 1000000);
    }
    std::vector<int> buffer(values.size());
    auto merge_with_buffer = [&](int *first, int *last) {
        merge_sort(first, last, buffer.data());
    };

    // --8<-- [start:figure]
    // A quiet figure draws only when the program says so
    auto f = figure(true);
    f->size(600, 640);
    // Colors are {transparency, red, green, blue}
    const std::array<float, 4> orange = {0.f, 0.90f, 0.55f, 0.f};
    const std::array<float, 4> blue = {0.f, 0.f, 0.30f, 0.65f};
    const std::array<float, 4> gray = {0.f, 0.55f, 0.55f, 0.55f};
    const std::vector<double> one = {1};

    // Above, the time of one sort, the median of the runs of each size
    auto top = f->add_axes({0.12f, 0.50f, 0.83f, 0.44f});
    auto insertion_line = top->loglog(one, one);
    insertion_line->color(orange).line_width(3);
    top->hold(true);
    auto merge_line = top->loglog(one, one);
    merge_line->color(blue).line_width(3);
    top->xlim({3, 3000});
    top->font_size(14);
    auto names = matplot::legend(
        top, std::vector<std::string>{"Insertion sort", "Merge sort"});
    names->location(legend::general_alignment::bottomright);
    names->font_size(14);
    names->box(false);

    // Below, the ratio of the two times, with its lowest and highest run
    auto bottom = f->add_axes({0.12f, 0.09f, 0.83f, 0.30f});
    auto ratio_line = bottom->loglog(one, one);
    ratio_line->color("black").line_width(3);
    bottom->hold(true);
    auto lowest_line = bottom->loglog(one, one);
    lowest_line->color(gray).line_width(1);
    auto highest_line = bottom->loglog(one, one);
    highest_line->color(gray).line_width(1);
    bottom
        ->loglog(std::vector<double>{3, 3000}, std::vector<double>{1, 1}, "--")
        ->color("black")
        .line_width(1);
    bottom->xlim({3, 3000});
    bottom->yticks({0.05, 0.1, 0.2, 0.5, 1, 2, 5, 10, 20, 50});
    bottom->title("Insertion time / merge time");
    bottom->xlabel("Values to sort");
    bottom->x_axis().label_font_size(14);
    bottom->font_size(14);
    // --8<-- [end:figure]

    // --8<-- [start:update]
    // One point for each size that is done
    std::vector<double> size, insertion, merge, ratio, lowest, highest;

    auto update_figure = [&](size_t n,
                             const std::vector<double> &insertion_runs,
                             const std::vector<double> &merge_runs,
                             const std::vector<double> &ratio_runs) {
        size.push_back(static_cast<double>(n));
        insertion.push_back(median_of(insertion_runs));
        merge.push_back(median_of(merge_runs));
        ratio.push_back(median_of(ratio_runs));
        lowest.push_back(min(ratio_runs));
        highest.push_back(max(ratio_runs));

        insertion_line->x_data(size).y_data(insertion);
        merge_line->x_data(size).y_data(merge);
        ratio_line->x_data(size).y_data(ratio);
        lowest_line->x_data(size).y_data(lowest);
        highest_line->x_data(size).y_data(highest);
        top->title("Time of one sort (µs): " + std::to_string(n) + " values");
        f->draw();

        // Let gnuplot draw before the next measurement. A text terminal
        // needs no such wait.
        if (f->backend()->output_format() != "dumb") {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
    };
    // --8<-- [end:update]

    // --8<-- [start:loop]
    constexpr int runs = 3;
    // 28 sizes from 4 to 2048, three for each time the size doubles
    for (int step = 0; step <= 27; ++step) {
        const auto n =
            static_cast<size_t>(std::lround(4 * std::pow(2., step / 3.)));
        std::vector<double> insertion_runs, merge_runs, ratio_runs;
        // A first run of each, not counted, warms up the caches
        time_sort(insertion_sort, values, n);
        time_sort(merge_with_buffer, values, n);
        for (int run = 0; run < runs; ++run) {
            // The two versions take turns to go first
            const bool merge_first = run % 2 == 1;
            double m =
                merge_first ? time_sort(merge_with_buffer, values, n) : 0;
            const double i = time_sort(insertion_sort, values, n);
            if (!merge_first) {
                m = time_sort(merge_with_buffer, values, n);
            }
            insertion_runs.push_back(i);
            merge_runs.push_back(m);
            ratio_runs.push_back(i / m);
        }
        // The figure changes only after all the runs of a size
        update_figure(n, insertion_runs, merge_runs, ratio_runs);
    }
    // --8<-- [end:loop]

    // Keeps the window open
    f->show();
}
