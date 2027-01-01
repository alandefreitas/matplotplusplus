#ifndef MATPLOTPLUSPLUS_CANDLESTICKS_H
#define MATPLOTPLUSPLUS_CANDLESTICKS_H

#include <array>
#include <initializer_list>
#include <matplot/core/axes_object.h>
#include <matplot/detail/config.h>
#include <matplot/util/handle_types.h>
#include <string>
#include <string_view>
#include <vector>

namespace matplot {
    class axes_type;

    /** Candlestick chart of prices

        Each candle has the prices of one period, such as a day. Its body goes
        from the open to the close price, and its wick from the low to the high
        price. The color of the body shows whether the price rose or fell. A
        candle with a price that is not finite is not drawn.
    */
    class MATPLOT_EXPORTS candlesticks : public axes_object {
      public:
        /** Create an empty candlestick chart

            @param parent Axes where the candles will be drawn
        */
        explicit candlesticks(class axes_type *parent);

        /** Create a candlestick chart with automatic x positions

            The candles are placed at x = 1, 2, ..., n. If the axes has no
            other objects, the x limits are set from the number of candles.
            Throws std::invalid_argument when the vectors have different sizes.

            @param parent Axes where the candles will be drawn
            @param open First price of each period
            @param high Highest price of each period
            @param low Lowest price of each period
            @param close Last price of each period
        */
        candlesticks(class axes_type *parent, const std::vector<double> &open,
                     const std::vector<double> &high,
                     const std::vector<double> &low,
                     const std::vector<double> &close);

        /** Create a candlestick chart at the given x positions

            If the axes has no other objects, the x limits are set from x.
            Throws std::invalid_argument when the vectors have different sizes.

            @param parent Axes where the candles will be drawn
            @param x Position of each candle along the x axis
            @param open First price of each period
            @param high Highest price of each period
            @param low Lowest price of each period
            @param close Last price of each period
        */
        candlesticks(class axes_type *parent, const std::vector<double> &x,
                     const std::vector<double> &open,
                     const std::vector<double> &high,
                     const std::vector<double> &low,
                     const std::vector<double> &close);

        /** Create a candlestick chart from an axes handle

            @param parent Axes handle where the candles will be drawn
            @param args Arguments forwarded to the constructor that takes an
            axes_type pointer
        */
        template <class... Args>
        candlesticks(const axes_handle &parent, Args &&...args)
            : candlesticks(parent.get(), std::forward<Args>(args)...) {}

        virtual ~candlesticks() = default;

      public /* axes object virtual functions */:
        /** Create the gnuplot command to draw the candles

            @return Gnuplot command with the wicks, the rising bodies and the
            falling bodies
        */
        std::string plot_string() override;

        /** Create the gnuplot key entry of the candles

            @param title Legend text of the candles
            @return Gnuplot key entry with the color of the rising candles
        */
        std::string legend_string(std::string_view title) override;

        /** Create the gnuplot inline data of the candles

            @return One data block for each element of plot_string()
        */
        std::string data_string() override;

        /** Check whether the candles use the colormap of the axes

            @return Always false
        */
        bool requires_colormap() override;

        /** Get the largest x value of the chart

            @return Right side of the last candle
        */
        double xmax() override;

        /** Get the smallest x value of the chart

            @return Left side of the first candle
        */
        double xmin() override;

        /** Get the largest price of the chart

            @return Largest of the high prices
        */
        double ymax() override;

        /** Get the smallest price of the chart

            @return Smallest of the low prices
        */
        double ymin() override;

        /** Get the category of the axes the candles belong to

            @return Always axes_object::axes_category::two_dimensional
        */
        enum axes_object::axes_category axes_category() override;

      public /* getters and setters */:
        /** Get the x positions

            @return Position of each candle, or an empty vector for 1, 2, ..., n
        */
        const std::vector<double> &x() const;
        /** Set the x positions

            A candle is only drawn when all of its prices exist, so the vectors
            can have different sizes while they change.

            @param x Position of each candle, or an empty vector for 1, 2, ...,
           n
            @return Reference to this object, so calls can be chained
        */
        class candlesticks &x(const std::vector<double> &x);

        /** Get the open prices

            @return First price of each period
        */
        const std::vector<double> &open() const;
        /** Set the open prices

            A candle is only drawn when all of its prices exist, so the vectors
            can have different sizes while they change.

            @param open First price of each period
            @return Reference to this object, so calls can be chained
        */
        class candlesticks &open(const std::vector<double> &open);

        /** Get the high prices

            @return Highest price of each period
        */
        const std::vector<double> &high() const;
        /** Set the high prices

            A candle is only drawn when all of its prices exist, so the vectors
            can have different sizes while they change.

            @param high Highest price of each period
            @return Reference to this object, so calls can be chained
        */
        class candlesticks &high(const std::vector<double> &high);

        /** Get the low prices

            @return Lowest price of each period
        */
        const std::vector<double> &low() const;
        /** Set the low prices

            A candle is only drawn when all of its prices exist, so the vectors
            can have different sizes while they change.

            @param low Lowest price of each period
            @return Reference to this object, so calls can be chained
        */
        class candlesticks &low(const std::vector<double> &low);

        /** Get the close prices

            @return Last price of each period
        */
        const std::vector<double> &close() const;
        /** Set the close prices

            A candle is only drawn when all of its prices exist, so the vectors
            can have different sizes while they change.

            @param close Last price of each period
            @return Reference to this object, so calls can be chained
        */
        class candlesticks &close(const std::vector<double> &close);

