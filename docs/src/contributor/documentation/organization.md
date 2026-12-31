# Organization

The place of each kind of content, and the decisions behind the shape of the website. A page that follows them does not undo an earlier choice.

## Places for Content

| Content | Section | Page |
| --- | --- | --- |
| A task that many readers have, in no field in particular | [Common Scenarios](../../user/common-scenarios/benchmarks.md) | [Benchmarks](../../user/common-scenarios/benchmarks.md) |
| The problem of one field | [Advanced Scenarios](../../user/advanced-scenarios/finance.md) | [Finance](../../user/advanced-scenarios/finance.md) |
| An idea of the library, such as a figure | [User Guide](../../user/figures/first-figure.md) | [First Figure](../../user/figures/first-figure.md) |
| One plot type with its code | [Gallery](../../gallery/line-plots/line-plot/index.md) | [Line Plot](../../gallery/line-plots/line-plot/index.md) |
| A fact to look up | [Reference](../../reference/design-rationale/index.md) | The API, the decisions, the research, the terms, the release notes |
| A rule of a change | [Project Invariants](../project-invariants/index.md) | [Menu](../project-invariants/documentation.md#menu), [Text of the Pages](../project-invariants/documentation.md#text-rules) |
| A feature added to the library | [How To](../how-to/new-plot-type.md) | [New Plot Type](../how-to/new-plot-type.md) |

## Decisions and Their Checks

| Decision | Reason | Check |
| --- | --- | --- |
| The User Guide follows the order in which a reader needs the ideas, with Figures and Subplots before the plot types | Each idea uses the ones before it, and the plot types are a list to pick from | Review |
| The Gallery holds the examples, and a Guide includes them instead of repeating them | One picture and one program for each plot, with no second copy to drift | `utils/lint/check_gallery.py`, `utils/lint/check_snippets.py` |
| A scenario starts from the problem of a person, with a figure that changes while the program runs | A reader recognizes their own work, and sees the results as the work goes, not at the end | Review |
| One page holds the whole reason for a design, and a Guide shows a box with a part of it | Two copies of a reason drift apart, and one of them ends up wrong | `utils/lint/check_rationale.py` |
| Research on other work stays out of the Design Rationale | Research is true of any library, and a decision is Matplot++'s own | Review |
| Every page is in the menu | A page outside the menu is found only by a search | `utils/lint/check_menu.py` |
| A fact has one home, and the other pages link to it | A copied fact goes stale in one of its two places | Review |
| The Installation page offers no package of Matplot++ from a package manager | We do not control those packages, and their commands age in our page | Review |
| The Gallery keeps its order and its pages | Readers and other websites link to the examples | `utils/lint/check_gallery.py`, Review |
| The Guides have no pages for what the library cannot do, such as saving an animated file | The features can come later, and a list of gaps goes stale | Review |
| The Advanced Scenarios with the most readers come first, starting with Finance and Scientific Research | Most readers find their own field sooner | Review |
| The API reference, the Literature, the Glossary, the Release Notes and the Contributors are written by the build from a source file | A list of symbols, citations, terms, releases or names kept by hand goes stale | `utils/lint/check_reference.py`, `utils/lint/check_literature.py`, the `docs` job |

## Pages with the Details

| Page | Content |
| --- | --- |
| [Text of the Pages](../project-invariants/documentation.md#text-rules) | Noun titles, no questions, and the structure of the text |
| [Code in the Pages](../project-invariants/documentation.md#code-in-the-pages) | The C++ of the pages, from files that CI compiles |
| [Design Rationale](../project-invariants/documentation.md#rationale) | The three parts of a decision, and the box a Guide shows |
| [Citations and Terms](../project-invariants/documentation.md#literature) | The keys and the terms that a page links to |
| [Menu](../project-invariants/documentation.md#menu) | The list that every page is in |
| [Website](website.md) | The parts of the site, and the command that builds them |
| [Codebase Layout](../codebase-layout/index.md) | The place of each file and directory |
| [Project Invariants](../project-invariants/index.md) | Every rule that CI checks, with the check of each one |
