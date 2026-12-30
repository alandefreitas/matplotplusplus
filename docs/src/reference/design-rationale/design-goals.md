# Design Goals

Data visualization can help programmers and scientists identify trends in their data and efficiently communicate these results with their peers. It is fundamental to scientific computing and metrics-driven development. Programmers can use interactive plotting to monitor their quality metrics more efficiently. Scientists rely on these tools to export their graphics in high-quality formats for scientific writings. The process of generating these graphics cannot be more expensive, in terms of development time, than the resources spent on the main problem at hand.

## Data Visualization

Data visualization can help us promptly recognize trends in data. It is an indispensable means to interpret large volumes of data and to watch high-performance applications. Besides tests and benchmarks, data visualization also enables programmers to benefit more effectively from metrics-driven development. These metrics are particularly critical for high-performance computing, where unit tests can only identify bugs in scenarios we know about. Also, benchmarks cannot ordinarily identify bottlenecks for code optimization that replicate the production environment and its edge cases. It is ineffective to work to improve systems without proper instruments to measure their performance.

## Three Goals

For these purposes, tools for data experts usually incorporate functions for graphics. The design goals of these libraries tend to revolve around three aims:

* Interactive plotting: plots usually comprise reactive objects that get refreshed as soon as the figure attributes change. These reactive objects are valuable for monitoring systems in real-time.
* Exporting tools: libraries should have the means to export images in high-quality formats to communicate results in scientific writings.
* Productivity: the interface should incorporate commands to instantly produce the most well-known varieties of plots with a single function call.

Additional commands should be required solely to attach supplementary plots to a figure or to customize plot features. Programmers should not spend substantial development time to produce plots. The development cost of including plots should be near zero. Matplotlib [@hunter2007] had the philosophy that it should take as few commands as possible to generate a plot. If feasible, that would be only one command. For instance, one should be able to create a line plot from `x` and `y` by

```python
plt.plot(x, y)
```

## Prior Art

The Matlab environment [@mathworks2020] embeds one of these graphic libraries. It incorporates a comfortable interface to interactively update plots and generate high-quality graphics for publications. This became one of the peculiarities that made Matlab a highly valuable environment for data analysis. Many scientists and programmers export their data to Matlab to adopt it as a mechanism for generating publication-quality images.

Likewise, Octave [@gnu2020] incorporates a similar syntax for the equivalent kinds of graphics. The earliest versions of Octave used Gnuplot [@williams2017] as a backend for its graphics. Later, it added other backends, such as one based on FLTK [@spitzak2004; @fltk2020]. Julia [@bezanson2017] is yet another programming language where data visualization is a common part of the work, through its plotting packages.

Meanwhile, Python has increasingly matured as a powerful means for data analysis, with libraries such as Pandas [@mckinney2011] and Numpy [@walt2011]. Python provides a compromise between abstraction and performance by transparently integrating high-performance compiled code.

In this context, Matplotlib became a dominant tool that satisfied the demand for a Python graphics library. Matplotlib incorporates functions to plot anything directly on an `Axes` object. It also has [two coding styles](functions-and-objects.md). The object-oriented style is more natural to Python programmers. Given an `Axes` object `ax`, one can create a line plot from `x` and `y` by

```python
ax.plot(x, y)
```

## What Matplot++ Offers

**Matplot++** is a graphics library for data visualization that provides interactive plotting, means for exporting plots in high-quality formats for scientific publications, a compact syntax consistent with similar libraries, dozens of plot categories with specialized algorithms, multiple coding styles, and supports generic backends. It is a [native C++ library](native-cpp-library.md).

The library maintains a high-level hierarchical structure to manage plots the user can create transparently with single function calls. The main library objects represent [figures][glossary] and [axes][glossary] that can hierarchically store child objects that can collectively represent plots in many categories. Each plot category includes algorithms to solve numerous hurdles demanded in data visualization. For instance, producing plots might involve calculating multi-dimensional histogram bins, generating word clouds, efficiently cropping maps, converting data between coordinate systems, identifying contour lines, producing network layouts, and applying filters to images.

## Performance

We are incrementally improving the code for performance and avoid any counter-productive coding patterns. Some objects that depend on expensive calculations, such as histograms, function lines and contour lines, use [lazy evaluation][glossary] to avoid calculating data for unnecessary plots. Having said that, **Matplot++** concentrates intensively on the design goals above: interactive plotting, high-quality exporting tools, and productivity. The rationale is that, for now, most applications of interest are environments where plotting is inexpensive compared to the processes we are monitoring.

## Conclusion

**Matplot++** is an alternative for data visualization in C++. Aiming at scientific computing, its design goals are interactive plotting, high-quality exporting tools, and simplicity. The library allows users to create sophisticated plots with a compact syntax. This enables programmers to monitor metrics and scientists to create high-quality figures for publications. Directions for more work include continuous performance gains, further specialized backends for multiple operating systems, and more types of backends in the present plot categories.

## For contributors

<!-- --8<-- [start:contributors] -->
A common plot takes one function call, such as `plot(x, y)`, and more calls are only needed to add other plots to a figure or to customize a plot. Keep it that way for every new plot type. When an object depends on an expensive calculation, prefer [lazy evaluation][glossary], as histograms and contour lines do, so no data is calculated for unnecessary plots. A few functions still calculate at once, such as `binscatter`, `fsurf` and `graph`.

**Checked by:** review.
<!-- --8<-- [end:contributors] -->

## For users

<!-- --8<-- [start:users] -->
Matplot++ has three design goals: interactive plots, which are refreshed as their figure changes, export in high-quality formats for scientific writing, and productivity. The most common plots take a single function call, so the development cost of including plots in a program is near zero.
<!-- --8<-- [end:users] -->
