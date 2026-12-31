// The code of docs/src/user/appearance/legends.md
#include <iostream>
#include <matplot/matplot.h>

#include "pictures.h"
#include <string>
#include <vector>

using namespace matplot;
using std::vector;

static const vector<double> x = linspace(0, 10);
static const vector<double> s1 =
    transform(x, [](double t) { return sin(t); });
static const vector<double> s2 =
    transform(x, [](double t) { return cos(t); });
static const vector<double> s3 =
    transform(x, [](double t) { return sin(t) / 2; });

static void three_plots() {
    plot(x, s1);
    hold(on);
    plot(x, s2);
    plot(x, s3);
}

void names_in_order() {
    // --8<-- [start:names]
    plot(x, s1);
    hold(on);
    plot(x, s2);
    ::matplot::legend({"sin(x)", "cos(x)"});
    // --8<-- [end:names]
}

void chosen_plots() {
    // --8<-- [start:chosen]
    auto first = plot(x, s1);
    hold(on);
    plot(x, s2);
    auto third = plot(x, s3);
    ::matplot::legend({first, third}, {"First", "Third"});
    // --8<-- [end:chosen]
}

void layout() {
    three_plots();
    // --8<-- [start:layout]
    auto l = ::matplot::legend({"sin(x)", "cos(x)", "sin(x) / 2"});
    l->location(legend::general_alignment::bottom);
    l->num_columns(3);
    l->box(false);
    // --8<-- [end:layout]
}

void outside() {
    three_plots();
    // --8<-- [start:outside]
    auto l = ::matplot::legend({"sin(x)", "cos(x)", "sin(x) / 2"});
    l->inside(false);
    // --8<-- [end:outside]
}

void hide() {
    // --8<-- [start:hide]
    ::matplot::legend(false);
    // --8<-- [end:hide]
}

// Not called by main: needs gnuplot
void save_pictures(const std::string &dir) {
    auto f = figure(true);
    f->size(900, 800);
    subplot(2, 1, 0);
    three_plots();
    ::matplot::legend({"sin(x)", "cos(x)", "sin(x) / 2"});
    title("Default");
    subplot(2, 1, 1);
    layout();
    ylim({-2, 1});
    title("Bottom, three columns, no box");
    page_pictures::readable();
    f->save(dir + "/legend-layout.svg");

    auto g = figure(true);
    g->size(700, 350);
    outside();
    page_pictures::readable();
    g->save(dir + "/legend-outside.svg");
}

int main() {
    // A quiet figure with no backend opens no window and needs no gnuplot
    figure_no_backend(true);
    names_in_order();
    figure_no_backend(true);
    chosen_plots();
    figure_no_backend(true);
    layout();
    figure_no_backend(true);
    outside();
    hide();
}
