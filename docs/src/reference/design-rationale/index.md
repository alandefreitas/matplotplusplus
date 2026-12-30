# Design Rationale

Why some things in Matplot++ are the way they are. Each page tells a decision and its reasons, the rule for contributors, and what it means for users. What we studied before deciding is in [Research](../research/index.md).

- [Design Goals](design-goals.md): what the library is for, and what it should make easy
- [A Native C++ Library](native-cpp-library.md): why not bindings, exported data, GUI widgets or raw Gnuplot
- [Functions and Objects](functions-and-objects.md): every plot as a free-standing function and as a method
- [Reactive Figures](reactive-figures.md): figures that draw on each change, or only when asked
- [Any Range as Data](any-range-as-data.md): plotting any range of values convertible to `double`
- [Method Chaining](method-chaining.md): changing a plot with one chain of calls
- [A Separate Backend Interface](backend-interface.md): why the objects do not draw themselves
- [Gnuplot by Default](gnuplot-by-default.md): why Gnuplot draws the figures, and why not OpenGL
