// A live view of the training of a small classifier. Page:
// docs/src/user/advanced-scenarios/machine-learning.md
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <matplot/matplot.h>
#include <random>
#include <string>
#include <thread>
#include <vector>

// --8<-- [start:data]
// Points of the plane in two classes, 0 and 1
struct samples {
    std::vector<double> x, y;
    std::vector<int> label;
};

// Made-up data: two half moons that reach into each other, with noise
samples two_moons(size_t count, std::mt19937 &random) {
    // The same numbers with every compiler
    auto uniform = [&] { return (random() + 1.) / 4294967297.; };
    auto normal = [&] {
        const double radius = std::sqrt(-2 * std::log(uniform()));
        return radius * std::cos(2 * matplot::pi * uniform());
    };

    samples s;
    for (size_t i = 0; i < count; ++i) {
        const int label = static_cast<int>(i % 2);
        const double angle = matplot::pi * uniform();
        double x = std::cos(angle);
        double y = std::sin(angle);
        if (label == 1) {
            x = 1 - x;
            y = 0.5 - y;
        }
        const double noise_x = 0.3 * normal();
        const double noise_y = 0.3 * normal();
        s.x.push_back(x + noise_x);
        s.y.push_back(y + noise_y);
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

    explicit classifier(std::mt19937 &random) {
        auto uniform = [&] { return (random() + 1.) / 4294967297.; };
        for (size_t k = 0; k < hidden; ++k) {
            for (size_t p = 0; p < 3; ++p) {
                weight_[4 * k + p] = 6 * uniform() - 3;
            }
            weight_[4 * k + 3] = 0.6 * uniform() - 0.3;
        }
    }

    // The probability that the point is of class 1
    double predict(double x, double y) const {
        double sum = weight_[4 * hidden];
        for (size_t k = 0; k < hidden; ++k) {
            sum += weight_[4 * k + 3] * unit(k, x, y);
        }
        return 1 / (1 + std::exp(-sum));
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
                const double back = error * weight_[4 * k + 3] * (1 - h * h);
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

// Mean cross-entropy: 0 for a sure and right answer, 0.69 for a coin toss
double loss(const classifier &net, const samples &s) {
    double sum = 0;
    for (size_t i = 0; i < s.label.size(); ++i) {
        const double p = net.predict(s.x[i], s.y[i]);
        const double correct = s.label[i] == 1 ? p : 1 - p;
        sum -= std::log(std::max(correct, 1e-12));
    }
    return sum / static_cast<double>(s.label.size());
}
// --8<-- [end:network]

// --8<-- [start:borders]
// The samples of each class, and the border where the network gives both
// classes the same probability
matplot::contours_handle plot_regions(matplot::axes_handle ax,
                                      const samples &s) {
    auto [x, y] = matplot::meshgrid(matplot::linspace(-2, 3, 51),
                                    matplot::linspace(-1.5, 2, 51));
    auto border = ax->contour(x, y, x, std::vector<double>{0.5});
    border->color("black").line_width(2);
    ax->hold(true);

    // Colors are {transparency, red, green, blue}
    const std::array<std::array<float, 4>, 2> colors = {
        {{0.f, 0.f, 0.f, 0.f}, {0.f, 0.80f, 0.27f, 0.55f}}};
    const std::array<const char *, 2> markers = {"o", "^"};
    for (int label = 0; label < 2; ++label) {
        std::vector<double> px, py;
        for (size_t i = 0; i < s.label.size(); ++i) {
            if (s.label[i] == label) {
                px.push_back(s.x[i]);
                py.push_back(s.y[i]);
            }
        }
        const size_t k = static_cast<size_t>(label);
        auto points = ax->plot(px, py, markers[k]);
        points->color(colors[k]).marker_face_color(colors[k]).marker_size(5);
    }
    ax->xlim({-2, 3});
    ax->ylim({-1.5, 2});
    ax->font_size(14);
    return border;
}
// --8<-- [end:borders]

int main() {
    using namespace matplot;

    // --8<-- [start:samples]
    std::mt19937 random(12);
    const samples training = two_moons(80, random);
    const samples validation = two_moons(400, random);
    // --8<-- [end:samples]

    // --8<-- [start:figure]
    // A quiet figure draws only when the program says so
    auto f = figure(true);
    f->size(600, 640);
    // Colors are {transparency, red, green, blue}. They differ in lightness,
    // so they also differ for color-blind readers
    const std::array<float, 4> orange = {0.f, 0.90f, 0.55f, 0.f};
    const std::array<float, 4> blue = {0.f, 0.f, 0.25f, 0.55f};

    // Above, the two losses of each epoch, on log axes
    auto top = f->add_axes({0.11f, 0.52f, 0.85f, 0.42f});
    auto training_line =
        top->loglog(std::vector<double>{1}, std::vector<double>{1});
    training_line->color(orange).line_width(3);
    top->hold(true);
    auto validation_line =
        top->loglog(std::vector<double>{1}, std::vector<double>{1});
    validation_line->color(blue).line_width(3);
    auto best_line =
        top->loglog(std::vector<double>{1}, std::vector<double>{1}, "--");
    best_line->color("black").line_width(1.5);
    top->xlim({1, 3000});
    top->ylim({0.01, 2});
    top->xlabel("Epoch");
    top->x_axis().label_font_size(14);
    top->font_size(14);
    auto key = matplot::legend(
        top, std::vector<std::string>{"Training", "Validation", "Kept epoch"});
    key->location(legend::general_alignment::bottomleft);
    key->font_size(14);
    key->box(false);

    // Below, the borders of the kept network and of the network now, with the
    // training samples
    auto kept_axes = f->add_axes({0.09f, 0.07f, 0.40f, 0.33f});
    auto kept_border = plot_regions(kept_axes, training);
    auto current_axes = f->add_axes({0.56f, 0.07f, 0.40f, 0.33f});
    auto border = plot_regions(current_axes, training);
    // --8<-- [end:figure]

    // --8<-- [start:update]
    std::vector<double> epochs, training_loss, validation_loss;
    const auto grid = meshgrid(linspace(-2, 3, 51), linspace(-1.5, 2, 51));
    auto probability_of = [&](const classifier &net) {
        return transform(grid.first, grid.second,
                         [&](double x, double y) { return net.predict(x, y); });
    };

    auto update_figure = [&](const classifier &net, const classifier &kept,
                             size_t best) {
        training_line->x_data(epochs).y_data(training_loss);
        validation_line->x_data(epochs).y_data(validation_loss);
        const double at = static_cast<double>(best);
        best_line->x_data({at, at}).y_data({0.01, 2});
        kept_border->z_data(probability_of(kept));
        border->z_data(probability_of(net));

        top->title("Loss, epoch " + std::to_string(epochs.size()));
        kept_axes->title("Kept: epoch " + std::to_string(best));
        current_axes->title("Now: epoch " + std::to_string(epochs.size()));
        f->draw();

        // This network is small and fast, so wait to make the changes
        // visible. A text terminal has no motion to see.
        if (f->backend()->output_format() != "dumb") {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    };
    // --8<-- [end:update]

    // --8<-- [start:loop]
    // Replace the network and its samples with your model and data
    classifier net(random);
    classifier kept = net;
    double lowest = loss(net, validation);
    size_t best = 1, next_update = 1;

    for (size_t epoch = 1; epoch <= 3000; ++epoch) {
        net.train(training, 0.2);
        epochs.push_back(static_cast<double>(epoch));
        training_loss.push_back(loss(net, training));
        validation_loss.push_back(loss(net, validation));
        if (validation_loss.back() < lowest) {
            lowest = validation_loss.back();
            kept = net;
            best = epoch;
        }

        // More epochs between updates as they go by, as on the log axis
        if (epoch == next_update || epoch == 3000) {
            update_figure(net, kept, best);
            next_update += 1 + next_update / 10;
        }
    }
    // --8<-- [end:loop]

    // Keeps the window open
    f->show();
}
