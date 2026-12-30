# Data Analysis

You got a table with the rent, the area, and the neighborhood of 240 apartments, and you want to model the rent. Before you fit anything, you look at the data: how are the values spread, how do the groups differ, and how do the variables move together?

The data here is made up, but the trap in it is real. This is what you find:

![A histogram of the rents, box plots of the rent in each neighborhood, and rent against area with one line for each neighborhood and one for all of them](../img/data-analysis/overview.svg)

In each neighborhood, a larger apartment costs more. All together, it seems to cost less. A single model of rent against area would tell you the wrong thing.

## How Are the Rents Spread?

Start with one column. A histogram counts the apartments in each range of rent:

![Histogram of the rent of all the apartments](../img/data-analysis/rent-distribution.svg)

The rents go from 503 to 1962 per month, mostly between 800 and 1400, with a second small hill near 1500. A histogram with more than one hill often means that there are groups in the data.

```cpp
--8<-- "tests/documentation/scenarios/data_analysis.cpp:distribution"
```

??? note "The data"

    The program makes the table with a small random number generator with a fixed seed, so you get the same data with any compiler. Your program would read your table instead.

    ```cpp
    --8<-- "tests/documentation/scenarios/random_numbers.h:generator"
    ```

    ```cpp
    --8<-- "tests/documentation/scenarios/data_analysis.cpp:data"
    ```

## Do the Neighborhoods Differ?

A box plot draws the middle value and the spread of each group side by side:

![Box plots of the rent and of the area in each neighborhood](../img/data-analysis/rent-groups.svg)

They differ, in opposite directions. The center has the highest rents, 1480 on average, and the smallest apartments, 45 m². The suburbs have the lowest rents, 965, and the largest apartments, 95 m².

```cpp
--8<-- "tests/documentation/scenarios/data_analysis.cpp:groups"
```

## How Do the Variables Move Together?

With `plotmatrix`, you see every pair of columns at once. The diagonal has the histogram of each column:

![Scatter plots of area, distance to the center, and rent against each other](../img/data-analysis/rent-pairs.svg)

Look at rent against area, at the bottom left. It is not one cloud but three stripes, and each stripe goes up.

```cpp
--8<-- "tests/documentation/scenarios/data_analysis.cpp:pairs"
```

## Is One Model Enough?

Color the points by neighborhood, and fit a straight line to each group and to all the points:

![Rent against area, colored by neighborhood, with a line for each group and a dashed line for all](../img/data-analysis/rent-relation.svg)

The line of all the points goes down, by 3.6 per square meter. The line of each neighborhood goes up: 21.6 in the center, 13.6 in midtown, and 10.0 in the suburbs. This reversal is called Simpson's paradox. Your model needs the neighborhood.

```cpp
--8<-- "tests/documentation/scenarios/data_analysis.cpp:relation"
```

## Put the Findings in One Figure

The histogram, the box plot, and the lines make a report on one page:

```cpp
--8<-- "tests/documentation/scenarios/data_analysis.cpp:figure"
```

```cpp
--8<-- "tests/documentation/scenarios/data_analysis.cpp:save"
```

The whole program is in [`data_analysis.cpp`](https://github.com/alandefreitas/matplotplusplus/blob/master/tests/documentation/scenarios/data_analysis.cpp), and its random numbers in [`random_numbers.h`](https://github.com/alandefreitas/matplotplusplus/blob/master/tests/documentation/scenarios/random_numbers.h).

## Next

- [Pass Data to Plot Functions](../data-and-plots/pass-data.md), with the containers of your program
- [Arrange Subplots](../axes-and-subplots/subplots.md)
- [Add a Legend](../appearance/legend.md)
- In the gallery: [histograms](../../gallery/data-distribution/histogram/index.md), [box plots](../../gallery/data-distribution/boxplot/index.md), [plot matrices](../../gallery/data-distribution/plot-matrix/index.md), [heatmaps](../../gallery/data-distribution/heatmap/index.md), and [parallel coordinates](../../gallery/data-distribution/parallel-coordinates/index.md)
