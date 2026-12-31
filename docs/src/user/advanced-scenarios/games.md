# Games

Players notice the one frame that arrives late, and an average frame time never shows it. With each frame of your C++ game loop on a plot, the spikes stand out during the play session, while you still remember the scene that caused them.

The problem here is a game that runs at 60 frames per second and stutters now and then:

* **Program**: [`examples/scenarios/games.cpp`](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/scenarios/games.cpp)
* **Frames**: 7200 frame times, two minutes of play, made up by the program
* **Budget**: 1000 ms / 60, or 16.7 ms for each frame
* **Place**: a window next to the game, while a tool drawn inside the game serves for an overlay

## Live Plot

![The average frame time stays far under the budget line while single frames jump over it at regular steps, one of them off the scale, and a histogram on a log scale shows those few slow frames apart from all the others](../img/games/games.gif)

## Frame Loop

```cpp
--8<-- "examples/scenarios/games.cpp:loop"
```

* **One call for the plot**: each 200 frames
* **Your game**: replace `made_up_game` with the work of your frame, timed with `std::chrono::steady_clock`, without the wait for the screen
* **Graphics card**: this clock sees the work of the processor only, so also plot the time that your graphics API reports for the card
* **Cost**: each update holds the thread that calls it and can cause a stutter of its own, so keep it out of the time you measure and out of release builds
* **Smoother play**: draw at a pause, or hand a copy of the times to another thread that owns the figure
* **Off the scale**: a frame over 37 ms gets a triangle at the top of the panel, and the last bar counts every frame of 35 ms or more
* **Early stop**: Ctrl+C in the terminal ends the program

## Figure Update

```cpp
--8<-- "examples/scenarios/games.cpp:update"
```

* **One drawing per update**: a [quiet figure](../figures/drawing-modes.md) changes only at `draw()`
* **New data**: `x_data` and `y_data` give the lines and dots their new points, and `data` gives the histogram all the times again
* **Pace**: the sleep slows down these made-up frames, and a real game needs none
* **Window**: it may flicker or take the focus at each update

??? note "Figure setup"

    ```cpp
    --8<-- "examples/scenarios/games.cpp:figure"
    ```

??? note "Made-up game"

    ```cpp
    --8<-- "examples/scenarios/games.cpp:game"
    ```

## Frame Time Findings

| Frames | Average | Over budget | Slowest |
|---|---|---|---|
| 1800 | 10.9 ms | 8 | 30.8 ms |
| 3600 | 10.9 ms | 12 | 31.2 ms |
| 7200 | 10.6 ms | 21 | 120.0 ms |

* **Healthy average**: it stays more than 5 ms under the budget for the whole run
* **Late frames**: 21 of 7200 are over budget. The 99th percentile is 13.0 ms and hides them, while the 99.9th is over 27 ms
* **Regular beat**: a tall spike comes every 600 frames, or 10 s, which points to a timer, here the autosave of the made-up game
* **Loose spikes**: the other 8 follow no rhythm, here the explosions, so note the scene when one appears
* **One freeze**: the triangle is a single frame of 120 ms, and it moves the average by less than 0.1 ms

## Next

- [Logarithmic Scales](../subplots/logarithmic-scales.md), for counts that differ by orders of magnitude
- [Plot Types](../data/plot-types.md), for other views of your times
- [Legends](../appearance/legends.md)
