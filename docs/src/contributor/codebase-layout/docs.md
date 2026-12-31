# `docs/`

`docs/` holds the website: the pages under `docs/src/`, the settings in `docs/mkdocs.yml` and the programs that write the pages that come from elsewhere. Nothing here installs. A page never keeps the C++ alone: it includes a file that the tests compile, under `tests/documentation/`, or the program itself, as the gallery pages do with `examples/gallery/`. A block that is not meant to compile says why in the `<!-- not tested: reason -->` line above it.

## Content That Belongs Elsewhere

| Content | Place |
| --- | --- |
| C++ that a page shows | A file under `tests/documentation/` or a program under [`examples/`](examples.md), which the page includes with `--8<--` |
| A script that checks the repository | [`utils/`](utils.md) |

## Contents

| Entry in `docs/` | Content |
| --- | --- |
| `src/` | The pages: `index.md`, `user/`, `contributor/`, `gallery/` and `reference/`. In `reference/`, the build writes the API, the literature, the glossary, the release notes and the contributors, and the other pages are written by hand |
| `mkdocs.yml` | The settings, the menu and the old addresses of the pages that moved |
| `build.py` | The build of the website |
| `mrdocs.yml`, `mrdocs/` | The API reference: the settings, the templates and the rules of the comments |
| `release_notes.py`, `contributors.py` | The pages of the release notes and the contributors |
| `downloads.py` | The reader of the GitHub lists that those pages show, with the last download of each list for a machine that cannot reach GitHub |
| `glossary.yml`, `literature.bib`, `contributors.yml` | The terms, the references and the names of the contributors |
| `extensions/` | Our Markdown extensions: the bibliography, the glossary, the literature and the links to the reference |
| `overrides/`, `tagfiles/` | The changes to the theme, and the names of cppreference for the links |
| `requirements.txt` | The Python packages of the website |

## Build Integration

`python3 docs/build.py` runs MrDocs for the API reference, then writes the literature, the glossary, the release notes and the contributors, and then builds the site with Zensical. `python3 docs/build.py --serve` opens a preview at `http://localhost:8000` that follows the edits.

* A new page is a Markdown file under `docs/src/`, with its line in the `nav` of `docs/mkdocs.yml`, or in `not_in_nav` when readers reach it another way. `utils/lint/check_menu.py` fails on a page that is in neither list.
* The build without `--serve` is strict: it fails on a link or an anchor that leads nowhere, on a page of the menu that does not exist, and on a page whose code includes a file that does not exist. `--serve` does not pass `--strict`, so a preview shows a page whose link is broken.
* Before MrDocs runs, the build removes the pages of the last run under `docs/src/reference/`, so the page of a name that is no longer in the headers does not stay. `docs/mrdocs/mrdocs.py` downloads the release of MrDocs that the project pins.

!!! guard "Guard"

    `utils/lint/lint.py` runs `check_menu.py` on the menu, `check_markdown_links.py` on the links, `check_snippets.py` on the code of the pages, `check_literature.py` on the citations, `check_rationale.py` on the pages of design rationale, `check_prose.py` on the wording and `check_gallery.py` on the gallery. Job `docs` builds the website, and job `publish-docs` publishes it.
