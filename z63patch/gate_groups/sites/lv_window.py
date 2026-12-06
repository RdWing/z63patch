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
"""Shared site "lv_window": the two BL call sites of the LV window leaf 0x411894D8 (0x40F1BAD4 in the
view pass, 0x40F1E160 in the per-frame window builder). Hook signatures and order are fixed here and
in native/arm_time/sites/lv_window.h: G7 (desqueeze: open-gate rows and the ratio, as its own records
did) then G10 (open gate, in the compositions whose G10 form has a hook here), both after the stock
leaf. Ranks 1 and 2 of the set ``lv_window.view``, which the mask site
``lv_mask`` (ranks 3 and 4) shares: windows install first and restore last, as G7's set did.
Any subset of the contributors works."""
from .. import Site

WINDOW_LEAF = 0x411894D8
WINDOW_SITES = (0x40F1BAD4, 0x40F1E160)

SITE = Site(
    name='lv_window', kind='code32', address=0x0, old=0x0,
    adapter='z63_site_lv_window', source='native/arm_time/sites/lv_window.c',
    cls='A', wrapper='C', set='lv_window.view', rank=1, needs_q=False,
    stock_calls={'stock_lv_window': WINDOW_LEAF},
    order=(('post', 7), ('post', 10)),
    addresses=WINDOW_SITES, callee=WINDOW_LEAF, ranks=(1, 2), declare_unused=False,
    purpose='LV window leaf call sites -> bl z63_site_lv_window (stock leaf once, then G7, then G10)')
