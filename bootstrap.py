#!/usr/bin/env python3
#
# Distributed under the MIT License. See the LICENSE file.
# SPDX-License-Identifier: MIT
#
# Copyright (c) 2026 Alan de Freitas (alandefreitas@gmail.com)
#

"""Install the dependencies of Matplot++, then build and install it.

The code is in utils/bootstrap. This file has to parse with an old Python, so
that it can say that the Python is too old.
"""

import os
import sys

if sys.version_info < (3, 8):
    sys.exit("bootstrap: Python 3.8 or later is required, and this is Python %d.%d. "
             "Install a newer Python and run this script with it." % sys.version_info[:2])

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "utils"))

from bootstrap.installer import main

sys.exit(main())
