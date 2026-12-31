//
// Distributed under the MIT License. See the LICENSE file.
// SPDX-License-Identifier: MIT
//
// Copyright (c) 2026 Alan de Freitas
//

// Writes and reads an image of each format with the installed library
#include <cstdio>
#include <matplot/matplot.h>

int main() {
    // Square, because imwrite swaps the width and the height
    const matplot::image_channels_t image(
        3, matplot::image_channel_t(32, matplot::image_row_t(32, 200)));
    int failures = 0;
    for (const char *name : {"image.png", "image.jpg", "image.tif"}) {
        matplot::imwrite(image, name);
        const auto read = matplot::imread(name);
        // JPEG is lossy
        const bool ok = read.size() == 3 && read[0].size() == 32 &&
                        read[0][0].size() == 32 && read[0][0][0] > 190;
        std::printf("%s %s\n", name, ok ? "ok" : "failed");
        failures += !ok;
    }
    return failures;
}
