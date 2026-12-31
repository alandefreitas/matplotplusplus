# New Gallery Example

You drew two stair plots in one figure, and it took you a while to find the way to name them in a legend. The gallery has ten stair examples, and none of them has a legend. This page adds yours as number eleven.

## The Program

The programs are in `examples/gallery/<category>/<type>`. The name of the file is the plot type and the next free number, so this one is `stairs_11.cpp`. Keep the program short, and end it with `show()`:

<!-- not tested: the program this page adds to examples/gallery -->
```cpp title="examples/gallery/line_plot/stairs/stairs_11.cpp"
#include <cmath>
#include <matplot/matplot.h>

int main() {
    using namespace matplot;

    std::vector<double> x = linspace(0, 3 * pi, 20);
    std::vector<double> y1 = transform(x, [](double x) { return sin(x); });
    std::vector<double> y2 = transform(x, [](double x) { return cos(x); });

    std::vector<std::vector<double>> y = {y1, y2};
    auto h = stairs(x, y);
    h[0]->display_name("sin");
    h[1]->display_name("cos");
    legend();

    show();
    return 0;
}
```

## The Files

The change has four new files, and one new line in three others:

| File | Content |
| --- | --- |
| `examples/gallery/line_plot/stairs/stairs_11.cpp` | The program, new |
| `examples/gallery/line_plot/stairs/CMakeLists.txt` | One line that builds the program and runs it as a test |
| `docs/src/user/examples/line_plot/stairs/stairs_11.svg` | The picture, new |
| `docs/src/user/examples/line_plot/stairs/stairs_11_thumb.png` | A small copy of the picture, new |
| `docs/src/gallery/line-plots/stairs/steps-and-a-legend.md` | The page, new |
| `docs/src/gallery/line-plots/stairs/index.md` | One line in the list of stair examples |
| `docs/mkdocs.yml` | One line in the menu |

An example that is not for the gallery goes in another directory of `examples/`, and needs no page.

## The Build

Add the program to the `CMakeLists.txt` in its directory. The name of the target is `example_` and the name of the program:

```cmake title="examples/gallery/line_plot/stairs/CMakeLists.txt"
add_matplot_example(example_stairs_11 stairs_11.cpp)
```

This line also makes the program a test. The test runs with `GNUTERM=dumb`, so it opens no window.

## The Picture

The program `generate_examples` runs your example and saves its picture. It needs `rsvg-convert`, from the package `librsvg` in Homebrew or `librsvg2-bin` in Ubuntu. Use a separate build directory, because `show()` does not wait in this build:

```bash
cmake --preset debug -B build/pictures -D MATPLOTPP_BUILD_FOR_DOCUMENTATION_IMAGES=ON
cmake --build build/pictures --parallel 4 --target example_stairs_11 generate_examples
build/pictures/utils/generate_examples/generate_examples
```

* **Result**: the picture and its thumbnail, in `docs/src/user/examples/line_plot/stairs`.
* **Other examples**: an example that has a picture is not run, and its picture does not change.
* **New version of a picture**: delete the old picture and its thumbnail, then run the program again.
* **Large pictures**: the program keeps a PNG if the SVG is more than twice its size. The page then links to the `.png` file.

## The Page

Copy the page of another stair example, such as [Step styles](../../gallery/line-plots/stairs/step-styles.md), to `steps-and-a-legend.md`. Change its four parts:

| Part | Content |
| --- | --- |
| Title | The name of the example, such as `# Steps and a legend` |
| Paragraph | One or two sentences on the plot, such as "Two stair plots, with their names in a legend." |
| Picture | The path of `stairs_11.svg`, from the directory of the page |
| Program | The path of `stairs_11.cpp`, from the root of the repository, in two places: the title of the code block and the `--8<--` line |

The website copies the code from the program, so the page never shows an old version. Then add the example to the list of stair examples:

```markdown title="docs/src/gallery/line-plots/stairs/index.md"
- [![](../../../user/examples/line_plot/stairs/stairs_11.svg){ loading=lazy } Steps and a legend](steps-and-a-legend.md)
```

## The Menu

Add the page to the menu, after the other stair examples:

```yaml title="docs/mkdocs.yml"
        - Steps and a legend: gallery/line-plots/stairs/steps-and-a-legend.md
```

## The Checks

Run the linters:

```bash
python3 -I utils/lint/lint.py
```

Three of the [linters](../project-invariants/index.md) check an example:

| Check | Rule |
| --- | --- |
| `check_gallery.py` | Every program of `examples/gallery` has a page with its code |
| `check_menu.py` | Every page is in the menu |
| `check_markdown_links.py` | Every link, picture and `--8<--` line leads to a file of the repository |

## Next Pages

| Goal | Page |
| --- | --- |
| Send the example | [Developer Workflow](../developer-workflow.md) |
| Find the file of each part | [Codebase Layout](../codebase-layout.md) |
| Find the section of a page | [Organization](../documentation/organization.md) |
| Fix a bug of the library on the way | [Bug Fix](bug-fix.md) |
