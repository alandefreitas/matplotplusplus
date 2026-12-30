# Simulation

You integrate the equations of a physical system, here a pendulum with friction, and you get thousands of numbers. Does the system behave as it should? With friction, its energy can only go down. Does yours?

This is the motion, as an angle over time and as a path in the plane of angle and angular velocity:

![The angle of a pendulum over time, and its path over the vector field of its equations](../img/simulation/simulation.svg)

The swings get smaller, and the path spirals into the rest position, where angle and velocity are zero.

## What Does the Pendulum Do?

The pendulum is 1 m long. You let it go from 160 degrees (2.8 rad), almost upright, and follow it for 20 s with a Runge-Kutta method. The first check is the formula that you know for small angles:

![The simulated angle against the formula for small angles](../img/simulation/simulation-position.svg)

The two curves disagree, and they should. The formula is only good for small angles. A large swing is slower: the first period of the simulation, from the release to the next return, is 2.93 s, and the last is 2.01 s, the period of the formula. So the simulation and the formula agree where the formula is valid.

```cpp
--8<-- "tests/documentation/scenarios/simulation.cpp:position"
```

??? note "The equations and the integrators"

    ```cpp
    --8<-- "tests/documentation/scenarios/simulation.cpp:data"
    ```

## Where Does the Motion Go?

In the plane of angle and velocity, each point is a state of the pendulum. The equations give the direction in which the state moves from that point, and `quiver` draws it as an arrow. Longer arrows mean a faster change.

![Phase portrait: the path of the pendulum follows the arrows and spirals into the center](../img/simulation/simulation-phase.svg)

The path starts at the red point and follows the arrows. Each turn is closer to the center, so the friction takes energy from the motion, and the pendulum comes to rest at the bottom.

```cpp
--8<-- "tests/documentation/scenarios/simulation.cpp:phase"
```

## Does the Energy Only Go Down?

The energy has two parts: one from the speed (kinetic) and one from the height (potential). Plot it over time, and compare two integrators with the same steps of 50 ms: Runge-Kutta, and the simpler method of Euler.

![The energy goes down with Runge-Kutta, and goes up again and again with Euler](../img/simulation/simulation-energy.svg)

With Runge-Kutta, the energy goes down from 19.1 J/kg to 0.06 J/kg and never rises. It stays flat for a moment where the pendulum stops to turn around, because friction does nothing to a pendulum at rest. With Euler's method, the energy rises again and again, and after 20 s it is still 13.8 J/kg. That is an error of the method, not of the pendulum. The angle alone would not show it so clearly.

```cpp
--8<-- "tests/documentation/scenarios/simulation.cpp:energy"
```

## Put the Motion in One Figure

The figure at the top is the two plots, one above the other:

```cpp
--8<-- "tests/documentation/scenarios/simulation.cpp:figure"
```

```cpp
--8<-- "tests/documentation/scenarios/simulation.cpp:save"
```

The whole program is in [`simulation.cpp`](https://github.com/alandefreitas/matplotplusplus/blob/master/tests/documentation/scenarios/simulation.cpp).

## Next

- [Arrange Subplots](../axes-and-subplots/subplots.md)
- [Style Lines and Markers](../appearance/lines-and-markers.md), to tell your curves apart
- [Add a Legend](../appearance/legend.md)
- In the gallery: [quiver plots](../../gallery/vector-fields/quiver/index.md), [3D lines](../../gallery/line-plots/line-plot-3d/index.md) for an orbit, and [function plots](../../gallery/line-plots/function-plot/index.md) to draw a formula directly
