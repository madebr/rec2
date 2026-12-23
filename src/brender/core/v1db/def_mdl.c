/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "def_mdl.h"

#include "brender/br_types.h"

// GLOBAL: CARMA2_HW 0x00665208
// GLOBAL: CARMA2_SW 0x0065f9a0
// GLOBAL: CARMA2_CHEAT 0x0066cac0
br_face default_model_faces[] = {
    { { 0, 1, 2, }, 1, NULL, 0, 0, 0, 0, BR_MATF_SMOOTH, },
    { { 0, 2, 3, }, 1, NULL, 0, 0, 0, 0, BR_MATF_LIGHT, },
    { { 0, 4, 5, }, 1, NULL, 0, 0, 0, 0, BR_MATF_SMOOTH, },
    { { 0, 5, 1, }, 1, NULL, 0, 0, 0, 0, BR_MATF_LIGHT, },
    { { 1, 5, 6, }, 1, NULL, 0, 0, 0, 0, BR_MATF_SMOOTH, },
    { { 1, 6, 2, }, 1, NULL, 0, 0, 0, 0, BR_MATF_LIGHT, },
    { { 2, 6, 7, }, 1, NULL, 0, 0, 0, 0, BR_MATF_SMOOTH, },
    { { 2, 7, 3, }, 1, NULL, 0, 0, 0, 0, BR_MATF_LIGHT, },
    { { 3, 7, 4, }, 1, NULL, 0, 0, 0, 0, BR_MATF_SMOOTH, },
    { { 3, 4, 0, }, 1, NULL, 0, 0, 0, 0, BR_MATF_LIGHT, },
    { { 4, 7, 6, }, 1, NULL, 0, 0, 0, 0, BR_MATF_SMOOTH, },
    { { 4, 6, 5, }, 1, NULL, 0, 0, 0, 0, BR_MATF_LIGHT, },
};

// GLOBAL: CARMA2_HW 0x006650c8
// GLOBAL: CARMA2_SW 0x0065f860
// GLOBAL: CARMA2_CHEAT 0x0066c980
br_vertex default_model_vertices[] = {
    { { { -1.f, -1.f,  1.f }, }, { { .0f,  .99f, }, }, },
    { { {  1.f, -1.f,  1.f }, }, { { .99f, .99f, }, }, },
    { { {  1.f,  1.f,  1.f }, }, { { .99f, .99f, }, }, },
    { { { -1.f,  1.f,  1.f }, }, { { .0f,  .99f, }, }, },
    { { { -1.f, -1.f, -1.f }, }, { { .0f,  .0f,  }, }, },
    { { {  1.f, -1.f, -1.f }, }, { { .99f, .0f,  }, }, },
    { { {  1.f,  1.f, -1.f }, }, { { .99f, .0f,  }, }, },
    { { { -1.f,  1.f, -1.f }, }, { { .0f,  .0f,  }, }, },
};

// GLOBAL: CARMA2_HW 0x006653e8
// GLOBAL: CARMA2_SW 0x0065fb80
// GLOBAL: CARMA2_CHEAT 0x0066cca0
br_model _BrDefaultModel = {
    0,
    "default_model",
    default_model_vertices,
    default_model_faces,
    BR_ASIZE(default_model_vertices),
    BR_ASIZE(default_model_faces),
    { { 0.f, 0.f, 0.f,}, },
    BR_MODF_UPDATEABLE,
};
