# Brand

The look and voice of Matplot++, on the website and everywhere else.

## Name and Tagline

- Write the name as **Matplot++**, never "matplot++" or "Matplotplusplus" in a text.
- The tagline is **The C++ graphics library for data visualization**. Keep it as it is, with "The".

## Icon

A line plot that draws the letter M, with a plus on each peak: M++.

![Icon](../../img/logo.svg#only-light){ width="96" }
![Icon](../../img/logo-dark.svg#only-dark){ width="96" }

| File in `docs/src/img` | Use |
|---|---|
| `logo.svg` | Light backgrounds |
| `logo-dark.svg` | Dark backgrounds |
| `favicon.svg` | Browser tabs. Its colors work on light and dark tabs. |
| `plusplus.svg`, `plusplus-dark.svg` | The two large plus signs of the name. Only for the name in a large size, never as an icon. |
| `cover.png` | The README and links to the website |

## Colors

| Color | Light mode | Dark mode | Use |
|---|---|---|---|
| Blue | `#0072bd` | `#3d9fe6` | Links, buttons and the first plus |
| Orange | `#d95319` | `#f0703a` | The second plus |
| Purple | `#7e2f8e` | `#b86bc9` | Only where the two large plus signs overlap |
| Ink | `#16203a` | `#eceff5` | Name, headings and text |
| Page | `#ffffff` | `#12151d` | Background |

Blue, orange and purple are default colors of the plots. The page stays white and ink, so that the plots are the most colorful part of it. The brand doesn't change the colors of the plots.

## Letters

- [Archivo](https://fonts.google.com/specimen/Archivo) for everything except code. Only the name and the page titles use its widest and heaviest letters. They're hard to read when small, so sections and menus use the normal width.
- [Red Hat Mono](https://fonts.google.com/specimen/Red+Hat+Mono) for code.

## Drawings

- **Graph paper** goes behind the banner of the home page, the page titles and the footer. Don't put it behind paragraphs.
- **Contour lines** go behind "Reasons to Use Matplot++" on the home page. Keep them pale, and put any text over them on a solid card.

## Text

Write short facts, and don't sell. Only the tagline makes a big claim.

| Write | Don't write |
|---|---|
| Most plots take one line of code. | Incredibly powerful plots with zero effort! |
| Matplot++ draws with gnuplot, so install gnuplot first. | Don't worry, there's just one tiny thing to install. |
| Use `plot` to draw y against x. | The `plot` function is a function that can be used to plot data. |

The styles are in `docs/src/stylesheets/extra.css`.
