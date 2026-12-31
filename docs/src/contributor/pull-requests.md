# Pull Requests

The last part of a contribution, from an open pull request to a release with your name in it. The [Developer Workflow](developer-workflow.md) has the steps up to this point.

## Description

The description tells a reviewer the problem and the result, because the code already shows the change. For a change in a plot, add a picture from before and one from after. Write `Fixes #123`, with the number of the issue you fix, and GitHub closes that issue at the merge.

## Checks

`.github/workflows/ci.yml` runs on each push, and on each pull request to `master`.

| Job | Work |
| --- | --- |
| `lint` | The linters, on the lines you changed |
| `cpp-matrix` | The list of compilers for `build` |
| `build` | Builds with pedantic warnings on GCC, Clang, Apple Clang, MSVC, MinGW and clang-cl. Then a project that uses the installed library. Tests run in the GCC coverage entry |
| `bootstrap` | `bootstrap.py` on Ubuntu, macOS and Windows, then a project that uses what it installed |
| `changelog` | A summary of the commits |
| `docs` | The comments of the public headers, and the website with no warning |
| `publish-docs` | On `master` and tags: publishes the website |
| `releases` | On `master` and tags: release notes, and a GitHub release for a tag |

The log of a job that failed opens from the pull request, and it shows the command to repeat on your computer. Push the fix to the same branch, and the checks run again.

## Review

A maintainer reads the change and may ask for others. A comment is about the code, and a different opinion is welcome in the answer. New commits go to the same branch, so the conversation stays in one place.

A pull request with one subject is easier to review. If the review finds a second problem that was there before your change, it can have a pull request of its own.

## Release

After the merge, your change is in `master`, and the website of the next build has its documentation. The next release takes the title of each commit as a line of its [release notes](../reference/release-notes.md), and thanks occasional contributors by their GitHub names. A maintainer writes the paragraph at the top of the notes.

Your name also enters the [list of contributors](../reference/contributors.md), which comes from the commits on GitHub.

<div class="next-steps" markdown>

## Next Steps

<div class="grid cards" markdown>

- :material-lightbulb-on: **You want to contribute again**

    Pick another [type of contribution](getting-started/contribution-types.md), or follow one of the [examples](how-to/new-plot-type.md).

- :material-message-text: **You have an idea and no code yet**

    Start a [discussion](https://github.com/alandefreitas/matplotplusplus/discussions) before you write it.

- :material-forum: **You know the library well now**

    Answer the questions of [other users](../user/community/help.md).

</div>

</div>
