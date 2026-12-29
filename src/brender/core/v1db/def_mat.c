/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "def_mat.h"

#include "core/fw/resource.h"
#include "core/math/matrix23.h"
#include "core/v1db/dbsetup.h"

// FUNCTION: CARMA2_HW 0x00526940
// FUNCTION: CARMA2_SW 0x00521fe0
// FUNCTION: CARMA2_CHEAT 0x0052c530
br_material* C2_HOOK_CDECL SetupDefaultMaterial(void) {
    // GLOBAL: CARMA2_HW 0x006ad520
    // GLOBAL: CARMA2_SW 0x006a6ca8
    // GLOBAL: CARMA2_CHEAT 0x006b4bb0
    static br_material* default_mat;

    C2_HOOK_BUG_ON(sizeof(br_material) != 156);
    C2_HOOK_ASSERT((uintptr_t)&v1db.res == (uintptr_t)0x0079f494);

    default_mat = BrResAllocate(v1db.res, sizeof(br_material), BR_MEMORY_MATERIAL);
    if (default_mat == NULL) {
        return NULL;
    }
    default_mat->identifier = "default_mat";
    default_mat->colour = BR_COLOUR_RGB(255, 255, 255);
    default_mat->opacity = 255;
    default_mat->ka = 0.1f;
    default_mat->kd = 0.7f;
    default_mat->ks = 0.0f;
    default_mat->power = 20.f;
    default_mat->flags = BR_MATF_LIGHT;
    BrMatrix23Identity(&default_mat->map_transform);
    default_mat->index_base = 10;
    default_mat->index_range = 31;
    return default_mat;
}
