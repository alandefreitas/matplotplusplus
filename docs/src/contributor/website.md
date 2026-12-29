# Website

One command generates the API reference, puts it together with the pages, and writes the HTML to `docs/site`. Run it from the root of the repository:

```bash
python3 -m venv .venv
.venv/bin/pip install -r docs/requirements.txt
.venv/bin/python docs/build.py
```

To see your changes while you write, use `--serve` and open <http://localhost:8000>:

```bash
.venv/bin/python docs/build.py --serve
```

The first step takes most of the time. With `--keep-reference`, the command uses the reference of the last run, so use it when you did not change a header.

| Part | Source | Made by |
| ---- | ------ | ------- |
| Guides and gallery | The pages in `docs/src` | You |
| API reference | The comments in `include/` | [MrDocs](https://www.mrdocs.com), with the settings in `docs/mrdocs.yml` |
| HTML | Both, with the settings in `docs/mkdocs.yml` | [Zensical](https://zensical.org) |

MrDocs needs CMake and a C++ compiler. The command downloads the release we use to `build/mrdocs`. If you have that release, set `MRDOCS` to the path of the program and nothing is downloaded.

Git ignores `docs/src/reference` and `docs/site`. Do not edit the pages there, because the next run replaces them.

## API reference

The reference comes from the comments of the public headers, which look like this:

```cpp
/** Set the width of the line

    The value is the gnuplot linewidth of the line element. The
    figure is redrawn.

    @param line_width Width of the line (default 0.5)
    @return Reference to this object, so calls can be chained
*/
```

CI checks that every public symbol has a comment with a summary, its parameters and its return value. To check it on your computer:

```bash
python3 -I utils/lint/check_reference.py
```

An overloaded function has one page for all its overloads. Its summary comes from the comments of the overloads when they say the same thing. When they do not, the check asks for a summary in `docs/mrdocs/extensions/overloads.js`.

Names that users do not need are listed in `docs/mrdocs.yml`. A name in `implementation-defined`, such as `matplot::detail`, has no page, and signatures show it as `/* implementation-defined */`. A name in `see-below`, such as `matplot::NotAxesHandle`, keeps its page and its comment, without the implementation.

### Links to the reference

To link a page to the reference, use the complete C++ name:

```markdown
The function [`plot`][matplot::plot] returns a [`line_handle`][matplot::line_handle].
```

The function [`plot`][matplot::plot] returns a [`line_handle`][matplot::line_handle].

A member has its class in the name, such as `matplot::axes_type::plot`. For an overloaded function, the link opens the page with all the overloads. The build fails when a name is not in the reference, for example after a function is renamed.

The links come from `docs/extensions/reference_links.py`, which reads the list of names that MrDocs writes to `docs/src/reference/reference.tag.xml`.

## Gallery

Each plot of the gallery is a page in `docs/src/gallery`, by category and type. For example, `gallery/line-plots/line-plot/line-styles.md` shows the picture and the code of `examples/gallery/line_plot/plot/plot_4.cpp`. To add a plot:

1. Add the example to `examples/gallery/` and its picture to the same category in `docs/src/user/examples/`.
2. Copy a page of the same type and change its title, picture, code and first paragraph.
3. Add the page to the `index.md` of its type and to the menu in `docs/mkdocs.yml`.

CI checks that every example in `examples/gallery/` has a page. An example that is not for the gallery goes in another directory of `examples/`. To check your branch against `master`:

```bash
python3 -I utils/lint/lint.py
```
