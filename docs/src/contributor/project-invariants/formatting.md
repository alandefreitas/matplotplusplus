# Formatting

The C++ of the repository follows `.clang-format`, applied to the lines of a change.

## Formatting of the Changed Lines { #changed-lines }

A branch formats the lines it adds or edits, so a diff shows the change and not the formatting of the file around it. The command of the [Developer Workflow](../developer-workflow.md#formatting) takes the merge base as its revision:

```bash
git add <files>
git clang-format --extensions h,cpp "$(git merge-base upstream/master HEAD)"
git add <files>
```

The command rewrites the files in place and its status is 1 after a change, so the second `git add` records the result. Do not run clang-format over a whole file, and do not send a commit that only reformats code: the diff hides the change that follows it, and the lines of another author become yours.

!!! guard "Guard"

    No tool checks this rule. The repository is not reformatted as a whole, so a file that predates a style rule keeps it until someone edits those lines.

## The Style of the Project { #clang-format }

`.clang-format` is the source of truth, and a new file follows it from its first line. The lines a reader of the code sees most often:

* an indent of 4 spaces, and a column limit of 80;
* a brace on the same line as the declaration;
* the `*` of a pointer and the `&` of a reference with the name, as in `FILE *file_` of `util/popen.h` and `const vector_2d &y`, which is the `PointerAlignment: Right` of the file;
* one space before the `:` of an inheritance list;
* the body of a namespace indented, one level for each namespace;
* the includes of a block sorted, with a quoted include before an angle one.

!!! guard "Guard"

    No tool checks it. `utils/lint/lint.py` runs the linters of the project, which never fail on formatting, so a branch with unformatted lines passes CI. The [header guards](naming-and-layout.md#header-guards) and the [include style](naming-and-layout.md#includes) are rules of their own, and they apply whether or not the lines are formatted.
