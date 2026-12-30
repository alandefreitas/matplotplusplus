# Benchmarks

You have two versions of an algorithm, here insertion sort and merge sort. Which one is faster, and from which size on?

This is the figure that answers it:

![The time of one sort against the number of values for both sorts on log axes, and below it the ratio of the two times, which crosses one between 160 and 192 values](../img/benchmarks/benchmarks.svg)

Insertion sort is faster for small arrays and merge sort for large ones. The winner changes between 160 and 224 values, and where exactly depends on the run.

The numbers in the figure come from one run on one computer, an Apple M4 Max with Apple clang 21 and `-O2`. Your computer, compiler and data give other numbers, and may give another crossover.

## What Do You Measure?

The two versions sort the same values, with the same compiler settings.

??? note "The two sorts"

    ```cpp
    --8<-- "tests/documentation/scenarios/benchmarks.cpp:algorithms"
    ```

??? note "How the program measures"

    One run times many sorts in a row, so that it is much longer than the step of the clock. Each sort gets other values. The two versions take turns, and the first run does not count. A benchmark library does this and more for you.

    ```cpp
    --8<-- "tests/documentation/scenarios/benchmarks.cpp:measure"
    ```

Run the program with any argument to measure on your computer. The page keeps the numbers of one run in the program, 11 runs of each version for each size, so the pictures stay the same:

??? note "The measured times"

    ```cpp
    --8<-- "tests/documentation/scenarios/benchmarks.cpp:data"
    ```

## How Does the Time Grow?

Both the size and the time cover a wide range, so use two log axes. There, a time that grows with a power of the size is a straight line, and a higher power is a steeper line:

![Time of one sort against size: insertion sort starts lower and rises faster than merge sort](../img/benchmarks/benchmarks-time.svg)

Each dot is one run, and the lines go through the median of each size. Insertion sort does work proportional to the square of the size: from 2048 to 4096 values, its time grows 3.9 times. Merge sort does work proportional to the size times its logarithm: its time grows 2.1 times.

```cpp
--8<-- "tests/documentation/scenarios/benchmarks.cpp:time"
```

## From Which Size Is Merge Sort Faster?

The crossing is hard to read between two lines that are close. The ratio of the two times shows it better:

![The time of insertion sort divided by the time of merge sort, crossing one between 160 and 192 values](../img/benchmarks/benchmarks-ratio.svg)

At 4 values, insertion sort takes 0.44 of the time of merge sort. At 4096 values, it takes 9.8 times as long. The median ratio passes 1 between 160 and 192 values in this run.

```cpp
--8<-- "tests/documentation/scenarios/benchmarks.cpp:ratio"
```

## Is the Difference Real?

A time changes from one run to the next, so compare the spread of the runs before you pick a winner. A box plot shows it for one size:

![Box plots of the runs of both sorts at 128, 192 and 256 values, apart at 128 and 256 and overlapping at 192](../img/benchmarks/benchmarks-spread.svg)

At 128 values, the slowest run of insertion sort is faster than the fastest run of merge sort. At 256 values, it is the other way around. In between, the runs overlap. Each panel has its own scale.

One run of the program is not the last word there. These are the medians at 192 values, in µs, of the run in the figures and of five more runs on the same computer:

| Run | 1 (plotted) | 2 | 3 | 4 | 5 | 6 |
|---|---|---|---|---|---|---|
| Insertion sort | 4.01 | 3.74 | 3.73 | 3.72 | 3.75 | 3.73 |
| Merge sort | 3.76 | 3.83 | 3.82 | 3.77 | 3.81 | 3.76 |

Merge sort wins the first run, and insertion sort the other five. In all six, insertion sort wins at 160 values and merge sort at 224.

```cpp
--8<-- "tests/documentation/scenarios/benchmarks.cpp:spread"
```

So the answer is a range, from 160 to 224 values. In practice, you would use both, with a merge sort that hands the small pieces to insertion sort. Any size in that range is a good place to switch: the medians there differ by 13% at most.

## Put It in One Figure

??? note "The code of the figure"

    ```cpp
    --8<-- "tests/documentation/scenarios/benchmarks.cpp:figure"
    ```

```cpp
--8<-- "tests/documentation/scenarios/benchmarks.cpp:save"
```

The whole program is in [`benchmarks.cpp`](https://github.com/alandefreitas/matplotplusplus/blob/master/tests/documentation/scenarios/benchmarks.cpp), and its random numbers in [`random_numbers.h`](https://github.com/alandefreitas/matplotplusplus/blob/master/tests/documentation/scenarios/random_numbers.h).

## Next

- [Control Ticks and Grid](../axes-and-subplots/ticks-and-grid.md)
- [Arrange Subplots](../axes-and-subplots/subplots.md)
- [Save a Figure](../figures/save-a-figure.md), to put it in a README
- [Add a Legend](../appearance/legend.md)
- In the gallery: [log-log plots](../../gallery/line-plots/loglog-plot/index.md), [box plots](../../gallery/data-distribution/boxplot/index.md), [error bars](../../gallery/line-plots/error-bars/index.md), and [bar charts](../../gallery/discrete-data/bar-plot/index.md)
