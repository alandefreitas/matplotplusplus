# Robotics

Your robot has a position sensor, such as a satellite receiver, and its readings are noisy. You run a Kalman filter on them. Is the estimate of the filter better than the readings themselves, and can you trust it?

This is the figure that answers it:

![Path of a robot on a figure eight, with its measurements and the estimate of the filter, and below them the errors of the estimate in x and in y, each inside its band](../img/robotics/robotics.svg)

The estimate stays much closer to the true path than the measurements, and its errors stay inside the band that the filter expects almost all the time.

## Where Did the Robot Go?

In a test you know the true path, so you can compare. Here the robot drives a figure eight, 20 m wide and 10 m tall, for two minutes. The sensor gives a position every 0.5 s, with a noise of 0.8 m in each direction.

![The true path of the robot and the noisy measurements around it](../img/robotics/robotics-measurements.svg)

The measurements follow the shape of the path, but many of them are more than a meter away from it.

```cpp
--8<-- "tests/documentation/scenarios/robotics.cpp:measurements"
```

These limits fit the size of these axes, 696 by 420 pixels, so 1 m is as long in x as in y and the path is not stretched. For axes of another size, change the limits.

## What Does the Filter Say?

The filter assumes that the robot keeps its velocity, and corrects this guess with each measurement. Its estimate is one more line on the same axes:

![The estimate of the filter follows the true path](../img/robotics/robotics-estimate.svg)

The estimate is a single path near the true one. In the turns at both ends it tends to run a little outside, because the filter expects the robot to go straight.

```cpp
--8<-- "tests/documentation/scenarios/robotics.cpp:estimate"
```

??? note "The robot and the filter"

    The simulated sensor uses a small random number generator with a fixed seed, so you get the same pictures with any compiler.

    ```cpp
    --8<-- "tests/documentation/scenarios/random_numbers.h:generator"
    ```

    ```cpp
    --8<-- "tests/documentation/scenarios/robotics.cpp:data"
    ```

## Is the Estimate Better?

A path can look good and still be wrong at some moments. The distance to the true position shows each moment:

![Distance to the true position over time, for the measurements and for the estimate](../img/robotics/robotics-error.svg)

Most measurements are between 0.5 m and 2 m away, and some are almost 3 m away. The estimate is rarely more than 1 m away. Its root mean square distance is 0.51 m, against 1.12 m for the measurements, so the filter removes more than half of the error.

```cpp
--8<-- "tests/documentation/scenarios/robotics.cpp:error"
```

## Can You Trust the Filter?

The filter also says how uncertain it is. If its model is right, about 95% of the errors stay between minus two and plus two of its standard deviations. Check both x and y.

![Errors in x and in y over time, each inside the band of two standard deviations of the filter](../img/robotics/robotics-band.svg)

The band is the same in x and in y. It is wide at the start, when the filter knows little, and narrows in about 10 s. In this run, 240 of the 241 errors in x (99.6%) and 233 in y (97%) are inside it. The 95% is an average, so one run can be above or below it, and these numbers give no sign that the filter is too sure of itself. With half the deviation of the acceleration, 0.06 m/s² instead of 0.12, only 209 errors in y (87%) would be inside: the filter would trust itself too much.

```cpp
--8<-- "tests/documentation/scenarios/robotics.cpp:band"
```

## Put Them in One Figure

To show the result to someone else, put the path above and the two errors below, and save the figure:

```cpp
--8<-- "tests/documentation/scenarios/robotics.cpp:figure"
```

```cpp
--8<-- "tests/documentation/scenarios/robotics.cpp:save"
```

The whole program is in [`robotics.cpp`](https://github.com/alandefreitas/matplotplusplus/blob/master/tests/documentation/scenarios/robotics.cpp), and its random numbers in [`random_numbers.h`](https://github.com/alandefreitas/matplotplusplus/blob/master/tests/documentation/scenarios/random_numbers.h).

## Next

- [Put Several Plots on the Same Axes](../axes-and-subplots/several-plots.md), with `hold`
- [Arrange Subplots](../axes-and-subplots/subplots.md), to place axes where you want them
- [Set the Limits and Aspect](../axes-and-subplots/limits.md) of your axes
- [Add a Legend](../appearance/legend.md)
- In the gallery: [filled areas](../../gallery/line-plots/area/index.md), [error bars](../../gallery/line-plots/error-bars/index.md), and [3D lines](../../gallery/line-plots/line-plot-3d/index.md) for a path in space
