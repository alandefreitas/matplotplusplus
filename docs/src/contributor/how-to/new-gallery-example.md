# New Gallery Example

The office voted on lunch, and the result deserves a pie chart, or a pizza chart. Nobody asked for this example. The files are real.

## Files

| Step | File | Change |
| --- | --- | --- |
| 1 | `examples/gallery/data_distribution/pie/pie_7.cpp` | The program, new. The name is the plot type and the next free number |
| 2 | `examples/gallery/data_distribution/pie/CMakeLists.txt` | One line that builds it and runs it as a test |
| 3 | `docs/src/user/examples/data_distribution/pie` | `pie_7.svg` and `pie_7_thumb.png`, made by a program |
| 4 | `docs/src/gallery/data-distribution/pie-chart/office-lunch.md` | The page, new |
| 5 | `index.md` of the same directory | One line in the list of pie examples |
| 6 | `docs/mkdocs.yml` | One line in the menu |

An example that is not for the gallery goes in another directory of `examples/`, and needs no page.

## Code

Keep the program short, with `#include <matplot/matplot.h>`, `using namespace matplot` and `show()` at the end of `main`. These are its lines:

```cpp
--8<-- "tests/documentation/new_gallery_example.cpp:program"
```

The line of the `CMakeLists.txt`, with a test that runs with `MATPLOT_BACKEND=headless_gnuplot`, so no window opens:

```cmake
add_matplot_example(example_pie_7 pie_7.cpp)
```

The picture needs `rsvg-convert`, from `librsvg` in Homebrew or `librsvg2-bin` in Ubuntu. The program `generate_examples` runs the example with the [headless backend](../../user/backends.md#pictures), so no window opens:

```bash
cmake --preset debug
cmake --build build/debug --parallel 4 --target example_pie_7 generate_examples
build/debug/utils/generate_examples/generate_examples
```

* **Existing pictures**: an example with a picture is not run. Delete the picture and its thumbnail for a new version.
* **Large pictures**: the program keeps a PNG if the SVG is more than twice its size, and the page links to the `.png` file.

The page has a title, a sentence or two, the picture and the program. Copy the page of [another pie example](../../gallery/data-distribution/pie-chart/labels.md) and change these four parts. The path of the program is there twice: the title of the code block and the `--8<--` line, which copies the code into the website. The lines of steps 5 and 6:

```markdown
- [![](../../../user/examples/data_distribution/pie/pie_7.svg){ loading=lazy } Office lunch](office-lunch.md)
```

```yaml
- Office lunch: gallery/data-distribution/pie-chart/office-lunch.md
```

## Result

![A pie chart of the office lunch, with the slice of pineapple pulled out](../img/office-lunch.svg)

## Tests

* The program itself, as the test `example_pie_7`.
* `python3 -I utils/lint/lint.py`, with three checks of examples:

| Check | Rule |
| --- | --- |
| `check_gallery.py` | A page with the code for every program of `examples/gallery` |
| `check_menu.py` | Every page in the menu |
| `check_markdown_links.py` | Every link, picture and `--8<--` line with a target in the repository |

## Pages to Update

* The new page, the `index.md` of its directory and `docs/mkdocs.yml`, as in the steps above.
