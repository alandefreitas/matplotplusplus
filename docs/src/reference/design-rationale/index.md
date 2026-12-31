# Design Rationale

The decisions behind Matplot++. Each page has a decision and its reasons, the rule for contributors, and the effect on users. Studies of other libraries and tools are in [Research](../research/index.md).

| Page | Decision |
| --- | --- |
| [Design Goals](design-goals.md) | The purpose of the library, and the tasks it should make easy |
| [A Native C++ Library](native-cpp-library.md) | A library in C++ instead of bindings, exported data, GUI widgets or raw Gnuplot |
| [Functions and Objects](functions-and-objects.md) | Every plot as a free-standing function and as a method |
| [Reactive Figures](reactive-figures.md) | Figures that draw on each change, or only on request |
| [Any Range as Data](any-range-as-data.md) | Plots of any range of values convertible to `double` |
| [Method Chaining](method-chaining.md) | Changes to a plot in one chain of calls |
| [A Separate Backend Interface](backend-interface.md) | Objects apart from the code that draws them |
| [Gnuplot by Default](gnuplot-by-default.md) | Gnuplot, and not OpenGL, as the default way to draw figures |
