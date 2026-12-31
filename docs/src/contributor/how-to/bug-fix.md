# Bug Fix

A line with `cups_of_coffee(0)` still trembles. The [property](new-property.md) is invented, and so is the bug. The steps and the files are real.

## Files

| Step | File | Change |
| --- | --- | --- |
| 1 | A program of a few lines | The bug, in the shortest form |
| 2 | `tests/axes_objects` and its `CMakeLists.txt` | A test that fails, and its target |
| 3 | `src/matplot/axes_objects/line.cpp` | The fix |
| 4 | The commit | `fix: tremble of a line with no coffee`, with a body that gives the behavior before and now |

## Code

Start with the shortest program that shows the bug:

```cpp
--8<-- "tests/documentation/bug_fix.cpp:report"
```

The library sends commands to Gnuplot. An [option of the build](../getting-started/environment.md#cmake-options) prints them, and the data of the line shows values that the program never gave. Use a separate build directory, because CMake remembers the option:

```bash
cmake --preset debug -B build/trace -D MATPLOT_TRACE_GNUPLOT_COMMANDS=ON
cmake --build build/trace --parallel 4
```

Run the program of the report with this build of the library, and look for the data of the line in the output.

Write the test before the fix. It compares the line with a plain one, with no window and no Gnuplot:

```cpp
--8<-- "tests/documentation/bug_fix.cpp:test"
```

A test of the commands of a whole figure can give the figure a `recorder`, the backend of `tests/core/recorder.h`, which only keeps them.

The target of such a test in `tests/axes_objects/CMakeLists.txt`:

```cmake
add_executable(matplot_coffee_test coffee.cpp)
target_link_libraries(matplot_coffee_test PRIVATE matplot)
target_include_directories(matplot_coffee_test
                           PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../core)
maybe_target_pedantic_warnings(matplot_coffee_test)
add_test(NAME coffee COMMAND matplot_coffee_test)
set_tests_properties(coffee PROPERTIES ENVIRONMENT "GNUTERM=dumb")
```

The test fails, so the bug is in the code. The cause is a first cup that nobody poured:

```diff
-        const double shake = 0.03 * (cups_ + 1);
+        const double shake = 0.03 * cups_;
```

## Result

Before the fix, the test prints:

```text
A line with 0 cups should not tremble
```

After the fix, it passes. Then `ctest --preset debug` runs all the tests, and `python3 -I utils/lint/lint.py` the linters.

## Tests

* The test of the report, which failed before the fix.
* The values near the edge, such as one cup.
* A property of the [drawing calls](new-backend.md#kinds-of-backend) needs a test of the vertices too.

## Pages to Update

* Usually none, because the pages show the behavior after the fix.
* A page that describes the wrong behavior. Search `docs/src` for the name of the function.
* No changelog: CI writes the release notes from the commit titles, as in [Developer Workflow](../developer-workflow.md#commit).
