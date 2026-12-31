# Finance

A mix of funds that was the best in the past can disappoint later. With plots that move while the C++ program works, you watch the search of the best mixes until it settles, and then see how much of their return is left in later years.

The problem here is the choice of a mix of bonds, property, stocks and tech, on made-up data. Nothing on this page is investment advice.

* **Programs**: [`examples/scenarios/finance_front.cpp`](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/scenarios/finance_front.cpp) searches the mixes, [`examples/scenarios/finance.cpp`](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/scenarios/finance.cpp) tests the choice, and both use [`portfolios.h`](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/scenarios/portfolios.h)
* **Mix**: no part is below zero, and the parts add up to 100%
* **Best ratio**: return divided by volatility, the Sharpe ratio when cash pays no interest
* **Volatility**: the deviation of the monthly returns, per year, the risk on this page
* **Return**: 12 times the average month, for a mix rebalanced each month with no fees

## Pareto Front

The Pareto front, or efficient frontier, has the mixes that no other one beats: more return is only possible with more volatility. Here the program searches it with 30000 random mixes, over five years of made-up returns.

For these rules a quadratic solver finds the front at once. A search like this one is for rules that such a solver cannot take, such as a fixed fee for each fund or a limit on the number of funds.

### Front Plot

![A cloud of random mixes grows, the front above it moves up and then settles, and the panel below shows bonds giving way to property and then property to tech along the front](../img/finance/front.gif)

### Search Loop

```cpp
--8<-- "examples/scenarios/finance_front.cpp:loop"
```

* **One call for the plot**: more portfolios between updates as they go by
* **Your data**: replace `made_up_returns` with your monthly returns
* **Early stop**: Ctrl+C in the terminal ends the program

### Front Update

```cpp
--8<-- "examples/scenarios/finance_front.cpp:update"
```

* **One drawing per update**: a [quiet figure](../figures/drawing-modes.md) changes only at `draw()`
* **New data**: `x_data` and `y_data` give each line, dot and area its new points
* **Pace**: the sleeps slow down these small programs, and a slow search or test needs none
* **Window**: it may flicker or take the focus at each update

??? note "Figure setup"

    ```cpp
    --8<-- "examples/scenarios/finance_front.cpp:figure"
    ```

??? note "Front search"

    ```cpp
    --8<-- "examples/scenarios/finance_front.cpp:front"
    ```

??? note "Made-up returns"

    ```cpp
    --8<-- "examples/scenarios/portfolios.h:returns"
    ```

??? note "Portfolios"

    ```cpp
    --8<-- "examples/scenarios/portfolios.h:portfolio"
    ```

### Front Findings

| Portfolios tried | Front under its final place, at most | Best ratio of return to volatility |
|---|---|---|
| 91 | 2.0 points | 1.44 |
| 929 | 0.6 points | 1.47 |
| 9763 | 0.4 points | 1.49 |
| 30000 | 0 | 1.50 |

The final place is the one after 30000 portfolios, known only at the end. The gap counts only the volatilities that the front already reaches.

* **Settled**: after about 10000 portfolios the front hardly moves, so a longer search gains little
* **Parts**: from left to right, bonds give way to property up to a volatility of about 10%, then property gives way to tech, and stocks all but disappear

## Out-of-Sample Test

The rule under test picks the diamond of the front, the mix with the best ratio, among all mixes in steps of 5%:

* **Test**: the mix is chosen with years 1 to 5 and held for years 6 to 10
* **Histories**: 500 of ten years each, made up by the program

### Test Plot

![Each tested history adds a dot, most of them under the line of equal returns, and below, the average return of years 1 to 5 stays above the average of years 6 to 10](../img/finance/finance.gif)

### Test Loop

```cpp
--8<-- "examples/scenarios/finance.cpp:loop"
```

* **One call for the plot**: after each 10 histories
* **Your data**: replace `made_up_returns` with your own histories, such as resamples of your monthly returns

### Test Update

```cpp
--8<-- "examples/scenarios/finance.cpp:update"
```

??? note "Figure setup"

    ```cpp
    --8<-- "examples/scenarios/finance.cpp:figure"
    ```

??? note "Rule"

    ```cpp
    --8<-- "examples/scenarios/finance.cpp:rule"
    ```

### Test Findings

| Histories | Average, years 1 to 5 | Average, years 6 to 10 | Dots below the line |
|---|---|---|---|
| 10 | 6.4% | 7.1% | 6 |
| 50 | 6.9% | 4.0% | 36 |
| 500 | 7.1% | 4.7% | 352 |

* **Too few tests**: after 10 histories, the mix seems to do even better later
* **Early answer**: from 20 histories on, the orange line stays more than 2 points above the blue one
* **Large promises**: most dots on the right are far below the line, and of the 43 histories above 12% in years 1 to 5, 35 returned less later
* **No sure thing**: 148 dots are on or above the line, so one good history says little about the rule

## Next

- [Drawing Modes](../figures/drawing-modes.md), for quiet and reactive figures
- [Plot Updates](../data/plot-updates.md), for new data in an existing plot
- [Legends](../appearance/legends.md)
