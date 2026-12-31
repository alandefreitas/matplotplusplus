// A live view of a filter at work on a stream, with the spectrum before and
// after it. Page: docs/src/user/advanced-scenarios/signal-processing.md
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <complex>
#include <matplot/matplot.h>
#include <string>
#include <thread>
#include <vector>

constexpr double sample_rate = 8000;
constexpr size_t block_size = 512;

// --8<-- [start:source]
// A made-up stream, in place of a sound card or a recording: tones at 250 and
// 1000 Hz that we want, and a whistle that starts after 2 s and climbs from
// 1400 Hz, 300 Hz each second
class made_up_signal {
  public:
    std::vector<double> next_block() {
        std::vector<double> block(block_size);
        for (double &v : block) {
            const double t = static_cast<double>(n_++) / sample_rate;
            auto tone = [t](double hertz) {
                return std::sin(2 * matplot::pi * hertz * t);
            };
            v = tone(250) + 0.5 * tone(1000);
            if (t > 2) {
                const double hertz = 1400 + 300 * (t - 2);
                phase_ += 2 * matplot::pi * hertz / sample_rate;
                v += 0.4 * std::sin(phase_);
            }
        }
        return block;
    }

  private:
    size_t n_{0};
    double phase_{0};
};
// --8<-- [end:source]

// --8<-- [start:filter]
// The filter under test: each output is the average of the last 6 samples.
// It keeps them from one block to the next
class moving_average {
  public:
    std::vector<double> operator()(const std::vector<double> &input) {
        std::vector<double> output;
        for (double v : input) {
            last_[next_++ % last_.size()] = v;
            double sum = 0;
            for (double x : last_) {
                sum += x;
            }
            output.push_back(sum / static_cast<double>(last_.size()));
        }
        return output;
    }

  private:
    std::array<double, 6> last_{};
    size_t next_{0};
};
// --8<-- [end:filter]

// --8<-- [start:spectrum]
// A fast Fourier transform, for a size that is a power of 2
void transform(std::vector<std::complex<double>> &x) {
    const size_t half = x.size() / 2;
    if (half == 0) {
        return;
    }
    std::vector<std::complex<double>> even(half), odd(half);
    for (size_t i = 0; i < half; ++i) {
        even[i] = x[2 * i];
        odd[i] = x[2 * i + 1];
    }
    transform(even);
    transform(odd);
    for (size_t k = 0; k < half; ++k) {
        const double angle =
            -matplot::pi * static_cast<double>(k) / static_cast<double>(half);
        const auto turned = std::polar(1., angle) * odd[k];
        x[k] = even[k] + turned;
        x[k + half] = even[k] - turned;
    }
}

// The level of each frequency of a block, in dB: a tone of amplitude 1 reads 0
std::vector<double> spectrum(const std::vector<double> &block) {
    std::vector<std::complex<double>> x(block.size());
    double weights = 0;
    for (size_t i = 0; i < block.size(); ++i) {
        // A Hann window, so that a tone does not spread over the spectrum
        const double weight =
            0.5 - 0.5 * std::cos(2 * matplot::pi * static_cast<double>(i) /
                                 static_cast<double>(block.size()));
        x[i] = weight * block[i];
        weights += weight;
    }
    transform(x);

    std::vector<double> level(block.size() / 2);
    for (size_t k = 0; k < level.size(); ++k) {
        level[k] =
            20 * std::log10(std::max(2 * std::abs(x[k]) / weights, 1e-6));
    }
    return level;
}
// --8<-- [end:spectrum]

