/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "bswap.h"

#define SWAP(A, B) { (A) ^= (B); (B) ^= (A); (A) ^= (B); }

// FUNCTION: CARMA2_HW 0x00528190
// FUNCTION: CARMA2_SW 0x00523830
// FUNCTION: CARMA2_CHEAT 0x0052dd80
br_uint_32 C2_HOOK_CDECL BrSwap32(br_uint_32 l) {
    union { // size: 0x4
        unsigned long l; // @0x0
        unsigned char c[4]; // @0x0
    } u;

    u.l = l;
    SWAP(u.c[0], u.c[3]);
    SWAP(u.c[1], u.c[2]);
    return u.l;
}

// FUNCTION: CARMA2_HW 0x005281d0
// FUNCTION: CARMA2_SW 0x00523870
// FUNCTION: CARMA2_CHEAT 0x0052ddc0
br_uint_16 C2_HOOK_CDECL BrSwap16(br_uint_16 s) {
    union { // size: 0x2
        unsigned short s; // @0x0
        unsigned char c[2]; // @0x0
    } u;

    u.s = s;
    SWAP(u.c[0], u.c[1]);
    return u.s;
}

// FUNCTION: CARMA2_HW 0x00528200
// FUNCTION: CARMA2_SW 0x005238a0
// FUNCTION: CARMA2_CHEAT 0x0052ddf0
br_float C2_HOOK_CDECL BrSwapFloat(br_float f) {
    union { // size: 0x4
        br_float f; // @0x0
        unsigned char c[4]; // @0x0
    } u;

    u.f = f;
    SWAP(u.c[0], u.c[3]);
    SWAP(u.c[1], u.c[2]);
    return u.f;
}

// FUNCTION: CARMA2_HW 0x00528240
// FUNCTION: CARMA2_SW 0x005238e0
// FUNCTION: CARMA2_CHEAT 0x0052de30
void* C2_HOOK_CDECL BrSwapBlock(void* block, int count, int size) {
    br_uint_8* cp;
    int i;
    int k;

    switch (size) {
    case 1:
        break;
    case 2:
        for (i = 0, cp = block; i < count; i++, cp += 2) {
            SWAP(cp[0], cp[1]);
        }
        break;
    case 3:
        for (i = 0, cp = block; i < count; i++, cp += 3) {
            SWAP(cp[0], cp[2]);
        }
        break;
    case 4:
        for (i = 0, cp = block; i < count; i++, cp += 4) {
            SWAP(cp[0], cp[3]);
            SWAP(cp[1], cp[2]);
        }
        break;
    case 8:
        for (i = 0, cp = block; i < count; i++, cp += 8) {
            SWAP(cp[0], cp[7]);
            SWAP(cp[1], cp[6]);
            SWAP(cp[2], cp[5]);
            SWAP(cp[3], cp[4]);
        }
        break;
    default:
        for (i = 0, cp = block; i < count; i++, cp += size) {
            for (k = 0; k < size / 2; k++) {
                SWAP(cp[k], cp[size - k - 1]);
            }
        }
        break;
    }
    return block;
}
