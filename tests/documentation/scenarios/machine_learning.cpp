// The code of docs/src/user/common-scenarios/machine-learning.md
#include "random_numbers.h"
#include <iostream>
#include <matplot/matplot.h>

// --8<-- [start:data]
#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include <vector>

using namespace matplot;
using std::vector;

// Points of the plane in two classes, 0 and 1
struct samples {
    vector<double> x, y;
    vector<int> label;
};

// Two half moons that reach into each other, with noise
samples two_moons(size_t count, random_numbers &numbers) {
    samples s;
    for (size_t i = 0; i < count; ++i) {
        const int label = static_cast<int>(i % 2);
        const double angle = pi * numbers.uniform();
        double x = std::cos(angle);
        double y = std::sin(angle);
        if (label == 1) {
            x = 1. - x;
            y = 0.5 - y;
        }
        s.x.push_back(x + 0.3 * numbers.normal());
        s.y.push_back(y + 0.3 * numbers.normal());
        s.label.push_back(label);
    }
    return s;
}
// --8<-- [end:data]

// --8<-- [start:network]
// A network with one hidden layer of tanh units and a sigmoid output
class classifier {
  public:
    static constexpr size_t hidden = 32;
    static constexpr size_t parameters = 4 * hidden + 1;

    explicit classifier(random_numbers &numbers) {
        for (size_t k = 0; k < hidden; ++k) {
            weight_[4 * k] = 2. * numbers.normal();
            weight_[4 * k + 1] = 2. * numbers.normal();
            weight_[4 * k + 2] = 2. * numbers.normal();
            weight_[4 * k + 3] = 0.2 * numbers.normal();
        }
    }

    // The probability that the point is of class 1
    double predict(double x, double y) const {
        double sum = weight_[4 * hidden];
        for (size_t k = 0; k < hidden; ++k) {
            sum += weight_[4 * k + 3] * unit(k, x, y);
        }
        return 1. / (1. + std::exp(-sum));
    }

    // One step of gradient descent with momentum on all the samples
    void train(const samples &s, double rate) {
        std::array<double, parameters> gradient{};
        for (size_t i = 0; i < s.label.size(); ++i) {
            // Derivative of the cross-entropy with respect to the sum
            const double error = (predict(s.x[i], s.y[i]) - s.label[i]) /
                                 static_cast<double>(s.label.size());
            for (size_t k = 0; k < hidden; ++k) {
                const double h = unit(k, s.x[i], s.y[i]);
                const double back = error * weight_[4 * k + 3] * (1. - h * h);
                gradient[4 * k] += back * s.x[i];
                gradient[4 * k + 1] += back * s.y[i];
                gradient[4 * k + 2] += back;
                gradient[4 * k + 3] += error * h;
            }
            gradient[4 * hidden] += error;
        }
        for (size_t p = 0; p < parameters; ++p) {
            velocity_[p] = 0.9 * velocity_[p] - rate * gradient[p];
            weight_[p] += velocity_[p];
        }
    }

  private:
    double unit(size_t k, double x, double y) const {
        return std::tanh(weight_[4 * k] * x + weight_[4 * k + 1] * y +
                         weight_[4 * k + 2]);
    }

    // For each hidden unit: two input weights, a bias, and an output weight.
    // The bias of the output is the last one
    std::array<double, parameters> weight_{};
    std::array<double, parameters> velocity_{};
};

// Mean cross-entropy: 0 for a sure and right answer, ln 2 for a coin toss
double loss(const classifier &net, const samples &s) {
    double sum = 0.;
    for (size_t i = 0; i < s.label.size(); ++i) {
        const double p = net.predict(s.x[i], s.y[i]);
        const double correct = s.label[i] == 1 ? p : 1. - p;
        sum -= std::log(std::max(correct, 1e-12));
    }
    return sum / static_cast<double>(s.label.size());
}

// The part of the samples that the network classifies right
double accuracy(const classifier &net, const samples &s) {
    size_t correct = 0;
    for (size_t i = 0; i < s.label.size(); ++i) {
        correct += (net.predict(s.x[i], s.y[i]) > 0.5) == (s.label[i] == 1);
    }
    return static_cast<double>(correct) / static_cast<double>(s.label.size());
}
// --8<-- [end:network]

