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
"""G13, black level flicker fix: sensor register 0x2830 = 0x01 in sensor modes 8-16.

ZR C2.00 writes sensor register 0x2830; the Z6III C2.01 never does. One record, the sensor
dispatcher's only BL to the packet sender (0x4116D4A4 `bl 0x4116D570`, reached by every type whose
handler ends in the shared tail 0x4116D49C). The adapter runs the stock sender with the stock
arguments first. Then, only when that returned 0, the rows are type 9's (x1 is type 9's length list
[0xA04CE57F0] + 0x11F810 and x0 is one of its rows [0xA04CE57F0] + 0x11F6D0 + 16 * r with r 2..10,
i.e. modes 8..16), and the group is LIVE, it calls the stock sender once more with the one packet
81 28 30 01 (length list [4, 0]) built on its own stack. That is the packet the stock sender sends
as the second entry of a [4, 4] list. The stock result is returned. Otherwise, with no page, the
group not selected or not LIVE: the stock call only.

Its own arm bit; requires only the infrastructure (no settings, menu or state). In s7-all, the
all-groups deliverable, and alone in stage s7-blacklevel. Emulator only: DO_NOT_FLASH like every stage. Turning the group off does not
put the register back: the sensor keeps the value until it is powered off."""
from . import Group, Code, bl_word

ID = 13
SLOT = (0x401C1000, 0x401C2000)
SEND_CALL, SENDER = 0x4116D4A4, 0x4116D570      # dispatcher tail: bl sender (x0 rows, x1 u16 length list)
BLOCK_PTR = 0xA04CE57F0                          # sensor block pointer (run-time allocation)
T9_ROWS, T9_LENS, T9_STRIDE = 0x11F6D0, 0x11F810, 16   # type 9: rows of modes 6..18, its length list
FIRST_ROW, LAST_ROW = 2, 10                      # modes 8..16
PACKET = bytes((0x81, 0x28, 0x30, 0x01))

STAGES = {'s7-blacklevel': ('marker', 'blacklevel')}

GROUP = Group(
    id=ID, name='blacklevel', title='Black level flicker fix (sensor register 0x2830 = 0x01 in modes 8-16)',
    source='native/arm_time/groups/blacklevel.c',
    slot=SLOT,
    records=(
        Code(address=SEND_CALL, old=bl_word(SEND_CALL, SENDER), symbol='z63_bl_send', link=True, cls='A', wrapper='C',
             needs_q=True,
             purpose='sensor dispatcher tail: after the stock type 9 rows of modes 8-16, one more packet 81 28 30 01 while LIVE'),
    ),
    stock_calls={'stock_send': SENDER},
    replay_tests=('tests/test_arm_time_s7_blacklevel.py',),
    movie_publish=True)          # never reads the published settings word
