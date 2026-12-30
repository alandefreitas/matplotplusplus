// The code of docs/src/user/common-scenarios/benchmarks.md
#include "random_numbers.h"
#include <iostream>
#include <matplot/matplot.h>

// --8<-- [start:algorithms]
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <string>
#include <vector>

using namespace matplot;
using std::vector;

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

// Version 2: sort each half, then merge the two, with a buffer of the same size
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
// Nanoseconds that one sort of n values takes, over one batch of many sorts.
// Each sort gets other values, so the processor cannot learn them
template <class Sort>
double time_sort(Sort sort, const vector<int> &values, size_t n) {
    vector<int> work = values;
    const size_t count = values.size() / n;
    const auto begin = std::chrono::steady_clock::now();
    for (size_t i = 0; i < count; ++i) {
        sort(work.data() + i * n, work.data() + (i + 1) * n);
    }
    const auto end = std::chrono::steady_clock::now();
    // Use the result, so that the compiler cannot drop the work
    if (!std::is_sorted(work.begin(), work.begin() + n)) {
        std::cout << "not sorted\n";
    }
    return std::chrono::duration<double, std::nano>(end - begin).count() /
           static_cast<double>(count);
}

// Print the table of times that the page plots
void measure(size_t runs) {
    random_numbers numbers(1);
    vector<int> values(1 << 18);
    for (int &v : values) {
        v = static_cast<int>(numbers.uniform() * 1e6);
    }
    vector<int> buffer(values.size());
    auto merge = [&](int *first, int *last) {
        merge_sort(first, last, buffer.data());
    };
    for (size_t n :
         {4, 8, 16, 32, 64, 128, 160, 192, 224, 256, 512, 1024, 2048, 4096}) {
        vector<double> insertion_times, merge_times;
        // One run of each in turn, so that a busy moment of the computer
        // does not fall on one version only
        for (size_t r = 0; r < runs + 1; ++r) {
            const double a = time_sort(insertion_sort, values, n);
            const double b = time_sort(merge, values, n);
            // The first run warms up the caches and is not counted
            if (r > 0) {
                insertion_times.push_back(a);
                merge_times.push_back(b);
            }
        }
        for (const auto *times : {&insertion_times, &merge_times}) {
            std::cout << n;
            for (double t : *times) {
                std::cout << ", " << std::round(10. * t) / 10.;
            }
            std::cout << "\n";
        }
    }
}
// --8<-- [end:measure]

// --8<-- [start:data]
// Nanoseconds for one sort of n values, 11 runs of each version. From one run
// of measure() on one computer: an Apple M4 Max, Apple clang 21, -O2
struct timing {
    size_t n;
    vector<double> insertion, merge;
};

