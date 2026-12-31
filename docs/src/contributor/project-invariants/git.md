# Git Repository

The history is the record of the project, and the release notes are read from it. The rules below keep it readable long after the change.

## Commit Types { #commit-type }

A commit title is `type: subject`. The type separates a change to the library from a change to its build or to its pages, both in the log and in the notes of a release.

| Type | Change |
| --- | --- |
| `feat` | A new feature |
| `fix` | A bug fix |
| `docs` | Documentation and comments |
| `test` | Tests |
| `refactor` | Code with the same behavior |
| `build` | CMake and scripts of the build |
| `ci` | The workflow of GitHub Actions |
| `chore` | Other upkeep |

```bash
git commit -m "added a way to plot dates"
```

The title above has no type, so a reader cannot tell whether the library or the workflow changed. The same change with a type:

```bash
git commit -m "feat: date plots"
```

!!! guard "Guard"

    No tool checks this rule. `git log --oneline` shows the title as it was written, and the `changelog` job of `.github/workflows/ci.yml` reads the same messages.

## Subjects That Name the Result { #commit-subject }

The subject names what the commit leaves behind, and starts with a noun, because the log is read as a list of results and not as a list of actions.

```bash
git commit -m "fix: fixed the off-by-one error in the title"
git commit -m "docs: updating the pages of the gallery"
```

The verb of the first repeats the type, and the two lines describe the work instead of the result. The fix:

```bash
git commit -m "fix: off-by-one in the title breaks"
git commit -m "docs: gallery with one page for each plot"
```

The body explains the reason, wrapped by your editor and not at a fixed column.

!!! guard "Guard"

    No tool checks this rule.

## One Concern in a Commit { #one-concern }

A commit holds one concern, so a reader reviews it in one pass and `git revert` undoes it without touching another change. A bug fix and a new function are two commits, and a function and its test are one.

A commit with two concerns is hard to review: the reader has to tell which lines belong to which, and a revert undoes both.

!!! guard "Guard"

    No tool checks this rule. A branch with one large commit passes CI, and the review is where the split happens.

## Branches From the Current Master { #branches }

A branch starts from the current `master` of the main repository, and a pull request goes back to it. The `master` of a fork may be behind, and a branch from there brings conflicts that are not yours.

```bash
git fetch upstream
git switch -c fix-title-line-breaks upstream/master
```

!!! guard "Guard"

    No tool checks this rule. GitHub shows the conflicts in the pull request.

## Release Notes From the Commit Messages { #release-notes }

The notes of a release come from the titles of its commits, so no changelog file needs an edit. A maintainer writes only the paragraph at the top.

```text
fix: values, colors and limits that setters and algorithms got wrong
docs: stable addresses for the pages of the API reference
build: linter for examples without a gallery page
```

The **Release Notes** page of the website comes from the releases on GitHub, which the `releases` job creates.

!!! guard "Guard"

    The `changelog` and `releases` jobs of `.github/workflows/ci.yml`, with `alandefreitas/cpp-actions/create-changelog`. The `changelog` job writes the summary of a push, and the `releases` job creates a release for a tag. Both read the last 150 commits, so an older message never reaches a note. Neither judges a message.

## Generated Files { #generated }

A file that a program writes on every run stays outside the repository, because it changes with the machine, it hides the change that matters in a diff, and a merge of two versions of it is a merge of two outputs. The build writes into `build/`, and the website writes `docs/site` and the pages of the reference, all of them in `.gitignore` or in `docs/.gitignore`. Git stops the command:

```bash
git add docs/src/reference/matplot/
```

```text
The following paths are ignored by one of your .gitignore files:
docs/src/reference/matplot
hint: Use -f if you really want to add them.
```

That directory is not in the history for the same reason. If a reader needs a file, the program that writes it goes in the repository and a step of the website build runs it.

The pictures of the pages are the exception, because the build of the website does not build the examples. `utils/generate_examples` writes `docs/src/user/examples/<category>/<type>/<example>.svg` with its thumbnail, or a `.png` when the SVG is more than twice as large, and `utils/record_gif.py` writes the animations of `docs/src/user/img`. Those files are tracked.

!!! guard "Guard"

    The `.gitignore` files name the paths a program writes, so `git add` refuses those files and a review sees anyone who forces one in. No tool checks the rest, so a tracked file that a program writes passes CI.
