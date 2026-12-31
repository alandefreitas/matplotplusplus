# Plotting Alternatives in C++

Modern C++ is being used for a variety of scientific applications. This environment can benefit considerably from graphics libraries that attend to the typical [aims](plotting-libraries.md#three-aims) of scientific data visualization.

Besides the option of exporting results to other environments, the customary alternatives in C++ are either non-dedicated libraries that depend on existing user interfaces or bindings to other languages. C++ has been valuable for a variety of scientific problems, but these alternatives do not attend to the aims we habitually expect from scientific libraries.

```mermaid
flowchart LR
    program["C++ program"]
    program -- "bindings" --> python["Matplotlib in Python"]
    program -- "CSV file" --> tool["Another tool"]
    program -- "GUI widgets" --> window["Window of the application"]
    program -- "pipe" --> gnuplot["Gnuplot process"]
```

Each alternative below draws the same plot, `sin(x)` from 0 to 10. The code belongs to other libraries, linked to their documentation.

![A line plot of sin(x) from 0 to 10](../../user/img/research/sine.svg)

## Bindings

One possibility is to use bindings to libraries meant for other high-level languages, such as Matplotlib. One such solution is [matplotlib-cpp](https://github.com/lava/matplotlib-cpp) [@evers2019]:

<!-- not tested: code of matplotlib-cpp, another library -->
```cpp
#include "matplotlibcpp.h"
#include <cmath>
#include <vector>

namespace plt = matplotlibcpp;

int main() {
    std::vector<double> x(100), y(100);
    for (int i = 0; i < 100; ++i) {
        x[i] = i * 10.0 / 99;
        y[i] = std::sin(x[i]);
    }
    plt::plot(x, y);
    plt::title("sin(x)");
    plt::save("sine.png");
    plt::show();
}
```

These bindings create a convenient environment without too much effort on the user side. However, bindings have six problems:

1. **Dependencies**: they might create the necessity of large extra dependencies in a project.
2. **Performance**: they could partially eliminate the performance advantages for which developers are likely to have transitioned to C++.
3. **Integration cost**: their cost of integration affects the productivity [aim](plotting-libraries.md#three-aims).
4. **Native GUIs**: they would make integration with native GUIs tough or even impracticable in some circumstances.
5. **Maintenance**: they rely on their maintainers to catch up with the primary package.
6. **Features**: they are invariably restricted by the features of the original library.

!!! note "Leaving C++"

    In these situations, depending on the complexity of the project and how much the programmers need data visualization, a more suitable possibility might be to leave the C++ environment entirely. That might be proper to some projects. It could also deny programmers the gains [C++ can offer](cpp-for-scientific-computing.md) to many high-performance projects.

## Exporting Data

A customary solution among C++ programmers is to export the data from a C++ application in a common format to other environments. The most informal format is probably files with Comma-Separated Values (CSV). Excel, Gnuplot, Matlab, or Python can effortlessly import these files.

The program writes the file, and a script of the other tool plots it:

=== "C++ Export"

    ```cpp
    --8<-- "tests/documentation/plotting_alternatives.cpp:csv"
    ```

=== "Python Script"

    [Matplotlib](https://matplotlib.org/stable/users/explain/quick_start.html) with NumPy:

    ```python
    import matplotlib.pyplot as plt
    import numpy as np

    x, y = np.loadtxt("sine.csv", delimiter=",", unpack=True)
    plt.plot(x, y)
    plt.title("sin(x)")
    plt.savefig("sine.png")
    ```

=== "Gnuplot Script"

    [Gnuplot](http://www.gnuplot.info/documentation.html):

    ```gnuplot
    set datafile separator ","
    set title "sin(x)"
    set terminal pngcairo
    set output "sine.png"
    plot "sine.csv" with lines notitle
    ```

**Benefit:** programmers can use other mechanisms to produce high-quality plots suitable for scientific publications. They also bypass the nuisance of learning, integrating, or even implementing a native library.

**Drawbacks:**

* **Development cost**: this hand-operated method is very unproductive in terms of development cost.
* **No interaction**: the user cannot watch the relevant metrics in real-time.
* **Longer development cycle**: various failures cannot be recognized until all experiments are finished.

### Automated Export

A program can also export and import the data in real-time to the second environment, for quasi-interactive plots.

* **Higher cost**: this requires a significantly higher development cost that could be better employed on the main project.
* **Frequent refreshes**: these would be comparable to a cumbersome and wasteful implementation of bindings, with all [their difficulties](#bindings).

## Plotting Widgets

There are innumerable libraries for GUIs in C++. GUI libraries in other programming languages are often bindings to these libraries.

??? note "Some GUI libraries in C++"

    Some representative examples are Qt, wxWidgets, Dear ImGui, Webview, Nana, gtkmm, FLTK, JUCE, Fox toolkit, CEGUI, Sciter, MiniGUI, GuiLite, and Elements [@qt2020; @wxwidgets2020; @cornut2020; @zaitsev2020; @hao2020; @cumming2020; @storer2020; @vanderzijp2020; @cegui2020; @sciter2020; @wei2020; @idea4good2020; @deguzman2020].

There are usually plotting widgets for these libraries:

| Library | Plots |
| --- | --- |
| **Qt** | Its own objects for Charts |
| **QCustomPlot** [@eichhammer2020] | Further functions for Qt |
| **Dear ImGui** | Objects for simplistic line plots and histograms |
| **ImPlot** [@pezent2020] | Shaded plots, scatter plots, bar graphs, error bars, pie charts, and heatmaps |
| **Webview** | Any other plotting library for HTML |

=== "Qt Charts"

    A whole application, with [Qt Charts](https://doc.qt.io/qt-6/qtcharts-index.html), deprecated since Qt 6.10 in favor of Qt Graphs:

    <!-- not tested: code of Qt Charts, another library -->
    ```cpp
    #include <QApplication>
    #include <QChart>
    #include <QChartView>
    #include <QLineSeries>
    #include <cmath>

    int main(int argc, char *argv[]) {
        QApplication app(argc, argv);
        auto series = new QLineSeries;
        for (int i = 0; i < 100; ++i) {
            double x = i * 10.0 / 99;
            series->append(x, std::sin(x));
        }
        auto chart = new QChart;
        chart->addSeries(series);
        chart->createDefaultAxes();
        chart->setTitle("sin(x)");
        chart->legend()->hide();
        QChartView view(chart);
        view.resize(640, 480);
        view.show();
        view.grab().save("sine.png");
        return app.exec();
    }
    ```

=== "ImPlot"

    The part that draws with [ImPlot](https://github.com/epezent/implot), once per frame. The application also creates the window, the graphics backend, and the contexts of Dear ImGui and ImPlot:

    <!-- not tested: code of ImPlot, another library -->
    ```cpp
    void draw_signal(const std::vector<double> &x,
                     const std::vector<double> &y) {
        ImGui::Begin("Signal");
        if (ImPlot::BeginPlot("sin(x)")) {
            ImPlot::PlotLine("y", x.data(), y.data(),
                             static_cast<int>(x.size()));
            ImPlot::EndPlot();
        }
        ImGui::End();
    }
    ```

Plotting widgets are normally quite restricted in their functions, but they have advantages:

* **Graphical interfaces**: a project with a GUI library can add supplemental plots to them.
* **Interaction**: the plots communicate excellently with the main application and the final user.

They are not suited for prototyping or scientific computing:

* **Cost of a GUI library**: a project that has not committed to one might find that including one, merely to observe data, is more costly in terms of development time than the main application.
* **Early prototypes**: they regularly need no user interface at all. In high-performance computing, these early stages of prototypes might be when we demand data visualization the most. This defeats the productivity [aim](plotting-libraries.md#three-aims).
* **Publication quality**: these widgets are usually not meant for high-quality graphics, which makes it more troublesome to communicate results.

## Gnuplot Pipes

A popular solution for plots in C++ is to create a pipe to a process running Gnuplot through direct commands. [Gnuplot-Iostream](http://stahlke.org/dan/gnuplot-iostream/) [@stahlke2020] implements an [`ostream`][std::basic_ostream] object that can communicate programmatically with Gnuplot:

<!-- not tested: code of Gnuplot-Iostream, another library -->
```cpp
#include "gnuplot-iostream.h"
#include <cmath>
#include <utility>
#include <vector>

int main() {
    std::vector<std::pair<double, double>> points;
    for (int i = 0; i < 100; ++i) {
        double x = i * 10.0 / 99;
        points.emplace_back(x, std::sin(x));
    }
    Gnuplot gp;
    gp << "set title 'sin(x)'\n";
    gp << "plot '-' with lines notitle\n";
    gp.send1d(points);
}
```

**Benefit:** programmers can interactively manage Gnuplot without multiple dependencies. The library itself needs [Boost](https://stahlke.org/dan/gnuplot-iostream/) and Gnuplot. The [terminals of Gnuplot](http://gnuplot.info/docs_5.5/Terminals.html) export plots to formats such as PNG, SVG, and LaTeX.

**Drawbacks**, besides the general [weaknesses of bindings](#bindings):

* **Strings of code**: programmers compose functions that form strings with the Gnuplot source code of a plot.
* **A second language**: the user needs to study a different language for plots.
* **Many commands**: even uncomplicated line plots might need an extensive number of them, so plotting is not as smooth as expected.

## Comparison

The [three aims](plotting-libraries.md#three-aims) of data visualization against each alternative:

| Alternative | Interactive Plotting | Exporting Tools | Productivity |
| --- | --- | --- | --- |
| **Bindings** | As far as the bound library goes | As far as the bound library goes | Lower, with a cost of integration |
| **Exported data, by hand** | None | High quality, in the other tool | Very low |
| **Exported data, automated** | Quasi-interactive | High quality, in the other tool | Low, with much more development |
| **GUI widgets** | Yes, inside the application | Usually not publication quality | Low without a GUI library in place |
| **Gnuplot pipes** | Yes, through Gnuplot | The formats of the Gnuplot terminals | Low, with a second language |
