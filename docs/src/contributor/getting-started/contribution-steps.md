# Contribution Steps

Pick something to do, branch off `upstream/master`, and open a pull request once the tests and the linters pass.

1. Pick one of the [types of contribution](contribution-types.md), or an [open issue](https://github.com/alandefreitas/matplotplusplus/issues).
2. For a complex feature, start a [discussion](https://github.com/alandefreitas/matplotplusplus/discussions) before you write it.
3. In your clone, run the [bootstrap script](../developer-workflow.md#bootstrap).
4. Create a branch off the `master` of the main repository, not off the one of your fork, which may be behind.
5. Write the change. The [Codebase Layout](../codebase-layout/index.md) has the place of each file, and the How To section has complete examples, such as a [new plot type](../how-to/new-plot-type.md).
6. Add tests, and update the pages that describe the behavior.
7. Follow the [C++ Conventions](../project-invariants/cpp.md), and name the commits as [Git Repository](../project-invariants/git.md#commit-type) says.
8. Run `just test` and `just lint`, and fix what they report.
9. Push the branch to your fork, where CI runs the [same checks](../pull-requests.md#checks) on every system.
10. Open the [pull request](../pull-requests.md).

<div class="next-steps" markdown>

## Next Steps

<div class="grid cards" markdown>

- :material-lightbulb-on: **You are looking for something to do**

    Pick one of the [types of contribution](contribution-types.md).

- :material-source-pull: **You have a change in mind**

    Set up the build with the [Developer Workflow](../developer-workflow.md).

- :material-file-search: **You do not know which file to change**

    Find its directory in the [Codebase Layout](../codebase-layout/index.md).

- :material-book-open-variant: **You want to see a complete change first**

    Follow a [new property](../how-to/new-property.md) or a [bug fix](../how-to/bug-fix.md) from the code to the tests.

</div>

</div>
