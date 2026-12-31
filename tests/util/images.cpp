#include <cstdio>
#include <iostream>
#include <matplot/matplot.h>

int failures = 0;

void check(bool ok, const std::string &name) {
    if (!ok) {
        ++failures;
        std::cerr << name << "\n";
    }
}

// An image with 32 rows, 48 columns and a different value in each pixel
matplot::image_channels_t sample_image() {
    matplot::image_channels_t image(
        3, matplot::image_channel_t(32, matplot::image_row_t(48)));
    for (size_t channel = 0; channel < 3; ++channel) {
        for (size_t i = 0; i < 32; ++i) {
            for (size_t j = 0; j < 48; ++j) {
                image[channel][i][j] =
                    static_cast<unsigned char>(5 * i + 3 * j + 7 * channel);
            }
        }
    }
    return image;
}

void check_file(const std::string &filename) {
    const matplot::image_channels_t image = sample_image();
    matplot::imwrite(image, filename);
    check(matplot::imread(filename) == image, "write and read " + filename);
    std::remove(filename.c_str());
}

// imresize() converts the image in the same way as imwrite()
void check_resize() {
    const matplot::image_channels_t image = sample_image();
    check(matplot::imresize(image, size_t{32}, size_t{48}) == image,
          "resize to the same size");
    const auto taller = matplot::imresize(image, size_t{64}, size_t{24});
    check(taller.size() == 3 && taller[0].size() == 64 &&
              taller[0][0].size() == 24,
          "resize to another shape");
    check(matplot::imresize(image, -1.) == matplot::imresize(image, 0.),
          "resize to a negative size");
}

int main() {
    // CImg writes BMP files with no image library
    check_file("image.bmp");
#ifdef MATPLOT_TEST_PNG
    check_file("image.png");
#endif
    check_resize();
    return failures;
}
