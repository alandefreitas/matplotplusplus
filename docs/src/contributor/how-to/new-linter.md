# New Linter

`check_synergy.py` rejects every page of the documentation with the word `synergy`. Nobody asked for this linter. The files are real. This page writes the word in code, which the linter allows.

## Files

| Step | File | Change |
| --- | --- | --- |
| 1 | `utils/lint/check_synergy.py` | The linter, new |
| 2 | `utils/lint/lint.py` | One `Guard` in `GUARDS`, and its line in the list at the top of the file |
| 3 | `utils/lint/sarif.py` | One entry in `RULE_PAGES`, with the page that holds the section of the rule |
| 4 | `docs/src/contributor/project-invariants/documentation.md` | A section in the page of the area, with the id of the rule as its anchor, such as `{ #synergy }` |

A rule is a section of the page of its area, so it adds no line to the menu, which lists the pages. A rule that belongs to no area becomes a page of its own, and the `nav` list of `docs/mkdocs.yml` gets its line.

## Code

The example is `tests/documentation/check_synergy.py`. The rule reads the pages with `markdown_pages.py`, so inline code and code blocks are not text:

```python
--8<-- "tests/documentation/check_synergy.py:rule"
```

A linter judges only the lines of your change, and every line with `--all`. `changed_lines.py` has the helpers, and `sarif.py` writes the findings for CI:

```python
--8<-- "tests/documentation/check_synergy.py:change"
```

The registration in `lint.py`:

```python
Guard("synergy", [[HERE / "check_synergy.py"]], incremental=True, writes_sarif=True),
```

CI runs `lint.py`, so the workflow needs no change.

## Result

A change with one bad page gives this:

```text
synergy: docs/src/user/plotting.md:3: Our teams have a lot of synergy.
synergy: failed (1 files)
```

## Tests

* A run on the whole website, with no finding:

```bash
python3 -I utils/lint/lint.py --all
```

* A page with the word on purpose, in a temporary directory, to see the rule fail.

## The Section of the Rule

The section goes after the sections of the rules of that area. It holds the id of the rule as its anchor, the promise with its reason, an example that breaks it, the fix, and the box that names the linter and what it does not check. [Cited References](../project-invariants/documentation.md#literature) is a section of that form.
