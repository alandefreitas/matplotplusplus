# Contributing Guidelines

If contributing with code, please leave the OpenGL backend and pedantic mode ON (`-DMATPLOTPP_BUILD_EXPERIMENTAL_OPENGL_BACKEND=ON -DMATPLOTPP_BUILD_WITH_PEDANTIC_WARNINGS=ON`), use [cppcheck](http://cppcheck.sourceforge.net/), and [clang-format](https://clang.llvm.org/docs/ClangFormat.html).

Example: CLion

![CLion Settings with Pedantic Mode](../user/img/pedantic_clion.png)

If contributing to the documentation, edit the pages in [`docs/src`](https://github.com/alandefreitas/matplotplusplus/tree/master/docs/src). The `.pages` file in each directory defines its part of the menu. To preview the website, run this from the root of the repository:

```bash
pip install mkdocs-material mkdocs-awesome-pages-plugin
mkdocs serve --config-file docs/mkdocs.yml
```
