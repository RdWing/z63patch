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
#ifndef Z63_SETTINGS_BIND_H
#define Z63_SETTINGS_BIND_H
#include <stdint.h>
/* Size/rate binding of the open-gate choice. Pure functions,
 * registers only, no table: used by the gate units' record reader (settings_record.c) and by the
 * hand-written field readers of groups/prores.c and groups/log.c.
 *
 * Record: bits 8-23 payload (unchanged layout; payload bit 12 = word bit 20 = open gate), bits
 * 24-31 check. The check term d = check ^ crc8(payload):
 *   d == 0                 plain record (every record written before the binding, and every record with
 *                          bit 20 clear);
 *   d == term(i), bit 20   open gate chosen for the eligible pair i, one of ten (N-RAW size 6 or 4,
 *                          6K / 4K, x rate 4..8, 59.94/50/30/25/24p):
 *                            i 0..5  rate 6..8, i = 3 * (size == 4) + rate - 6,
 *                                    terms 0x0F 0x33 0x3C 0x55 0x5A 0x66;
 *                            i 6..9  rate 4 or 5, i = 6 + 2 * (size == 4) + rate - 4,
 *                                    terms 0x69 0x96 0x99 0xA5;
 *   anything else          foreign.
 * The ten terms have weight 4, are distinct, nonzero, at Hamming distance >= 4 from each other and
 * from 0, and no XOR of two of {0, terms} is a single bit or the CRC syndrome of a single payload
 * bit: so any one-bit error in bits 8-31 of any valid record (plain or bound) is foreign, as before
 * the binding.
 *
 * Indices 0..5 and their terms are those of the earlier six-pair format, so a record that format
 * wrote reads the same here. A unit of the six-pair format reads a record bound with one of the
 * four 60p / 50p terms as foreign (tests/test_feature_settings_bind.py, fixture
 * tests/gate_fixtures/settings_six_pair/). */
#define Z63_OG_BIND_TERMS_LO 0x9669665a553c330full   /* term(i) = byte i, i 0..7 */
#define Z63_OG_BIND_TERMS_HI 0xa599ull               /* term(8 + i) = byte i */
#define Z63_OG_BIND_NONE 10u

/* The pair index of (size, rate), 0..9, or Z63_OG_BIND_NONE when the pair is not in the format. */
static inline uint32_t z63_og_bind_index(uint32_t size,uint32_t rate) {
    if(size!=6u&&size!=4u)return Z63_OG_BIND_NONE;
    if(rate>=6u&&rate<=8u)return (size==4u?3u:0u)+rate-6u;
    return rate>=4u&&rate<=5u?6u+(size==4u?2u:0u)+rate-4u:Z63_OG_BIND_NONE;
}
/* The check term of pair i (0 for i >= 10). */
static inline uint32_t z63_og_bind_term(uint32_t i) {
    if(i<8u)return (uint32_t)(Z63_OG_BIND_TERMS_LO>>(8u*i))&255u;
    return i<10u?(uint32_t)(Z63_OG_BIND_TERMS_HI>>(8u*(i-8u)))&255u:0u;
}
/* The pair a nonzero term names, Z63_OG_BIND_NONE for none (branch-free zero-byte search over
 * both words; the lowest flagged byte is exact). */
static inline uint32_t z63_og_bind_find(uint32_t d) {
    d&=255u;
    if(!d)return Z63_OG_BIND_NONE;
    uint64_t x=Z63_OG_BIND_TERMS_LO^((uint64_t)d*0x0101010101010101ull);
    uint64_t t=(x-0x0101010101010101ull)&~x&0x8080808080808080ull;
    if(t)return (uint32_t)(__builtin_ctzll(t)>>3);
    uint64_t y=Z63_OG_BIND_TERMS_HI^((uint64_t)d*0x0101ull);
    uint64_t u=(y-0x0101ull)&~y&0x8080ull;
    return u?8u+(uint32_t)(__builtin_ctzll(u)>>3):Z63_OG_BIND_NONE;
}
#ifdef Z63_OG_HEVC
/* The experimental H.265 3:2 stage only (built with -DZ63_OG_HEVC; no other stage and no package):
 * three more terms, with bit 20, for the H.265 8-bit 3:2 choice. The stock settings keep the UHD
 * row (H.265 8-bit size 2) and its rate; the term names the rate:
 *   j 0..2  H.265 8-bit size 2, rate 6..8 (29.97/25/23.976p), j = rate - 6, terms 0xAA 0xC3 0xCC.
 * With the ten pair terms they keep every rule above (weight 4, distinct, distance >= 4 from each
 * other, from the ten and from 0, no pairwise XOR a single bit or a single payload bit's CRC
 * syndrome). A unit built without the switch reads such a record as foreign. */