// --8<-- [start:training]
struct training_run {
    samples training, validation;
    // The loss after each epoch, one step with all the training samples
    vector<double> epoch, training_loss, validation_loss;
    // The network at its lowest validation loss, and at the end
    classifier best, last;
    size_t best_epoch;
};

// Early stopping: the training ends when the validation loss has not improved
// for `patience` epochs
training_run train_classifier(std::uint64_t seed, size_t epochs,
                              size_t patience) {
    random_numbers numbers(seed);
    const samples training = two_moons(80, numbers);
    const samples validation = two_moons(400, numbers);
    classifier net(numbers);
    training_run run{training, validation, {}, {}, {}, net, net, 0};

    double lowest = loss(net, validation);
    for (size_t epoch = 1; epoch <= epochs; ++epoch) {
        net.train(training, 0.2);
        run.epoch.push_back(static_cast<double>(epoch));
        run.training_loss.push_back(loss(net, training));
        run.validation_loss.push_back(loss(net, validation));
        if (run.validation_loss.back() < lowest) {
            lowest = run.validation_loss.back();
            run.best = net;
            run.best_epoch = epoch;
        }
        // --8<-- [start:stopping]
        if (epoch - run.best_epoch >= patience) {
            break;
        }
        // --8<-- [end:stopping]
    }
    run.last = net;
    return run;
}
// --8<-- [end:training]

// --8<-- [start:loss]
void plot_loss(axes_handle ax, const training_run &run) {
    // On a log axis, the late epochs crowd together: draw each 1% of them
    vector<double> epoch, train_loss, validation_loss;
    for (size_t i = 0; i < run.epoch.size(); ++i) {
        if (epoch.empty() || run.epoch[i] >= 1.01 * epoch.back() ||
            i + 1 == run.epoch.size()) {
            epoch.push_back(run.epoch[i]);
            train_loss.push_back(run.training_loss[i]);
            validation_loss.push_back(run.validation_loss[i]);
        }
    }
    auto training = ax->loglog(epoch, train_loss);
    training->line_width(2);
    ax->hold(true);
    auto validation = ax->loglog(epoch, validation_loss);
    validation->line_width(2);
    // A vertical line where the validation loss is the lowest
    const double at = static_cast<double>(run.best_epoch);
    auto stop =
        ax->loglog(vector<double>{at, at}, vector<double>{0.005, 3.}, "--");
    stop->color("black");
    ax->xlim({1., 5000.});
    ax->ylim({0.005, 3.});
    ax->xlabel("Epoch");
    ax->ylabel("Loss");
    auto key =
        matplot::legend(ax, vector<std::string>{"Training", "Validation",
                                                "Lowest validation loss"});
    key->location(legend::general_alignment::bottomleft);
}
// --8<-- [end:loss]

// --8<-- [start:regions]
// The region that the network gives to each class, with the samples on top
void plot_regions(axes_handle ax, const classifier &net, const samples &s) {
    auto [X, Y] = meshgrid(linspace(-2., 3., 71), linspace(-1.5, 2., 71));
    auto probability =
        transform(X, Y, [&](double x, double y) { return net.predict(x, y); });
    // Fill where the probability of class 1 is above 0.5, with a line at the
    // border. The rest stays white, the region of class 0
    ax->contourf(X, Y, probability, vector<double>{0.5, 1.01});
    ax->colormap(
        vector<vector<double>>{{1.00, 0.86, 0.74}, {1.00, 0.86, 0.74}});
    ax->color_box_range(0., 1.);
    ax->color_box(false);
    ax->hold(true);

    const std::array<std::array<float, 4>, 2> colors = {
        {{0.f, 0.00f, 0.30f, 0.70f}, {0.f, 0.80f, 0.25f, 0.00f}}};
    const std::array<const char *, 2> markers = {"o", "^"};
    for (int label = 0; label < 2; ++label) {
        vector<double> x, y;
        for (size_t i = 0; i < s.label.size(); ++i) {
            if (s.label[i] == label) {
                x.push_back(s.x[i]);
                y.push_back(s.y[i]);
            }
        }
        const size_t k = static_cast<size_t>(label);
        auto points = ax->plot(x, y, markers[k]);
        points->color(colors[k]).marker_face_color(colors[k]).marker_size(5);
    }
    ax->xlim({-2., 3.});
    ax->ylim({-1.5, 2.});
    ax->xlabel("x");
    ax->ylabel("y");
}
// --8<-- [end:regions]