        /** Get the color of the candles whose close is not below their open

            @return Color as {alpha, red, green, blue} (default green {0, 0.165,
           0.616, 0.361})
        */
        const color_array &rising_color() const;
        /** Set the color of the candles whose close is not below their open

            @param rising_color Color as {alpha, red, green, blue}, each from 0
           to 1
            @return Reference to this object, so calls can be chained
        */
        class candlesticks &rising_color(const color_array &rising_color);
        /** Set the color of the candles whose close is not below their open

            @param rising_color Opaque color as {red, green, blue}, each from 0
           to 1
            @return Reference to this object, so calls can be chained
        */
        class candlesticks &
        rising_color(const std::array<float, 3> &rising_color);
        /** Set the color of the candles whose close is not below their open

            @param rising_color Color with three values {red, green, blue} or
            four values {alpha, red, green, blue}
            @return Reference to this object, so calls can be chained
        */
        class candlesticks &
        rising_color(std::initializer_list<float> rising_color);
        /** Set the color of the candles whose close is not below their open

            @param rising_color Color name such as "blue", a short name such as
           "b", or a hexadecimal color such as "#FF0000"
            @return Reference to this object, so calls can be chained
        */
        class candlesticks &rising_color(std::string_view rising_color);

        /** Get the color of the candles whose close is below their open

            @return Color as {alpha, red, green, blue} (default red {0, 0.82,
           0.286, 0.357})
        */
        const color_array &falling_color() const;
        /** Set the color of the candles whose close is below their open

            @param falling_color Color as {alpha, red, green, blue}, each from 0
           to 1
            @return Reference to this object, so calls can be chained
        */
        class candlesticks &falling_color(const color_array &falling_color);
        /** Set the color of the candles whose close is below their open

            @param falling_color Opaque color as {red, green, blue}, each from 0
           to 1
            @return Reference to this object, so calls can be chained
        */
        class candlesticks &
        falling_color(const std::array<float, 3> &falling_color);
        /** Set the color of the candles whose close is below their open

            @param falling_color Color with three values {red, green, blue} or
            four values {alpha, red, green, blue}
            @return Reference to this object, so calls can be chained
        */
        class candlesticks &
        falling_color(std::initializer_list<float> falling_color);
        /** Set the color of the candles whose close is below their open

            @param falling_color Color name such as "blue", a short name such as
           "b", or a hexadecimal color such as "#FF0000"
            @return Reference to this object, so calls can be chained
        */
        class candlesticks &falling_color(std::string_view falling_color);

        /** Get the color of the wicks and of the edges of the bodies

            @return Color as {alpha, red, green, blue} (default black {0, 0, 0,
           0})
        */
        const color_array &edge_color() const;
        /** Set the color of the wicks and of the edges of the bodies

            @param edge_color Color as {alpha, red, green, blue}, each from 0 to
           1
            @return Reference to this object, so calls can be chained
        */
        class candlesticks &edge_color(const color_array &edge_color);
        /** Set the color of the wicks and of the edges of the bodies

            @param edge_color Opaque color as {red, green, blue}, each from 0 to
           1
            @return Reference to this object, so calls can be chained
        */
        class candlesticks &edge_color(const std::array<float, 3> &edge_color);
        /** Set the color of the wicks and of the edges of the bodies

            @param edge_color Color with three values {red, green, blue} or
            four values {alpha, red, green, blue}
            @return Reference to this object, so calls can be chained
        */
        class candlesticks &edge_color(std::initializer_list<float> edge_color);
        /** Set the color of the wicks and of the edges of the bodies

            @param edge_color Color name such as "blue", a short name such as
           "b", or a hexadecimal color such as "#FF0000"
            @return Reference to this object, so calls can be chained
        */
        class candlesticks &edge_color(std::string_view edge_color);

        /** Get the width of the bodies as a fraction of the space between
           candles

            @return Width from 0 to 1, where 1 leaves no space (default 0.64)
        */
        float body_width() const;
        /** Set the width of the bodies as a fraction of the space between
           candles

            @param body_width Width from 0 to 1, where 1 leaves no space
            @return Reference to this object, so calls can be chained
        */
        class candlesticks &body_width(float body_width);

        /** Get the width of the wicks and of the edges of the bodies

            @return Width of the lines (default 1)
        */
        float line_width() const;
        /** Set the width of the wicks and of the edges of the bodies

            @param line_width Width of the lines
            @return Reference to this object, so calls can be chained
        */
        class candlesticks &line_width(float line_width);

        /** Check whether the candles are visible

            @return True if the candles are drawn (default true)
        */
        bool visible() const override;
        /** Set whether the candles are visible

            @param visible True to draw the candles
            @return Reference to this object, so calls can be chained
        */
        class candlesticks &visible(bool visible);

      private:
        /** Number of candles with all prices */
        size_t size() const;

        /** Position of a candle */
        double position(size_t i) const;

        /** Whether all values of a candle are finite */
        bool is_drawn(size_t i) const;

        /** Width of the bodies in the x axis */
        double absolute_width() const;

        /** Data of the bodies that rise or fall, one line for each candle */
        std::string body_data(bool rising) const;

        /** Data of the wicks, one line for each candle */
        std::string wick_data() const;

        /** Set the x limits of a new plot */
        void set_limits();

        std::vector<double> x_{};
        std::vector<double> open_{};
        std::vector<double> high_{};
        std::vector<double> low_{};
        std::vector<double> close_{};

        color_array rising_color_{0.f, 0.165f, 0.616f, 0.361f};
        color_array falling_color_{0.f, 0.82f, 0.286f, 0.357f};
        color_array edge_color_{0.f, 0.f, 0.f, 0.f};
        float body_width_{0.64f};
        float line_width_{1.f};
        bool visible_{true};
    };
} // namespace matplot

#endif // MATPLOTPLUSPLUS_CANDLESTICKS_H
