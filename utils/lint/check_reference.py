#!/usr/bin/env python3
#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas (alandefreitas@gmail.com)
#

"""Check the comments of the public headers.

Every symbol of the API reference needs a complete comment, in the form that
`style_problems` shows. MrDocs finds what is missing, with the settings in
docs/mrdocs.yml and our own rules in docs/mrdocs/extensions/documentation.js.

    python3 -I utils/lint/check_reference.py
"""

import re
import subprocess
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(REPO / "docs" / "mrdocs"))

import mrdocs

COMMAND = re.compile(r"(?<!\w)\\(brief|t?param|returns?|see|note|warning)\b")


def style_problems():
    """Return the comments of the public headers that are not written like this:

        /** Summary

            Details

            @param name Description
        */
    """
    found = []
    for path in sorted((REPO / "include").rglob("*.h")):
        inside = False
        for number, line in enumerate(path.read_text(encoding="utf-8").split("\n"), 1):
            problem = ""
            text = line.strip()
            if text.startswith("///"):
                problem = "write the comment as /** Summary */, not with ///"
            elif inside and text.startswith("*") and not text.startswith("*/"):
                problem = "do not start the lines of the comment with *"
            elif text == "/**":
                problem = "write the summary on the line of the /**"
            inside = (inside or text.startswith("/**")) and "*/" not in text
            if not problem and (inside or text.startswith("/**")) and COMMAND.search(text):
                problem = "write the command with @, such as @param"
            if problem:
                found.append("%s:%d: %s" % (path.relative_to(REPO), number, problem))
    return found


def main():
    found = style_problems()
    for problem in found:
        print(problem)

    with tempfile.TemporaryDirectory(prefix="matplot-reference-") as temp:
        command = [mrdocs.find(), "--config=%s" % mrdocs.CONFIG, "--generator=noop",
                   "--warn-as-error", "--log-level=warn", "--output=%s" % temp]
        failed = subprocess.run(command).returncode != 0

    if found or failed:
        print("reference: some comments are missing or do not follow the rules")
        return 1
    print("reference: ok")
    return 0


if __name__ == "__main__":
    sys.exit(main())
