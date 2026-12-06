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
/* Shared site "lv_mask": the two memcmp calls of the view pass (0x40F1B7F0, 0x40F1B880).
 * Declared by z63patch/gate_groups/sites/lv_mask.py; included into the gate core through the
 * generated gate_sites.inc when a group of the composition contributes. One merged adapter for
 * both records. z63_site_lv_mask makes the acquire load of P first (x16), then calls
 * z63_site_lv_mask_c with x3 = x22: the gate lookup and the contributors' phases (lv_view.inc), the
 * stock memcmp exactly once with x0-x2 (its three arguments), then the post hooks in the site's
 * order on the mask. It returns memcmp's x0 and puts the mask into x22 (unchanged when no hook
 * changed it). w22 holds the change mask from 0x40F1B75C until 0x40F1B9EC (mov w25,w22) and is
 * read nowhere else in between (static checks in tests/test_arm_time_s7_desqueeze.py), so changing
 * this callee-saved register is the record's purpose. Hook signatures: sites/lv_mask.h. */
#include "lv_mask.h"
#include "lv_view.inc"
u64 stock_lv_memcmp(u64 a0,u64 a1,u64 a2);
#define Z63_X_DECLARE_PRE(g,hook) u32 hook(u64 page,u32 phase,u32 mask);
Z63_SITE_LV_MASK_PRE(Z63_X_DECLARE_PRE)
/* The pre hooks on the mask; returns the x22 to leave (unchanged when no hook changed w22). */
__attribute__((used)) u64 z63_site_lv_mask_c(u64 x22) {
    struct z63_lv_view e=lv_view_enter();
    u32 mask=(u32)x22;
#define Z63_X_PRE(g,hook) if(Z63_LV_PH(e,g))mask=hook(e.p,Z63_LV_PH(e,g),mask);
    if(e.p) {Z63_SITE_LV_MASK_PRE(Z63_X_PRE)}
    __asm__ volatile("":::"memory");
    return mask!=(u32)x22?(u64)mask:x22;
}
__asm__(
".text\n"
".p2align 2\n"
".global z63_site_lv_mask\n"
".type z63_site_lv_mask,%function\n"
"z63_site_lv_mask:\n"
"  stp x29,x30,[sp,#-48]!\n"
"  mov x29,sp\n"
"  stp x0,x1,[sp,#16]\n"
"  str x2,[sp,#32]\n"
"  movz x16,#0xae20\n"
"  movk x16,#0x028c,lsl #16\n"
"  movk x16,#0xa,lsl #32\n"
"  ldar x16,[x16]\n"
"  mov x0,x22\n"
"  bl z63_site_lv_mask_c\n"
"  mov x22,x0\n"
"  ldp x0,x1,[sp,#16]\n"
"  ldr x2,[sp,#32]\n"
"  bl stock_lv_memcmp\n"
"  ldp x29,x30,[sp],#48\n"
"  ret\n"
".size z63_site_lv_mask,.-z63_site_lv_mask\n"
);
/* The X macros are per site: several sites are included into one core. */
#undef Z63_X_DECLARE_PRE
#undef Z63_X_PRE
