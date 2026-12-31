#ifndef MATPLOTPLUSPLUS_FONT_NAME_H
#define MATPLOTPLUSPLUS_FONT_NAME_H

#include <matplot/core/figure_type.h>
#include <matplot/util/common.h>
#include <string>

namespace matplot::detail {
    // Name of a font in a gnuplot command.
    //
    // Some terminals of gnuplot draw with libgd, which has no text at all when
    // the font is "Helvetica" and the URW fonts are not installed. An empty
    // name is the default font of the terminal, as in the tick labels.
    inline std::string font_name(const figure_type &figure,
                                 const std::string &font) {
        const auto &backend = figure.backend();
        const std::string terminal = backend ? backend->output_format() : "";
        const bool uses_libgd = terminal == "jpeg" || terminal == "gif" ||
                                terminal == "png" || terminal == "sixelgd";
        return uses_libgd && font == "Helvetica" ? "" : escape(font);
    }
} // namespace matplot::detail

#endif
