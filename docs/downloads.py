#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas
#

"""Read the lists that the pages show from GitHub, and keep the last download.

A page that shows a list of the repository, such as the contributors or the
release notes, asks GitHub for it, and GitHub gives a hundred entries at most in
one answer, so a long list takes several requests.

The last download of each list is kept in a file of build/ and used when GitHub
cannot be reached. Without a saved copy the list is unknown, the page is written
without it, and the page only links to GitHub. When `CI` is set, a download that
fails stops the program: a website that is missing a list is worse than no
website. `GITHUB_TOKEN` is sent when it is set, which allows more requests.
"""

import json
import os
import sys
import urllib.request

PER_PAGE = 100


def saved_list(url, accept, keep, path, what):
    """Return the entries of a GitHub list, from GitHub or from the last download.

    `url` is the address of the list with one %d for the number of the page,
    `accept` is the type of the answer, `keep` turns one entry of the list into
    the entries to keep, `path` is the file of the last download, and `what`
    names the list in the messages. It returns None when GitHub cannot be
    reached and there is no saved copy.
    """
    headers = {"Accept": accept}
    if os.environ.get("GITHUB_TOKEN"):
        headers["Authorization"] = "Bearer " + os.environ["GITHUB_TOKEN"]
    try:
        found = []
        page = 1
        while True:
            request = urllib.request.Request(url % page, headers=headers)
            with urllib.request.urlopen(request, timeout=30) as answer:
                entries = json.load(answer)
            for entry in entries:
                found += keep(entry)
            if len(entries) < PER_PAGE:
                break
            page += 1
    except Exception as error:
        if os.environ.get("CI"):
            sys.exit("error: cannot download the %s: %s" % (what, error))
        if path.exists():
            print("warning: cannot download the %s (%s); using %s" % (what, error, path),
                  file=sys.stderr)
            return json.loads(path.read_text(encoding="utf-8"))
        print("warning: cannot download the %s (%s); the page only links to them" % (what, error),
              file=sys.stderr)
        return None
    path.parent.mkdir(exist_ok=True)
    path.write_text(json.dumps(found, indent=1), encoding="utf-8")
    return found
