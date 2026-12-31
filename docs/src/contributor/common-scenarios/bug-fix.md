# Bug Fix

You give a plot a title with two lines, and the second line does not appear. This page follows that bug from the report to the commit. The bug was real, and the fix is in the library.

## The Report

Start with the shortest program that shows the bug:

```cpp
--8<-- "tests/documentation/bug_fix.cpp:report"
```

Gnuplot prints `Unexpected }`, and the figure has only the first line of the title:

![The title of the report before the fix](../img/title-line-break-before.svg)

A title with one line works, so the problem is the line break.

## The Commands

The library sends commands to Gnuplot. An [option of the build](../getting-started/environment.md#cmake-options) prints them. Use a separate build directory for it, because CMake remembers the option:

```bash
cmake --preset debug -B build/trace -D MATPLOT_TRACE_GNUPLOT_COMMANDS=ON
cmake --build build/trace --parallel 4
```

Run the program of the report with this build of the library, and look for the title in the output. Before the fix, it was:

```text
set title "{/:Bold one
two}" enhanced
```

A line break ends a Gnuplot command, so Gnuplot reads two broken commands. The function `escape`, in `src/matplot/util/common.cpp`, prepares the text of a title for Gnuplot. The fix starts there.

## The Test

Write the test before the fix. This one replaces Gnuplot with a `recorder`, a backend that only keeps the commands. The test needs no window and no Gnuplot:

```cpp
--8<-- "tests/documentation/bug_fix.cpp:test"
```

The test fails now, and passes after the fix.

The full test is `tests/core/line_breaks.cpp`. It also covers the other texts of a figure: legend titles, axis labels, the window title and the labels of a graph.

## The Fix

Before the fix, `escape` changed only the quotes. Now it also writes a line break as `\n`, which Gnuplot understands:

```diff
-        std::regex_replace(std::back_inserter(escaped), label.begin(), label.end(), std::regex("\""), "\\\"");
+        // A line break would end the gnuplot command, so it is written as \n
+        for (size_t i = 0; i < label.size(); ++i) {
+            const char c = label[i];
+            if (c == '\r' && label.substr(i + 1, 1) == "\n") {
+                continue;
+            }
+            if (c == '"') {
+                escaped += "\\\"";
+            } else if (c == '\n') {
+                escaped += "\\n";
+            } else {
+                escaped += c;
+            }
+        }
```

Now both lines appear, but only the first one is bold. Gnuplot ends the style `{/:Bold ...}` at the line break. A new function gives each line its own style:

```diff
+    std::string enhanced_group(std::string_view style, std::string_view text) {
+        const std::string open = "{/:" + std::string(style) + " ";
+        std::string group = open;
+        for (size_t i = 0; i < text.size(); ++i) {
+            if (text[i] != '\\' || i + 1 == text.size()) {
+                group += text[i];
+            } else if (text[++i] == 'n') {
+                group += "}\\n" + open;
+            } else {
+                // another escape sequence, such as a quote or a backslash
+                group += '\\';
+                group += text[i];
+            }
+        }
+        return group + "}";
+    }
```

The titles of figures, subplots and legends use the new function, and so do the axis labels. The window title has no style, so it uses only `escape`.

Two lines also need more room. The function `calculate_margins`, in `src/matplot/core/axes_type.cpp`, counts the lines of the title and moves the top of the plot down. It does not move axes with a position set by the user. The commands after the fix:

| Title | `set title` | `set tmargin at screen` |
| --- | --- | --- |
| `one` | `"{/:Bold one}" enhanced` | 0.925 |
| `one\ntwo` | `"{/:Bold one}\n{/:Bold two}" enhanced` | 0.886 |

The program of the report now draws both lines:

![The title of the report after the fix](../img/title-line-break-after.svg)

## The Change Ready to Send

| Part | Content |
| --- | --- |
| Title | `fix: line breaks in titles` |
| Body | The behavior before the fix, and the behavior now |
| Files | `src/matplot/util/common.cpp`, `src/matplot/core/axes_type.cpp`, `src/matplot/core/axis_type.cpp`, `src/matplot/core/figure_type.cpp`, `include/matplot/util/common.h` |
| Test | `tests/core/line_breaks.cpp` |
| Checks | `python3 -I utils/lint/lint.py`, and the tests of the library |

## Next Pages

| Goal | Page |
| --- | --- |
| Send the fix | [Developer Workflow](../developer-workflow.md) |
| Find the file of each part | [Codebase Layout](../codebase-layout.md) |
| Add an example to the gallery | [New Gallery Example](new-gallery-example.md) |
