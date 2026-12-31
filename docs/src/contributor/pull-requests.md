# Pull Requests

The last part of a contribution, from a branch on your computer to a release with your name in it.

## Contributions We Don't Accept { #contributions-we-dont-accept }

The only thing we ask you is to make sure your contribution is not destructive. We don't accept a change that:

* **Removes or deprecates an optional feature.** Other people use the features that one person does not need.
* **Drops a feature to support an older version of C++.** The change needs an equivalent alternative for the people who use the feature.
* **Drops a feature to avoid a dependency.** This also needs an equivalent alternative.
* **Makes a costly promise with nobody to keep it.** Support for a new platform or tool needs a person who stays to maintain it.
* **Is extractive.** An [extractive contribution](https://llvm.org/docs/AIToolPolicy.html#extractive-contributions) takes more work from the people who review it than the project gains from it, as the LLVM project defines it.

In doubt, please open a [discussion](https://github.com/alandefreitas/matplotplusplus/discussions) first.

## Conventions { #conventions }

No tool checks these conventions, so a reviewer may ask for them.

* **Subject.** A pull request has one. A bug fix and an unrelated cleanup are two pull requests, and so is an old problem that the review finds.
* **Description.** It has the problem and the result, because the code already shows the change. For a change in a plot, add a picture from before and one from after.
* **Issue.** Write `Fixes #123` with the number of the issue, and GitHub closes it at the merge.
* **Tests.** A bug fix has a test that failed before it, and a new feature has a test of its own.
* **Commits.** Each one has [one concern](project-invariants/git.md#one-concern), and a title such as `fix: line breaks in titles`, with [a type](project-invariants/git.md#commit-type) and [the result](project-invariants/git.md#commit-subject).

## Checks { #checks }

CI runs on each push, also in your fork. Push the branch there first and fix what fails, so the pull request opens with the checks green. GitHub keeps the workflows of a new fork off, and the **Actions** tab of the fork turns them on.

```bash
git push -u origin fix-title-line-breaks
```

After that, open the pull request against `master`. A later push to the same branch runs the checks again.

## Review

A maintainer reads the change and may ask for others. A comment is about the code, and a different opinion is welcome in the answer. New commits go to the same branch, so the conversation stays in one place.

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

- :material-bookshelf: **You want to go deeper**

    Read the reasons behind the library in the [Design Rationale](../reference/design-rationale/index.md), and the [Research](../reference/research/index.md) that led to it.

</div>

</div>
