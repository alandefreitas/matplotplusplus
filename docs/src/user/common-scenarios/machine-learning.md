# Machine Learning

You train a small classifier in C++. The program prints a loss, and the loss goes down. Is the network learning, and what did it learn?

This is the figure that answers it, for a network that separates two half moons of points:

![The loss on the training and on the validation samples over the epochs, and below it the region of each class after 60 and after 5000 epochs](../img/machine-learning/machine-learning.svg)

The training loss keeps going down. The validation loss goes down only until epoch 60, and then it rises: from there on, the network learns the noise of its 80 training samples.

## Is It Learning?

The loss tells how wrong the probabilities of the network are. Here it is the mean cross-entropy, which is 0 for sure and right answers, and 0.69 for a coin toss. Compute it after each epoch, which here is one step of gradient descent on all the training samples. Compute it also on validation samples, which the network never trains on.

![The training loss falls to 0.01, and the validation loss has its lowest point at epoch 60 and then rises](../img/machine-learning/machine-learning-loss.svg)

Both axes are logarithmic, so you see the first epochs as well as the last ones. The two losses fall together at first. The validation loss is the lowest, 0.22, at epoch 60. At epoch 5000 the training loss is 0.01, but the validation loss is 0.79, worse than a coin toss: the network is often sure and wrong.

```cpp
--8<-- "tests/documentation/scenarios/machine_learning.cpp:loss"
```

??? note "The data and the network"

    The program makes the two moons with a small random number generator with a fixed seed, so you get the same samples with any compiler. The network has one hidden layer of 32 units. Your program would use your data and your library.

    ```cpp
    --8<-- "tests/documentation/scenarios/machine_learning.cpp:data"
    ```

    ```cpp
    --8<-- "tests/documentation/scenarios/machine_learning.cpp:network"
    ```

    ```cpp
    --8<-- "tests/documentation/scenarios/machine_learning.cpp:training"
    ```

## What Did It Learn?

The inputs are two numbers, so you can draw the decision regions: ask the network about each point of a grid, and fill where it answers class 1.

![Decision regions with the training samples: a smooth border after 60 epochs, and a border with islands around single samples after 5000](../img/machine-learning/machine-learning-regions.svg)

After 60 epochs, the border follows the shape of the moons, and a few training samples are on the wrong side. After 5000 epochs, every training sample is on the right side. To get there, the network drew islands around single samples.

```cpp
--8<-- "tests/documentation/scenarios/machine_learning.cpp:regions"
```

## Which Network Do You Keep?

Draw the same two regions with the 400 validation samples:

![The same decision regions with the validation samples, which do not follow the islands of the later network](../img/machine-learning/machine-learning-validation.svg)

The islands are not in the data: the validation samples around them are mostly of the other class.

| Network | Right on the training samples | Right on the validation samples |
|---|---|---|
| After 60 epochs | 93.75% | 91% |
| After 5000 epochs | 100% | 86.25% |

Keep the network of the lowest validation loss. You do not have to train for 5000 epochs to find it: with early stopping, the training ends when the validation loss has not improved for a while, here 500 epochs, and so after epoch 560.

```cpp
--8<-- "tests/documentation/scenarios/machine_learning.cpp:stopping"
```

This is not one unlucky data set. Run the program with any argument to repeat the training with 30 data sets. In all 30, the validation loss ends at more than twice its lowest value, and stopping early keeps the same network. In 28 of them, the later network is right less often on the validation samples.

!!! note "The validation samples are not a test"

    You used them to pick the epoch, so their 91% is a little optimistic. For a number to report, keep a third set of samples that you use only at the end.

## Put It in One Figure

```cpp
--8<-- "tests/documentation/scenarios/machine_learning.cpp:figure"
```

```cpp
--8<-- "tests/documentation/scenarios/machine_learning.cpp:save"
```

The whole program is in [`machine_learning.cpp`](https://github.com/alandefreitas/matplotplusplus/blob/master/tests/documentation/scenarios/machine_learning.cpp), and its random numbers in [`random_numbers.h`](https://github.com/alandefreitas/matplotplusplus/blob/master/tests/documentation/scenarios/random_numbers.h).

## Next

- [Control Ticks and Grid](../axes-and-subplots/ticks-and-grid.md) of your log axes
- [Use Colormaps and Color Bars](../appearance/colormaps.md), for the colors of the regions
- [Arrange Subplots](../axes-and-subplots/subplots.md)
- [Add a Legend](../appearance/legend.md)
- In the gallery: [log-log plots](../../gallery/line-plots/loglog-plot/index.md), [filled contours](../../gallery/contour-plots/filled-contour/index.md), and [scatter plots](../../gallery/data-distribution/scatter-plot/index.md)
