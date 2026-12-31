# Project Invariants

The rules that each change keeps, and the check of each one.

| Rule | Check | Page |
| --- | --- | --- |
| Only listed entries at the top level | `utils/lint/check_layout.py` | [Codebase Layout](../codebase-layout/index.md) |
| Links to files that exist | `utils/lint/check_markdown_links.py` | [Markdown Links](markdown-links.md) |
| Every page in the menu | `utils/lint/check_menu.py` | [Menu](menu.md) |
| A gallery page for every gallery example | `utils/lint/check_gallery.py` | [Gallery](../documentation/website.md#gallery) |
| C++ of the pages from compiled files | `utils/lint/check_snippets.py` | [Code in the Pages](code-in-the-pages.md) |
| Code of the pages that compiles and runs | Tests `documentation_*` | [Code in the Pages](code-in-the-pages.md) |
| Every reference cited, and no repeated key | `utils/lint/check_literature.py` | [Citations and Terms](citations-and-terms.md) |
| Three parts in each page of design rationale | `utils/lint/check_rationale.py` | [Design Rationale](design-rationale.md) |
| Plain text: noun titles, no questions, no walls of text | `utils/lint/check_prose.py` | [Text of the Pages](prose.md) |
| The design rules of the library code, such as `touch` and not `draw` in a setter | Review | [Design Rationale](design-rationale.md) |
| Tests that pass | `ctest`, in the GCC coverage entry of job `build` | [Tests](../developer-workflow.md#tests) |
| A complete comment for every public symbol | `utils/lint/check_reference.py`, job `docs` | [API Reference](../documentation/website.md#api-reference) |
| A website with no warning | Job `docs` | [Website](../documentation/website.md) |
| No compiler warning | Pedantic warnings, job `build` | [CMake Options](../getting-started/environment.md#cmake-options) |
| An installed library that projects find as `matplot` and `Matplot++`, and support for `FetchContent` | Job `build` | [CI Jobs](../developer-workflow.md#ci-jobs) |
| A working `bootstrap.py` | Job `bootstrap` | [CI Jobs](../developer-workflow.md#ci-jobs) |

`utils/lint/lint.py` runs the linters that need no build, which are all of the above but `check_reference.py`:

```bash
python3 -I utils/lint/lint.py
```
