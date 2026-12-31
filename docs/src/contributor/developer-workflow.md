# Developer Workflow

The steps of a change, from a branch to a pull request. Run each command in the root of the repository. On Windows, type `python` instead of `python3`.

## Setup

Once, a fork and its clone with the [tools](getting-started/quickstart.md#tools) of the Quickstart. The remote `upstream` is the main repository, and `origin` is your fork.

| Clone you have | Command in its directory |
| --- | --- |
| None | `gh repo fork alandefreitas/matplotplusplus --clone`, then `cd matplotplusplus` |
| Of the main repository | `gh repo fork --remote` |
| Of your fork | `git remote add upstream https://github.com/alandefreitas/matplotplusplus.git` |

With write access to the main repository, keep your clone of it and add the `upstream` remote, as in the last row. Then, for every clone:

```bash
gh repo set-default alandefreitas/matplotplusplus
```

Then the build, with the image libraries of the [Quickstart](getting-started/quickstart.md#dependencies) installed first:

=== "Linux and macOS"

    ```bash
    python3 bootstrap.py --skip-build
    cmake --preset debug
    ```

=== "Windows"

    ```powershell
    python bootstrap.py --skip-build --build-type Debug --tests
    cmake --preset debug-windows-msvc
    ```

## Branch

Each change starts from the current `master` of the main repository:

```bash
git fetch upstream
git switch -c fix-title-line-breaks upstream/master
```

## Code

* **Files**: the [Codebase Layout](codebase-layout/index.md) has the place of each one.
* **Rules**: the [Project Invariants](project-invariants/index.md) have the ones of each change.

## Formatting

The second command changes the C++ lines of your branch, so the files are added again. Its exit status is 1 after a change.

```bash
git add <files>
git clang-format --extensions h,cpp "$(git merge-base upstream/master HEAD)"
git add <files>
```

## Tests

Build and run all of them:

=== "Linux and macOS"

    ```bash
    cmake --build --preset debug --parallel 4
    ctest --preset debug
    ```

=== "Windows"

    ```powershell
    cmake --build --preset debug-windows-msvc --parallel 4
    ctest --preset debug-windows-msvc
    ```

While you work, build and run only one, such as `tests/core/reactive.cpp`:

=== "Linux and macOS"

    ```bash
    cmake --build --preset debug --parallel 4 --target matplot_reactive_test
    ctest --preset debug -R "^reactive$"
    ```

=== "Windows"

    ```powershell
    cmake --build --preset debug-windows-msvc --parallel 4 --target matplot_reactive_test
    ctest --preset debug-windows-msvc -R "^reactive$"
    ```

CI does not build the OpenGL backend. A change to `backend/`, `axes_objects/` or the drawing code is also built [with it](getting-started/environment.md#opengl-backend).

## Linters

```bash
python3 -I utils/lint/lint.py
```

After a change to a public header, also check its comments:

```bash
python3 -I utils/lint/check_reference.py
```

## Website

For changes to `docs/` or to the comments of the headers:

=== "Linux and macOS"

    ```bash
    python3 -m venv .venv
    .venv/bin/pip install -r docs/requirements.txt
    .venv/bin/python docs/build.py
    ```

=== "Windows"

    ```powershell
    python -m venv .venv
    .venv\Scripts\pip install -r docs/requirements.txt
    .venv\Scripts\python docs/build.py
    ```

* **Pages**: edit them in [`docs/src`](https://github.com/alandefreitas/matplotplusplus/tree/master/docs/src).
* **Menu**: the `nav` list in `docs/mkdocs.yml`.
* **Moved pages**: add the old address to `redirect_maps` in the same file.
* **More**: [Website](documentation/website.md) has the preview and the links to the API reference.

## Release Notes

No changelog file needs an edit. CI writes the release notes from the commit messages.

## Commit

The title is `type: subject`, with a noun first in the subject.

```bash
git add <files>
git commit -m "fix: line breaks in titles"
```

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

## Pull Request

Push the branch to your fork, and open the pull request against `master`:

```bash
git push -u origin fix-title-line-breaks
gh pr create --base master
```

## CI Jobs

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
