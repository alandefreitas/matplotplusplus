# Design Rationale

The reasons behind the choices of Matplot++. A guide tells you how to use the library, with a short box where a choice affects you. This section has the whole reason, and the rule that a new change follows. Studies of other libraries and tools are in [Research](../research/index.md).

## Decisions

* A common plot takes [one function call](design-goals.md).
* The library is [written in C++](native-cpp-library.md), not bound to a library of another language.
* Every plot is both a [free function and a method](functions-and-objects.md).
* A figure [draws on each change](reactive-figures.md), or only on request.
* A plot takes [any range of values](any-range-as-data.md) that converts to `double`.
* Setters of plot objects [return the object](method-chaining.md), so calls chain.
* The objects of a plot are [apart from the backend](backend-interface.md) that draws them.
* [Gnuplot draws by default](gnuplot-by-default.md), through a pipe.