// --8<-- [start:figure]
void plot_overview(figure_handle f, const training_run &run) {
    auto curves = f->add_axes({0.09f, 0.52f, 0.87f, 0.43f});
    plot_loss(curves, run);
    curves->title("Loss while training");

    auto early = f->add_axes({0.09f, 0.08f, 0.38f, 0.33f});
    plot_regions(early, run.best, run.training);
    early->title("After " + std::to_string(run.best_epoch) + " epochs");
    auto late = f->add_axes({0.58f, 0.08f, 0.38f, 0.33f});
    plot_regions(late, run.last, run.training);
    late->title("After " + std::to_string(run.epoch.size()) + " epochs");

    // Larger text, for a picture shown smaller than it is
    for (const auto &ax : f->children()) {
        ax->font_size(12);
    }
}
// --8<-- [end:figure]

// Not called by main: it saves the pictures of the page
void save_machine_learning() {
    // Patience as long as the run, to see what more training does
    const training_run run = train_classifier(12, 5000, 5000);

    // --8<-- [start:save]
    auto f = figure(true);
    f->size(800, 800);
    plot_overview(f, run);
    f->save("machine-learning.svg");
    // --8<-- [end:save]

    {
        auto g = figure(true);
        g->size(800, 420);
        auto ax = g->add_axes({0.09f, 0.13f, 0.87f, 0.82f});
        plot_loss(ax, run);
        ax->font_size(12);
        g->save("machine-learning-loss.svg");
    }
    auto g = figure(true);
    g->size(800, 340);
    auto early = g->add_axes({0.09f, 0.15f, 0.38f, 0.74f});
    plot_regions(early, run.best, run.training);
    early->title("After " + std::to_string(run.best_epoch) + " epochs");
    auto late = g->add_axes({0.58f, 0.15f, 0.38f, 0.74f});
    plot_regions(late, run.last, run.training);
    late->title("After 5000 epochs");
    for (const auto &ax : g->children()) {
        ax->font_size(12);
    }
    g->save("machine-learning-regions.svg");

    auto h = figure(true);
    h->size(800, 340);
    auto first = h->add_axes({0.09f, 0.15f, 0.38f, 0.74f});
    plot_regions(first, run.best, run.validation);
    first->title("After " + std::to_string(run.best_epoch) + " epochs");
    auto second = h->add_axes({0.58f, 0.15f, 0.38f, 0.74f});
    plot_regions(second, run.last, run.validation);
    second->title("After 5000 epochs");
    for (const auto &ax : h->children()) {
        ax->font_size(12);
    }
    h->save("machine-learning-validation.svg");
}

// How the two networks of a run compare, for one seed
bool show_run(std::uint64_t seed) {
    const training_run run = train_classifier(seed, 5000, 5000);
    const training_run stopped = train_classifier(seed, 5000, 500);
    const double lowest = run.validation_loss[run.best_epoch - 1];
    std::cout << "Seed " << seed << ": lowest validation loss " << lowest
              << " at epoch " << run.best_epoch << ", at the end "
              << run.validation_loss.back() << "; training loss at the end "
              << run.training_loss.back() << "; right on training "
              << 100. * accuracy(run.best, run.training) << "% then "
              << 100. * accuracy(run.last, run.training) << "%, on validation "
              << 100. * accuracy(run.best, run.validation) << "% then "
              << 100. * accuracy(run.last, run.validation)
              << "%; with a patience of 500 it stops after "
              << stopped.epoch.size() << " epochs and keeps epoch "
              << stopped.best_epoch << "\n";
    return run.validation_loss.back() > 2. * lowest &&
           stopped.best_epoch == run.best_epoch;
}

int main(int argc, char **) {
    const training_run run = train_classifier(12, 5000, 5000);
    // A quiet figure with no backend opens no window and needs no gnuplot
    auto f = figure_no_backend(true);
    plot_overview(f, run);

    // What the page says about these numbers. Any argument runs 30 seeds
    bool rises = show_run(12);
    if (argc > 1) {
        for (std::uint64_t seed = 1; seed <= 30; ++seed) {
            rises = show_run(seed) && rises;
        }
    }
    return rises ? 0 : 1;
}
