# Embedded Systems

A board that resets on the bench leaves little behind: its log just stops. With each line plotted on your computer as the board sends it, a C++ program shows the supply voltage sinking toward the brown-out limit, and the loads that pull it there, before the chip gives up.

The problem here is a battery device with a motor and a radio, and an unexplained reset. Matplot++ runs on the computer that receives the data, not on the board.

* **Program**: [`examples/scenarios/embedded_systems.cpp`](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/scenarios/embedded_systems.cpp)
* **Board**: made up by the program, one line each 0.1 s for a minute
* **Line**: milliseconds since the start, temperature, supply voltage, motor on or off, radio on or off, such as `43000,55.89,2.82,1,1`
* **Limits**: the chip resets under 2.8 V, and the firmware stops the device over 85 °C

## Live Plot

![The supply voltage drops lower each time the motor and the radio are on together, until the board resets, while the temperature stays far under its limit](../img/embedded-systems/embedded-systems.gif)

## Serial Loop

```cpp
--8<-- "examples/scenarios/embedded_systems.cpp:loop"
```

* **One call for the plot**: once per second of the board
* **Your board**: replace `board` with your source of lines, such as a `std::ifstream` on the serial port, once its speed is set
* **Reset**: a clock that goes back marks one, and a [value that is not a number](../data/data-arguments.md) leaves a gap in the lines
* **Long runs**: the plot and the memory keep the last minute
* **Early stop**: Ctrl+C in the terminal ends the program

## Figure Update

```cpp
--8<-- "examples/scenarios/embedded_systems.cpp:update"
```

* **One drawing per update**: a [quiet figure](../figures/drawing-modes.md) changes only at `draw()`
* **New data**: `x_data` and `y_data` give each line and stair its new points
* **Pace**: the sleep slows down these made-up lines, and a real board needs none
* **Window**: it may flicker or take the focus at each update

??? note "Figure setup"

    ```cpp
    --8<-- "examples/scenarios/embedded_systems.cpp:figure"
    ```

??? note "Lines and columns"

    ```cpp
    --8<-- "examples/scenarios/embedded_systems.cpp:log"
    ```

??? note "Made-up board"

    ```cpp
    --8<-- "examples/scenarios/embedded_systems.cpp:board"
    ```

## Reset Findings

| Motor and radio both on | Lowest supply | Left over the limit |
|---|---|---|
| At 12 s | 2.87 V | 0.07 V |
| At 28 s | 2.82 V | 0.02 V |
| At 43 s | 2.82 V, the last line | Reset |

* **Loads**: the lowest points come when the radio sends while the motor runs, and they get lower as the battery runs down
* **Early warning**: at 28 s the supply is 0.02 V from the limit, 15 s before the reset
* **Not the heat**: the temperature reaches 60 °C at most, and its limit is 85 °C
* **Missing crossing**: no line reads under 2.8 V, so log the reset cause register of the chip to confirm the brown-out
* **Fix to try**: keep the radio quiet while the motor runs, or give it a supply that holds through its bursts

## Next

- [Data Arguments](../data/data-arguments.md), for the containers of your program
- [Subplot Grids](../subplots/subplot-grids.md)
- [Ticks and Grid](../subplots/ticks-and-grid.md), for names on the ticks
- [Stairs](../../gallery/line-plots/stairs/index.md), in the gallery
