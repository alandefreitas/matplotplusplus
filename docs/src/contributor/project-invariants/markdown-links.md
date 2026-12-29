# Markdown Links

CI checks the links in the Markdown files a change touches. A link is valid when its target exists:

- relative to the Markdown file, for links and images
- relative to the repository, for files included with `--8<--`

Web addresses and the `#section` of a link are not checked. To check your branch against `master`:

```bash
python3 -I utils/lint/lint.py
```

With `--all`, it checks every Markdown file, which also finds links to a file you moved or removed.
