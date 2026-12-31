//
// Created by Alan Freitas on 2020-07-04.
//

#ifndef MATPLOTPLUSPLUS_COLORS_H
#define MATPLOTPLUSPLUS_COLORS_H

#include <matplot/detail/config.h>
#include <array>
#include <string>
#include <vector>

namespace matplot {
    /** Named colors for plots and axes

        Each value has a lowercase name, from `to_string`, and an
        `{alpha, red, green, blue}` array from 0 to 1, from `to_array`. Alpha 0
        is opaque and alpha 1 is fully transparent.
    */
    enum class color {
        /** Blue color as `{0, 0, 0, 1}` */
        blue,
        /** Black color as `{0, 0, 0, 0}` */
        black,
        /** Red color as `{0, 1, 0, 0}` */
        red,
        /** Green color as `{0, 0, 1, 0}` */
        green,
        /** Yellow color as `{0, 1, 1, 0}` */
        yellow,
        /** Cyan color as `{0, 0, 1, 1}` */
        cyan,
        /** Magenta color as `{0, 1, 0, 1}` */
        magenta,
        /** White color as `{0, 1, 1, 1}` */
        white,
        /** No color, fully transparent, as `{1, 0, 0, 0}` */
        none,
    };

    /** Lowercase name of a named color

        For example, `color::blue` gives "blue" and `color::none` gives
        "none". Throws `std::logic_error` for an invalid value.

        @param c Color to convert
        @return Name of the color
    */
    MATPLOT_EXPORTS
    std::string to_string(matplot::color c);

    /** Color from its name or a single-letter code

        A string with one character is converted with `char_to_color`, so
        "b" gives blue and "k" gives black. Other strings are compared with
        the lowercase names "blue", "black", "red", "green", "yellow",
        "cyan", "magenta", "white" and "none". Any other string throws
        `std::invalid_argument`, including hex strings such as "0x0000FF".

        @param s Color name or single-letter color code
        @return Color with that name
    */
    MATPLOT_EXPORTS
    matplot::color string_to_color(std::string_view s);

    /** Color from a single-letter color code

        The codes are 'b' for blue, 'k' for black, 'r' for red, 'g' for
        green, 'y' for yellow, 'c' for cyan, 'm' for magenta, 'w' for white
        and 'n' for none. Any other character throws `std::invalid_argument`.

        @param c Color code
        @return Color for the code
    */
    MATPLOT_EXPORTS
    matplot::color char_to_color(char c);

    /** Check whether a character is a single-letter color code

        The valid codes are 'b', 'k', 'r', 'g', 'y', 'c', 'm', 'w' and 'n'.

        @param c Character to check
        @return True for a valid color code, false for other characters
    */
    MATPLOT_EXPORTS
    bool is_valid_color_char(char c);

    /** Color as alpha, red, green and blue values

        For example, blue gives `{0, 0, 0, 1}` and none gives
        `{1, 0, 0, 0}`. Throws `std::logic_error` for an invalid value.

        @param c Color to convert
        @return Color as `{alpha, red, green, blue}` from 0 to 1, where
        alpha 0 is opaque
    */
    MATPLOT_EXPORTS
    std::array<float, 4> to_array(matplot::color c);

    /** Color from a vector of gray, RGB or RGBA values

        A vector with 1 value is gray at that level, a vector with 3 values
        is red, green and blue, and a vector with 4 values is alpha, red,
        green and blue. A vector with any other size gives `{0, 0, 0, 0}`.

        @tparam T Type of the color components
        @param c Gray value, RGB values or RGBA values
        @return Color as `{alpha, red, green, blue}` from 0 to 1, where
        alpha 0 is opaque
    */
    template <class T> std::array<float, 4> to_array(std::vector<T> c) {
        std::array<float, 4> r{0.f, 0.f, 0.f, 0.f};
        if (c.size() == 1) {
            r[0] = 0.f;
            r[1] = static_cast<float>(c[0]);
            r[2] = static_cast<float>(c[0]);
            r[3] = static_cast<float>(c[0]);
        } else if (c.size() == 3) {
            r[0] = 0.f;
            r[1] = static_cast<float>(c[0]);
            r[2] = static_cast<float>(c[1]);
            r[3] = static_cast<float>(c[2]);
        } else if (c.size() == 4) {
            r[0] = static_cast<float>(c[0]);
            r[1] = static_cast<float>(c[1]);
            r[2] = static_cast<float>(c[2]);
            r[3] = static_cast<float>(c[3]);
        }
        return r;
    }

