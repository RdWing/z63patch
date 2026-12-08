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
"""G10 in the H.265 3:2 stages only: the 3:2 view while an H.265 3:2 session records, through the
shared sites `lv_window` (the LV window leaf calls 0x40F1BAD4, 0x40F1E160) and `lv_mask` (the
view-pass memcmp calls 0x40F1B7F0, 0x40F1B880); hooks in native/arm_time/groups/open_gate_view.c
(built with -DZ63_OG_HEVC, included by open_gate.c).

Not a part of GROUP (not in PARTS): only the H.265 3:2 variants (open_gate.py _hevc_variant) add
SHARED, so no other composition contributes to these sites from G10. Standby keeps stock's 16:9
window {0,54,1024,630} (the standby readout is stock's 16:9 band). The record-start view pass of an
admitted session (view-pass mode 8, hv_on) forces the window recompute and the window becomes
{0,0,1024,682}; the recording-end event below puts it back before the standby plan, and failing
that the next view pass of any kind (the stop pass, or a menu close or the mode lever) forces it back. The screen output follows the window (the per-frame rectangle at spec+0x1C0). G10
state +0x30 (in the 10c range, unused by 10c): 1 while the 3:2 recording view is decided, 2 after
the stop event ended it (until the next pass clears it).

One record of its own (only in those variants): the stock BL 0x40F6E398 -> 0x40F62768 (the mode
event 9 at the end of a recording, before the standby plan and the reservation release) becomes
bl g10_ogv_stop, which puts the window back to the 16:9 rows there, so the standby plan's first
frames are placed in the 16:9 window; the stop pass then only clears the state. Composed with G7
(no view-pass option: s7-all2) it also puts a window holding the 3:2 rows squeezed by one of G7's
ratios back to the 16:9 rows squeezed by that ratio (G7's standby window; ogv_dq_stop)."""
from . import Shared, Code, bl_word

SHARED = (Shared(site='lv_window'), Shared(site='lv_mask'))

STOP_EVENT, STOP_EVENT_BL = 0x40F62768, 0x40F6E398
STOCK_CALLS = {'stock_ogv_mode': STOP_EVENT}
RECORDS = (Code(address=STOP_EVENT_BL, old=bl_word(STOP_EVENT_BL, STOP_EVENT), symbol='g10_ogv_stop', link=True, cls='A',
                wrapper='C', purpose='recording-end mode event: bl 0x40F62768 (w0 = 9) -> bl g10_ogv_stop (the 3:2 recording '
                'view ends here: the window it set goes back to the 16:9 rows before the standby plan; then stock)',
                set='ogview', rank=1, needs_q=True, stores=True),)
