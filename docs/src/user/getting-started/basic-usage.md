# Basic Usage

You have [installed the library](installation.md) and want to see a plot from your own project. You need two files: a program and the file that builds it.

## Write the Program

```cpp title="main.cpp"
--8<-- "tests/integration/main.cpp:program"
```

`plot` draws a line through the numbers, and `show` keeps the window open. [Show Your First Figure](../figures/first-figure.md) explains what these calls create, and [Control When a Figure Is Drawn](../figures/when-a-figure-is-drawn.md) says more about `show`.

## Build It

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

## Add a Second Line

Put these lines before `matplot::show();`. Without `hold`, the second `plot` would replace the first one:

```cpp
--8<-- "tests/documentation/basic_usage.cpp:second-line"
```

![The first line and a second one in another color](../img/getting-started/second-line.svg)

More in [Put Several Plots on the Same Axes](../axes-and-subplots/several-plots.md).

## Add a Title and Labels

Next, say what the reader of the plot is looking at:

```cpp
--8<-- "tests/documentation/basic_usage.cpp:labels"
```

![The two lines with a title and a label on each axis](../img/getting-started/title-and-labels.svg)

More in [Add Titles and Labels](../appearance/titles-and-labels.md).

## Save It to a File

To put the plot in a report, save it. The extension picks the format:

```cpp
--8<-- "tests/documentation/basic_usage.cpp:save"
```

The file `my-plot.svg` holds the picture above. It is written in the directory where you run the program. More in [Save a Figure](../figures/save-a-figure.md).

## Change the Plot After It Is Made

`plot` returns a handle to the line. Keep it, and you can change the line later without calling `plot` again. First, keep the handle:

```cpp
--8<-- "tests/documentation/basic_usage.cpp:keep-handle"
```

Then, before `matplot::show();`, make that line thicker and give it new values:

```cpp
--8<-- "tests/documentation/basic_usage.cpp:change"
```

![The first line is thicker and now curves up to 16](../img/getting-started/changed-plot.svg)

More in [Change a Plot After Creating It](../data-and-plots/change-a-plot.md).

## No Window Opens?

| What you see | Why | What to do |
|--------------|-----|------------|
| The console says that `gnuplot` is not found, or `Opening the gnuplot failed` | Matplot++ draws with [Gnuplot](installation.md#gnuplot-526), and it is not installed or not in your `PATH` | Install it, then open a new terminal |
| Nothing appears and the program waits, or the plot is drawn as text in the console | This Gnuplot cannot open windows: on a server, in a container, with the package `gnuplot-nox`, or because the variable `GNUTERM` names another terminal | [Save the plot to a file](#save-it-to-a-file), or use a Gnuplot with the `qt` or `wxt` terminal |
| The window closes right away | The program ended before you saw it | Call `matplot::show();` at the end |
| `show()` does not wait | The program has no console input, as in the output panel of some editors | Run it in a terminal |

## Where to Go Next

* Choose how to call the library, and when it draws: [Choose Functions or Objects](../figures/functions-or-objects.md) and [Control When a Figure Is Drawn](../figures/when-a-figure-is-drawn.md).
* Find the plot for your data: [Pick a Plot for Your Data](../data-and-plots/pick-a-plot.md) or the [gallery](../../gallery/index.md).
* See it solve a problem like yours: [Robotics](../common-scenarios/robotics.md), [Data Analysis](../common-scenarios/data-analysis.md), [Finance](../common-scenarios/finance.md), or [another scenario](index.md).
