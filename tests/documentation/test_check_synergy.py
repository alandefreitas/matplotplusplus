#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas
#

"""Run the rule of the page on new linters on a text it rejects and one it allows."""

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import check_synergy

if not list(check_synergy.findings("Our teams have a lot of synergy.\n")):
    sys.exit("the rule should report the word")
if list(check_synergy.findings("The word `synergy` is inline code.\n")):
    sys.exit("the rule should allow the word in code")
