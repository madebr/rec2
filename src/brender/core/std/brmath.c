/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "brmath.h"

#include "c2_math.h"

// FUNCTION: CARMA2_HW 0x0053f4a0
// FUNCTION: CARMA2_SW 0x0053ab40
// FUNCTION: CARMA2_CHEAT 0x00545090
float C2_HOOK_CDECL BrFloatFloor(float f) {
    return floorf(f);
}

// FUNCTION: CARMA2_HW 0x0053f4c0
// FUNCTION: CARMA2_SW 0x0053ab60
// FUNCTION: CARMA2_CHEAT 0x005450b0
float C2_HOOK_CDECL BrFloatCeil(float f) {
    return ceilf(f);
}

// FUNCTION: CARMA2_HW 0x0053f4e0
// FUNCTION: CARMA2_SW 0x0053ab80
// FUNCTION: CARMA2_CHEAT 0x005450d0
float C2_HOOK_CDECL BrFloatSqrt(float f) {

#ifdef REC2_MATCHING
    return (float)sqrt(f);
#else
    return sqrtf(f);
#endif
}

// FUNCTION: CARMA2_HW 0x0053f4f0
// FUNCTION: CARMA2_SW 0x0053ab90
// FUNCTION: CARMA2_CHEAT 0x005450e0
float C2_HOOK_CDECL BrFloatPow(float a, float b) {

    return (float)pow(a, b);
}

// FUNCTION: CARMA2_HW 0x0053f500
// FUNCTION: CARMA2_SW 0x0053aba0
// FUNCTION: CARMA2_CHEAT 0x005450f0
float C2_HOOK_CDECL BrFloatAtan2(float x, float y) {

    return atan2f(x, y);
}
