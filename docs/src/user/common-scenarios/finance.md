# Finance

You have a few assets and you want to split your money between them. Which mixes give the most return for each level of risk?

The funds and their returns here are made up, and nothing on this page is advice to invest. This is the figure that answers the question, for ten years of monthly returns of four funds:

![Return against volatility of random portfolios of four funds, with the Pareto front on top, and below it the part of each fund in the portfolios of the front](../img/finance/finance.svg)

Each point is a portfolio, which is a way to split the money. The black line is the Pareto front, also called the efficient frontier: for these portfolios, you only get more return by taking more volatility. The panel below shows what to hold at each point of the front.

## What Did Each Fund Do?

Start with the value of 100 put in each fund:

![Value over ten years of 100 put in each of the four funds](../img/finance/finance-growth.svg)

Tech ends highest, at 317, and falls the hardest on the way. Property ends at 261, Stocks at 251, and Bonds at 131.

??? note "The code of the growth"

    ```cpp
    --8<-- "tests/documentation/scenarios/finance.cpp:growth"
    ```

??? note "The data"

    The program makes the returns with a small random number generator with a fixed seed, so you get the same ten years with any compiler. Your program would read your prices instead, divide each price by the one of the month before, and subtract 1.

    ```cpp
    --8<-- "tests/documentation/scenarios/finance.cpp:data"
    ```

## How Much Does Each Fund Swing?

The monthly returns of the calmest and of the wildest fund, on the same scale:

![Monthly returns of Bonds, all close to zero, and of Tech, far above and below it](../img/finance/finance-swings.svg)

Bonds never moves more than 6% in a month. Tech goes from -18% to 24%.

??? note "The code of the two panels"

    ```cpp
    --8<-- "tests/documentation/scenarios/finance.cpp:swings"
    ```

Two numbers sum up each fund:

- The return per year is the mean of the monthly returns, times 12.
- The volatility per year is their standard deviation, times √12. It measures how much the returns swing, and it is the risk on this page.

| Fund | Return | Volatility |
|---|---|---|
| Bonds | 2.9% | 5.4% |
| Property | 10.3% | 11.4% |
| Stocks | 10.7% | 17.1% |
| Tech | 15.0% | 26.3% |

This return is an average. The value of your money grows more slowly when the returns swing: Tech averages 15.0% a year, but 100 growing to 317 in ten years is 12.2% a year.

## Which Mixes Are Worth It?

A portfolio is the part of the money in each fund. Here the parts stay the same every month, so you move money between the funds to keep them, with no fees, and no part is below zero. The return of a portfolio is the average of the returns of its funds, weighted by the parts. Its volatility is never more than that average, and usually less, because the funds do not all fall in the same months. This is diversification.

??? note "The return and volatility of a portfolio"

    ```cpp
    --8<-- "tests/documentation/scenarios/finance.cpp:measure"
    ```

Try many portfolios, and draw each as a point:

![Random portfolios as gray points, the Pareto front above them, the four funds, the least volatile portfolio and the best ratio](../img/finance/finance-front.svg)

One portfolio beats another when it has at least as much return and no more volatility, and is better in one of the two. The front has the portfolios that no other one beats:

```cpp
--8<-- "tests/documentation/scenarios/finance.cpp:pareto"
```

The front is what you choose from. Which point of it is right depends on how much volatility you accept. Two points stand out:

| | Least volatile | Best ratio |
|---|---|---|
| Return | 3.9% | 6.7% |
| Volatility | 5.0% | 6.5% |
| Bonds | 87% | 54% |
| Property | 5% | 36% |
| Stocks | 6% | 3% |
| Tech | 2% | 7% |

- The least volatile portfolio beats Bonds alone: it has less volatility and more return.
- The best ratio is the most return for each unit of volatility. This is the Sharpe ratio when cash pays no interest.
- A portfolio with a quarter of the money in each fund returns 9.7% with a volatility of 11.8%. It is not on the front, which returns 11.0% with the same volatility.

??? note "How the program tries the portfolios"

    It takes each fund alone and random mixes of the four. A mix of two portfolios of the front is often good too, so it adds such mixes three times.

    ```cpp
    --8<-- "tests/documentation/scenarios/finance.cpp:portfolios"
    ```

    ```cpp
    --8<-- "tests/documentation/scenarios/finance.cpp:mixes"
    ```

Then plot the portfolios, the front on top of them, and the points you care about:

```cpp
--8<-- "tests/documentation/scenarios/finance.cpp:front"
```

??? note "The helpers of the plots"

    `in_percent` gives the two vectors of a plot, `mark` draws one marker with its name, and `thin` keeps one portfolio for each 0.1% of volatility.

    ```cpp
    --8<-- "tests/documentation/scenarios/finance.cpp:helpers"
    ```

    ```cpp
    --8<-- "tests/documentation/scenarios/finance.cpp:drawing"
    ```

## What Is in the Portfolios of the Front?

Stack the parts of the funds along the front, from the calmest to the most volatile:

![Stacked areas of the parts of the four funds along the front](../img/finance/finance-weights.svg)

From left to right, Bonds give way to Property, up to a volatility of about 12%. Past that point Property gives way to Tech. Stocks has a small part at most, because Property returned almost as much with much less volatility. The small teeth come from the random search.

```cpp
--8<-- "tests/documentation/scenarios/finance.cpp:weights"
```

## Would the Front Have Worked?

The front above knows all ten years. In practice you only know the past. So compute the front with the first five years, and see what the same portfolios did in the next five:

![The front of the first five years, and far below it the return and volatility of the same portfolios in the next five years](../img/finance/finance-later.svg)

The best ratio of years 1 to 5 returned 8.7% a year with a volatility of 7.4%. In years 6 to 10, the same mix returned 5.6% with a volatility of 7.1%. At the right end, the front showed 23%, and the same mix, all in Tech, then returned 7%.

This is not bad luck in this one history. The program repeats the test with 1000 other histories of the same funds. On average, the best ratio showed 7.2% and then returned 4.6%, while its volatility went from 7.0% to 7.2%. The return was lower in 725 of the 1000.

!!! warning "Past returns are a weak guide"

    The front picks the funds that happened to do well, so it tends to promise too much. In this test, volatility holds up much better than return. Treat the front as a picture of the past, not as a forecast.

??? note "The code of this comparison"

    ```cpp
    --8<-- "tests/documentation/scenarios/finance.cpp:later"
    ```

## Put It in One Figure

To show the choice to someone else, put the front above what it holds, with the same axis of volatility, and save the figure:

??? note "The code of the figure"

    ```cpp
    --8<-- "tests/documentation/scenarios/finance.cpp:figure"
    ```

```cpp
--8<-- "tests/documentation/scenarios/finance.cpp:save"
```

The whole program is in [`finance.cpp`](https://github.com/alandefreitas/matplotplusplus/blob/master/tests/documentation/scenarios/finance.cpp), and its random numbers in [`random_numbers.h`](https://github.com/alandefreitas/matplotplusplus/blob/master/tests/documentation/scenarios/random_numbers.h).

## Next

- [Put Several Plots on the Same Axes](../axes-and-subplots/several-plots.md), with `hold`
- [Arrange Subplots](../axes-and-subplots/subplots.md)
- [Add a Legend](../appearance/legend.md)
- [Set the Limits and Aspect](../axes-and-subplots/limits.md)
- In the gallery: [scatter plots](../../gallery/data-distribution/scatter-plot/index.md), [filled areas](../../gallery/line-plots/area/index.md), and [bar charts](../../gallery/discrete-data/bar-plot/index.md)
