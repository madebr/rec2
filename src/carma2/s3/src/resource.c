/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "../include/s3/internal/resource.h"

// FUNCTION: CARMA2_HW 0x00565af7
// FUNCTION: CARMA2_SW 0x00561197
// FUNCTION: CARMA2_CHEAT 0x0056b6e7
void* C2_HOOK_FASTCALL S3MemAllocate(br_size_t size, br_uint_8 type) {
    void *result;

    result = BrMemAllocate(size, type);
    return result;
}

// FUNCTION: CARMA2_HW 0x00565b1d
// FUNCTION: CARMA2_SW 0x005611bd
// FUNCTION: CARMA2_CHEAT 0x0056b70d
void C2_HOOK_FASTCALL S3MemFree(void* p) {

    BrMemFree(p);
}

// FUNCTION: CARMA2_HW 0x00568bdc
// FUNCTION: CARMA2_SW 0x0056427c
// FUNCTION: CARMA2_CHEAT 0x0056e7cc
int C2_HOOK_FASTCALL S3GetFileSize(FILE *pF) {
    struct {
        int current;
        int end;
    } pos;

    pos.current = ftell(pF);
    fseek(pF, 0, SEEK_END);
    pos.end = ftell(pF);
    fseek(pF, pos.current, SEEK_SET);
    return pos.end;
}
