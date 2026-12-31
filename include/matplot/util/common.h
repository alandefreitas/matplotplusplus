//
// Created by Alan Freitas on 2020-07-03.
//

#ifndef MATPLOTPLUSPLUS_COMMON_H
#define MATPLOTPLUSPLUS_COMMON_H

#include <matplot/detail/config.h>
#include <algorithm>
#include <cctype>
#include <complex>
#include <functional>
#include <map>
#include <matplot/util/concepts.h>
#include <numeric>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace matplot {
    MATPLOT_EXPORTS
    bool iequals(std::string_view str1, std::string_view str2);
    MATPLOT_EXPORTS
    bool is_true(std::string_view str);
    MATPLOT_EXPORTS
    bool is_false(std::string_view str);
    MATPLOT_EXPORTS
    std::string run_and_get_output(const std::string &command);
    MATPLOT_EXPORTS
    std::string escape(std::string_view label);
    /** Put each line of an escaped text in its own group

        gnuplot ends a group at a line break, so each line has a group of its
        own, such as "{/:Bold text}".

        @param style Style of the groups, such as "Bold"
        @param text Escaped text, with line breaks written as backslash and n
        @return The groups of the lines, in the same order
    */
    std::string enhanced_group(std::string_view style, std::string_view text);

    inline void ltrim(std::string &s) {
        s.erase(s.begin(), std::find_if(s.begin(), s.end(), [](int ch) {
                    return !std::isspace(ch);
                }));
    }

    inline void rtrim(std::string &s) {
        s.erase(std::find_if(s.rbegin(), s.rend(),
                             [](int ch) { return !std::isspace(ch); })
                    .base(),
                s.end());
    }

    inline void rtrim(std::string &s, char d) {
        s.erase(
            std::find_if(s.rbegin(), s.rend(), [d](int ch) { return ch != d; })
                .base(),
            s.end());
    }

    /** Decimal text from a number without trailing zeros

        The number is written in fixed notation with 10 decimal digits
        and trailing zeros are removed, so 2.5 gives "2.5".

        @tparam T Type of the number
        @param num Number to convert
        @return Decimal string for `num`
    */
    template <class T> std::string num2str(Arithmetic<T> num) {
        std::ostringstream ss;
        ss.precision(10);
        ss << std::fixed;
        ss << num;
        std::string str = ss.str();
        // remove trailing zeros, so that 2.5 is "2.5" and not "2.5000000000"
        if (str.find('.') != std::string::npos) {
            str.erase(str.find_last_not_of('0') + 1);
            if (str.back() == '.') {
                str.pop_back();
            }
        }
        return str;
    }

    /** Text from a number with a printf-style format

        The format is applied with `snprintf` to a buffer of 100
        characters. If the formatted text does not fit, the result is the
        same as `num2str(num)`.

        @tparam T Type of the number
        @param num Number to convert
        @param format Format string such as "%.2f"
        @return Formatted string for `num`
    */
    template <class T>
    std::string num2str(Arithmetic<T> num, const std::string &format) {
        constexpr int max_buffer_size = 100;
        char buffer[max_buffer_size];
        int cx = snprintf(buffer, max_buffer_size, format.c_str(), num);
        if (cx >= 0 && cx < max_buffer_size) {
            return std::string(buffer);
        } else {
            return num2str(num);
        }
    }

    /** Number parsed from a string

        The text is read with an input string stream. The default number
        type is `double`.

        @tparam T Type of the number (default `double`)
        @param text Text to parse
        @return Parsed number, or 0 when the text cannot be parsed
    */
    template <class T = double> T str2num(std::string_view text) {
        std::istringstream ss((std::string(text)));
        T result;
        return ss >> result ? result : 0;
    }

    /** One-dimensional array of doubles */
    using vector_1d = std::vector<double>;

    /** Matrix as rows of doubles

        Each element is a row of the matrix, so `x[i][j]` is the value at
        row `i` and column `j`.
    */
    using vector_2d = std::vector<vector_1d>;

    /** Linearly spaced values between two bounds

        Returns 100 values evenly spaced from `lower_bound` to
        `upper_bound`, both included.

        @param lower_bound First value
        @param upper_bound Last value
        @return Vector of 100 values from `lower_bound` to `upper_bound`
    */
    MATPLOT_EXPORTS
    std::vector<double> linspace(double lower_bound, double upper_bound);

    /** Linearly spaced values between two bounds with a given count

        The values are evenly spaced from `lower_bound` to `upper_bound`,
        both included. When `n` is 1, the result contains only
        `lower_bound`, and when `n` is 0 the result is empty.

        @param lower_bound First value
        @param upper_bound Last value
        @param n Number of values
        @return Vector of `n` values from `lower_bound` to `upper_bound`
    */
    MATPLOT_EXPORTS
    std::vector<double> linspace(double lower_bound, double upper_bound,
                                 size_t n);

    /** Powers of 10 at linearly spaced exponents between two bounds

        Returns 50 values from `10^lower_bound` to `10^upper_bound`, both
        included.

        @param lower_bound Exponent of the first value
        @param upper_bound Exponent of the last value
        @return Vector of 50 values from `10^lower_bound` to
        `10^upper_bound`
    */
    MATPLOT_EXPORTS
    std::vector<double> logspace(double lower_bound, double upper_bound);

    /** Powers of 10 at a given number of linearly spaced exponents

        The exponents are evenly spaced from `lower_bound` to
        `upper_bound`, both included.

        @param lower_bound Exponent of the first value
        @param upper_bound Exponent of the last value
        @param n Number of values
        @return Vector of `n` values from `10^lower_bound` to
        `10^upper_bound`
    */
    MATPLOT_EXPORTS
    std::vector<double> logspace(double lower_bound, double upper_bound,
                                 size_t n);

    /** Consecutive values from lower_bound to upper_bound

        Starts at `lower_bound`, adds 1 at each step and stops before the
        value would pass `upper_bound`.

        @param lower_bound First value
        @param upper_bound Upper limit for the last value
        @return Vector of values with step 1 from `lower_bound`
    */
    MATPLOT_EXPORTS
    std::vector<double> iota(double lower_bound, double upper_bound);

    /** Values from lower_bound to upper_bound with a given step

        Starts at `lower_bound`, adds `step` at each step and stops
        before the value would pass `upper_bound`.

        @param lower_bound First value
        @param step Increment between values
        @param upper_bound Upper limit for the last value
        @return Vector of values with the given step from `lower_bound`
    */
    MATPLOT_EXPORTS
    std::vector<double> iota(double lower_bound, double step,
                             double upper_bound);

    /** Vector with a function applied to each element

        @param x Values to transform
        @param fn Function applied to each value
        @return Vector with `fn(x[i])` at position `i`
    */
    MATPLOT_EXPORTS
    vector_1d transform(const vector_1d &x, std::function<double(double)> fn);
    /** Vector with a function applied to elements of two vectors

        The function is called with `x[i]` and `y[i]` for each index up to
        the size of the shorter vector. The result has the size of `x`,
        and values with no matching element in `y` are 0.

        @param x First vector of values
        @param y Second vector of values
        @param fn Function applied to each pair of values
        @return Vector with `fn(x[i], y[i])` at position `i`
    */
    MATPLOT_EXPORTS
    vector_1d transform(const vector_1d &x, const vector_1d &y,
                        std::function<double(double, double)> fn);
    /** Matrix with a function applied to each element

        The rows can have different sizes, and each row of the result has the
        size of the row of `x`.

        @param x Matrix of values to transform
        @param fn Function applied to each value
        @return Matrix with `fn(x[i][j])` at row `i` and column `j`
    */
    MATPLOT_EXPORTS
    vector_2d transform(const vector_2d &x, std::function<double(double)> fn);
    /** Matrix with a function applied to elements of two matrices

        The result has the smaller number of rows of `x` and `y`. The rows can
        have different sizes, and each row of the result has the size of the
        shorter of the two rows.

        @param x First matrix of values
        @param y Second matrix of values
        @param fn Function applied to each pair of values
        @return Matrix with `fn(x[i][j], y[i][j])` at row `i` and column
        `j`
    */
    MATPLOT_EXPORTS
    vector_2d transform(const vector_2d &x, const vector_2d &y,
                        std::function<double(double, double)> fn);

    /** Vector with all rows of a matrix joined in order

        @param x Matrix to flatten
        @return Vector with the elements of each row one after another
    */
    MATPLOT_EXPORTS
    vector_1d flatten(const vector_2d &x);

    /** Sorted vector with duplicate values removed

        @param x Values to deduplicate
        @return Vector with the distinct values of `x` in increasing
        order
    */
    MATPLOT_EXPORTS
    std::vector<double> unique(const std::vector<double> &x);

    /** Smallest value in a vector of doubles

        @param x Values to compare
        @return Smallest value, or the largest `double` when `x` is empty
    */
    MATPLOT_EXPORTS
    double min(const std::vector<double> &x);
    /** Smallest value in a matrix of doubles

        @param x Rows of values to compare
        @return Smallest value over all rows; `x` must have at least one
        row
    */
    MATPLOT_EXPORTS
    double min(const std::vector<std::vector<double>> &x);
    /** Largest value in a vector of doubles

        @param x Values to compare
        @return Largest value, or `-std::numeric_limits<double>::max()`
        when `x` is empty
    */
    MATPLOT_EXPORTS
    double max(const std::vector<double> &x);
    /** Largest value in a matrix of doubles

        @param x Rows of values to compare
        @return Largest value over all rows; `x` must have at least one
        row
    */
    MATPLOT_EXPORTS
    double max(const std::vector<std::vector<double>> &x);
    /** Smallest and largest values in a vector of doubles

        @param x Values to compare
        @return Pair with the smallest and largest values; for an empty
        vector, the values from `min(x)` and `max(x)` are returned
    */
    MATPLOT_EXPORTS
    std::pair<double, double> minmax(const std::vector<double> &x);

    /** Smaller of two values

        @tparam T Type of the values
        @param val1 First value
        @param val2 Second value
        @return `val1` when `val1 < val2`, `val2` otherwise
    */
    template <typename T> T min(T val1, T val2) {
        return val1 < val2 ? val1 : val2;
    }

    /** Smallest of several values

        @tparam T Type of the values
        @tparam Ts Types of the further values
        @param val1 First value
        @param val2 Second value
        @param vs Further values to compare
        @return Smallest of all values
    */
    template <typename T, typename... Ts> T min(T val1, T val2, Ts &&...vs) {
        return val1 < val2 ? min(val1, std::forward<Ts>(vs)...)
                           : min(val2, std::forward<Ts>(vs)...);
    }

    /** Larger of two values

        @tparam T Type of the values
        @param val1 First value
        @param val2 Second value
        @return `val1` when `val1 > val2`, `val2` otherwise
    */
    template <typename T> T max(T val1, T val2) {
        return val1 > val2 ? val1 : val2;
    }

    /** Largest of several values

        @tparam T Type of the values
        @tparam Ts Types of the further values
        @param val1 First value
        @param val2 Second value
        @param vs Further values to compare
        @return Largest of all values
    */
    template <typename T, typename... Ts> T max(T val1, T val2, Ts &&...vs) {
        return val1 > val2 ? max(val1, std::forward<Ts>(vs)...)
                           : max(val2, std::forward<Ts>(vs)...);
    }

    /** Arithmetic mean of a vector

        @param x Values to average
        @return Sum of the values divided by their number, or 0 when `x`
        is empty
    */
    MATPLOT_EXPORTS
    double mean(const std::vector<double> &x);
    /** Sample standard deviation of a vector

        Each deviation from the mean is squared, and the sum is divided
        by `n - 1`, where `n` is the number of values. A single value
        gives NaN.

        @param x Values to measure
        @return Square root of the sum of squared deviations divided by
        `x.size() - 1`
    */
    MATPLOT_EXPORTS
    double stddev(const std::vector<double> &x);

    MATPLOT_EXPORTS
    void wait();

    /** Pi, the ratio of a circle circumference to its diameter */
    constexpr double pi =
        3.141592653589793238462643383279502884197169399375105820974944592307816406286;
    /** Quiet NaN value of type double */
    constexpr double NaN = std::numeric_limits<double>::quiet_NaN();

    /** Vector passed through unchanged

        @tparam T Type of the elements
        @param result Vector to return
        @return Same vector as `result`
    */
    template <class T> std::vector<T> vectorize(const std::vector<T> &result) {
        return result;
    }

    /** One-element vector with a single value

        @tparam T Type of the value
        @param result Value to place in the vector
        @return Vector with one element equal to `result`
    */
    template <class T> std::vector<T> vectorize(const T &result) {
        return std::vector<T>({result});
    }

    /** Fixed-size array from an initializer list

        Values are copied in order. Elements not filled by the list are
        set to 0, and extra values are ignored.

        @tparam N Number of elements in the array
        @tparam T Type of the elements
        @param il Values to copy
        @return Array with `N` elements
    */
    template <size_t N, class T>
    inline std::array<T, N> to_array(std::initializer_list<T> il) {
        std::array<T, N> r{};
        auto r_it = r.begin();
        auto il_it = il.begin();
        while (r_it != r.end() && il_it != il.end()) {
            *r_it = *il_it;
            ++r_it;
            ++il_it;
        }
        return r;
    }

    /** Fixed-size array from a vector

        Values are copied in order. Elements not filled by the vector are
        set to 0, and extra values are ignored.

        @tparam N Number of elements in the array
        @tparam T Type of the elements
        @param v Values to copy
        @return Array with `N` elements
    */
    template <size_t N, class T>
    inline std::array<T, N> to_array(const std::vector<T> &v) {
        std::array<T, N> r{};
        auto r_it = r.begin();
        auto v_it = v.begin();
        while (r_it != r.end() && v_it != v.end()) {
            *r_it = *v_it;
            ++r_it;
            ++v_it;
        }
        return r;
    }

    /** Internal helpers used by the library implementation

        Holds the global figure registry functions and template helpers
        such as `forward_or_copy`.
    */
    namespace detail {
        /** Return type that forwards the input or converts it

            The type is `const U &` when `T` and `U` are the same type,
            and `U` otherwise.
        */
        template <typename T, typename U>
        using forward_or_copy =
            std::conditional_t<std::is_same_v<T, U>, const U &, U>;
    }

    /** Vector of doubles from a range of numbers

        @tparam T Type of the input range
        @param v Range of values convertible to `double`
        @return `v` itself when `T` is `vector_1d`, or a new vector with
        each value cast to `double`
    */
    template <class T>
    detail::forward_or_copy<T, vector_1d> to_vector_1d(const T &v) {
        if constexpr (std::is_same_v<T, vector_1d>) {
            return v;
        } else {
            using std::begin, std::end;
            vector_1d r(v.size());
            std::transform(v.begin(), v.end(), r.begin(), [](const auto &x) {
                return static_cast<double>(x);
            });
            return r;
        }
    }

    /** Matrix of doubles from a range of ranges of numbers

        @tparam T Type of the input range
        @param v Range of ranges of values convertible to `double`
        @return `v` itself when `T` is `vector_2d`, or a new matrix with
        each row converted with `to_vector_1d`
    */
    template <class T>
    detail::forward_or_copy<T, vector_2d> to_vector_2d(const T &v) {
        if constexpr (std::is_same_v<T, vector_2d>) {
            return v;
        } else {
            using std::begin, std::end;

            vector_2d r(std::distance(begin(v), end(v)));
            std::transform(
                begin(v), end(v), r.begin(),
                [](auto &&e) -> vector_1d { return to_vector_1d(e); });
            return r;
        }
    }

    /** Three-dimensional array of doubles from nested ranges

        @tparam T Type of the input range
        @param v Range of ranges of ranges of values convertible to
        `double`
        @return `v` itself when `T` is `std::vector<vector_2d>`, or a new
        array with each element converted with `to_vector_2d`
    */
    template <class T>
    detail::forward_or_copy<T, std::vector<vector_2d>>
    to_vector_3d(const T &v) {
        if constexpr (std::is_same_v<T, std::vector<vector_2d>>) {
            return v;
        } else {
            using std::begin, std::end;

            std::vector<vector_2d> r(std::distance(begin(v), end(v)));
            std::transform(
                begin(v), end(v), r.begin(),
                [](auto &&e) -> vector_2d { return to_vector_2d(e); });
            return r;
        }
    }

    /** Euclidean length of a vector

        @tparam T Type of the elements
        @param v Components of the vector
        @return Square root of the sum of squared elements
    */
    template <class T> inline T norm(const std::vector<T> &v) {
        T sum = 0.;
        for (const auto &vk : v) {
            sum += pow(vk, 2.);
        }
        return sqrt(sum);
    }

    /** Random value from a normal distribution

        @param mean Mean of the distribution
        @param stddev Standard deviation of the distribution. With 0, the
        result is the mean
        @return Random value
    */
    MATPLOT_EXPORTS
    double randn(double mean, double stddev);
    /** Vector of random values from a normal distribution

        @param n Number of values
        @param mean Mean of the distribution
        @param stddev Standard deviation of the distribution. With 0, the
        result is the mean
        @return Vector of `n` random values
    */
    MATPLOT_EXPORTS
    std::vector<double> randn(size_t n, double mean, double stddev);

    /** Random value from an exponential distribution

        @param lambda Rate parameter of the distribution
        @param multiplier Factor applied to the sampled value (default 1.0)
        @return Random value from the exponential distribution multiplied
        by `multiplier`
    */
    MATPLOT_EXPORTS
    double rande(double lambda, double multiplier = 1.0);
    /** Vector of random values from an exponential distribution

        @param n Number of values
        @param lambda Rate parameter of the distribution
        @param multiplier Factor applied to each sampled value (default
        1.0)
        @return Vector of `n` random values
    */
    MATPLOT_EXPORTS
    std::vector<double> rande(size_t n, double lambda, double multiplier = 1.0);

    /** Random value from a Pareto distribution

        @param scale Scale parameter, the smallest value of the
        distribution
        @param shape Shape parameter (default 1.0)
        @return Random value from the Pareto distribution
    */
    MATPLOT_EXPORTS
    double randp(double scale, double shape = 1.0);
    /** Vector of random values from a Pareto distribution

        @param n Number of values
        @param scale Scale parameter, the smallest value of the
        distribution
        @param shape Shape parameter (default 1.0)
        @return Vector of `n` random values
    */
    MATPLOT_EXPORTS
    std::vector<double> randp(size_t n, double scale, double shape = 1.0);

    /** Random integer from a uniform distribution

        @param imin Smallest value
        @param imax Largest value
        @return Random integer from `imin` to `imax`, both included
    */
    MATPLOT_EXPORTS
    int randi(int imin, int imax);
    /** Vector of random integers from a uniform distribution

        @param n Number of values
        @param imin Smallest value
        @param imax Largest value
        @return Vector of `n` random integers from `imin` to `imax`, both
        included
    */
    MATPLOT_EXPORTS
    std::vector<int> randi(size_t n, int imin, int imax);

    /** Random value from a uniform distribution

        @param lower_bound Smallest value
        @param upper_bound Upper limit, not included
        @return Random value from `lower_bound` to `upper_bound`
    */
    MATPLOT_EXPORTS
    double rand(double lower_bound, double upper_bound);
    /** Vector of random values from a uniform distribution

        @param n Number of values
        @param lower_bound Smallest value
        @param upper_bound Upper limit, not included
        @return Vector of `n` random values
    */
    MATPLOT_EXPORTS
    vector_1d rand(size_t n, double lower_bound, double upper_bound);
    /** Matrix of random values from a uniform distribution

        @param rows Number of rows
        @param cols Number of columns
        @param lower_bound Smallest value
        @param upper_bound Upper limit, not included
        @return Matrix with `rows` rows and `cols` columns of random
        values
    */
    MATPLOT_EXPORTS
    vector_2d rand(size_t rows, size_t cols, double lower_bound,
                   double upper_bound);

    /** Flat vector with the elements of a matrix

        The elements are placed in the result row by row, from the first
        row to the last.

        @param X Matrix with the values
        @return Vector with all elements of `X` in row order
    */
    MATPLOT_EXPORTS
    std::vector<double> reshape(const std::vector<std::vector<double>> &X);

    /** Vector with the elements of two vectors joined

        @param a Vector with the first elements
        @param b Vector with the elements after `a`
        @return Vector with the elements of `a` followed by the elements
        of `b`
    */
    MATPLOT_EXPORTS
    std::vector<double> concat(const std::vector<double> &a,
                               const std::vector<double> &b);

    /** Vector with the elements of three or more vectors joined

        @tparam Args Types of the further vectors
        @param a First vector
        @param b Second vector
        @param args Further vectors to join
        @return Vector with the elements of all vectors in order
    */
    template <class... Args>
    std::vector<double> concat(const std::vector<double> &a,
                               const std::vector<double> &b, Args &&...args) {
        std::vector<double> r = concat(a, b);
        return concat(r, std::forward<Args>(args)...);
    }

    /** Value limited to the range between two bounds

        @param x Value to limit
        @param lower_bound Smallest value returned
        @param upper_bound Largest value returned
        @return `lower_bound` when `x <= lower_bound`, `upper_bound` when
        `x >= upper_bound`, and `x` otherwise
    */
    MATPLOT_EXPORTS
    double truncate(double x, double lower_bound, double upper_bound);

    template <class Arg1, class TUPLE>
    void reorder_parameter_pack_in_tuple(TUPLE &t, Arg1 x) {
        std::get<Arg1>(t) = x;
    }

    template <class Arg1, class... Args, class TUPLE>
    void reorder_parameter_pack_in_tuple(TUPLE &t, Arg1 x, Args &&...args) {
        std::get<Arg1>(t) = x;
        reorder_parameter_pack_in_tuple(t, std::forward<Args>(args)...);
    }

    /** Read the whole contents of a text file

        Throws `std::system_error` when the file cannot be opened.

        @param filename Path of the file to read
        @return Contents of the file as a string
    */
    MATPLOT_EXPORTS
    std::string fileread(const std::string &filename);

    /** Positions of sorted elements written to an output iterator

        The values from `first` to `last` are sorted with `comp`, and
        `rank_input` receives the original index of each value in sorted order.
        For example, values {30, 10, 20} with `std::less<double>` write the
        indices 1, 2, 0.

        @tparam T Type of the input iterators
        @tparam T2 Type of the output iterator (default `T`)
        @tparam FN Type of the comparison function
        @param first Iterator to the first value
        @param last Iterator past the last value
        @param rank_input Output iterator that receives the indices
        @param comp Comparison function applied to the values
    */
    template <class T, class T2 = T, class FN = std::less<>>
    void rank_elements(T first, T last, T2 rank_input,
                       FN comp = FN()) {
        using value_and_rank =
            std::pair<std::remove_reference_t<decltype(*first)> const *,
                      size_t>;
        std::vector<value_and_rank> v;
        size_t r = 0;
        while (first != last) {
            v.emplace_back(&(*first), r);
            ++first;
            ++r;
        }
        std::sort(v.begin(), v.end(), [comp](const auto &a, const auto &b) {
            return comp(*a.first, *b.first);
        });
        for (const auto &[ptr, ranking] : v) {
            (void)ptr;
            *rank_input = ranking;
            ++rank_input;
        }
    }

    /** Cosine of an angle in degrees

        @param degrees Angle in degrees
        @return Cosine of the angle
    */
    MATPLOT_EXPORTS
    double cosd(double degrees);

    /** Sine of an angle in degrees

        @param degrees Angle in degrees
        @return Sine of the angle
    */
    MATPLOT_EXPORTS
    double sind(double degrees);

    /** Angles in radians from angles in degrees

        @param degrees Angles in degrees
        @return Vector with each angle multiplied by pi and divided by
        180
    */
    MATPLOT_EXPORTS
    std::vector<double> deg2rad(const std::vector<double> &degrees);

    /** Angle in radians from an angle in degrees

        @param degrees Angle in degrees
        @return Angle multiplied by pi and divided by 180
    */
    MATPLOT_EXPORTS
    double deg2rad(double degrees);

    /** Round up the maximum polar value */
    MATPLOT_EXPORTS
    double round_polar_max(double polar_max);

    /** Equivalent angle in the range from 0 to 2*pi radians

        @param radian Angle in radians, possibly negative or above 2*pi
        @return Angle from 0 to 2*pi radians with the same direction
    */
    MATPLOT_EXPORTS
    double to_positive_radian(double radian);

    /** Angle in radians of a vector given its components

        The angle is measured from the positive x axis and is in the
        range from 0 to 2*pi.

        @param u Component along the x axis
        @param v Component along the y axis
        @return Angle in radians from 0 to 2*pi
    */
    MATPLOT_EXPORTS
    double vector_radians(double u, double v);

    /** Length of a vector given its components

        @param u Component along the x axis
        @param v Component along the y axis
        @return Square root of `u * u + v * v`
    */
    MATPLOT_EXPORTS
    double vector_magnitude(double u, double v);

    /** Angle in radians of a complex number

        The angle is measured from the positive real axis and is in the
        range from 0 to 2*pi.

        @param v Complex number
        @return Angle of `v` in radians from 0 to 2*pi
    */
    MATPLOT_EXPORTS
    double vector_radians(std::complex<double> v);

    /** Length of a complex number

        @param v Complex number
        @return Distance of `v` from the origin
    */
    MATPLOT_EXPORTS
    double vector_magnitude(std::complex<double> v);

    /** Cartesian coordinates from polar coordinates

        Computes `(rho * cos(theta), rho * sin(theta))`.

        @param theta Angle in radians
        @param rho Radius
        @return Pair with the x and y coordinates
    */
    MATPLOT_EXPORTS
    std::pair<double, double> pol2cart(double theta, double rho);
    /** Cartesian coordinates from vectors of polar coordinates

        Each point uses the angle and radius at the same index. When the
        vectors have different sizes, values of `theta` past the end of
        `rho` give 0.

        @param theta Angles in radians
        @param rho Radii
        @return Pair of vectors with the x and y coordinates, one per
        angle
    */
    MATPLOT_EXPORTS
    std::pair<vector_1d, vector_1d> pol2cart(vector_1d theta, vector_1d rho);
    /** Cartesian coordinates from angles in radians and one radius

        @param theta Angles in radians
        @param rho Radius for every point
        @return Pair of vectors with the x and y coordinates, one per
        angle
    */
    MATPLOT_EXPORTS
    std::pair<vector_1d, vector_1d> pol2cart(vector_1d theta, double rho);

    /** Cartesian coordinates from an elliptical angle and radii

        Computes `(rho_w * cos(theta), rho_h * sin(theta))`.

        @param theta Angle in radians
        @param rho_w Horizontal radius
        @param rho_h Vertical radius
        @return Pair with the x and y coordinates
    */
    MATPLOT_EXPORTS
    std::pair<double, double> elliptic2cart(double theta, double rho_w,
                                            double rho_h);
    /** Cartesian coordinates from a vector of elliptical angles

        @param theta Angles in radians
        @param rho_w Horizontal radius
        @param rho_h Vertical radius
        @return Pair of vectors with the x and y coordinates, one per
        angle
    */
    MATPLOT_EXPORTS
    std::pair<vector_1d, vector_1d> elliptic2cart(vector_1d theta, double rho_w,
                                                  double rho_h);
    /** Cartesian coordinates from vectors of elliptical angles and radii

        Each point uses the angle and radii at the same index. All three
        vectors must have the same size.

        @param theta Angles in radians
        @param rho_w Horizontal radii
        @param rho_h Vertical radii
        @return Pair of vectors with the x and y coordinates, one per
        angle
    */
    MATPLOT_EXPORTS
    std::pair<vector_1d, vector_1d>
    elliptic2cart(vector_1d theta, vector_1d rho_w, vector_1d rho_h);

    /** Grid of coordinates from two vectors

        In the first matrix every row is `x`; in the second matrix every
        column is `y`. `X[i][j]` is `x[j]` and `Y[i][j]` is `y[i]`.

        @param x Values along the columns
        @param y Values along the rows
        @return Pair with two coordinate matrices, each with `y.size()`
        rows and `x.size()` columns
    */
    MATPLOT_EXPORTS
    std::pair<vector_2d, vector_2d> meshgrid(const vector_1d &x,
                                             const vector_1d &y);
    /** Grid of coordinates from one vector along both directions

        @param x_and_y Values used along both the rows and the columns
        @return Pair with the result of `meshgrid(x_and_y, x_and_y)`
    */
    MATPLOT_EXPORTS
    std::pair<vector_2d, vector_2d> meshgrid(const vector_1d &x_and_y);

    /** Numerical gradient of a vector

        The first and last values use forward and backward differences.
        Other values use the average of the two neighboring differences.

        @param z Values of the function
        @param spacing Distance between neighboring values (default 1.0)
        @return Vector with the derivative at each position, with the
        same size as `z`
    */
    MATPLOT_EXPORTS
    vector_1d gradient(const vector_1d &z, double spacing = 1.0);
    /** Numerical gradient of a matrix with equal spacing in both directions

        @param z Values of the function as a matrix
        @param spacing Distance between neighboring elements in both
        directions (default 1.0)
        @return Pair with the derivative between columns first and the
        derivative between rows second
    */
    MATPLOT_EXPORTS
    std::pair<vector_2d, vector_2d> gradient(const vector_2d &z,
                                             double spacing = 1.0);
    /** Numerical gradient of a matrix along both directions

        The derivative between columns divides by `spacing_x` and the
        derivative between rows divides by `spacing_y`.

        @param z Values of the function as a matrix
        @param spacing_x Distance between neighboring elements in each row
        @param spacing_y Distance between neighboring rows
        @return Pair with the derivative between columns first and the
        derivative between rows second
    */
    MATPLOT_EXPORTS
    std::pair<vector_2d, vector_2d>
    gradient(const vector_2d &z, double spacing_x, double spacing_y);

    /** Value of the MATLAB peaks function at a point

        @param x X coordinate
        @param y Y coordinate
        @return Value of the peaks function at `(x, y)`
    */
    MATPLOT_EXPORTS
    double peaks(double x, double y);
    /** Values of the MATLAB peaks function over a grid

        Evaluates `peaks(X[i][j], Y[i][j])` for each element. The result
        has the smaller row and column count of `X` and `Y`.

        @param X X coordinates as a matrix
        @param Y Y coordinates as a matrix
        @return Matrix with the peaks value at each coordinate
    */
    MATPLOT_EXPORTS
    vector_2d peaks(const vector_2d &X, const vector_2d &Y);
    /** MATLAB peaks function over a square grid of points

        The grid has `N` points in each direction, evenly spaced from -3
        to 3.

        @param N Number of points along each grid direction (default 49)
        @return Tuple with the `X` and `Y` grids and the `Z` values of
        the peaks function
    */
    MATPLOT_EXPORTS
    std::tuple<vector_2d, vector_2d, vector_2d> peaks(size_t N = 49);

    template <class T1, class T2> struct pair_hash {
        std::size_t operator()(const std::pair<T1, T2> &p) const {
            std::size_t h1 = std::hash<T1>()(p.first);
            std::size_t h2 = std::hash<T2>()(p.second);
            return h1 ^ h2;
        }
    };

    template <class T> std::pair<size_t, size_t> size(const std::vector<T> &v) {
        if (v.empty()) {
            return std::make_pair(0, 0);
        } else {
            return std::make_pair(v.size(), v[0].size());
        }
    }

    /** Matrix of zeros with the given number of rows and columns

        @param rows Number of rows
        @param cols Number of columns
        @return Matrix with `rows` rows of `cols` zeros
    */
    MATPLOT_EXPORTS
    vector_2d zeros(size_t rows, size_t cols);
    /** Matrix of ones with the given number of rows and columns

        @param rows Number of rows
        @param cols Number of columns
        @return Matrix with `rows` rows of `cols` ones
    */
    MATPLOT_EXPORTS
    vector_2d ones(size_t rows, size_t cols);

    /** One row of pixel values in an image channel */
    using image_row_t = std::vector<unsigned char>;
    /** One color channel of an image as a list of rows */
    using image_channel_t = std::vector<image_row_t>;
    /** Image as a list of color channels

        An image has 1 channel when grayscale, 3 channels when RGB and 4
        channels when RGBA.
    */
    using image_channels_t = std::vector<image_channel_t>;

    namespace detail {
        /** Image channel from a matrix of any numeric type

            @tparam T Type of the matrix
            @param m Matrix with values from 0 to 255
            @return Matrix with the same shape and one byte per pixel
        */
        template <class T> image_channel_t to_image_channel(const T &m) {
            image_channel_t channel;
            for (const auto &row : m) {
                image_row_t &pixels = channel.emplace_back();
                for (const auto &pixel : row) {
                    pixels.emplace_back(static_cast<unsigned char>(pixel));
                }
            }
            return channel;
        }
    } // namespace detail

    /** Read an image file into a list of color channels

        The file is decoded with CImg. A grayscale image has 1 channel,
        an RGB image has 3 channels and an RGBA image has 4 channels. If
        the file cannot be opened, the result is empty.

        @param filename Path of the image file
        @return Image channels, or an empty image when the file cannot
        be opened
    */
    MATPLOT_EXPORTS
    image_channels_t imread(const std::string &filename);

    /** Interpolation method used to resize an image

        The values select the interpolation type that CImg uses in
        `imresize`.
    */
    enum class image_interpolation {
        /** Raw memory resize without interpolation */
        raw,
        /** No interpolation, new space filled from boundary values */
        additional_space,
        /** Nearest-neighbor interpolation */
        nearest,
        /** Moving average interpolation */
        moving_average,
        /** Linear interpolation */
        bilinear,
        /** Grid interpolation */
        grid,
        /** Cubic interpolation */
        bicubic,
        /** Lanczos interpolation */
        lanczos
    };

    /** Grayscale image from the average of the three color channels

        @param A Image with at least 3 channels
        @return Single-channel image where each pixel is the average of
        the first three channels
    */
    MATPLOT_EXPORTS
    image_channel_t rgb2gray(const image_channels_t &A);
    /** Color image from a grayscale image and a colormap

        Each gray value from 0 to 255 is interpolated through the
        colormap to red, green and blue values.

        @param A Single-channel grayscale image
        @param colormap Colors as `{red, green, blue}` values from 0 to 1
        @return Image with 3 channels
    */
    MATPLOT_EXPORTS
    image_channels_t gray2rgb(const image_channel_t &A,
                              const std::vector<std::vector<double>> &colormap);
    /** Color image from a grayscale image with black to white colors

        The gray value of each pixel becomes the same red, green and blue
        value.

        @param A Single-channel grayscale image
        @return Image with 3 channels
    */
    MATPLOT_EXPORTS
    image_channels_t gray2rgb(const image_channel_t &A);
    /** Color image from the first channel of an image and a colormap

        Only the first channel of `A` is used. The other channels are
        ignored.

        @param A Image with at least one channel
        @param colormap Colors as `{red, green, blue}` values from 0 to 1
        @return Image with 3 channels
    */
    MATPLOT_EXPORTS
    image_channels_t gray2rgb(const image_channels_t &A,
                              const std::vector<std::vector<double>> &colormap);
    /** Color image from the first channel of an image in black and white

        Only the first channel of `A` is used and mapped from black to
        white. The other channels are ignored.

        @param A Image with at least one channel
        @return Image with 3 channels
    */
    MATPLOT_EXPORTS
    image_channels_t gray2rgb(const image_channels_t &A);

    /** Resize an image by a scale factor

        The new height and width are `scale` times the current ones,
        truncated to an integer. An empty input gives an empty image.

        @param A Image with 1, 3 or 4 channels
        @param scale Factor applied to the height and width
        @param m Interpolation method (default
        `image_interpolation::bicubic`)
        @return Resized image
    */
    MATPLOT_EXPORTS
    image_channels_t
    imresize(const image_channels_t &A, double scale,
             image_interpolation m = image_interpolation::bicubic);

    /** Resize an image to a given height and width

        @param A Image with 1, 3 or 4 channels
        @param height New height in pixels
        @param width New width in pixels
        @param m Interpolation method (default
        `image_interpolation::bicubic`)
        @return Resized image with `height` rows and `width` columns per
        channel
    */
    MATPLOT_EXPORTS
    image_channels_t
    imresize(const image_channels_t &A, size_t height, size_t width,
             image_interpolation m = image_interpolation::bicubic);

    /** Save an image to a file

        The file format is chosen from the extension of `filename`.

        @param A Image with 1, 3 or 4 channels
        @param filename Path of the file to write
    */
    MATPLOT_EXPORTS
    void imwrite(const image_channels_t &A, const std::string &filename);

    /** Save a grayscale image to a file with colors from a colormap

        The gray values from 0 to 255 are mapped to red, green and blue
        values with `gray2rgb` before saving.

        @param A Single-channel grayscale image
        @param colormap Colors as `{red, green, blue}` values from 0 to 1
        @param filename Path of the file to write
    */
    MATPLOT_EXPORTS
    void imwrite(const image_channel_t &A,
                 const std::vector<std::vector<double>> &colormap,
                 const std::string &filename);

    /** Save an image to a file

        The file format is chosen from the extension of `filename`.

        @param A Image with 1, 3 or 4 channels
        @param filename Path of the file to write
    */
    MATPLOT_EXPORTS
    void imwrite(const image_channels_t &A, const std::string &filename);

    /** Add a vignette that fades pixels from the center to the corners

        Grayscale images are first converted to 3 channels, and a fourth
        channel with alpha 255 is added when missing. Pixels outside a
        centered ellipse get a lower alpha, from 255 at the ellipse edge
        to 0 at the farthest corner. The ellipse radius is `min_radius`
        times half the smaller image side, and `exponent` shapes the
        falloff.

        @param A Image with 1, 3 or 4 channels
        @param min_radius Radius of the clear center as a fraction of half
        the smaller image side (default 1.0)
        @param exponent Exponent applied to the normalized distance from
        the ellipse edge (default 0.5)
        @return Image with 4 channels and lower alpha near the corners,
        or `A` when it is empty
    */
    MATPLOT_EXPORTS
    image_channels_t imvignette(const image_channels_t &A,
                                double min_radius = 1., double exponent = 0.5);

    /** Identity matrix

        @tparam T Type of the elements (default `double`)
        @param n Number of rows and columns
        @return Matrix with `n` rows and columns, with 1 on the main
        diagonal and 0 elsewhere
    */
    template <class T = double> std::vector<std::vector<T>> eye(size_t n) {
        std::vector<std::vector<T>> r(n, std::vector<T>(n, static_cast<T>(0)));
        for (size_t i = 0; i < n; ++i) {
            r[i][i] = 1.;
        }
        return r;
    }

    /** Matrix with rows and columns exchanged

        The element at row `i` and column `j` moves to row `j` and
        column `i`.

        @param z Matrix to transpose
        @return Matrix with `z[0].size()` rows and `z.size()` columns
    */
    MATPLOT_EXPORTS
    vector_2d transpose(const vector_2d &z);

    /** Split text into tokens at any delimiter character

        Consecutive delimiters are skipped, so the result has no empty
        tokens.

        @param text Text to split
        @param delimiters Characters that separate tokens (default
        " ',\n\r\t\".!?:")
        @return Tokens in the order they appear in the text
    */
    MATPLOT_EXPORTS
    std::vector<std::string>
    tokenize(std::string_view text,
             std::string_view delimiters = " ',\n\r\t\".!?:");

    /** Count the occurrences of each token

        Tokens in the black list are skipped. The result is ordered from
        the most frequent token to the least frequent.

        @param tokens Tokens to count
        @param black_list Tokens to exclude, sorted or not
        @param max_cloud_size Maximum number of tokens returned (default 100)
        @return Pair of unique tokens and their counts, ordered by
        decreasing count
    */
    MATPLOT_EXPORTS
    std::pair<std::vector<std::string>, std::vector<size_t>>
    wordcount(const std::vector<std::string> &tokens,
              const std::vector<std::string> &black_list,
              size_t max_cloud_size = 100);

    /** Count words in a text after splitting it into tokens

        The text is split with `tokenize`, then tokens in the black list
        are skipped. The result is ordered from the most frequent token
        to the least frequent.

        @param text Text to split and count
        @param black_list Tokens to exclude, sorted or not
        @param delimiters Characters that separate tokens (default
        " ',\n\r\t\".!?:;")
        @param max_cloud_size Maximum number of tokens returned (default 100)
        @return Pair of unique tokens and their counts, ordered by
        decreasing count
    */
    MATPLOT_EXPORTS
    std::pair<std::vector<std::string>, std::vector<size_t>>
    wordcount(std::string_view text, const std::vector<std::string> &black_list,
              std::string_view delimiters = " ',\n\r\t\".!?:;",
              size_t max_cloud_size = 100);

    /** Difference from x to the next larger floating point number

        @tparam FLOAT Floating point type: `float`, `double` or
        `long double`
        @param x Value (default 1.0)
        @return Gap between `x` and the next representable value above it
    */
    template <class FLOAT>
    std::enable_if_t<std::is_same_v<FLOAT, float> ||
                         std::is_same_v<FLOAT, double> ||
                         std::is_same_v<FLOAT, long double>,
                     FLOAT>
    eps(FLOAT x = 1.) {
        constexpr long double max_long_double =
            std::numeric_limits<long double>::max();
        // std::nexttoward is more precise than std::nextafter
        if constexpr (std::is_same_v<FLOAT, double>) {
            return std::nexttoward(x, max_long_double) - x;
        } else if constexpr (std::is_same_v<FLOAT, float>) {
            return std::nexttowardf(x, max_long_double) - x;
        } else if constexpr (std::is_same_v<FLOAT, long double>) {
            return std::nexttowardl(x, max_long_double) - x;
        } else {
            throw std::logic_error(
                "eps: FLOAT type needs to be float, double or long double");
        }
    }

    /** Vector with the values of a vector repeated a number of times

        The result has `a.size() * n` elements, with `a` copied in order
        `n` times. For example, `repmat({1, 2}, 3)` gives
        `{1, 2, 1, 2, 1, 2}`.

        @tparam T Type of the elements
        @param a Vector to repeat
        @param n Number of copies
        @return Vector with `n` copies of `a` after each other
    */
    template <class T>
    std::vector<T> repmat(const std::vector<T> &a, size_t n) {
        std::vector<T> b(a.size() * n);
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = 0; j < a.size(); ++j) {
                b[i * a.size() + j] = a[j];
            }
        }
        return b;
    }

    struct ticks_results {
        std::vector<double> ticks;
        std::vector<std::string> tickLabels;
        std::string scaleStr;
        std::vector<double> minorTicks;
        std::vector<double> overhang;
    };

    /** Find ticks at "nice" intervals for an axis
        For now, we only use our own ticks when we need to take control
        over the gnuplot ticks. Sometimes the gnuplot ticks does not
        give us the behaviour we expect. For instance, this is the case
        when plotting parallel coordinates.
        We could easily adapt class axis to always use this function
        instead of the automatic gnuplot ticks but there's no need
        for that at the moment.
        The algorithm in this function is inspired by this matplot script:
        https://www.mathworks.com/matlabcentral/fileexchange/30671-calcticks
        We don't implement the version for log scale because, by coincidence,
        the library does not need it at this point.
        @param limits_min Minimum value
        @param limits_max Maximum value
        @param horizontal True if axis is horizontal (this changes the room for
        labels) @param text_size Size in height or width of a char @param log
        True if scale is logarithmic (this will throw an error for now) @return
        Nice ticks and their labels in a ticks_results struct @see
        https://www.mathworks.com/matlabcentral/fileexchange/30671-calcticks
    */
    MATPLOT_EXPORTS
    ticks_results calcticks(double limits_min = -5, double limits_max = +5,
                            bool horizontal = false, double text_size = 1.25,
                            bool separateExp = true, bool log = false);

    /** Euclidean distance between two points

        @param x1 X coordinate of the first point
        @param y1 Y coordinate of the first point
        @param x2 X coordinate of the second point
        @param y2 Y coordinate of the second point
        @return Distance between `(x1, y1)` and `(x2, y2)`
    */
    MATPLOT_EXPORTS
    double distance(double x1, double y1, double x2, double y2);

    /** Simple read-only 2d view for vector_2d.
        It could iterates over all vector's elements and get value using
        only one index (offset).
    */
    class MATPLOT_EXPORTS vector_2d_view {
        using vector_2d = matplot::vector_2d;
        const vector_2d &_vec;
        const std::size_t _sz;

        /** Helper method for determining the whole array size.
            Required for caching inner vector's size.
        */
        std::size_t calculate_size(const vector_2d &vec) {
            return std::accumulate(vec.begin(), vec.end(), (std::size_t)(0),
                                   [](auto cnt, const auto &inner_vec) {
                                       return cnt + inner_vec.size();
                                   });
        }

      public:
        static const double &get_element_from_offset(const vector_2d &vec,
                                                     std::size_t offset) {
            std::size_t row_size = vec[0].size();
            std::size_t cur_row = offset / row_size;
            std::size_t cur_column = offset % row_size;
            return vec[cur_row][cur_column];
        }

        static vector_2d_view from_vector_2d(const vector_2d &vec) {
            return vector_2d_view(vec);
        }
        std::size_t size() const { return _sz; }
        vector_2d_view(const vector_2d &vec)
            : _vec(vec), _sz(calculate_size(vec)) {}

        double operator()(std::size_t i, std::size_t j) {
            return _vec.at(i).at(j);
        }
        friend class iterator;

        class iterator {
            vector_2d_view *const _vec;
            std::size_t _row_offset;
            std::size_t _col_offset;

            static bool is_empty_iterator(const iterator &it) {
                return it._vec == nullptr;
            }
            static bool is_end_iterator(const iterator &it) {
                return is_empty_iterator(it) ||
                       it._row_offset * it._col_offset >= it._vec->size();
            }

          public:
            iterator(vector_2d_view *const vec)
                : _vec(vec), _row_offset(0), _col_offset(0) {}

            bool operator==(const iterator &it) const {
                return is_end_iterator(it)
                           ? is_end_iterator(*this)
                           : it._vec == _vec && it._row_offset == _row_offset &&
                                 it._col_offset == _col_offset;
            }

            auto operator*() const { return (*_vec)(_row_offset, _col_offset); }

            iterator &operator++() {
                _col_offset++;
                if (_col_offset >= _vec->_vec.at(_row_offset).size()) {
                    _col_offset = 0;
                    _row_offset++;
                }
                return *this;
            }

            // iterator traits
            using value_type = double;
        };
        iterator begin() { return iterator{this}; }
        iterator end() { return iterator{nullptr}; }
    };

} // namespace matplot

#endif // MATPLOTPLUSPLUS_COMMON_H
