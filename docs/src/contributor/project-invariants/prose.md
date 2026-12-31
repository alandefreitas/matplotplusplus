# Text of the Pages

CI checks the text of every page, of the glossary, and of the menu titles, in the lines a change touched.

| Rule | Error |
| --- | --- |
| [Question words](#question-word) | A title, sentence, or fragment that starts with a question word |
| [Questions](#question) | A sentence that ends with a question mark |
| [Titles with verbs](#verb-title) | A title that starts with a verb |
| [Walls of text](#wall-of-text) | Long runs of plain paragraphs |
| [Parentheses in titles](#parentheses-title) | A word in parentheses in a heading |

## Question Words { #question-word }

No heading, sentence, list item, table cell, or fragment after a colon starts with "what", "how", "why", "which", "who", "whose", or "where". The same holds for the text after a bold text or a link that starts a list item.

| Error | Fix |
| --- | --- |
| `## What Can Go Wrong` | `## Common Errors` |
| `[Backends](backends.md): how figures are drawn` | `[Backends](backends.md): the drawing of figures` |

The word "when" is an error in titles and fragments. At the start of a full sentence it is only a warning, which does not fail the run.

## Questions { #question }

No sentence ends with a question mark. The same holds for headings and the alternative text of pictures.

| Error | Fix |
| --- | --- |
| `No Window Opens?` | `Missing Window` |

## Titles with Verbs { #verb-title }

A heading of level 1 to 3, or a title of the menu, is a noun.

| Error | Fix |
| --- | --- |
| `## Use a Second Y Axis` | `## Secondary Y-Axis` |
| `## Add a Legend` | `## Legends` |

The linter knows a list of verbs, `VERBS` in `utils/lint/check_prose.py`, and does not know grammar. Some words of the list are also nouns, such as "plot" and "color". A title with one of them is an error only if the next word shows a verb, as in "Color the Background".

## Walls of Text { #wall-of-text }

Text has a visible structure. A page has:

* At most 2 paragraphs in a row. A list, table, picture, diagram, code block, box, or heading ends the run.
* At most 80 words in a paragraph.

## Parentheses in Titles { #parentheses-title }

A heading has no plain word in parentheses. Code, such as `cla()`, and acronyms are fine.

| Error | Fix |
| --- | --- |
| `## Saving (Manually)` | `## Manual Saving` |

## Exceptions

No line can be silenced. A real case that a rule gets wrong needs a new narrow rule in the code of the linter.

One exception is in place:

* The name of the "How To" section of the Contributor Guide, as a whole title, table cell or link.

To check your branch against `master`:

```bash
python3 -I utils/lint/lint.py
```

To list every error of the whole website:

```bash
python3 -I utils/lint/check_prose.py --all
```
