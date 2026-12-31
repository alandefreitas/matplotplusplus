# Website

One command generates the API reference, puts it together with the pages, and writes the HTML to `docs/site`. It needs Python 3.11 or later, because of Zensical, which writes the HTML. Run it from the root of the repository:

```bash
python3 -m venv .venv
.venv/bin/pip install -r docs/requirements.txt
.venv/bin/python docs/build.py
```

To see your changes while you write, use `--serve` and open <http://localhost:8000>:

```bash
.venv/bin/python docs/build.py --serve
```

The first step takes most of the time. With `--keep-reference`, the command uses the reference of the last run, so use it when you did not change a header. The Literature and Glossary pages are made when the command starts, so start it again after you add an entry.

| Part | Source | Made by |
| ---- | ------ | ------- |
| Guides and gallery | The pages in `docs/src` | You |
| API reference | The comments in `include/` | [MrDocs](https://www.mrdocs.com), with the settings in `docs/mrdocs.yml` |
| Literature and Glossary | `docs/literature.bib` and `docs/glossary.yml` | `docs/build.py` |
| Release Notes | The releases on GitHub | `docs/build.py` |
| Contributors | The contributors of the repository on GitHub, with their names in `docs/contributors.yml` | `docs/build.py` |
| HTML | All of them, with the settings in `docs/mkdocs.yml` | [Zensical](https://zensical.org) |

MrDocs needs CMake and a C++ compiler. The command downloads the release we use to `build/mrdocs`. If you have that release, set `MRDOCS` to the path of the program and nothing is downloaded.

Git ignores `docs/site` and the generated pages of `docs/src/reference`. Do not edit them, because the next run replaces them.

## API reference

The reference comes from the comments of the public headers, which look like this:

```cpp
--8<-- "tests/documentation/website.cpp:comment"
```

CI checks that every public symbol has a comment with a summary, its parameters and its return value. To check it on your computer:

```bash
python3 -I utils/lint/check_reference.py
```

* **Overloads**: an overloaded function has one page for all of them. Its summary comes from their comments when they say the same thing. Otherwise, the check asks for a summary in `docs/mrdocs/extensions/overloads.js`.
* **Hidden names**: names that users do not need are listed in `docs/mrdocs.yml`. A name in `implementation-defined`, such as `matplot::detail`, has no page, and signatures show it as `/* implementation-defined */`. A name in `see-below`, such as `matplot::NotAxesHandle`, keeps its page and its comment, without the implementation.
* **Addresses**: the address of a page depends only on the headers, so links from other websites keep working. For example, `reference/matplot/plot/` has all the overloads of the function, and `reference/matplot/plot-1/` has the first one in the header. The criteria are in `docs/mrdocs/extensions/pretty-anchors.js`, and the build stops if two pages still have the same address.

### Links to the reference

A name in backticks becomes a link when it is in our reference or in [cppreference](https://en.cppreference.com). Links to cppreference open in a new tab.

| You write | It links to |
| --------- | ----------- |
| `` `plot` `` or `` `plot(x, y)` `` | `plot(x, y)`, with all its overloads |
| `` `line` object `` or `` `line` class `` | `line` object, the type and not the function |
| `` `histogram::normalization` `` | `histogram::normalization`, a member of a class |
| `` `std::vector` `` or `` `vector<double>` `` | `vector<double>` in cppreference |
| `` `<vector>` `` | `<vector>`, the header, in cppreference |
| `` [the line][matplot::line_handle] `` | [the line][matplot::line_handle], with your own text |
| `` `plot`{ .no-link } `` | `plot`{ .no-link }, no link |

A member needs the name of its class, because many classes have a `line_width`. Names of the standard library need the `std::` or template arguments. A name in backticks that is not in the lists stays as code. In a link with your own text, an unknown name stops the build, for example after a function is renamed.

The links come from `docs/extensions/reference_links.py`. The names of our reference are in `docs/src/reference/reference.tag.xml`, which MrDocs writes, and those of cppreference are in `docs/tagfiles`.

## Animated Pictures

The pages of the common and advanced scenarios show a GIF of a program while it runs. `utils/record_gif.py` makes it from the program as it is, with no window on the screen. It needs gnuplot and ffmpeg, on Linux or macOS.

Build the examples with `-D MATPLOTPP_BUILD_EXAMPLES=ON`, then:

```bash
python3 utils/record_gif.py build/examples/scenarios/example_scenario_simulation docs/src/user/img/simulation/simulation.gif
```

* **Frames**: each `draw()` of one figure is one frame, and the figure must be quiet.
* **Options**: `--help` lists the ones for the speed, size and colors.
* **Pauses**: a program that pauses between frames skips the pause when the output format of its backend is `dumb`, as in the tests.
* **Size**: keep each file under about 500 kB.

## Gallery

Each plot of the gallery is a page in `docs/src/gallery`, by category and type. For example, `gallery/line-plots/line-plot/line-styles.md` shows the picture and the code of `examples/gallery/line_plot/plot/plot_4.cpp`.

CI checks that every example in `examples/gallery/` has a page. [New Gallery Example](../common-scenarios/new-gallery-example.md) goes through the program, the picture and the page of one, and the linters of the repository check the rest:

```bash
python3 -I utils/lint/lint.py
```