    /** Color from a name, a color code or a hex string

        A single character is converted with `char_to_color`, and the names
        "blue", "black", "red", "green", "yellow", "cyan", "magenta", "white"
        and "none" are recognized. Any other string is read as a hex string:
        "0xRRGGBB", "0xAARRGGBB", "#RRGGBB", "#AARRGGBB", "RRGGBB" or
        "AARRGGBB". Each hex component is divided by 255. Any other string,
        such as a name with a typo, throws `std::invalid_argument`.

        @param str_color Color name, color code or hex string
        @return Color as `{alpha, red, green, blue}` from 0 to 1, where
        alpha 0 is opaque
    */
    MATPLOT_EXPORTS
    std::array<float, 4> to_array(std::string_view str_color);

    /** Name or hex string of a color

        A color that equals one of the named colors from `to_array` gives
        its lowercase name, such as "blue" or "white". Any other color
        gives the hex string "0xAARRGGBB" with uppercase digits, where
        each component is multiplied by 255. The value `{1, 0, 0, 0}` of
        `color::none` gives "0xFF000000".

        @param c Color as `{alpha, red, green, blue}` from 0 to 1
        @return Color name or "0xAARRGGBB" hex string
    */
    MATPLOT_EXPORTS
    std::string to_string(const std::array<float, 4> &c);
    /** Name or hex string of an opaque color

        The color has alpha 0, so the result is the same as `to_string` for
        `{0, red, green, blue}`.

        @param c Color as `{red, green, blue}` from 0 to 1
        @return Color name or "0x00RRGGBB" hex string
    */
    MATPLOT_EXPORTS
    std::string to_string(const std::array<float, 3> &c);

    /** Color from the cycle of seven default line colors

        The cycle is blue, orange, yellow, purple, green, light blue and
        dark red. The same colors are in `palette::default_colors_map`.
        Indexes past 6 wrap around to the start of the cycle.

        @param index Position in the color cycle
        @return Color as `{alpha, red, green, blue}` from 0 to 1, where
        alpha 0 is opaque
    */
    constexpr std::array<float, 4> default_color(size_t index) {
        constexpr size_t num_default_colors = 7;
        size_t color_index = index % num_default_colors;
        switch (color_index) {
        case 0:
            return {0, 0, 0.447f, 0.741f};
        case 1:
            return {0, 0.85f, 0.325f, 0.098f};
        case 2:
            return {0, 0.929f, 0.694f, 0.125f};
        case 3:
            return {0, 0.494f, 0.184f, 0.556f};
        case 4:
            return {0, 0.466f, 0.674f, 0.188f};
        case 5:
            return {0, 0.301f, 0.745f, 0.933f};
        case 6:
            return {0, 0.635f, 0.078f, 0.184f};
        default:
            return {};
        }
    }

