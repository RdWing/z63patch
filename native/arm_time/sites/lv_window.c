// SPDX-License-Identifier: AGPL-3.0-only
// SPDX-FileCopyrightText: 2026 RdWing
/**
 * z63patch - Nikon Z6III Modifications
 * AGPLv3 Open Source. Use is subject to license terms.
 * DO NOT ALTER OR REMOVE COPYRIGHT NOTICES OR THIS FILE HEADER.
 *
 * @package z63patch
 * @license AGPLv3 License (https://opensource.org/licenses/AGPL-3.0)
 *
 *   Copyright (C) 2026 RdWing
 *
 */
/* Shared site "lv_window": the two BL call sites of the LV window leaf 0x411894D8.
 * Declared by z63patch/gate_groups/sites/lv_window.py; included into the gate core through the
 * generated gate_sites.inc when a group of the composition contributes. One merged adapter for
 * both records: the gate lookup first, the contributors' phases, the stock leaf exactly once with
 * the caller's argument registers x0-x7, then the post hooks in the site's order.
 * Hook signatures: sites/lv_window.h. */
#include "lv_window.h"
#include "lv_view.inc"
u64 stock_lv_window(u64 a0,u64 a1,u64 a2,u64 a3);
#define Z63_X_DECLARE_POST(g,hook) void hook(u64 page,u32 phase,u32 output,u32 window_class,void *rect,u64 result);
Z63_SITE_LV_WINDOW_POST(Z63_X_DECLARE_POST)
/* The leaf 0x411894D8 is a leaf function reading x0-x3 only (and x8-x11 as scratch), so the
 * caller's x0-x3 are passed on and x4-x7 are not (static check in
 * tests/test_arm_time_s7_desqueeze.py, test_callees_take_register_arguments_only). */
__attribute__((used)) u64 z63_site_lv_window_c(u64 a0,u64 a1,u64 a2,u64 a3) {
    struct z63_lv_view e=lv_view_enter();
    u64 r=stock_lv_window(a0,a1,a2,a3);
#define Z63_X_POST(g,hook) if(Z63_LV_PH(e,g))hook(e.p,Z63_LV_PH(e,g),(u32)a0,(u32)a1,(void *)a3,r);
    if(e.p) {Z63_SITE_LV_WINDOW_POST(Z63_X_POST)}
    __asm__ volatile("":::"memory");
    return r;
}
__asm__(
".text\n"
".p2align 2\n"
".global z63_site_lv_window\n"
".type z63_site_lv_window,%function\n"
"z63_site_lv_window:\n"
"  movz x16,#0xae20\n"
"  movk x16,#0x028c,lsl #16\n"
"  movk x16,#0xa,lsl #32\n"
"  ldar x16,[x16]\n"
"  b z63_site_lv_window_c\n"
".size z63_site_lv_window,.-z63_site_lv_window\n"
);
/* The X macros are per site: several sites are included into one core. */
#undef Z63_X_DECLARE_POST
#undef Z63_X_POST
