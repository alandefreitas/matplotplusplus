# Code in the Pages

The C++ in the User Guide, the Contributor Guide and the pages of `docs/src/reference/design-rationale` and `docs/src/reference/research` lives in `tests/documentation`, where it is compiled and run as a test. Pages can also include whole examples from `examples/gallery`. The whole programs of the common scenarios live in `examples/scenarios`, which is built with the examples. The program of the installation page is in `tests/integration`, which CI builds against the installed library. A file marks each part a page shows:

<!-- not tested: the marks around a section -->
```cpp
// ;--8<-- [start:range]
set<int> y = {6,3,8,2,5};
plot(y);
// ;--8<-- [end:range]
```

The page includes the section by its name, and the indentation of the section is removed:

````markdown
```cpp
;--8<-- "tests/documentation/data_arguments.cpp:range"
```
````

A new `.cpp` file in that directory becomes a test on its own. It should open no window and need no gnuplot, so start it with `figure_no_backend(true)` and keep that line outside the sections. Code that shows, saves or resizes a figure, or asks for its size, goes in a function of the same file that `main` does not call, so it is compiled and not run.

A block that is not meant to compile, such as a signature or the wrong way to do something, says why in the line before it:

````markdown
<!-- not tested: a signature -->
```cpp
line_handle plot(const std::vector<double> &y);
```
````

CI checks the blocks each change touches. To check your branch against `master`:

```bash
python3 -I utils/lint/lint.py
```
