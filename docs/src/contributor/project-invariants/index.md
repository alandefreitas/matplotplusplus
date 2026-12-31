# Project Invariants

The promises this project makes about its own code, and the check of each one. A promise without a check breaks without notice. The invariants cover the code, the documentation and the repository; the behavior of the library, such as the drawing of a figure, is the work of the tests.

Change a promise and its check in the same commit, so the page and the check never disagree. A rule that no tool checks says so in its box.

## Linter Command { #linter-command }

```bash
python3 -I utils/lint/lint.py
```

`just lint` runs the same command. None of these checks needs a build. The check of the reference comments does, and it runs in the `docs` job instead ([Comments of the Public API](documentation.md#reference)). Some checks judge what your branch changed: the lines it adds or edits and the files it adds, renames or removes, against the merge base with the default branch of `upstream`, then `upstream/master`, then `origin/master`.

The others compare whole files, and run only when the change touched one of the files they read. Otherwise they print `<check>: not affected` and pass. A problem they find in an old page fails a change that touched another page of the same kind.

| Option | Effect |
| --- | --- |
| `--base REF` | Another branch or commit to compare with |
| `--all` | Every check reads the whole tree |
| `--files PATH...` | Only those paths, for the checks that take files |
| `--sarif FILE` | The findings of every check, as one SARIF file |

No check takes files today, so `--files` limits nothing yet. Without a base and without `--all`, the run names the refs it tried and exits 1. The status is 1 when a check failed, and 0 otherwise. No check reads the formatting, so the run never fails on it ([Formatting](formatting.md)).