const vector<timing> timings = {
    {4,
     {13.2, 13.4, 13.6, 13.8, 13.1, 12.3, 13.4, 13.3, 13.5, 13.1, 13.},
     {30.4, 30., 29.7, 29.5, 28., 28.9, 30.2, 30.6, 30.4, 29.7, 30.}},
    {8,
     {40., 37.5, 37.3, 37., 40.8, 37.3, 37.5, 37.6, 37.7, 37., 36.6},
     {81.7, 81.4, 80.4, 79.9, 82.7, 81.8, 82.7, 81.8, 80.7, 79.9, 79.7}},
    {16,
     {96., 100.1, 95.4, 95.3, 94.3, 94.2, 99.1, 97.3, 91.2, 89.8, 96.1},
     {196.4, 193.8, 193.4, 194.5, 193.1, 193.4, 191.3, 192.2, 176.1, 182.6,
      189.5}},
    {32,
     {248.8, 246.6, 244.9, 249.1, 245.2, 245.9, 259.6, 242.7, 246.5, 244.4,
      244.2},
     {442.8, 443.4, 443.8, 458., 451.2, 441.4, 436.5, 438.5, 441.1, 441.2,
      445.5}},
    {64,
     {652.9, 643.2, 661.6, 654.9, 616.5, 632.5, 668.7, 616.8, 631.4, 755.8,
      651.3},
     {1033., 1060., 1008., 1032., 1001., 991., 991.3, 998.9, 1108., 1107.,
      1017.}},
    {128,
     {1859., 1855., 1775., 1923., 1949., 1936., 2007., 1852., 1893., 1818.,
      1900.},
     {2396., 2228., 2365., 2287., 2469., 2441., 2275., 2396., 2213., 2185.,
      2221.}},
    {160,
     {2732., 2708., 2733., 2745., 2675., 2704., 2813., 2771., 2716., 2596.,
      2960.},
     {2867., 3106., 2941., 3004., 3044., 3087., 2975., 2924., 3000., 2944.,
      3308.}},
    {192,
     {3784., 4027., 4013., 4142., 3799., 4026., 4145., 4132., 3874., 3759.,
      3822.},
     {3640., 3845., 3705., 4124., 3598., 4058., 3760., 3745., 3806., 3757.,
      3770.}},
    {224,
     {4943., 5359., 4866., 5212., 4743., 5282., 5384., 5158., 5394., 4638.,
      4863.},
     {4983., 4693., 4526., 4455., 4735., 4755., 4647., 4733., 4819., 4262.,
      4520.}},
    {256,
     {6154., 6118., 5627., 6194., 5865., 6119., 6144., 6193., 6143., 6130.,
      6191.},
     {5084., 4968., 4874., 5169., 5095., 5025., 5048., 5155., 5074., 5105.,
      5072.}},
    {512,
     {20960., 20720., 20070., 21180., 20140., 20620., 20950., 20970., 20950.,
      20960., 20960.},
     {11010., 10770., 11200., 11090., 10950., 10930., 10930., 11110., 11100.,
      11070., 11100.}},
    {1024,
     {75530., 75940., 72840., 75580., 77250., 76130., 76360., 77660., 74980.,
      75220., 76320.},
     {24460., 23820., 24070., 23350., 24400., 24280., 24270., 24590., 24870.,
      24260., 23810.}},
    {2048,
     {284900., 287900., 287500., 289300., 280800., 285400., 287400., 286200.,
      298000., 287800., 288500.},
     {47650., 48660., 53300., 52090., 55730., 53400., 53080., 53220., 53390.,
      52580., 52850.}},
    {4096,
     {1114000., 1107000., 1104000., 1111000., 1109000., 1114000., 1108000.,
      1092000., 1090000., 1098000., 1102000.},
     {114200., 114000., 112800., 113700., 114700., 112700., 112700., 111300.,
      112100., 107800., 112000.}},
};

// Median microseconds at 192 values, for the run above and for five more runs
// of measure() on the same computer, all of them
struct medians_of_run {
    double insertion, merge;
};

const vector<medians_of_run> runs_at_192 = {{4.01, 3.76}, {3.74, 3.83},
                                            {3.73, 3.82}, {3.72, 3.77},
                                            {3.75, 3.81}, {3.73, 3.76}};
// --8<-- [end:data]

// --8<-- [start:time]
double median_of(vector<double> values) {
    std::sort(values.begin(), values.end());
    return values[values.size() / 2];
}

// Every run as a dot, and a line through the median of each size
void plot_time(axes_handle ax) {
    const vector<std::array<float, 4>> colors = {{0.f, 0.00f, 0.45f, 0.70f},
                                                 {0.f, 0.85f, 0.33f, 0.10f}};
    vector<vector<double>> medians(2);
    vector<double> size;
    for (const timing &t : timings) {
        size.push_back(static_cast<double>(t.n));
        medians[0].push_back(median_of(t.insertion) / 1000.);
        medians[1].push_back(median_of(t.merge) / 1000.);
    }
    for (size_t k = 0; k < 2; ++k) {
        auto median_line = ax->loglog(size, medians[k]);
        median_line->color(colors[k]).line_width(2);
        ax->hold(true);
    }
    for (size_t k = 0; k < 2; ++k) {
        vector<double> x, y;
        for (const timing &t : timings) {
            for (double ns : k == 0 ? t.insertion : t.merge) {
                x.push_back(static_cast<double>(t.n));
                y.push_back(ns / 1000.);
            }
        }
        auto dots = ax->loglog(x, y, "o");
        dots->color(colors[k]).marker_size(4);
    }
    ax->xlim({3., 6000.});
    ax->ylim({0.005, 3000.});
    ax->xlabel("Values to sort");
    ax->ylabel("Time of one sort (µs)");
    auto key = matplot::legend(
        ax, vector<std::string>{"Insertion sort", "Merge sort"});
    key->location(legend::general_alignment::topleft);
}
// --8<-- [end:time]

