# Signal Processing

A filtered signal can look clean sample by sample and still have lost part of the content you wanted. With the spectra of its input and output on screen while your C++ program works through the stream, you see at once the tones that the filter cuts, and later the whistle that it lets through.

The problem here is a moving average of 6 samples, used to remove a whistle from a signal:

* **Program**: [`examples/scenarios/signal_processing.cpp`](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/scenarios/signal_processing.cpp)
* **Signal**: made up by the program, sampled at 8000 Hz, with wanted tones at 250 and 1000 Hz
* **Whistle**: it starts after 2 s and climbs from 1400 Hz, 300 Hz each second
* **Blocks**: 512 samples each, filtered one after the other

## Live Plot

![The wave after the filter looks smooth, the 1000 Hz tone comes out weaker than it went in, and a curve traces the level of the climbing whistle after the filter, with one deep notch between two humps](../img/signal-processing/signal-processing.gif)

## Block Loop

```cpp
--8<-- "examples/scenarios/signal_processing.cpp:loop"
```

* **One call for the plot**: each 4 blocks, about 4 times per second of signal
* **Your stream**: replace `made_up_signal` with the blocks of your sound card, radio or recording
* **Your filter**: replace `moving_average` with yours, and keep its state between blocks
* **Live card**: read it on a thread of its own and pass the blocks through a queue, so that a slow drawing loses no samples
* **Early stop**: Ctrl+C in the terminal ends the program

## Figure Update

```cpp
--8<-- "examples/scenarios/signal_processing.cpp:update"
```

* **One drawing per update**: a [quiet figure](../figures/drawing-modes.md) changes only at `draw()`
* **New data**: `x_data` and `y_data` give the waves, spectra and curve their new points
* **Pace**: the sleep slows down these made-up blocks, and a live stream needs none
* **Window**: it may flicker or take the focus at each update

??? note "Figure setup"

    ```cpp
    --8<-- "examples/scenarios/signal_processing.cpp:figure"
    ```

??? note "Made-up signal"

    ```cpp
    --8<-- "examples/scenarios/signal_processing.cpp:source"
    ```

??? note "Moving average"

    ```cpp
    --8<-- "examples/scenarios/signal_processing.cpp:filter"
    ```

??? note "Short Fourier transform"

    The library has no Fourier transform, so the program brings a short one.

    ```cpp
    --8<-- "examples/scenarios/signal_processing.cpp:spectrum"
    ```

## Filter Findings

| Tone | Level before | Level after |
|---|---|---|
| Wanted, 250 Hz | 0 dB | -0.5 dB |
| Wanted, 1000 Hz | -6 dB | -16 dB |
| Whistle near 2000 Hz | -8 dB | -21 dB |
| Whistle near 2650 Hz | -9 dB | -46 dB |
| Whistle near 3250 Hz | -8 dB | -24 dB |

* **Smooth, not right**: the output wave has lost its jagged edges and, from the first update, most of the 1000 Hz tone, which keeps less than a third of its amplitude
* **Uneven rejection**: the curve has a deep notch near 2650 Hz and humps on both sides
* **Loud leftover**: near 2000 Hz, the whistle comes out only 5 dB under the 1000 Hz tone that you want
* **Next candidate**: try a filter that is flat up to 1000 Hz and compare its curve

## Next

- [Lines and Markers](../appearance/lines-and-markers.md)
- [Subplot Grids](../subplots/subplot-grids.md), for more views of a signal
- [Plot Updates](../data/plot-updates.md), for new data in an existing plot
