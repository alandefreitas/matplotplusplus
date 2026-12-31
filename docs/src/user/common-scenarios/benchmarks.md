# Benchmarks

A benchmark can take hours, and its last sizes take the longest. With a plot that grows while the C++ program runs, you see early which version wins and whether the measurements are stable, long before the last size.

The problem here is a choice between two sorting algorithms:

* **Program**: [`examples/scenarios/benchmarks.cpp`](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/scenarios/benchmarks.cpp)
* **Versions**: insertion sort and merge sort
* **Sizes**: 28 sizes from 4 to 2048 values
* **Repetitions**: 3 runs of each version for each size

## Live Plot

![The times of insertion sort and merge sort grow size by size on log axes, and below them the ratio of the two times rises and crosses one, with thin lines for its lowest and highest run](../img/benchmarks/benchmarks.gif)

## Measurement Loop

```cpp
--8<-- "examples/scenarios/benchmarks.cpp:loop"
```

* **One call for the plot**: after all the runs of a size, so the figure changes between measurements
* **Fair order**: the two versions take turns to go first
* **Early stop**: Ctrl+C in the terminal ends the program

## Figure Update

```cpp
--8<-- "examples/scenarios/benchmarks.cpp:update"
```

* **One drawing per size**: a [quiet figure](../figures/drawing-modes.md) changes only at `draw()`
* **Medians**: each size adds one point to each line
* **Pause**: in a window, the program waits for gnuplot to draw before it measures again
* **Window**: it may flicker or take the focus at each update

??? note "Figure setup"

    ```cpp
    --8<-- "examples/scenarios/benchmarks.cpp:figure"
    ```

??? note "The two sorts"

    ```cpp
    --8<-- "examples/scenarios/benchmarks.cpp:algorithms"
    ```

??? note "Time of one sort"

    ```cpp
    --8<-- "examples/scenarios/benchmarks.cpp:measure"
    ```

## Curve Findings

* **Small arrays**: the line of insertion sort is below the one of merge sort, and the ratio is under 1
* **Large arrays**: the line of insertion sort is steeper, because its time grows with the square of the size
* **Crossover**: the ratio passes 1 at a size that depends on the computer, so measure it on yours
* **Stability**: thin gray lines mark the lowest and highest ratio of the runs, and where they leave the black line, one run is not enough
* **Best of both**: a merge sort can hand its small pieces to insertion sort

## Next

- [Drawing Modes](../figures/drawing-modes.md), for quiet and reactive figures
- [Ticks and Grid](../subplots/ticks-and-grid.md), for log axes
- [Plot Updates](../data/plot-updates.md), for new data in an existing plot