// --8<-- [start:ratio]
// How many times longer insertion sort takes, for each run
void plot_ratio(axes_handle ax) {
    vector<double> size, ratio, x, y;
    for (const timing &t : timings) {
        size.push_back(static_cast<double>(t.n));
        ratio.push_back(median_of(t.insertion) / median_of(t.merge));
        // The two versions of a run were measured one after the other
        for (size_t r = 0; r < t.insertion.size(); ++r) {
            x.push_back(static_cast<double>(t.n));
            y.push_back(t.insertion[r] / t.merge[r]);
        }
    }
    auto ratio_line = ax->loglog(size, ratio);
    ratio_line->color("black").line_width(2);
    ax->hold(true);
    auto dots = ax->loglog(x, y, "o");
    dots->color("black").marker_size(4);
    // Above this line merge sort is faster, below it insertion sort
    auto even =
        ax->loglog(vector<double>{3., 6000.}, vector<double>{1., 1.}, "--");
    even->color("red").line_width(1.5);
    ax->xlim({3., 6000.});
    ax->ylim({0.3, 15.});
    ax->yticks({0.5, 1., 2., 5., 10.});
    ax->xlabel("Values to sort");
    ax->ylabel("Insertion time / merge time");
    ax->text(4., 4., "Merge sort is faster above the line");
}
// --8<-- [end:ratio]

// --8<-- [start:spread]
// The runs of both versions for one size, as two boxes
void plot_spread(axes_handle ax, size_t n) {
    for (const timing &t : timings) {
        if (t.n != n) {
            continue;
        }
        vector<double> microseconds;
        vector<std::string> version;
        for (double ns : t.insertion) {
            microseconds.push_back(ns / 1000.);
            version.push_back("Insertion");
        }
        for (double ns : t.merge) {
            microseconds.push_back(ns / 1000.);
            version.push_back("Merge");
        }
        ax->boxplot(microseconds, version);
        // Some space above and below the runs
        const auto [lowest, highest] =
            std::minmax_element(microseconds.begin(), microseconds.end());
        const double space = 0.1 * (*highest - *lowest);
        ax->ylim({*lowest - space, *highest + space});
        ax->title(std::to_string(n) + " values");
    }
}
// --8<-- [end:spread]

// --8<-- [start:figure]
void plot_overview(figure_handle f) {
    auto time = f->add_axes({0.10f, 0.45f, 0.86f, 0.50f});
    plot_time(time);
    time->title("Time against size");
    // The panel below has the same axis
    time->xlabel("");

    auto ratio = f->add_axes({0.10f, 0.08f, 0.86f, 0.29f});
    plot_ratio(ratio);

    // Larger text, for a picture shown smaller than it is
    for (const auto &ax : f->children()) {
        ax->font_size(12);
    }
}
// --8<-- [end:figure]

// Not called by main: it saves the pictures of the page
void save_benchmarks() {
    // --8<-- [start:save]
    auto f = figure(true);
    f->size(800, 800);
    plot_overview(f);
    f->save("benchmarks.svg");
    // --8<-- [end:save]

    auto step = [&](auto plot_step, unsigned height, const char *file) {
        auto g = figure(true);
        g->size(800, height);
        auto ax = g->add_axes({0.10f, 0.13f, 0.86f, 0.82f});
        plot_step(ax);
        ax->font_size(12);
        g->save(file);
    };
    step(plot_time, 480, "benchmarks-time.svg");
    step(plot_ratio, 400, "benchmarks-ratio.svg");

    auto g = figure(true);
    g->size(800, 340);
    const std::array<size_t, 3> sizes = {128, 192, 256};
    for (size_t i = 0; i < sizes.size(); ++i) {
        auto ax = g->add_axes(
            {0.09f + 0.315f * static_cast<float>(i), 0.11f, 0.24f, 0.78f});
        plot_spread(ax, sizes[i]);
        if (i == 0) {
            ax->ylabel("Time of one sort (µs)");
        }
        ax->font_size(12);
    }
    g->save("benchmarks-spread.svg");
}

// With an argument, it measures again and prints the table of this computer
int main(int argc, char **) {
    if (argc > 1) {
        measure(11);
        return 0;
    }
    // A quiet figure with no backend opens no window and needs no gnuplot
    auto f = figure_no_backend(true);
    plot_overview(f);
    plot_spread(f->add_subplot(2, 1, 0), 192);

    // What the page says about these numbers
    for (const timing &t : timings) {
        const double insertion = median_of(t.insertion);
        const double merge = median_of(t.merge);
        std::cout << t.n << " values: insertion " << insertion / 1000.
                  << " us, merge " << merge / 1000. << " us, ratio "
                  << insertion / merge << "\n";
    }
    for (const medians_of_run &run : runs_at_192) {
        std::cout << "192 values, one run: insertion " << run.insertion
                  << " us, merge " << run.merge << " us\n";
    }
    return 0;
}
