#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas
#

"""Write the page Contributors from the contributors of the repository on GitHub.

docs/build.py calls `write_page`. GitHub gives the login, the link and the avatar
of each contributor, and not the name the page shows, so the names are in
docs/contributors.yml. The accounts that are not people are left out: the bots
GitHub marks, and the ones in `BOTS`.

The last download is kept in build/contributors.json and used when GitHub cannot
be reached. Without it, the page only links to the contributors on GitHub.
"""

from pathlib import Path

import yaml

import downloads

REPOSITORY = "alandefreitas/matplotplusplus"
WEBSITE = "https://github.com/%s" % REPOSITORY
API = "https://api.github.com/repos/%s/contributors?per_page=100&page=%%d" % REPOSITORY
ACCEPT = "application/vnd.github+json"
NAMES = Path(__file__).resolve().parent / "contributors.yml"
SAVED = Path(__file__).resolve().parents[1] / "build" / "contributors.json"
PAGE = "reference/contributors.md"

# The pictures of a row of the table of the page
COLUMNS = 6

# Accounts that GitHub counts as contributors and that are not people. GitHub
# gives the type `Bot` to the accounts of applications, and not to these.
BOTS = ("actions-user",)


def kept_contributor(contributor):
    """Return the fields of one contributor of GitHub."""
    return [{name: contributor.get(name)
             for name in ("login", "avatar_url", "html_url", "type")}]


def contributors():
    """Return the contributors, or None when there is no way to know them."""
    return downloads.saved_list(API, ACCEPT, kept_contributor, SAVED, "contributors")


def people(found):
    """Return the contributors that are people, each with the name of the page."""
    data = yaml.safe_load(NAMES.read_text(encoding="utf-8"))
    kept = [contributor for contributor in found
            if contributor.get("type") != "Bot" and contributor["login"] not in BOTS]
    logins = {contributor["login"] for contributor in kept}
    kept += [{"login": login,
              "html_url": "https://github.com/" + login,
              "avatar_url": "https://github.com/%s.png" % login}
             for login in data["missing"] if login not in logins]
    return [dict(contributor, name=data["names"].get(contributor["login"], contributor["login"]))
            for contributor in kept]


def escape(value):
    """Return text as HTML that shows it."""
    return value.replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;")


def write_page(docs_dir):
    """Write the page Contributors in the directory of the pages."""
    lines = ["# Contributors", "",
             '<div class="contributors">',
             "<!-- --8<-- [start:list] -->"]
    found = contributors()
    if found is None:
        # The page of the User Community includes this part, so it stays here
        lines.append('See the <a href="%s/graphs/contributors">contributors on GitHub</a>.' % WEBSITE)
    else:
        kept = people(found)
        lines += ["<table>", "\t<tbody>"]
        for start in range(0, len(kept), COLUMNS):
            lines.append("\t\t<tr>")
            for contributor in kept[start:start + COLUMNS]:
                lines += ['            <td align="center">',
                          '                <a href="%s">' % contributor["html_url"],
                          '                    <img src="%s" width="100;" alt="%s"/>'
                          % (contributor["avatar_url"], escape(contributor["login"])),
                          "                    <br />",
                          "                    <sub><b>%s</b></sub>" % escape(contributor["name"]),
                          "                </a>",
                          "            </td>"]
            lines.append("\t\t</tr>")
        lines += ["\t</tbody>", "</table>"]
    lines += ["<!-- --8<-- [end:list] -->",
              "</div>", "",
              "We would also like to thank [The Icculus Microgrant](https://icculus.org/microgrant2020).",
              ""]
    (docs_dir / PAGE).write_text("\n".join(lines), encoding="utf-8")
