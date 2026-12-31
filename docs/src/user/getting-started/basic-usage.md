# Basic Usage

You have [installed the library](installation.md) and want to see a plot from your own project. You need two files: a program and the file that builds it.

## Program

```cpp title="main.cpp"
--8<-- "tests/integration/main.cpp:program"
```

`plot` draws a line through the numbers, and `show` keeps the window open. [First Figure](../figures/first-figure.md) explains what these calls create, and [Drawing Modes](../figures/drawing-modes.md) says more about `show`.

## CMake Build

Put this file next to `main.cpp`. `find_package` looks for the installed library:

```cmake title="CMakeLists.txt"
--8<-- "tests/integration/CMakeLists.txt:project"
```

Then run these commands in the same directory:

=== "Ubuntu"

    ```bash
    cmake -B build
    cmake --build build
    ./build/myprogram
    ```

=== "macOS"

    ```bash
    cmake -B build
    cmake --build build
    ./build/myprogram
    ```

=== "Windows"

    ```bash
    cmake -B build
    cmake --build build --config Release
    .\build\Release\myprogram.exe
    ```

The last command opens a window like this one. Press Enter in the console to end the program.

![A line from 1 to 5](../img/getting-started/first-plot.svg)

## Second Line

Put these lines before `matplot::show();`. Without `hold`, the second `plot` would replace the first one:

```cpp
--8<-- "tests/documentation/basic_usage.cpp:second-line"
```

![The first line and a second one in another color](../img/getting-started/second-line.svg)

More in [Multiple Plots](../subplots/multiple-plots.md).

## Title and Labels

Next, say what the reader of the plot is looking at:

```cpp
--8<-- "tests/documentation/basic_usage.cpp:labels"
```

![The two lines with a title and a label on each axis](../img/getting-started/title-and-labels.svg)

More in [Titles and Labels](../appearance/titles-and-labels.md).

## Figure File

To put the plot in a report, save it. The extension picks the format:

```cpp
--8<-- "tests/documentation/basic_usage.cpp:save"
```

The file `my-plot.svg` holds the picture above. It is written in the directory where you run the program. More in [Figure Files](../figures/figure-files.md).

## Plot Updates

`plot` returns a handle to the line. Keep it, and you can change the line later without calling `plot` again. First, keep the handle:

```cpp
--8<-- "tests/documentation/basic_usage.cpp:keep-handle"
```

Then, before `matplot::show();`, make that line thicker and give it new values:

```cpp
--8<-- "tests/documentation/basic_usage.cpp:change"
```

![The first line is thicker and now curves up to 16](../img/getting-started/changed-plot.svg)

More in [Plot Updates](../data/plot-updates.md).

## Missing Window

| Symptom | Cause | Fix |
|--------------|-----|------------|
| The console says that `gnuplot` is not found, or `Opening the gnuplot failed` | Matplot++ draws with Gnuplot, and it is not installed or not in your `PATH`. See the tab **Gnuplot** of [Dependencies](installation.md#dependencies) | Install it, then open a new terminal. If it is installed in another directory, [set its path](../backends.md#path-of-gnuplot) |
| Nothing appears and the program waits, or the plot is drawn as text in the console | This Gnuplot cannot open windows: on a server, in a container, with the package `gnuplot-nox`, or because the variable `GNUTERM` names another terminal | [Save the plot to a file](#figure-file), or use a Gnuplot with the `qt` or `wxt` terminal |
| The window closes right away | The program ended before you saw it | Call `matplot::show();` at the end |
| `show()` does not wait | The program has no console input, as in the output panel of some editors | Run it in a terminal |

<div class="next-steps" markdown>

## Next Steps

<div class="grid cards" markdown>

- :material-chart-scatter-plot: **You have data and no plot in mind**

    Match it in [Plot Types](../data/plot-types.md), or pick a picture in the [gallery](../../gallery/index.md).

- :material-format-paint: **Your plot needs another look**

    Change its [colors](../appearance/colors.md), [lines and markers](../appearance/lines-and-markers.md), or [legend](../appearance/legends.md).

- :material-sitemap: **Your program is getting larger**

    Pass [objects](../figures/functions-and-objects.md) to your functions, and choose [when the figure draws](../figures/drawing-modes.md).

- :material-briefcase-search: **You want to see a whole program**

    Read one that plots while it runs: [data analysis](../common-scenarios/data-analysis.md), [finance](../advanced-scenarios/finance.md), or [robotics](../advanced-scenarios/robotics.md).

</div>

</div>
