# Machine Learning

A falling training loss can hide a model that has started to memorize its samples. With the validation loss and the decision border on the screen while the C++ program trains, you see overfitting begin, and you can stop there instead of waiting for the last epoch.

The problem here is a classifier for two classes of points:

* **Program**: [`examples/scenarios/machine_learning.cpp`](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/scenarios/machine_learning.cpp)
* **Data**: two half moons of points with noise, made up by the program, 80 to train and 400 to validate
* **Model**: a network with one hidden layer of 32 units, trained for 3000 epochs
* **Kept network**: the one with the lowest validation loss so far

## Live Plot

![The training loss keeps falling while the validation loss turns up after the dashed line, and the border of the network now grows loops around a few samples that the kept border does not have](../img/machine-learning/machine-learning.gif)

## Training Loop

```cpp
--8<-- "examples/scenarios/machine_learning.cpp:loop"
```

* **One call for the plot**: often at the start, and rarely later, as the log axis needs
* **Your model**: replace `classifier` and `two_moons` with your own model and data
* **Early stop**: Ctrl+C in the terminal ends the program

## Figure Update

```cpp
--8<-- "examples/scenarios/machine_learning.cpp:update"
```

* **One drawing per update**: a [quiet figure](../figures/drawing-modes.md) changes only at `draw()`
* **New data**: `x_data` and `y_data` give the loss lines new points, and `z_data` gives each border new probabilities
* **Pace**: the sleep slows down this small network, and a large one needs none
* **Window**: it may flicker or take the focus at each update

??? note "Figure setup"

    ```cpp
    --8<-- "examples/scenarios/machine_learning.cpp:figure"
    ```

??? note "Border plot"

    ```cpp
    --8<-- "examples/scenarios/machine_learning.cpp:borders"

    --8<-- "examples/scenarios/machine_learning.cpp:samples"
    ```

??? note "Made-up samples"

    ```cpp
    --8<-- "examples/scenarios/machine_learning.cpp:data"
    ```

??? note "Network"

    ```cpp
    --8<-- "examples/scenarios/machine_learning.cpp:network"
    ```

## Training Findings

| Epoch | Training loss | Validation loss |
|---|---|---|
| 13 | 0.34 | 0.25 |
| 17 | 0.35 | 0.30 |
| 81 | 0.20 | 0.22 |
| 500 | 0.10 | 0.36 |
| 3000 | 0.04 | 0.82 |

* **False alarm**: the blue line also goes up between epochs 13 and 17, and comes down again, so wait for many epochs without a new low before you stop
* **Turn**: after epoch 81, the blue line never gets lower, and later it climbs steadily while the orange one keeps falling
* **Memorized samples**: the border of the latest network bends and closes loops around a few points, and the kept border stays smooth
* **Price**: the last network is right on 98.75% of the training samples and 86.5% of the validation samples, against 91.25% and 90.75% for the kept one
* **Not a test**: the validation samples chose the epoch, so report the quality of your model on samples that chose nothing

## Next

- [Logarithmic Scales](../subplots/logarithmic-scales.md), for early and late epochs on one axis
- [Subplot Grids](../subplots/subplot-grids.md)
- [Plot Updates](../data/plot-updates.md), for new data in an existing plot