int main() {
    using namespace matplot;

    // --8<-- [start:figure]
    // A quiet figure draws only when the program says so
    auto f = figure(true);
    f->size(600, 640);
    // Colors are {transparency, red, green, blue}. They differ in lightness,
    // so they also differ for color-blind readers
    const std::array<float, 4> orange = {0.f, 0.90f, 0.55f, 0.f};
    const std::array<float, 4> blue = {0.f, 0.f, 0.25f, 0.55f};
    const std::array<float, 4> pink = {0.f, 0.80f, 0.47f, 0.65f};
    const std::vector<double> zero = {0};

    // Above, the first 16 ms of the block, before and after the filter
    auto top = f->add_axes({0.11f, 0.59f, 0.85f, 0.35f});
    top->hold(true);
    auto input_wave = top->plot(zero, zero);
    input_wave->color(orange).line_width(2);
    auto output_wave = top->plot(zero, zero);
    output_wave->color(blue).line_width(3);
    top->xlim({0, 16});
    top->ylim({-2.2, 3});
    top->xlabel("Time in the block (ms)");
    top->x_axis().label_font_size(14);
    top->font_size(14);
    auto names = matplot::legend(
        top, std::vector<std::string>{"Before the filter", "After"});
    names->location(legend::general_alignment::top);
    names->horizontal(true);
    names->font_size(13);
    names->box(false);

    // Below, the spectrum of the same block, before and after, and the level
    // of the whistle after the filter at each frequency that it passed
    auto bottom = f->add_axes({0.11f, 0.09f, 0.85f, 0.36f});
    bottom->hold(true);
    auto input_spectrum = bottom->plot(zero, zero);
    input_spectrum->color(orange).line_width(2.5);
    auto output_spectrum = bottom->plot(zero, zero);
    output_spectrum->color(blue).line_width(2);
    auto whistle_line = bottom->plot(std::vector<double>{-100}, zero);
    whistle_line->color(pink).line_width(3);
    bottom->xlim({0, sample_rate / 2});
    bottom->ylim({-60, 30});
    bottom->yticks({-60, -40, -20, 0});
    bottom->xlabel("Frequency (Hz)");
    bottom->x_axis().label_font_size(14);
    bottom->font_size(14);
    auto key = matplot::legend(
        bottom,
        std::vector<std::string>{"Before", "After", "Whistle after, so far"});
    key->location(legend::general_alignment::top);
    key->horizontal(true);
    key->font_size(13);
    key->box(false);
    // --8<-- [end:figure]

    // --8<-- [start:update]
    std::vector<double> milliseconds, hertz;
    for (size_t i = 0; i < block_size; ++i) {
        milliseconds.push_back(1000 * static_cast<double>(i) / sample_rate);
    }
    for (size_t k = 0; k < block_size / 2; ++k) {
        hertz.push_back(sample_rate * static_cast<double>(k) / block_size);
    }

    std::vector<double> whistle_hertz, whistle_level;

    auto update_figure = [&](const std::vector<double> &input,
                             const std::vector<double> &output,
                             double seconds) {
        // A short block, such as the last one of a recording
        if (input.size() != block_size) {
            return;
        }
        const auto before = spectrum(input);
        const auto after = spectrum(output);
        input_wave->x_data(milliseconds).y_data(input);
        output_wave->x_data(milliseconds).y_data(output);
        input_spectrum->x_data(hertz).y_data(before);
        output_spectrum->x_data(hertz).y_data(after);

        // The bins of 1000 Hz, and of the strongest tone above 1200 Hz
        constexpr auto wanted =
            static_cast<size_t>(1000 * block_size / sample_rate);
        constexpr auto above =
            static_cast<size_t>(1200 * block_size / sample_rate);
        const auto whistle = static_cast<size_t>(
            std::max_element(before.begin() + above, before.end()) -
            before.begin());
        std::string heard = "no whistle yet";
        if (before[whistle] > -20) {
            whistle_hertz.push_back(hertz[whistle]);
            whistle_level.push_back(after[whistle]);
            whistle_line->x_data(whistle_hertz).y_data(whistle_level);
            heard = "whistle at " + num2str(hertz[whistle], "%.0f") + " Hz, " +
                    num2str(after[whistle], "%.0f") + " after";
        }
        top->title("Signal at " + num2str(seconds, "%.1f") +
                   " s: 1000 Hz loses " +
                   num2str(before[wanted] - after[wanted], "%.0f") + " dB");
        bottom->title("Spectrum (dB): " + heard);
        f->draw();

        // These blocks are instant, so wait to make the motion visible.
        // A text terminal has no motion to see.
        if (f->backend()->output_format() != "dumb") {
            std::this_thread::sleep_for(std::chrono::milliseconds(80));
        }
    };
    // --8<-- [end:update]

    // --8<-- [start:loop]
    // Replace with the blocks of your sound card, radio or recording
    made_up_signal source;
    moving_average filter;

    for (int block = 1; block <= 160; ++block) {
        const std::vector<double> input = source.next_block();
        const std::vector<double> output = filter(input);

        // Every block is filtered, and each fourth one is drawn
        if (block % 4 == 0) {
            update_figure(input, output, block * block_size / sample_rate);
        }
    }
    // --8<-- [end:loop]

    // Keeps the window open
    f->show();
}