    /** Named color palettes for plots and images

        It holds sequential, diverging and qualitative colormaps as functions
        that return a list of colors. Each color is a `{red, green, blue}`
        vector from 0 to 1.

        These articles and projects describe some of the palettes, and the
        choice of colors for a plot:

        - [Guidelines for Selecting Colors for Diverging Schemes on Maps](https://doi.org/10.1179/caj.1996.33.2.79)
        - [mpl colormaps](https://bids.github.io/colormap/), with viridis, magma, inferno and plasma
        - [Optimizing colormaps with consideration for color vision deficiency](https://doi.org/10.1371/journal.pone.0199239), with cividis
        - [True Colors of Oceanography](https://doi.org/10.5670/oceanog.2016.66)
        - [Bad Colour Maps Hide Big Features and Create False Anomalies](https://doi.org/10.1071/aseg2015ab107)
        - [Scientific colour maps](https://zenodo.org/record/4153113)
    */
    namespace palette {
        /** Qualitative palette of eight soft colors

            The 8 base colors are light green, light purple, light orange, pale
            yellow, blue, pink, brown and gray. Each color is a
            `{red, green, blue}` vector from 0 to 1. When n is not 8, the
            colors are interpolated from the 8 base colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> accent(size_t n = 8);
        /** Sequential palette from near-white to dark blue

            Each color is a `{red, green, blue}` vector from 0 to 1. When n
            is not 8, the colors are interpolated from the 8 base colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> blues(size_t n = 8);
        /** Diverging palette from brown to blue-green

            The 8 base colors go from brown through light cream to
            blue-green. Each color is a `{red, green, blue}` vector from 0
            to 1. When n is not 8, the colors are interpolated from the 8
            base colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> brbg(size_t n = 8);
        /** Sequential palette from near-white to dark green

            The 8 base colors start at near-white with a cyan tint and go
            through light green to dark green. Each color is a
            `{red, green, blue}` vector from 0 to 1. When n is not 8, the
            colors are interpolated from the 8 base colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> bugn(size_t n = 8);
        /** Sequential palette from near-white to dark purple

            The 8 base colors go from near-white through light blue and
            purple to dark purple. Each color is a `{red, green, blue}`
            vector from 0 to 1. When n is not 8, the colors are
            interpolated from the 8 base colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> bupu(size_t n = 8);
        /** Sequential palette from pale yellow to dark red

            Each color is a `{red, green, blue}` vector from 0 to 1. When n
            is not 9, the colors are interpolated from the 9 base colors.

            @param n Number of colors to return (default 9)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> chromajs(size_t n = 9);
        /** Qualitative palette of eight dark colors

            The 8 base colors are teal, orange, purple, pink, green,
            yellow, brown and gray. Each color is a `{red, green, blue}`
            vector from 0 to 1. When n is not 8, the colors are
            interpolated from the 8 base colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> dark2(size_t n = 8);
        /** Sequential palette from pale green to dark blue

            The 8 base colors go from pale green through teal to dark blue.
            Each color is a `{red, green, blue}` vector from 0 to 1. When n
            is not 8, the colors are interpolated from the 8 base colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> gnbu(size_t n = 8);
        /** Diverging palette from green to purple

            The 10 base colors go from green through pale cream to purple.
            Each color is a `{red, green, blue}` vector from 0 to 1. When n
            is not 10, the colors are interpolated from the 10 base colors.

            @param n Number of colors to return (default 10)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> gnpu(size_t n = 10);
        /** Sequential palette from near-white to dark green

            The 8 base colors go from near-white through light green to
            dark green. Each color is a `{red, green, blue}` vector from 0
            to 1. When n is not 8, the colors are interpolated from the 8
            base colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> greens(size_t n = 8);
        /** Sequential palette from white to dark gray

            The 8 base colors go from white to dark gray. Each color is a
            `{red, green, blue}` vector from 0 to 1. When n is not 8, the
            colors are interpolated from the 8 base colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> greys(size_t n = 8);
        /** Perceptually uniform palette from black through purple to yellow

            The 256 base colors go from black through purple and red to
            pale yellow. Each color is a `{red, green, blue}` vector from 0
            to 1. When n is not 256, the colors are interpolated from the
            256 base colors.

            @param n Number of colors to return (default 256)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> inferno(size_t n = 256);
        /** Rainbow palette from blue through cyan to red

            The 64 base colors go from dark blue through cyan and yellow to
            dark red. Each color is a `{red, green, blue}` vector from 0 to
            1. When n is not 64, the colors are interpolated from the 64
            base colors.

            @param n Number of colors to return (default 64)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> jet(size_t n = 64);
        /** Rainbow palette from blue through green to red

            The 256 base colors go from dark indigo through green and
            yellow to dark red. Each color is a `{red, green, blue}` vector
            from 0 to 1. When n is not 256, the colors are interpolated
            from the 256 base colors.

            @param n Number of colors to return (default 256)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> turbo(size_t n = 256);
        /** Perceptually uniform palette from black through pink to yellow

            The 256 base colors go from black through purple and pink to
            pale yellow. Each color is a `{red, green, blue}` vector from 0
            to 1. When n is not 256, the colors are interpolated from the
            256 base colors.

            @param n Number of colors to return (default 256)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> magma(size_t n = 256);
        /** Sequential palette from white to dark orange

            The 8 base colors go from white through light orange to dark
            orange. Each color is a `{red, green, blue}` vector from 0 to
            1. When n is not 8, the colors are interpolated from the 8 base
            colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> oranges(size_t n = 8);
        /** Sequential palette from near-white to dark red

            The 8 base colors go from near-white through orange to dark
            red. Each color is a `{red, green, blue}` vector from 0 to 1.
            When n is not 8, the colors are interpolated from the 8 base
            colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> orrd(size_t n = 8);
        /** Qualitative palette of light and dark color pairs

            The 8 base colors are light blue, dark blue, light green, dark
            green, pink, red, light orange and orange. Each color is a
            `{red, green, blue}` vector from 0 to 1. When n is not 8, the
            colors are interpolated from the 8 base colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> paired(size_t n = 8);
        /** Palette from blue through green and orange to yellow

            The 64 base colors go from dark blue through blue-green and
            orange to yellow. Each color is a `{red, green, blue}` vector
            from 0 to 1. When n is not 64, the colors are interpolated from
            the 64 base colors.

            @param n Number of colors to return (default 64)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> parula(size_t n = 64);
        /** Qualitative palette of eight soft pastel colors

            The 8 base colors are light red, light blue, light green, light
            purple, light orange, pale yellow, beige and light pink. Each
            color is a `{red, green, blue}` vector from 0 to 1. When n is
            not 8, the colors are interpolated from the 8 base colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> pastel1(size_t n = 8);
        /** Qualitative palette of eight pale pastel colors

            The 8 base colors are pale green, pale orange, pale purple,
            pale pink, light green, pale yellow, beige and gray. Each color
            is a `{red, green, blue}` vector from 0 to 1. When n is not 8,
            the colors are interpolated from the 8 base colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> pastel2(size_t n = 8);
        /** Diverging palette from pink to green

            The 8 base colors go from dark pink through light yellow to
            green. Each color is a `{red, green, blue}` vector from 0 to 1.
            When n is not 8, the colors are interpolated from the 8 base
            colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> piyg(size_t n = 8);
        /** Perceptually uniform palette from blue through pink to yellow

            The 256 base colors go from dark blue through purple and pink
            to pale yellow. Each color is a `{red, green, blue}` vector
            from 0 to 1. When n is not 256, the colors are interpolated
            from the 256 base colors.

            @param n Number of colors to return (default 256)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> plasma(size_t n = 256);
        /** Diverging palette from purple to green

            The 8 base colors go from purple through light cream to green.
            Each color is a `{red, green, blue}` vector from 0 to 1. When n
            is not 8, the colors are interpolated from the 8 base colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> prgn(size_t n = 8);
        /** Sequential palette from light purple to dark blue

            The 8 base colors go from light purple through light blue to
            dark blue. Each color is a `{red, green, blue}` vector from 0
            to 1. When n is not 8, the colors are interpolated from the 8
            base colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> pubu(size_t n = 8);
        /** Sequential palette from light purple to dark green

            The 8 base colors go from light purple through blue to dark
            green. Each color is a `{red, green, blue}` vector from 0 to 1.
            When n is not 8, the colors are interpolated from the 8 base
            colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> pubugn(size_t n = 8);
        /** Diverging palette from orange to purple

            The 8 base colors go from brown-orange through light gray to
            purple. Each color is a `{red, green, blue}` vector from 0 to
            1. When n is not 8, the colors are interpolated from the 8 base
            colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> puor(size_t n = 8);
        /** Sequential palette from near-white to dark red-purple

            The 8 base colors go from near-white through pink to dark
            red-purple. Each color is a `{red, green, blue}` vector from 0
            to 1. When n is not 8, the colors are interpolated from the 8
            base colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> purd(size_t n = 8);
        /** Sequential palette from near-white to dark purple

            The 8 base colors go from near-white through light purple to
            dark purple. Each color is a `{red, green, blue}` vector from 0
            to 1. When n is not 8, the colors are interpolated from the 8
            base colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> purples(size_t n = 8);
        /** Diverging palette from red to blue

            The 8 base colors go from dark red through light gray to dark
            blue. Each color is a `{red, green, blue}` vector from 0 to 1.
            When n is not 8, the colors are interpolated from the 8 base
            colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> rdbu(size_t n = 8);
        /** Diverging palette from red to dark gray

            The 8 base colors go from dark red through light gray to dark
            gray. Each color is a `{red, green, blue}` vector from 0 to 1.
            When n is not 8, the colors are interpolated from the 8 base
            colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> rdgy(size_t n = 8);
        /** Sequential palette from light pink to dark purple

            The 8 base colors go from light pink through pink to dark
            purple. Each color is a `{red, green, blue}` vector from 0 to
            1. When n is not 8, the colors are interpolated from the 8 base
            colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> rdpu(size_t n = 8);
        /** Diverging palette from red through yellow to blue

            The 8 base colors go from red through pale yellow to blue. Each
            color is a `{red, green, blue}` vector from 0 to 1. When n is
            not 8, the colors are interpolated from the 8 base colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> rdylbu(size_t n = 8);
        /** Diverging palette from red through yellow to green

            The 8 base colors go from red through pale yellow to green.
            Each color is a `{red, green, blue}` vector from 0 to 1. When n
            is not 8, the colors are interpolated from the 8 base colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> rdylgn(size_t n = 8);
        /** Sequential palette from near-white to dark red

            The 8 base colors go from near-white through light red to dark
            red. Each color is a `{red, green, blue}` vector from 0 to 1.
            When n is not 8, the colors are interpolated from the 8 base
            colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> reds(size_t n = 8);
        /** Palette from dark purple through brown to light sand

            The 10 base colors go from dark purple through reddish brown to
            pale cream. Each color is a `{red, green, blue}` vector from 0
            to 1. When n is not 10, the colors are interpolated from the 10
            base colors.

            @param n Number of colors to return (default 10)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> sand(size_t n = 10);
        /** Qualitative palette of eight bright colors

            The 8 base colors are red, blue, green, purple, orange, yellow,
            brown and pink. Each color is a `{red, green, blue}` vector
            from 0 to 1. When n is not 8, the colors are interpolated from
            the 8 base colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> set1(size_t n = 8);
        /** Qualitative palette of eight muted colors

            The 8 base colors are teal, orange, blue, pink, green, yellow,
            brown and gray. Each color is a `{red, green, blue}` vector
            from 0 to 1. When n is not 8, the colors are interpolated from
            the 8 base colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> set2(size_t n = 8);
        /** Qualitative palette of eight mixed pastel colors

            The 8 base colors are teal, pale yellow, lavender, salmon, blue,
            orange, green and pink. Each color is a `{red, green, blue}` vector
            from 0 to 1. When n is not 8, the colors are interpolated from the
            8 base colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> set3(size_t n = 8);
        /** Diverging palette from red through yellow and green to blue

            The 8 base colors go from red through orange, yellow and green
            to blue. Each color is a `{red, green, blue}` vector from 0 to
            1. When n is not 8, the colors are interpolated from the 8 base
            colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> spectral(size_t n = 8);
        /** Perceptually uniform palette from purple through green to yellow

            The 256 base colors go from dark purple through blue and green
            to yellow. Each color is a `{red, green, blue}` vector from 0
            to 1. When n is not 256, the colors are interpolated from the
            256 base colors.

            @param n Number of colors to return (default 256)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> viridis(size_t n = 256);
        /** Palette from white through yellow and orange to dark red

            The 5 base colors are white, yellow, orange, red and dark red.
            Each color is a `{red, green, blue}` vector from 0 to 1. When n
            is not 5, the colors are interpolated from the 5 base colors.

            @param n Number of colors to return (default 5)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> whylrd(size_t n = 5);
        /** Sequential palette from pale yellow to dark green

            The 8 base colors go from pale yellow through light green to
            dark green. Each color is a `{red, green, blue}` vector from 0
            to 1. When n is not 8, the colors are interpolated from the 8
            base colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> ylgn(size_t n = 8);
        /** Sequential palette from pale yellow through green to dark blue

            The 8 base colors go from pale yellow through green and teal to
            dark blue. Each color is a `{red, green, blue}` vector from 0
            to 1. When n is not 8, the colors are interpolated from the 8
            base colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> ylgnbu(size_t n = 8);
        /** Sequential palette from pale yellow through orange to brown

            The 8 base colors go from pale yellow through orange to brown.
            Each color is a `{red, green, blue}` vector from 0 to 1. When n
            is not 8, the colors are interpolated from the 8 base colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> ylorbr(size_t n = 8);
        /** Sequential palette from pale yellow through orange to dark red

            The 8 base colors go from pale yellow through orange to dark
            red. Each color is a `{red, green, blue}` vector from 0 to 1.
            When n is not 8, the colors are interpolated from the 8 base
            colors.

            @param n Number of colors to return (default 8)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> ylorrd(size_t n = 8);
        /** Palette from yellow through orange to dark red

            The 4 base colors are yellow, orange, red and dark red. Each
            color is a `{red, green, blue}` vector from 0 to 1. When n is
            not 4, the colors are interpolated from the 4 base colors.

            @param n Number of colors to return (default 4)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> ylrd(size_t n = 4);
        /** Hue cycle from red through green and blue back to red

            The 64 base colors step through the hue circle from red through
            yellow, green, cyan, blue and magenta back to red. Each color
            is a `{red, green, blue}` vector from 0 to 1. When n is not 64,
            the colors are interpolated from the 64 base colors.

            @param n Number of colors to return (default 64)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> hsv(size_t n = 64);
        /** Palette from black through red and yellow to white

            The 64 base colors go from black through red and yellow to
            white. Each color is a `{red, green, blue}` vector from 0 to 1.
            When n is not 64, the colors are interpolated from the 64 base
            colors.

            @param n Number of colors to return (default 64)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> hot(size_t n = 64);
        /** Palette from cyan to magenta

            The 64 base colors go from cyan to magenta, with red rising and
            green falling while blue stays at 1. Each color is a
            `{red, green, blue}` vector from 0 to 1. When n is not 64, the
            colors are interpolated from the 64 base colors.

            @param n Number of colors to return (default 64)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> cool(size_t n = 64);
        /** Palette from magenta to yellow

            The 64 base colors go from magenta to yellow, with green rising and
            blue falling while red stays at 1. Each color is a
            `{red, green, blue}` vector from 0 to 1. When n is not 64, the
            colors are interpolated from the 64 base colors.

            @param n Number of colors to return (default 64)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> spring(size_t n = 64);
        /** Palette from green to yellow

            The 64 base colors go from dark green to yellow, with red
            rising from 0 to 1 and green rising from 0.5 to 1 while blue
            stays at 0.4. Each color is a `{red, green, blue}` vector from
            0 to 1. When n is not 64, the colors are interpolated from the
            64 base colors.

            @param n Number of colors to return (default 64)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> summer(size_t n = 64);
        /** Palette from red to yellow

            The 64 base colors go from red to yellow, with green rising
            from 0 to 1 while red stays at 1 and blue stays at 0. Each
            color is a `{red, green, blue}` vector from 0 to 1. When n is
            not 64, the colors are interpolated from the 64 base colors.

            @param n Number of colors to return (default 64)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> autumn(size_t n = 64);
        /** Palette from blue to green

            The 64 base colors go from blue to green, with green rising
            from 0 to 1 and blue falling from 1 to 0.5 while red stays at
            0. Each color is a `{red, green, blue}` vector from 0 to 1.
            When n is not 64, the colors are interpolated from the 64 base
            colors.

            @param n Number of colors to return (default 64)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> winter(size_t n = 64);
        /** Sequential palette from black to white

            The 64 base colors go from black to white in equal steps. Each
            color is a `{red, green, blue}` vector from 0 to 1. When n is
            not 64, the colors are interpolated from the 64 base colors.

            @param n Number of colors to return (default 64)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> gray(size_t n = 64);
        /** Palette from black through blue-gray to white

            The 64 base colors go from near-black through blue-gray to
            white. Each color is a `{red, green, blue}` vector from 0 to 1.
            When n is not 64, the colors are interpolated from the 64 base
            colors.

            @param n Number of colors to return (default 64)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> bone(size_t n = 64);
        /** Palette from black through copper to light orange

            The 64 base colors go from black through copper brown to light
            orange. Each color is a `{red, green, blue}` vector from 0 to
            1. When n is not 64, the colors are interpolated from the 64
            base colors.

            @param n Number of colors to return (default 64)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> copper(size_t n = 64);
        /** Palette from dark brown through pink to white

            The 64 base colors go from dark brown through dusty pink to
            white. Each color is a `{red, green, blue}` vector from 0 to 1.
            When n is not 64, the colors are interpolated from the 64 base
            colors.

            @param n Number of colors to return (default 64)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> pink(size_t n = 64);
        /** Palette of the seven default line colors repeated

            The 64 base colors repeat blue, orange, yellow, purple, green,
            light blue and dark red, the colors from `default_color`. Each
            color is a `{red, green, blue}` vector from 0 to 1. When n is
            not 64, the colors are interpolated from the 64 base colors.

            @param n Number of colors to return (default 64)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> lines(size_t n = 64);
        /** Palette of 64 colors from the RGB color cube

            The 64 base colors are sampled from the RGB cube at three
            levels of blue, then ramps of red, green and blue, then black,
            gray levels and white. Each color is a `{red, green, blue}`
            vector from 0 to 1. When n is not 64, the colors are
            interpolated from the 64 base colors.

            @param n Number of colors to return (default 64)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> colorcube(size_t n = 64);
        /** Palette of six prism colors repeated

            The 64 base colors repeat red, orange, yellow, green, blue and
            purple. Each color is a `{red, green, blue}` vector from 0 to
            1. When n is not 64, the colors are interpolated from the 64
            base colors.

            @param n Number of colors to return (default 64)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> prism(size_t n = 64);
        /** Palette of red, white, blue and black repeated

            The 64 base colors repeat red, white, blue and black. Each
            color is a `{red, green, blue}` vector from 0 to 1. When n is
            not 64, the colors are interpolated from the 64 base colors.

            @param n Number of colors to return (default 64)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> flag(size_t n = 64);
        /** Palette of 64 identical white colors

            All 64 base colors are `{1, 1, 1}`. Each color is a
            `{red, green, blue}` vector from 0 to 1. When n is not 64, the
            colors are interpolated from the 64 base colors.

            @param n Number of colors to return (default 64)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> white(size_t n = 64);
        /** Default colormap from blue through green to yellow

            The colors are the same as `parula`. Axes that do not set a
            colormap start with this one. Each color is a `{red, green, blue}`
            vector from 0 to 1. When n is not 64, the colors are interpolated
            from the 64 base colors.

            @param n Number of colors to return (default 64)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> default_map(size_t n = 64);
        /** Colormap of the seven default line colors

            The 7 base colors are the colors from `default_color` for
            indexes 0 to 6: blue, orange, yellow, purple, green, light blue
            and dark red. Each color is a `{red, green, blue}` vector from
            0 to 1. When n is not 7, the colors are interpolated from the 7
            base colors.

            @param n Number of colors to return (default 7)
            @return Vector of n colors as `{red, green, blue}` from 0 to 1
        */
        MATPLOT_EXPORTS
        std::vector<std::vector<double>> default_colors_map(size_t n = 7);
    } // namespace palette

    /** Color at a value interpolated from a colormap

        The range from min to max is mapped linearly to the colors of `cm`, and
        colors between two entries are blended. Values outside the range are
        clamped to the ends. When min is greater than max, the two are swapped.
        When min equals max, the color in the middle of the colormap is
        returned. An empty colormap gives opaque black.

        @param value Value to map to a color, clamped to the range from min
        to max
        @param min Start of the value range
        @param max End of the value range
        @param cm Colormap as `{red, green, blue}` colors from 0 to 1
        @return Color as `{alpha, red, green, blue}` from 0 to 1, where
        alpha 0 is opaque
    */
    MATPLOT_EXPORTS
    std::array<float, 4>
    colormap_interpolation(double value, double min, double max,
                           const std::vector<std::vector<double>> &cm);

} // namespace matplot

#endif // MATPLOTPLUSPLUS_COLORS_H
