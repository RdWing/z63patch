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
/* Shared site "lv_mask" (z63patch/gate_groups/sites/lv_mask.py): the hook signatures, defined once.
 * A contributor includes this header and defines its hook with exactly this prototype; the core
 * adapter (lv_mask.c) includes it too.
 *
 * Role "pre", order G7, G10, BEFORE the stock memcmp 0x4163B3C0 of the view pass (the hooks
 * read neither buffer): each hook with a nonzero phase gets the change mask as the previous one
 * left it (w22 at the call for the first) and returns the mask to pass on. The adapter puts the
 * last mask into x22 when it differs from w22 (x22 is left as it was otherwise), then calls memcmp
 * with the caller's x0-x2 and returns its x0. */
#ifndef Z63_SITE_LV_MASK_H
#define Z63_SITE_LV_MASK_H
#include <stdint.h>
uint32_t z63h_lv_mask_g7(uint64_t page,uint32_t phase,uint32_t mask);    /* role pre */
uint32_t z63h_lv_mask_g10(uint64_t page,uint32_t phase,uint32_t mask);   /* role pre */
#endif
