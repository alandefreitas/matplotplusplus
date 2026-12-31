# Layout

The shape of the repository. [Codebase Layout](../codebase-layout/index.md) has the place of each file and directory, and these rules keep the tree and that page together.

## Entries of the Top Level { #layout }

A reader who opens the repository sees the directories of the project and nothing else, so a new directory at the top level is a decision, not a detail of a change. The top level holds the entries of the lists in `utils/lint/check_layout.py`, and the check reads each list as the source of truth.

A directory that no list names fails:

```text
layout: notes/: tracked at the top level but not in the layout lists of utils/lint/check_layout.py
```

The fix is a place under a directory that is allowed, or the entry in the lists and in the tables of [Codebase Layout](../codebase-layout/index.md) in the same commit.

!!! guard "Guard"

    `utils/lint/check_layout.py`, the `layout` guard of `lint.py`, names the entries that break the rule, such as a new entry that no list has, or a listed one that was removed. It reports only the problems that your branch adds, and `--all` judges the whole tree. The check also compares the lists with the tables of the page, so an entry in one and not the other fails.

## No README in a Directory With a Page { #readme }

The documentation page of a directory holds what a README of that directory would hold, and one of the two copies would go stale. The eight directories of the top level, `include/matplot/` and `src/matplot/` have no `README.md`.

A README in one of them fails:

```text
layout: include/matplot/README.md: not allowed, the page docs/src/contributor/codebase-layout/include.md is the source
```

The fix is the text in the page that describes the directory.

!!! guard "Guard"

    `utils/lint/check_layout.py`, the `layout` guard of `lint.py`, reads the eight directories of the top level, `include/matplot`, `src/matplot` and the top of each C++ project, and nothing deeper. It leaves a `README.md` inside a directory further down alone. The check also reports a directory without a page and a page without a directory.

## Layout of C++ Projects { #project-roots }

A C++ project is read like the root of the repository: its top level holds the directories and files the layout allows, plus a `CMakeLists.txt`, and no `README.md`. The projects are `utils/generate_examples` and each directory inside a `libs/`, at any depth. No project has a `libs/` today. The dependencies in `external/` keep the layout of their authors.

A README at the top of a project fails:

```text
layout: utils/generate_examples/README.md: not allowed, a C++ tool has no README.md at its top
```

The fix is the text in the documentation page of the project.

!!! guard "Guard"

    `utils/lint/check_layout.py`, the `layout` guard of `lint.py`, reads the roots of the projects and nothing deeper. It reads the `libs/` inside a project, where each directory is a project of its own. The message names the kind of project, such as `a C++ tool`.
