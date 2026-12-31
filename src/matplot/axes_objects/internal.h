#ifndef MATPLOTPLUSPLUS_AXES_OBJECTS_INTERNAL_H
#define MATPLOTPLUSPLUS_AXES_OBJECTS_INTERNAL_H

#include <algorithm>
#include <matplot/util/common.h>
#include <sstream>
#include <string>
#include <string_view>

namespace matplot::internal {
    /** Whether the first row of a matrix has values to plot

        The first row is the one that defines the columns of a grid.

        @param m Matrix
        @return True when the first row of the matrix has values
    */
    inline bool has_values(const vector_2d &m) {
        return !m.empty() && !m[0].empty();
    }

    /** Whether any row of a matrix has values to plot

        The rows of a matrix are independent series, so an empty row does not
        mean that there is nothing to plot.

        @param m Matrix
        @return True when a row of the matrix has values
    */
    inline bool has_any_values(const vector_2d &m) {
        return std::any_of(m.begin(), m.end(),
                           [](const auto &row) { return !row.empty(); });
    }

    /** The smallest value of a matrix, or the default value when it has none

        The first value is the start, so a matrix whose first value is NaN has
        no smallest value, as with std::min_element.

        @param m Matrix
        @param default_value Value of a matrix without any value
        @return The smallest value of the matrix
    */
    inline double matrix_min(const vector_2d &m, double default_value) {
        bool first = true;
        double result = default_value;
        for (const auto &row : m) {
            for (const double value : row) {
                result = first ? value : std::min(result, value);
                first = false;
            }
        }
        return result;
    }

    /** The largest value of a matrix, or the default value when it has none

        The first value is the start, so a matrix whose first value is NaN has
        no largest value, as with std::max_element.

        @param m Matrix
        @param default_value Value of a matrix without any value
        @return The largest value of the matrix
    */
    inline double matrix_max(const vector_2d &m, double default_value) {
        bool first = true;
        double result = default_value;
        for (const auto &row : m) {
            for (const double value : row) {
                result = first ? value : std::max(result, value);
                first = false;
            }
        }
        return result;
    }

    /** The lines that end a data block of a data string, and nothing else

        A hidden object still sends its data blocks, because the plot command
        expects them, but the blocks are empty.

        @param data Data string of the object
        @return The `e` lines of the data string, and nothing else
    */
    inline std::string empty_blocks(std::string_view data) {
        std::istringstream lines{std::string(data)};
        std::string line;
        std::string blocks;
        while (std::getline(lines, line)) {
            const size_t first = line.find_first_not_of(' ');
            if (first != std::string::npos && line.substr(first) == "e") {
                blocks += "e\n";
            }
        }
        return blocks;
    }
} // namespace matplot::internal

#endif // MATPLOTPLUSPLUS_AXES_OBJECTS_INTERNAL_H