#define Z63_OG_HEVC_TERMS 0xccc3aau   /* term(j) = byte j */
#define Z63_OG_HEVC_NONE 3u
/* The H.265 pair index of (H.265 8-bit size, rate), 0..2, or Z63_OG_HEVC_NONE. */
static inline uint32_t z63_og_hevc_index(uint32_t size,uint32_t rate) {
    return size==2u&&rate>=6u&&rate<=8u?rate-6u:Z63_OG_HEVC_NONE;
}
static inline uint32_t z63_og_hevc_term(uint32_t j) {
    return j<3u?(Z63_OG_HEVC_TERMS>>(8u*j))&255u:0u;
}
static inline uint32_t z63_og_hevc_find(uint32_t d) {
    d&=255u;
    return d==0xaau?0u:d==0xc3u?1u:d==0xccu?2u:Z63_OG_HEVC_NONE;
}
#ifdef Z63_OG_HEVC10
/* With the 10-bit part (-DZ63_OG_HEVC10 as well), bit 20 of a record with an H.265 term names the
 * file type the choice belongs to: set = H.265 8-bit (as above), clear = H.265 10-bit, with the
 * same three terms naming the rate of that file type's own size and rate slots. No new term: a
 * single-bit error still never reaches a valid record (flipping bit 20 alone changes the check
 * term by the CRC syndrome of payload bit 12, which no XOR of two of {0, terms} equals). A build
 * without this switch reads the 10-bit form as foreign. */
#define Z63_OG_HEVC_TEN_TERM 0x100u   /* encoder argument only: term | this = write the 10-bit form */
#ifdef Z63_OG_HEVCL
/* The two-class stage (-DZ63_OG_HEVCL as well): a second H.265 10-bit class, the large class (4800 x
 * 3200), stored as the 5.4K row of H.265 10-bit (size 7) at rate 6..8 and bound by its own three
 * terms: bit 20 clear with the pair terms of indices 0..2 (0x0F 0x33 0x3C), j = rate - 6. Without
 * this switch every build reads bit 20 clear with a pair term as foreign (the pair terms need bit
 * 20), so the combination was unused. No term is added to the set {0, ten pair terms, three H.265
 * terms}: the single-bit rule above holds unchanged (it depends only on that set; flipping bit 20
 * changes the check term by the CRC syndrome of payload bit 12). Each class keeps its own terms, so
 * a size change 2 <-> 7 at the same rate, by any route, reads as no choice, as in the 10-bit stage.
 * A unit without the switch reads a large-class record as foreign. */
#define Z63_OG_HEVCL_TERM 0x200u      /* encoder argument only: term | this = write the large-class form */
static inline uint32_t z63_og_hevcl_index(uint32_t size,uint32_t rate) {
    return size==7u&&rate>=6u&&rate<=8u?rate-6u:Z63_OG_HEVC_NONE;
}
/* The large-class index a term names with bit 20 clear (payload bit 12), else Z63_OG_HEVC_NONE. */
static inline uint32_t z63_og_hevcl_find(uint32_t payload,uint32_t d) {
    if((payload>>12)&1u)return Z63_OG_HEVC_NONE;
    d&=255u;
    return d==0x0fu?0u:d==0x33u?1u:d==0x3cu?2u:Z63_OG_HEVC_NONE;   /* z63_og_bind_term(0..2) */
}
#endif
#endif
#endif
/* A check term the record format accepts for this payload. */
static inline uint32_t z63_og_term_ok(uint32_t payload,uint32_t d) {
    d&=255u;
#ifdef Z63_OG_HEVCL
    if(z63_og_hevcl_find(payload,d)<Z63_OG_HEVC_NONE)return 1u;   /* the large-class form */
#endif
#ifdef Z63_OG_HEVC10
    if(d&&z63_og_hevc_find(d)<Z63_OG_HEVC_NONE)return 1u;   /* either form */
#elif defined(Z63_OG_HEVC)
    if(d&&((payload>>12)&1u)&&z63_og_hevc_find(d)<Z63_OG_HEVC_NONE)return 1u;
#endif
    return !d||(((payload>>12)&1u)&&z63_og_bind_find(d)<Z63_OG_BIND_NONE);
}
/* The payload marker (bits 13-15, m = payload & 0xe000). Without the stills opt-in switch: v2
 * 0xa000, v3 0xc000. With it (-DZ63_BL_OPTIN) two more: v2 with the stills black level opt-in
 * 0x8000 and v3 with it 0xe000, so every marker with bit 15 set is a record marker, bit 14 is the
 * version and the opt-in is bit 13 == bit 14. The CRC, the field layout and every check term are
 * unchanged: a one-bit error that turns one marker into another changes the CRC by that bit's
 * syndrome, which no accepted term absorbs. A reader built without the switch reads an opt-in
 * record as foreign. */
#ifdef Z63_BL_OPTIN
#define Z63_MARK_OK(m)    (((m)&0x8000u)!=0u)
#define Z63_MARK_V3(m)    (((m)&0x4000u)!=0u)
#define Z63_MARK_OPTIN(m) (((((m)>>13)^((m)>>14))&1u)==0u)
#else
#define Z63_MARK_OK(m)    ((m)==0xa000u||(m)==0xc000u)
#define Z63_MARK_V3(m)    ((m)==0xc000u)
#endif
#endif
