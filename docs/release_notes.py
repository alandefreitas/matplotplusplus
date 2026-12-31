#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas
#

"""Write the page Release Notes from the releases on GitHub. docs/build.py calls `write_page`.

The notes are the HTML that GitHub renders, so they look as they do there. The page
shows the paragraphs before the first heading. The rest, with each change, is in a box
that the reader opens.

The last download is kept in build/releases.json and used when GitHub cannot be
reached. Without it, the page only links to the releases. When `CI` is set, a
download that fails is an error.
"""

import os
import re
from pathlib import Path

import downloads

REPOSITORY = "alandefreitas/matplotplusplus"
WEBSITE = "https://github.com/%s" % REPOSITORY
API = "https://api.github.com/repos/%s/releases?per_page=100&page=%%d" % REPOSITORY
ACCEPT = "application/vnd.github.html+json"
SAVED = Path(__file__).resolve().parents[1] / "build" / "releases.json"
PAGE = "reference/release-notes.md"

# GitHub gives an image uploaded to a note an address that works for five minutes.
# The same image also has a permanent one.
SIGNED = re.compile(r'https://private-user-images\.githubusercontent\.com/\d+/\d+-([0-9a-f-]{36})\.\w+\?[^"]*')
PERMANENT = r"https://github.com/user-attachments/assets/\1"
TAG = re.compile(r'<[a-zA-Z](?:[^<>"]|"[^"]*")*>')


def kept_release(release):
    """Return the fields of one release, and none for a draft."""
    # A token with write access also gets the drafts
    if release["draft"]:
        return []
    fields = {name: release.get(name) for name in ("tag_name", "published_at", "html_url")}
    fields["body_html"] = SIGNED.sub(PERMANENT, release.get("body_html") or "")
    return [fields]


def releases():
    """Return the releases, newest first, or None when there is no way to know them."""
    found = downloads.saved_list(API, ACCEPT, kept_release, SAVED, "releases")
    if found is None:
        return None
    return sorted(found, key=lambda release: release["published_at"], reverse=True)


def html_of(body, tag):
    """Return the notes of a release as HTML that fits under its heading.

    It is one line, so that Markdown and our extensions leave it as it is.
    """
    levels = [int(level) for level in re.findall(r"<h([1-6])\b", body)]
    if levels:
        body = re.sub(r"(</?h)([1-6])\b", lambda m: m[1] + str(min(int(m[2]) - min(levels) + 3, 6)), body)
    # Releases repeat ids, such as those of footnotes. GitHub adds `user-content-`
    # to an id and not always to the links to it.
    # Only inside tags: code in a note can have the same text.
    ids = re.compile(r'( id="| href="#| aria-describedby=")(?:user-content-)?')
    body = TAG.sub(lambda element: ids.sub(lambda m: m[1] + tag + "-", element[0]), body)
    # MathJax would read `$$` in the notes as math
    start = re.search(r"(?:<div[^>]*>\s*)?<h[1-6]\b", body)
    if start:
        body = '%s<details class="note"><summary>Changes in %s</summary>%s</details>' % (
            body[:start.start()], tag, body[start.start():])
    return '<div class="release tex2jax_ignore">%s</div>' % body.strip().replace("\n", "&#10;")


def write_page(docs_dir):
    """Write the page Release Notes in the directory of the pages."""
    lines = ["# Release Notes", ""]
    found = releases()
    if found is None:
        lines += ["See the [releases on GitHub](%s/releases)." % WEBSITE, ""]
        found = []
    # The website of a tag is built before GitHub has its release
    tag = os.environ.get("GITHUB_REF_NAME")
    if os.environ.get("GITHUB_REF_TYPE") == "tag" and tag not in [release["tag_name"] for release in found]:
        lines += ["## %s { #%s }" % (tag, tag), "",
                  "[%s on GitHub](%s/releases/tag/%s)" % (tag, WEBSITE, tag), ""]
    for position, release in enumerate(found):
        tag = release["tag_name"]
        lines += ["## %s { #%s }" % (tag, tag), "",
                  "Released on %s." % release["published_at"][:10], ""]
        if release.get("body_html"):
            lines.append(html_of(release["body_html"], tag))
        elif position + 1 < len(found):
            changes = "%s...%s" % (found[position + 1]["tag_name"], tag)
            lines.append("Full changelog: [%s](%s/compare/%s)" % (changes, WEBSITE, changes))
        else:
            lines.append("[%s on GitHub](%s)" % (tag, release["html_url"]))
        lines.append("")
    (docs_dir / PAGE).write_text("\n".join(lines), encoding="utf-8")
