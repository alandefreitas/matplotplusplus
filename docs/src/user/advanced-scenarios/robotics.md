# Robotics

A Kalman filter that trusts its own model too much can look right for the first meters and then drift away. With its estimate and its error on the screen while the C++ program drives, or while it plays a log, you can stop a bad tuning long before the run ends.

The problem here is the tuning of a filter for a position sensor:

* **Program**: [`examples/scenarios/robotics.cpp`](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/scenarios/robotics.cpp)
* **Robot**: made up by the program, a figure eight of 20 m by 10 m in two minutes, with a position every 0.5 s and 0.8 m of noise
* **Tunings**: the careful filter allows for accelerations of 0.12 m/s², the too sure one for 0.01 m/s²
* **Check**: with a right model, about 95% of the errors stay within two of the deviations that the filter itself expects, the dashed lines

## Live Plot

![A robot drives a figure eight: the blue estimate stays near the true path, while the orange one runs wide of it and its error leaves the dashed lines again and again](../img/robotics/robotics.gif)

## Sensor Loop

```cpp
--8<-- "examples/scenarios/robotics.cpp:loop"
```

* **One call for the plot**: each 4 readings
* **Your source**: replace `simulated_robot` with your sensor, log or message queue
* **True path**: the error needs a reference, such as a simulation. Without one, plot each measurement minus its prediction, between two of its own deviations, the square root of `s` in the filter. A filter that is too sure leaves that band too
* **Early stop**: Ctrl+C in the terminal ends the program

## Figure Update

```cpp
--8<-- "examples/scenarios/robotics.cpp:update"
```

* **One drawing per update**: a [quiet figure](../figures/drawing-modes.md) changes only at `draw()`
* **New data**: `x_data` and `y_data` give each line its new points
* **Pace**: the sleep slows down these made-up readings, and a real sensor needs none
* **Window**: it may flicker or take the focus at each update

??? note "Figure setup"

    ```cpp
    --8<-- "examples/scenarios/robotics.cpp:figure"
    ```

??? note "Made-up robot"

    ```cpp
    --8<-- "examples/scenarios/robotics.cpp:sensor"
    ```

??? note "Kalman filter"

    ```cpp
    --8<-- "examples/scenarios/robotics.cpp:filter"
    ```

??? note "Error check"

    ```cpp
    --8<-- "examples/scenarios/robotics.cpp:check"
    ```

## Tuning Findings

| Error in y outside the dashed lines | Careful | Too sure |
|---|---|---|
| After 14 s | 1 of 29 | 3 of 29 |
| After 30 s | 1 of 61 | 35 of 61 |
| After 120 s | 8 of 241 | 196 of 241 |

* **Quiet start**: for the first 10 s or so, the two estimates are about equally close to the truth
* **Early warning**: from 14 s on, the orange error climbs above its dashed line, and the count of errors outside in its title keeps rising
* **Turns**: the too sure filter expects the robot to go straight, so it runs wide in each turn and its error swings to about 3 m
* **Worse than the sensor**: over the whole run, its root mean square distance to the truth is 2.3 m, the sensor alone has 1.1 m, and the careful filter 0.5 m
* **Healthy filter**: the blue error leaves its band a few times and comes back, and 8 of 241 is within the 5% that a right model allows

## Next

- [Multiple Plots](../subplots/multiple-plots.md), with `hold`
- [Free Placement](../subplots/free-placement.md), for a map with panels under it
- [Limits and Aspect Ratio](../subplots/limits-and-aspect-ratio.md), so that 1 m is as long in x as in y
- [Plot Updates](../data/plot-updates.md), for new data in an existing plot
