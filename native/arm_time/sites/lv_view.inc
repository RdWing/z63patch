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
/* Shared by the adapters of the sites lv_window and lv_mask (included by both, one copy): the gate
 * lookup and the contributors' phases in one call. Each adapter's entry is a stub that makes the
 * acquire load of P first and then reaches its C part, which calls lv_view_enter before the stock
 * call: the page (0 = none) and the phase of every contributor of either site (each group once),
 * 4 bits per group id. The stock functions are called directly (bl; they are the sites' declared
 * stock calls, linked as externals), not through a veneer. */
#ifndef Z63_SITE_LV_VIEW_INC
#define Z63_SITE_LV_VIEW_INC
#ifndef Z63_SITE_LV_WINDOW_CONTRIBUTORS
#define Z63_SITE_LV_WINDOW_CONTRIBUTORS(X)
#endif
#ifndef Z63_SITE_LV_MASK_CONTRIBUTORS
#define Z63_SITE_LV_MASK_CONTRIBUTORS(X)
#endif
#define Z63_X_LV_ID(g,hook) |(1u<<(g))
#define Z63_LV_IDS (0u Z63_SITE_LV_WINDOW_CONTRIBUTORS(Z63_X_LV_ID) Z63_SITE_LV_MASK_CONTRIBUTORS(Z63_X_LV_ID))
struct z63_lv_view{u64 p,ph;};
#define Z63_LV_PH(e,g) ((u32)((e).ph>>(4u*(g)))&15u)
NOINLINE static struct z63_lv_view lv_view_enter(void) {
    struct z63_lv_view e={gate_page(),0};
    if(e.p) {
#pragma clang loop unroll(full)
        for(u32 g=1;g<16u;g++)if((Z63_LV_IDS>>g)&1u)e.ph|=(u64)site_phase(e.p,g)<<(4u*g);
    }
    return e;
}
#endif
