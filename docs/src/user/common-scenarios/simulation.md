# Simulation

A simulation can go wrong long before it ends. With a plot that moves while the C++ program runs, a wrong result shows up in the first seconds, and you can stop there.

The problem here is a pendulum with friction:

* **Program**: [`examples/scenarios/simulation.cpp`](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/scenarios/simulation.cpp)
* **System**: 1 m long, let go from 160 degrees
* **Methods**: Euler and Runge-Kutta, both with steps of 50 ms
* **Expectation**: friction only takes energy away, so the energy can only go down

## Live Plot

![Two pendulums swing while their energy is plotted: the orange line of Euler goes up again and again, and the blue line of Runge-Kutta goes down to zero](../img/simulation/simulation.gif)

## Simulation Loop

```cpp
--8<-- "examples/scenarios/simulation.cpp:loop"
```

* **One call for the plot**: the rest of the loop is the simulation
* **Early stop**: Ctrl+C in the terminal ends the program

## Figure Update

```cpp
--8<-- "examples/scenarios/simulation.cpp:update"
```

* **One drawing per update**: a [quiet figure](../figures/drawing-modes.md) changes only at `draw()`
* **New data**: `x_data` and `y_data` give each line its new points
* **Pace**: the sleep slows down this small model, and a heavy simulation needs none
* **Window**: it may flicker or take the focus at each update

??? note "Figure setup"

    ```cpp
    --8<-- "examples/scenarios/simulation.cpp:figure"
    ```

??? note "Pendulum model"

    ```cpp
    --8<-- "examples/scenarios/simulation.cpp:model"
    ```

## Energy Findings

| Time | Euler | Runge-Kutta |
|---|---|---|
| 0 s | 19.1 J/kg | 19.1 J/kg |
| 5 s | 15.6 J/kg | 5.1 J/kg |
| 20 s | 13.8 J/kg | 0.06 J/kg |

* **Early warning**: between 1.6 s and 2.1 s, the energy of Euler goes up from 16.9 to 17.3 J/kg, which friction cannot do
* **Method error**: the orange line keeps going up and down, and the orange pendulum still swings at the end
* **Healthy run**: the energy of Runge-Kutta never goes up, and it stays flat only for a moment, where the pendulum turns around

## Next

- [Drawing Modes](../figures/drawing-modes.md), for quiet and reactive figures
- [Plot Updates](../data/plot-updates.md), for new data in an existing plot
- [Legends](../appearance/legends.md)
