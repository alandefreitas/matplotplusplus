#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas
#

"""Write the page Release Notes from the releases on GitHub. docs/build.py calls `write_page`.

The notes are the HTML that GitHub renders, so they look as they do there.

The last download is kept in build/releases.json and used when GitHub cannot be
reached. Without it, the page only links to the releases. When `CI` is set, a
download that fails is an error. `GITHUB_TOKEN` is used when it is set.
"""

import json
import os
import re
import sys
import urllib.request
from pathlib import Path

REPOSITORY = "alandefreitas/matplotplusplus"
WEBSITE = "https://github.com/%s" % REPOSITORY
API = "https://api.github.com/repos/%s/releases?per_page=100&page=%%d" % REPOSITORY
SAVED = Path(__file__).resolve().parents[1] / "build" / "releases.json"
PAGE = "reference/release-notes.md"

# GitHub gives an image uploaded to a note an address that works for five minutes.
# The same image also has a permanent one.
SIGNED = re.compile(r'https://private-user-images\.githubusercontent\.com/\d+/\d+-([0-9a-f-]{36})\.\w+\?[^"]*')
PERMANENT = r"https://github.com/user-attachments/assets/\1"
TAG = re.compile(r'<[a-zA-Z](?:[^<>"]|"[^"]*")*>')


def download():
    """Return the published releases, newest first."""
    # This type gives the notes as the HTML that GitHub renders, in `body_html`
    headers = {"Accept": "application/vnd.github.html+json"}
    if os.environ.get("GITHUB_TOKEN"):
        headers["Authorization"] = "Bearer " + os.environ["GITHUB_TOKEN"]
    releases = []
    page = 1
    while True:
        with urllib.request.urlopen(urllib.request.Request(API % page, headers=headers), timeout=30) as answer:
            found = json.load(answer)
        # A token with write access also gets the drafts
        for release in found:
            if not release["draft"]:
                kept = {name: release.get(name) for name in ("tag_name", "published_at", "html_url")}
                kept["body_html"] = SIGNED.sub(PERMANENT, release.get("body_html") or "")
                releases.append(kept)
        if len(found) < 100:
            return sorted(releases, key=lambda release: release["published_at"], reverse=True)
        page += 1


def releases():
    """Return the releases, or None when there is no way to know them."""
    try:
        found = download()
    except Exception as error:
        if os.environ.get("CI"):
            sys.exit("error: cannot download the releases: %s" % error)
        if SAVED.exists():
            print("warning: cannot download the releases (%s); using %s" % (error, SAVED), file=sys.stderr)
            return json.loads(SAVED.read_text(encoding="utf-8"))
        print("warning: cannot download the releases (%s); the page only links to them" % error, file=sys.stderr)
        return None
    SAVED.parent.mkdir(exist_ok=True)
    SAVED.write_text(json.dumps(found, indent=1), encoding="utf-8")
    return found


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
