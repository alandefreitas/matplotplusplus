# Migration Notes

A new design of the library is in progress, over time. A symbol that is going to change is marked as [deprecated](https://en.cppreference.com/w/cpp/language/attributes/deprecated) first, so your compiler can tell you. No symbol is marked as deprecated today.

When you update to a new version:

1. Read the [Release Notes](../../reference/release-notes.md).
2. Build with compiler warnings on. A deprecated symbol gives a warning on the line that uses it.

## Coming from Matplotlib or Matlab

The names are close to both. Here are the same calls side by side, after `using namespace matplot;`:

| To | Matplotlib | Matlab | Matplot++ |
|----|------------|--------|-----------|
| Draw a line | `plt.plot(x, y)` | `plot(x, y)`{ .no-link } | `plot(x, y);` |
| Draw a dashed red line | `plt.plot(x, y, "r--")` | `plot(x, y, 'r--')`{ .no-link } | `plot(x, y, "r--");` |
| Keep the plots already there | the default | `hold on`{ .no-link } | `hold(on);` |
| Draw points | `plt.scatter(x, y)` | `scatter(x, y)`{ .no-link } | `scatter(x, y);` |
| Draw bars | `plt.bar(x, y)` | `bar(x, y)`{ .no-link } | `bar(x, y);` |
| Draw a histogram | `plt.hist(y)` | `histogram(y)`{ .no-link } | `hist(y);` |
| Name the x axis | `plt.xlabel("x")` | `xlabel('x')`{ .no-link } | `xlabel("x");` |
| Set the title | `plt.title("t")` | `title('t')`{ .no-link } | `title("t");` |
| Set the x limits | `plt.xlim(0, 10)` | `xlim([0 10])`{ .no-link } | `xlim({0, 10});` |
| Add a legend | `plt.legend(["a", "b"])` | `legend('a', 'b')`{ .no-link } | `legend({"a", "b"});` |
| Select the first of two subplots | `plt.subplot(2, 1, 1)` | `subplot(2, 1, 1)`{ .no-link } | `subplot(2, 1, 0);` |
| Save to a file | `plt.savefig("plot.png")` | `saveas(gcf, 'plot.png')`{ .no-link } | `save("plot.png");` |
| Show the window | `plt.show()` | not needed | `show();` |

Watch out for these:

* `subplot` [counts the cells](../axes-and-subplots/subplots.md) from 0, not from 1.
* A new plot replaces the one before, unless you call `hold(on)`.
* `show()` waits until you press Enter in the console.

[Basic Usage](basic-usage.md) builds a first program with these calls.
