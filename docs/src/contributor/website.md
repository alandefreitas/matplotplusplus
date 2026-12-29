# Website

The pages are in `docs/src` and the settings in `docs/mkdocs.yml`. To see your changes, run this from the root of the repository and open <http://localhost:8000>:

```bash
pip install "zensical~=0.1.8"
zensical serve --config-file docs/mkdocs.yml
```

## Gallery

Each plot of the gallery is a page in `docs/src/gallery`, by category and type. For example, `gallery/line-plots/line-plot/line-styles.md` shows the picture and the code of `examples/gallery/line_plot/plot/plot_4.cpp`. To add a plot:

1. Add the example to `examples/gallery/` and its picture to the same category in `docs/src/user/examples/`.
2. Copy a page of the same type and change its title, picture, code and first paragraph.
3. Add the page to the `index.md` of its type and to the menu in `docs/mkdocs.yml`.

CI checks that every example in `examples/gallery/` has a page. An example that is not for the gallery goes in another directory of `examples/`. To check your branch against `master`:

```bash
python3 -I utils/lint/lint.py
```
