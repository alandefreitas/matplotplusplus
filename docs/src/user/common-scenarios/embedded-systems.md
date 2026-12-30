# Embedded Systems

Your device reset itself in the field, and you have the log it wrote until then. Was it too hot, or did the supply fail? And what was it doing at that moment?

The device logs on its own, and you plot on your computer: Matplot++ does not run on the device. Here the log is a made-up minute of a battery device with a motor and a radio. This is the figure that answers the question:

![The supply voltage with the brown-out limit, the states of the motor and the radio, and the temperature with its limit, on the same time axis, with a dotted line at the reset](../img/embedded-systems/embedded-systems.svg)

The log points to a brown-out: the supply was falling toward its limit at 43 s, when the radio started to send while the motor was running. The temperature was far from its limit.

## What Is in the Log?

One line every 0.1 s: the milliseconds since the device started, the temperature, the supply voltage, and whether the motor and the radio are on.

```text
milliseconds,celsius,volts,motor,radio
42900,55.7173,2.95692,1,0
43000,56.0038,2.81176,1,1
2000,54.0316,3.17005,0,0
```

After the line of 43 s, the clock starts again: this is a reset. So a time that goes back is a reset, and so is a gap, for a clock that keeps running. Where lines are missing, put a value that is not a number (NaN), and the plots leave a gap there instead of joining the two sides:

```cpp
--8<-- "tests/documentation/scenarios/embedded_systems.cpp:gap"
```

??? note "Reading the log"

    The standard library is enough.

    ```cpp
    --8<-- "tests/documentation/scenarios/embedded_systems.cpp:read"
    ```

??? note "Where this log comes from"

    The program writes the log with a small random number generator with a fixed seed. Your program would open your file instead.

    ```cpp
    --8<-- "tests/documentation/scenarios/embedded_systems.cpp:data"
    ```

## Was It Too Hot?

Start with the first suspect. Draw the temperature with the limit of your device as a line:

![Temperature over time, always far under the limit of 85 degrees](../img/embedded-systems/embedded-temperature.svg)

No. The temperature rises while the motor runs, but the highest value is 60 °C, and the limit is 85 °C.

```cpp
--8<-- "tests/documentation/scenarios/embedded_systems.cpp:temperature"
```

The limit is a line across the plot. Every plot of the log also uses the same time axis, with the reset marked on it:

```cpp
--8<-- "tests/documentation/scenarios/embedded_systems.cpp:time"
```

## Did the Supply Fail?

A brown-out detector resets the chip when the supply voltage falls below a limit, here 2.8 V:

![Supply voltage over time, with drops that go lower each time, the last one close to the brown-out limit at 43 seconds](../img/embedded-systems/embedded-voltage.svg)

Probably. The last line reads 2.81 V, the lowest of the log and just above the limit. The voltage was on its way down, so the crossing itself is not in the log.

```cpp
--8<-- "tests/documentation/scenarios/embedded_systems.cpp:voltage"
```

## What Was Running?

A state is on or off and changes at once, so draw it as stairs. Give each state its own height:

![The motor and the radio as stairs over time](../img/embedded-systems/embedded-states.svg)

Each drop of the voltage is a load that starts. With both loads on, the lowest voltage was 2.87 V at 11 s and 2.82 V at 27 s. The battery runs down, from 3.30 V with no load at the start to 3.13 V at the end, so the same loads take the supply lower each time.

```cpp
--8<-- "tests/documentation/scenarios/embedded_systems.cpp:states"
```

## What Happened First?

Look at the lines around the reset, each with its own marker:

![The last second before the reset: the radio turns on and the voltage falls to just above the limit in the same line of the log](../img/embedded-systems/embedded-reset.svg)

The motor was already on. The radio turns on and the voltage falls in the same line of the log, the last one. So they are less than 0.1 s apart, and the log cannot tell more than that.

??? note "The code of this figure"

    ```cpp
    --8<-- "tests/documentation/scenarios/embedded_systems.cpp:reset"
    ```

To confirm a brown-out, log the reset cause register of the chip when it starts: a watchdog or a crash also leaves a log that just stops. If it is a brown-out, do not let the radio send while the motor runs, or give the radio a supply that holds through its bursts.

## Put It in One Figure

The three signals on the same time axis make a report of the failure:

??? note "The code of the figure"

    ```cpp
    --8<-- "tests/documentation/scenarios/embedded_systems.cpp:figure"
    ```

```cpp
--8<-- "tests/documentation/scenarios/embedded_systems.cpp:save"
```

The whole program is in [`embedded_systems.cpp`](https://github.com/alandefreitas/matplotplusplus/blob/master/tests/documentation/scenarios/embedded_systems.cpp), and its random numbers in [`random_numbers.h`](https://github.com/alandefreitas/matplotplusplus/blob/master/tests/documentation/scenarios/random_numbers.h).

## Next

- [Pass Data to Plot Functions](../data-and-plots/pass-data.md), with the containers of your program
- [Arrange Subplots](../axes-and-subplots/subplots.md)
- [Control Ticks and Grid](../axes-and-subplots/ticks-and-grid.md), to name the ticks
- [Style Lines and Markers](../appearance/lines-and-markers.md)
- In the gallery: [stairs](../../gallery/line-plots/stairs/index.md) and [line plots](../../gallery/line-plots/line-plot/index.md)
