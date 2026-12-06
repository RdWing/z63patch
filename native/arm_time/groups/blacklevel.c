/* SPDX-License-Identifier: AGPL-3.0-only
 * SPDX-FileCopyrightText: 2026 RdWing
 *
 * z63patch - Nikon Z6III Modifications
 * AGPLv3 Open Source. Use is subject to license terms.
 * DO NOT ALTER OR REMOVE COPYRIGHT NOTICES OR THIS FILE HEADER.
 *
 * @package z63patch
 * @license AGPLv3 License (https://opensource.org/licenses/AGPL-3.0)
 *
 *   Copyright (C) 2026 RdWing
 *
 * G13: black level flicker fix (emulator only, DO_NOT_FLASH; z63patch/gate_groups/blacklevel.py).
 *
 * One record: 0x4116D4A4 bl 0x4116D570, the sensor dispatcher's call of the packet sender
 * (x0 = packet bytes, x1 = u16 length list ending in 0; returns 0 when every packet went out).
 * The dispatcher's shared tail reaches it for many packet types; type 9 is the only one whose
 * length list is the block's +0x11F810, and its rows (16 B each) start at +0x11F6D0 for mode 6.
 *
 * The stock call runs first with the stock arguments. When it returned 0, the arguments are
 * type 9's rows of modes 8..16 and the group is LIVE, the sender runs once more with the packet
 * 81 28 30 01 and the length list [4, 0], both on this frame's stack (the sender's transport
 * copies the bytes into its own TX buffer before the transfer and keeps no pointer to them). The
 * stock result is returned in every case. No page, not selected, not LIVE, another type or mode:
 * the stock call only. No loop, no store outside the frame but the ACT count. */
#include <stdint.h>
#include "../gate_api.h"
typedef uint32_t u32;typedef uint64_t u64;

#define BL 13u
#define BLOCK_PTR  0xa04ce57f0ull
#define T9_ROWS    0x11f6d0u
#define T9_LENS    0x11f810u
#define T9_STRIDE  16u
#define FIRST_ROW  2u          /* mode 8 */
#define LAST_ROW   10u         /* mode 16 */
#define PACKET     0x01302881u /* bytes 81 28 30 01 */

u32 stock_send(u64 bytes,u64 lens);

u32 z63_bl_send(u64 bytes,u64 lens);
u32 z63_bl_send(u64 bytes,u64 lens) {
    u64 p=z63g_page();
    u32 r=stock_send(bytes,lens);
    if(!p||r)return r;
    u64 blk=z63g_ld64(BLOCK_PTR);
    if(lens!=blk+T9_LENS)return r;
    u64 d=bytes-(blk+T9_ROWS+FIRST_ROW*T9_STRIDE);
    if(d>(LAST_ROW-FIRST_ROW)*T9_STRIDE||(d&(T9_STRIDE-1u)))return r;
    u32 ph=z63g_act_enter(p,BL);
    if(!ph)return r;
    if(ph==Z63_LIVE) {
        volatile u32 frame[2];
        frame[0]=PACKET;
        frame[1]=4u;           /* u16 lengths 4, 0 */
        (void)stock_send((u64)(uintptr_t)&frame[0],(u64)(uintptr_t)&frame[1]);
    }
    z63g_act_leave(p,BL);
    return r;
}
