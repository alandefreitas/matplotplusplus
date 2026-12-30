# Citations and Terms

## Literature

The references are in `docs/literature.bib`. A page cites one by its key:

```markdown
Matplotlib [@hunter2007] had that philosophy. Two works [@barrett2005; @zakai2011].
```

[@hunter2007] shows like this, as a link to the page [Literature](../../reference/literature.md) with the whole citation as its tooltip. A key that is not in the file stops the build of the website.

CI checks that each reference is cited by a page, and that no key is repeated. A reference that stays on purpose without a citation says why:

```bibtex
@software{nana2020,
  author = {{Jinhao}},
  year = {2020},
  title = {Nana},
  uncited = {listed in the white paper, not cited there}
}
```

To check your branch against `master`:

```bash
python3 -I utils/lint/lint.py
```

## Glossary

The terms are in `docs/glossary.yml`, with their definition and their other names:

```yaml
- term: quiet mode
  also: [non-reactive mode]
  definition: Figures in quiet mode are updated by calling the functions draw() or show().
```

A page links to a term where it first matters:

```markdown
Figures in [quiet mode][glossary] are updated by calling `draw()`.
```

[Quiet mode][glossary] shows like this, with the definition as its tooltip. A term that is not in the file stops the build of the website.
