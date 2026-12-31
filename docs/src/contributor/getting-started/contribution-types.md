# Contribution Types

Feel free to contribute with new features to this library. For complex features and changes, consider [getting feedback](https://github.com/alandefreitas/matplotplusplus/discussions/new) from the community first. Contributing to an existing code base with its own conventions might seem intricate at first but please don't let that discourage you from sharing your ideas.

There are many ways in which you can contribute to this library:

* **New environments.** Test the library on a system or a compiler that we don't have. The open reports are about [Windows](https://github.com/alandefreitas/matplotplusplus/issues?q=is%3Aopen+is%3Aissue+label%3A%22cross-platform+issue+-+windows%22), [Linux](https://github.com/alandefreitas/matplotplusplus/issues?q=is%3Aopen+is%3Aissue+label%3A%22cross-platform+issue+-+linux%22) and [macOS](https://github.com/alandefreitas/matplotplusplus/issues?q=is%3Aopen+is%3Aissue+label%3A%22cross-platform+issue+-+macos%22).
* **Bugs.** Find them, report them or fix them, with the steps of a [bug fix](../how-to/bug-fix.md). They are [compilation errors](https://github.com/alandefreitas/matplotplusplus/issues?q=is%3Aopen+is%3Aissue+label%3A%22bug+-+compilation+error%22), [compilation warnings](https://github.com/alandefreitas/matplotplusplus/issues?q=is%3Aopen+is%3Aissue+label%3A%22bug+-+compilation+warning%22), [runtime errors](https://github.com/alandefreitas/matplotplusplus/issues?q=is%3Aopen+is%3Aissue+label%3A%22bug+-+runtime+error%22) or [runtime warnings](https://github.com/alandefreitas/matplotplusplus/issues?q=is%3Aopen+is%3Aissue+label%3A%22bug+-+runtime+warning%22).
* **Plot categories.** Write the algorithm of a [new plot type](../how-to/new-plot-type.md). People have already [asked for some](https://github.com/alandefreitas/matplotplusplus/issues?q=is%3Aopen+is%3Aissue+label%3A%22enhancement+-+plot+categories%22).
* **Backends.** Draw the figures with something other than gnuplot, through the [backend interface](../how-to/new-backend.md).
* **Examples.** Share an interesting plot as a [gallery example](../how-to/new-gallery-example.md).
* **Documentation.** Report or fix a [problem in these pages](https://github.com/alandefreitas/matplotplusplus/issues?q=is%3Aopen+is%3Aissue+label%3A%22enhancement+-+documentation%22).
* **Your own idea.** Whatever seems interesting to you.

## Contributions We Don't Accept

The only thing we ask you is to make sure your contribution is not destructive. We don't accept a change that:

* **Removes or deprecates an optional feature.** Other people use the features that one person does not need.
* **Drops a feature to support an older version of C++.** The change needs an equivalent alternative for the people who use the feature.
* **Drops a feature to avoid a dependency.** This also needs an equivalent alternative.
* **Makes a costly promise with nobody to keep it.** Support for a new platform or tool needs a person who stays to maintain it.
* **Is extractive.** An [extractive contribution](https://llvm.org/docs/AIToolPolicy.html#extractive-contributions) takes more work from the people who review it than the project gains from it, as the LLVM project defines it.

In doubt, please open a [discussion](https://github.com/alandefreitas/matplotplusplus/discussions) first.
