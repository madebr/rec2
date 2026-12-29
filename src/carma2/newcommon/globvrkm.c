/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "globvrkm.h"

#include "globvars.h"


// GLOBAL: CARMA2_HW 0x00655f40
// GLOBAL: CARMA2_SW 0x00650d50
// GLOBAL: CARMA2_CHEAT 0x0065c7c0
br_scalar gCamera_zoom = 0.2f;

// GLOBAL: CARMA2_HW 0x0074c7b0
// GLOBAL: CARMA2_SW 0x00742e70
// GLOBAL: CARMA2_CHEAT 0x00753e50
br_actor* gCamera_list[2] = { NULL };

// GLOBAL: CARMA2_HW 0x0074c7b8
// GLOBAL: CARMA2_SW 0x00742e78
// GLOBAL: CARMA2_CHEAT 0x00753e58
br_scalar gMin_camera_car_distance = 0.f;

// GLOBAL: CARMA2_HW 0x0068b910
// GLOBAL: CARMA2_SW 0x00685e58
// GLOBAL: CARMA2_CHEAT 0x006931b4
int gCar_flying;

// GLOBAL: CARMA2_HW 0x00655f54
// GLOBAL: CARMA2_SW 0x00650d64
// GLOBAL: CARMA2_CHEAT 0x0065c7d4
tCar_spec* gCar_to_view = &gProgram_state.current_car;

#ifdef REC2_HW
// GLOBAL: CARMA2_HW 0x0068d93c
int gNetscore_box_created;
#endif

// GLOBAL: CARMA2_HW 0x0068d940
// GLOBAL: CARMA2_SW 0x00687998
// GLOBAL: CARMA2_CHEAT 0x006951e0
tU32 gCar_to_view_id;

// GLOBAL: CARMA2_HW 0x0068b914
// GLOBAL: CARMA2_SW 0x00685e5c
// GLOBAL: CARMA2_CHEAT 0x006931b8
int gCamera_reset;

// GLOBAL: CARMA2_HW 0x0068b90c
// GLOBAL: CARMA2_SW 0x00685e54
// GLOBAL: CARMA2_CHEAT 0x006931b0
int gCamera_sign;

// GLOBAL: CARMA2_HW 0x0068b908
// GLOBAL: CARMA2_SW 0x00685e50
// GLOBAL: CARMA2_CHEAT 0x006931ac
br_angle gCamera_yaw;

// GLOBAL: CARMA2_HW 0x0074c9f0
// GLOBAL: CARMA2_SW 0x007430b0
// GLOBAL: CARMA2_CHEAT 0x00754090
br_scalar gCamera_height;

// GLOBAL: CARMA2_HW 0x00655f48
// GLOBAL: CARMA2_SW 0x00650d58
// GLOBAL: CARMA2_CHEAT 0x0065c7c8
br_vector3 gView_direction = { { 0.f, 0.f, -1.f }};
