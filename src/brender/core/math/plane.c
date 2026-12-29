/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "plane.h"

#include "core/std/brmath.h"

#include "brender/br_inline_funcs.h"

#include "c2_math.h"

// FUNCTION: CARMA2_HW 0x00536fb0
// FUNCTION: CARMA2_SW 0x00532650
// FUNCTION: CARMA2_CHEAT 0x0053cba0
br_int_32 C2_HOOK_CDECL BrPlaneEquation(br_vector4* eqn, const br_vector3* v0, const br_vector3* v1, const br_vector3* v2) {
    br_vector3 a;
    br_vector3 b;
    float ax, ay, az;
    float bx, by, bz;
    float nx, ny, nz, d;
    float l;

    BrVector3Sub(&a, v1, v0);
    BrVector3Sub(&b, v2, v0);

    ax = (a.v[0]);
    ay = (a.v[1]);
    az = (a.v[2]);

    bx = (b.v[0]);
    by = (b.v[1]);
    bz = (b.v[2]);

    nx = ay * bz - az * by;
    ny = az * bx - ax * bz;
    nz = ax * by - ay * bx;

    l = BrFloatSqrt(nx * nx + ny * ny + nz * nz);

    if (l != 0.0f) {
        l = 1.0f / l;
        nx *= l;
        ny *= l;
        nz *= l;
    } else {
        nx = 0.0f;
        ny = 0.0f;
        nz = 1.0f;
    }

    d = nx * (v0->v[0]) + ny * (v0->v[1]) + nz * (v0->v[2]);

    eqn->v[0] = (nx);
    eqn->v[1] = (ny);
    eqn->v[2] = (nz);
    eqn->v[3] = (d);

    return l == 0.0f;
}
