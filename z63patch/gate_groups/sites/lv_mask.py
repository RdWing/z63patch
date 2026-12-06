# SPDX-License-Identifier: AGPL-3.0-only
# SPDX-FileCopyrightText: 2026 RdWing
#
# z63patch - Nikon Z6III Modifications
# AGPLv3 Open Source. Use is subject to license terms.
# DO NOT ALTER OR REMOVE COPYRIGHT NOTICES OR THIS FILE HEADER.
#
# @package z63patch
# @license AGPLv3 License (https://opensource.org/licenses/AGPL-3.0)
#
#   Copyright (C) 2026 RdWing
#
"""Shared site "lv_mask": the two memcmp calls of the view pass (0x40F1B7F0, 0x40F1B880, BL 0x4163B3C0)
that together cover every path from the mask region's entries (0x40F1B748, side entry 0x40F1B758) to
the change-mask point 0x40F1B9EC (mov w25,w22). memcmp has callers elsewhere; these two are every
stock BL call of it inside the region. Hook signatures and order are fixed here and in
native/arm_time/sites/lv_mask.h: G7 then G10, role pre (before the stock memcmp, which reads only
the two buffers; neither hook reads them), each returning the change mask, on the phase taken just
before it, as G7's own records did. The adapter puts the mask into x22 (callee-saved, on purpose),
then calls memcmp with the caller's x0-x2 and returns its x0:
w22 holds the change mask from 0x40F1B75C until 0x40F1B9EC and is read nowhere else in between
(the static path-coverage and liveness checks in tests/test_arm_time_s7_desqueeze.py). Ranks 3 and
4 of the set ``lv_window.view`` (after the window site): installed after the window records,
restored before them. Any subset of the contributors works."""
from .. import Site

MEMCMP = 0x4163B3C0
MASK_SITES = (0x40F1B7F0, 0x40F1B880)
MASK_REGION = (0x40F1B748, 0x40F1B9F0)

SITE = Site(
    name='lv_mask', kind='code32', address=0x0, old=0x0,
    adapter='z63_site_lv_mask', source='native/arm_time/sites/lv_mask.c',
    cls='A', wrapper='C', set='lv_window.view', rank=3, needs_q=False,
    stock_calls={'stock_lv_memcmp': MEMCMP},
    order=(('pre', 7), ('pre', 10)),
    addresses=MASK_SITES, callee=MEMCMP, ranks=(3, 4), region=MASK_REGION, declare_unused=False,
    purpose='view-pass memcmp call sites -> bl z63_site_lv_mask (stock memcmp once, then G7, then G10 on the mask in w22)')
