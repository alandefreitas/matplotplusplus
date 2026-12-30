# Menu

CI checks that every page of the website is in the menu, which is the `nav` list in `docs/mkdocs.yml`:

```yaml
nav:
  - Home: index.md
  - Contributor Guide:
    - Menu: contributor/project-invariants/menu.md
```

To leave a page out on purpose, add it to `not_in_nav` in the same file:

```yaml
not_in_nav: |
  /user/some-page.md
```

To check your branch against `master`:

```bash
python3 -I utils/lint/lint.py
```
