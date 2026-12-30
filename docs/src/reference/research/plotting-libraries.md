# Plotting Libraries

## What Data Visualization Is For { #data-visualization }

Data visualization can help programmers and scientists identify trends in their data and efficiently communicate these results with their peers. It is fundamental to scientific computing and metrics-driven development. It is an indispensable means to interpret large volumes of data and to watch high-performance applications. Programmers can use interactive plotting to monitor their quality metrics more efficiently. Scientists rely on these tools to export their graphics in high-quality formats for scientific writings. The process of generating these graphics cannot be more expensive, in terms of development time, than the resources spent on the main problem at hand.

Besides tests and benchmarks, data visualization also enables programmers to benefit more effectively from metrics-driven development. These metrics are particularly critical for high-performance computing, where unit tests can only identify bugs in scenarios we know about. Also, benchmarks cannot ordinarily identify bottlenecks for code optimization that replicate the production environment and its edge cases. It is ineffective to work to improve systems without proper instruments to measure their performance.

## Three Aims

For these purposes, tools for data experts usually incorporate functions for graphics. The design goals of these libraries tend to revolve around three aims:

* Interactive plotting: plots usually comprise reactive objects that get refreshed as soon as the figure attributes change. These reactive objects are valuable for monitoring systems in real-time.
* Exporting tools: libraries should have the means to export images in high-quality formats to communicate results in scientific writings.
* Productivity: the interface should incorporate commands to instantly produce the most well-known varieties of plots with a single function call.

Matplotlib [@hunter2007] had the philosophy that it should take as few commands as possible to generate a plot. If feasible, that would be only one command. For instance, one should be able to create a line plot from `x` and `y` by

```python
plt.plot(x, y)
```

## Prior Art

The Matlab environment [@mathworks2020] embeds one of these graphic libraries. It incorporates a comfortable interface to interactively update plots and generate high-quality graphics for publications. This became one of the peculiarities that made Matlab a highly valuable environment for data analysis. Many scientists and programmers export their data to Matlab to adopt it as a mechanism for generating publication-quality images.

Likewise, Octave [@gnu2020] incorporates a similar syntax for the equivalent kinds of graphics. The earliest versions of Octave used Gnuplot [@williams2017] as a backend for its graphics. Later, it added other backends, such as one based on FLTK [@spitzak2004; @fltk2020]. It now also provides a backend based on OpenGL. Julia [@bezanson2017] is yet another programming language where data visualization is a common part of the work, through its plotting packages.

Meanwhile, Python has increasingly matured as a powerful means for data analysis, with libraries such as Pandas [@mckinney2011] and Numpy [@walt2011]. Python provides a compromise between abstraction and performance by transparently integrating high-performance compiled code.

In this context, Matplotlib became a dominant tool that satisfied the demand for a Python graphics library. Matplotlib incorporates functions to plot anything directly on an `Axes` object. It also has [two coding styles](#two-styles-in-matplotlib). The object-oriented style is more natural to Python programmers. Given an `Axes` object `ax`, one can create a line plot from `x` and `y` by

```python
ax.plot(x, y)
```

## Two Styles in Matplotlib

Matplotlib has a syntax comparable to the Matlab graphics library, which simplifies the transition from Matlab to Python for data scientists. Differently from Matlab, though, Matplotlib supports two coding styles. The first coding style uses the object-oriented class methods while the second is a wrapper around these objects to make the plots available as free-standing functions. The second coding style is designed to emulate the Matlab environment for transitioning users. In the first versions of Matplotlib, Barrett et al. had a major express plan to conceive an interface as similar as possible to Matlab [@barrett2005].

## Backends in Other Libraries

Libraries such as Matplotlib, and languages with plotting capabilities, like Octave, usually have many backends for drawing objects, depending on the operating system and user demands. For interactive plots, these usually involve backends that are specific to the operating system.

## Networks and Toolboxes

It seems like Matplotlib has no special plot category for networks. In Python, this can be solved with NetworkX [@networkx2020]. It is also important to note that Matlab has innumerable astounding toolboxes for various categories of problems and these toolboxes tend to include graphics for their specific domains.
