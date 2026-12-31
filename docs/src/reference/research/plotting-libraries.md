# Plotting Libraries

## Data Visualization { #data-visualization }

Data visualization is fundamental to scientific computing and metrics-driven development.

| Purpose | Benefit |
| --- | --- |
| **Trends** | Programmers and scientists identify trends in their data |
| **Communication** | Efficient communication of results with peers |
| **Large volumes of data** | An indispensable means to interpret them |
| **Monitoring** | A watch on high-performance applications. With interactive plotting, programmers monitor their quality metrics more efficiently |
| **Publications** | Scientists rely on these tools to export their graphics in high-quality formats for scientific writings |

!!! info "Development Cost"

    The process of generating these graphics cannot be more expensive, in development time, than the resources spent on the main problem at hand.

### Metrics-Driven Development

Besides tests and benchmarks, data visualization enables programmers to benefit more effectively from metrics-driven development. These metrics are particularly critical for high-performance computing:

* **Unit tests** can only identify bugs in scenarios we know about.
* **Benchmarks** cannot ordinarily identify bottlenecks for code optimization that replicate the production environment and its edge cases.
* **Improvements**: it is ineffective to work to improve systems without proper instruments to measure their performance.

## Three Aims

For these purposes, tools for data experts usually incorporate functions for graphics. The design goals of these libraries tend to revolve around three aims:

| Aim | Content |
| --- | --- |
| **Interactive plotting** | Reactive objects that get refreshed as soon as the figure attributes change, valuable for monitoring systems in real-time |
| **Exporting tools** | Images in high-quality formats to communicate results in scientific writings |
| **Productivity** | Commands that produce the most well-known varieties of plots with a single function call |

Matplotlib [@hunter2007] had the philosophy that it should take as few commands as possible to generate a plot. If feasible, that would be only one command, such as a line plot from `x` and `y`:

```python
plt.plot(x, y)
```

## Established Libraries { #prior-art }

The same plot, `sin(x)` from 0 to 10, saved to a file, in four environments. This is code of other projects:

=== "Matlab"

    [`plot`](https://www.mathworks.com/help/matlab/ref/plot.html) and [`exportgraphics`](https://www.mathworks.com/help/matlab/ref/exportgraphics.html):

    ```matlab
    x = linspace(0, 10);
    plot(x, sin(x))
    title("sin(x)")
    exportgraphics(gcf, "sine.png")
    ```

=== "Octave"

    [Two-dimensional plots](https://docs.octave.org/latest/Two_002dDimensional-Plots.html) and [`print`](https://docs.octave.org/latest/Printing-and-Saving-Plots.html):

    ```matlab
    x = linspace(0, 10);
    plot(x, sin(x))
    title("sin(x)")
    print("sine.png")
    ```

=== "Julia"

    The [Plots](https://docs.juliaplots.org/stable/tutorial/) package:

    ```julia
    using Plots

    x = range(0, 10, length=100)
    plot(x, sin.(x), title="sin(x)")
    savefig("sine.png")
    ```

=== "Python"

    [Matplotlib](https://matplotlib.org/stable/users/explain/quick_start.html) with NumPy:

    ```python
    import matplotlib.pyplot as plt
    import numpy as np

    x = np.linspace(0, 10, 100)
    plt.plot(x, np.sin(x))
    plt.title("sin(x)")
    plt.savefig("sine.png")
    ```

### Matlab

The Matlab environment [@mathworks2020] embeds one of these graphic libraries:

* **A comfortable interface** to interactively update plots and generate high-quality graphics for publications.
* **A highly valuable environment** for data analysis, with this interface as one of the peculiarities that made it so. Many scientists and programmers export their data to Matlab to generate publication-quality images.

### Octave

Octave [@gnu2020] incorporates a similar syntax for the equivalent kinds of graphics:

* **Earliest versions**: Gnuplot [@williams2017] as a backend for its graphics.
* **Later**: other backends, such as one based on FLTK [@spitzak2004; @fltk2020].
* **Now**: also a backend based on OpenGL.

### Julia

Julia [@bezanson2017] is yet another programming language where data visualization is a common part of the work, through its plotting packages.

### Python and Matplotlib

Python has increasingly matured as a powerful means for data analysis, with libraries such as Pandas [@mckinney2011] and Numpy [@walt2011]. It provides a compromise between abstraction and performance by transparently integrating high-performance compiled code.

In this context, Matplotlib became a dominant tool that satisfied the demand for a Python graphics library. It incorporates functions to plot anything directly on an `Axes` object, and it has [two coding styles](#two-styles-in-matplotlib).

## Two Styles in Matplotlib

Matplotlib has a syntax comparable to the Matlab graphics library, which simplifies the transition from Matlab to Python for data scientists. Differently from Matlab, though, Matplotlib supports two [coding styles](https://matplotlib.org/stable/users/explain/quick_start.html):

* **Object-oriented**: class methods, more natural to Python programmers.
* **Free-standing functions**: a wrapper around these objects, designed to emulate the Matlab environment for transitioning users.

=== "Object-Oriented"

    Given an `Axes` object `ax`:

    ```python
    fig, ax = plt.subplots()
    ax.plot(x, y)
    ax.set_title("sin(x)")
    ```

=== "Free-Standing Functions"

    ```python
    plt.plot(x, y)
    plt.title("sin(x)")
    ```

In the first versions of Matplotlib, Barrett et al. had a major express plan to conceive an interface as similar as possible to Matlab [@barrett2005].

## Backends in Other Libraries

Libraries such as Matplotlib, and languages with plotting capabilities, like Octave, usually have many backends for drawing objects. The choice depends on the operating system and user demands. For interactive plots, these usually involve backends that are specific to the operating system.

```mermaid
flowchart LR
    code["Plot code"] --> library["Plotting library"]
    library --> window["Interactive backend: a window of the system"]
    library --> file["File backend: PNG, SVG, PDF"]
```

In Matplotlib, [one call selects the backend](https://matplotlib.org/stable/users/explain/figure/backends.html):

```python
import matplotlib
matplotlib.use("qtagg")
import matplotlib.pyplot as plt
```

## Networks and Toolboxes

* **Networks**: it seems like Matplotlib has no special plot category for networks. In Python, this can be solved with NetworkX [@networkx2020].
* **Toolboxes**: Matlab has innumerable astounding toolboxes for various categories of problems. These toolboxes tend to include graphics for their specific domains.

[NetworkX](https://networkx.org/documentation/stable/reference/drawing.html) draws a graph through Matplotlib:

```python
import matplotlib.pyplot as plt
import networkx as nx

nx.draw(nx.complete_graph(5))
plt.show()
```
