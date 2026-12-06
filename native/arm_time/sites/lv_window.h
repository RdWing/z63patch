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
/* Shared site "lv_window" (z63patch/gate_groups/sites/lv_window.py): the hook signatures, defined once.
 * A contributor includes this header and defines its hook with exactly this prototype; the core
 * adapter (lv_window.c) includes it too.
 *
 * Role "post", order G7, G10, AFTER the stock LV window leaf 0x411894D8(output, window class, x2,
 * rect, ...): x0 the output index, x1 the window class, x3 the rectangle the leaf filled (x0..y1,
 * u16 each). A hook runs when its phase taken before the leaf call is nonzero (the rule G7's own
 * window records had; the hook's ACT hold re-checks the phase) and may edit the rectangle in
 * place; `result` is the leaf's x0 (0: nothing written). The adapter returns it. */
#ifndef Z63_SITE_LV_WINDOW_H
#define Z63_SITE_LV_WINDOW_H
#include <stdint.h>
void z63h_lv_window_g7(uint64_t page,uint32_t phase,uint32_t output,uint32_t window_class,void *rect,uint64_t result);    /* role post */
void z63h_lv_window_g10(uint64_t page,uint32_t phase,uint32_t output,uint32_t window_class,void *rect,uint64_t result);   /* role post */
#endif
