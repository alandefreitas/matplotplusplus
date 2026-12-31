# Scientific Research

A study that computes or repeats for hours gives its answer at the end, unless you look on the way. With plots that grow while the C++ program runs, you watch the uncertainty of a measured difference shrink run by run, and check the order of a numerical method before the finest grid is done.

The page has two studies, both on made-up problems:

* **Repeated runs**: the yield of a reaction with two catalysts and with none
* **Convergence study**: the error of a solver on finer and finer grids

## Repeated Runs

A measured value changes from run to run, so a paper reports the mean of many runs with its 95% confidence interval. The program repeats a made-up experiment 64 times for each condition.

* **Program**: [`examples/scenarios/scientific_statistics.cpp`](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/scenarios/scientific_statistics.cpp)
* **Conditions**: no catalyst, catalyst A, and catalyst B, with true mean yields of 62%, 70% and 73%, and a deviation of 6 points
* **Question**: a difference between the two catalysts, the one comparison planned before the runs
* **Intervals**: Student's t for each mean, and Welch's for the difference

### Interval Plot

![Points of each run pile up in three columns while the interval of each mean gets shorter, and below, the interval of the difference between the two catalysts narrows until it stays above zero](../img/scientific-research/statistics.gif)

### Run Loop

```cpp
--8<-- "examples/scenarios/scientific_statistics.cpp:loop"
```

* **One call for the plot**: after each run of the three conditions, from the fifth on
* **Your experiment**: replace `run_experiment` with a run of your experiment or simulation
* **Early stop**: Ctrl+C in the terminal ends the program

### Interval Update

```cpp
--8<-- "examples/scenarios/scientific_statistics.cpp:update"
```

* **One drawing per update**: a [quiet figure](../figures/drawing-modes.md) changes only at `draw()`
* **Pace**: the sleeps slow down these small programs, and a large solver or a real experiment needs none
* **Window**: it may flicker or take the focus at each update

??? note "Figure setup"

    ```cpp
    --8<-- "examples/scenarios/scientific_statistics.cpp:figure"
    ```

??? note "Confidence intervals"

    ```cpp
    --8<-- "examples/scenarios/scientific_statistics.cpp:interval"
    ```

??? note "Made-up experiment"

    ```cpp
    --8<-- "examples/scenarios/scientific_statistics.cpp:experiment"
    ```

### Interval Findings

| Runs of each | B minus A | 95% interval |
|---|---|---|
| 5 | 3.9 | -5.3 to 13.1 |
| 17 | 4.0 | 0.04 to 8.0 |
| 20 | 3.3 | -0.3 to 6.8 |
| 64 | 2.9 | 0.8 to 5.1 |

* **Narrower means**: with 5 runs, each mean is known within 6 to 9 points, and with 64 runs within about 1.5
* **Unclear, then clear**: the interval of the difference holds zero at first, leaves it at run 17, takes it back at run 20, goes in and out again, and stays above zero from run 44 on
* **Common case**: the random numbers were chosen to show this, and about 6 in 10 such experiments also leave zero and take it back
* **Peeking**: with no difference at all, a look after every run from 5 to 64 finds one in about 28% of the experiments, and a single look at run 64 in 5%, so stopping at run 17, the first time zero is outside, is not safe
* **Runs set before**: choose their number, or a sequential rule, before the first run, and here 64 runs find a difference of 3 points about 4 times in 5
* **Overlap**: the intervals of the two catalysts still overlap a little at run 64, while the interval of their difference is above zero, so judge a difference by its own interval

## Convergence Study

The problem is the steady temperature of a square plate. Each finer grid costs much more than the one before it.

* **Program**: [`examples/scenarios/scientific_research.cpp`](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/scenarios/scientific_research.cpp)
* **Method**: finite differences, solved by successive over-relaxation until no point moves by 1e-8 in a sweep
* **Grids**: h = 1/16, 1/32, 1/64 and 1/128
* **Expectation**: a method of order 2, so half the spacing gives a quarter of the error

### Error Plot

![The error of each grid falls sweep by sweep and ends flat, each grid four times lower than the one before, and below, one dot per finished grid lands on the line of order 2](../img/scientific-research/convergence.gif)

### Convergence Loop

```cpp
--8<-- "examples/scenarios/scientific_research.cpp:loop"
```

* **One call for the plot**: each 10 sweeps, and when a grid is done
* **Your solver**: replace `plate` with your own, with one sweep or step at a time
* **Exact solution**: the error needs one, so test your solver on a problem that has it, or compare each grid with the next finer one

### Solver Update

```cpp
--8<-- "examples/scenarios/scientific_research.cpp:update"
```

* **New data**: `x_data` and `y_data` give the line of the grid its new points

??? note "Figure setup"

    ```cpp
    --8<-- "examples/scenarios/scientific_research.cpp:figure"
    ```

??? note "Plate solver"

    ```cpp
    --8<-- "examples/scenarios/scientific_research.cpp:solver"
    ```

### Convergence Findings

| Grid | Error left (degrees) | Sweeps until flat |
|---|---|---|
| h = 1/16 | 0.111 | 35 |
| h = 1/32 | 0.0278 | 77 |
| h = 1/64 | 0.0070 | 171 |
| h = 1/128 | 0.0017 | 370 |

"Flat" here means within 1% of the error left.

* **Order 2**: each error left is a quarter of the one before, and the dots fall on the dashed line
* **Dip**: each line drops under its flat part and comes back up, so a solver stopped there would report an error that is too low

## Next

- [Logarithmic Scales](../subplots/logarithmic-scales.md), for errors that span many powers of ten
- [Figure Files](../figures/figure-files.md), to put the last figure in a paper
- [Legends](../appearance/legends.md)
