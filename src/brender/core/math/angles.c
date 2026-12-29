/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "angles.h"

#include "matrix34.h"
#include "matrix4.h"
#include "quat.h"

// GLOBAL: CARMA2_HW 0x0066cba0
// GLOBAL: CARMA2_SW 0x00667330
// GLOBAL: CARMA2_CHEAT 0x00674450
const order_info OrderAxes[32] = {
    { 0, 1, 2, },
    { 1, 2, 0, },
    { 2, 0, 1, },
    { 0, 0, 0, },
    { 0, 2, 1, },
    { 1, 0, 2, },
    { 2, 1, 0, },
    { 0, 0, 0, },
    { 0, 1, 2, },
    { 1, 2, 0, },
    { 2, 0, 1, },
    { 0, 0, 0, },
    { 0, 2, 1, },
    { 1, 0, 2, },
    { 2, 1, 0, },
    { 0, 0, 0, },
    { 0, 1, 2, },
    { 1, 2, 0, },
    { 2, 0, 1, },
    { 0, 0, 0, },
    { 0, 2, 1, },
    { 1, 0, 2, },
    { 2, 1, 0, },
    { 0, 0, 0, },
    { 0, 1, 2, },
    { 1, 2, 0, },
    { 2, 0, 1, },
    { 0, 0, 0, },
    { 0, 2, 1, },
    { 1, 0, 2, },
    { 2, 1, 0, },
    { 0, 0, 0, },
};

// FUNCTION: CARMA2_HW 0x00531de0
// FUNCTION: CARMA2_SW 0x0052d480
// FUNCTION: CARMA2_CHEAT 0x005379d0
br_matrix34* C2_HOOK_CDECL BrEulerToMatrix34(br_matrix34* mat, const br_euler* euler) {
    br_uint_8 o;
    br_angle ti;
    br_angle tj;
    br_angle th;
    br_scalar ci;
    br_scalar cj;
    br_scalar ch;
    br_scalar si;
    br_scalar sj;
    br_scalar sh;
    br_scalar cc;
    br_scalar cs;
    br_scalar sc;
    br_scalar ss;
    int a0;
    int a1;
    int a2;

    o = euler->order;
    if (o & 0x10) {
        ti = euler->c;
        tj = euler->b;
        th = euler->a;
    } else {
        ti = euler->a;
        tj = euler->b;
        th = euler->c;
    }
    if (o & 0x4) {
        ti = -ti;
        tj = -tj;
        th = -th;
    }
    ci = BR_COS(ti);
    cj = BR_COS(tj);
    ch = BR_COS(th);

    si = BR_SIN(ti);
    sj = BR_SIN(tj);
    sh = BR_SIN(th);

    cc = BR_MUL(ci, ch);
    cs = BR_MUL(ci, sh);
    sc = BR_MUL(si, ch);
    ss = BR_MUL(si, sh);

    a0 = OrderAxes[o].a0;
    a1 = OrderAxes[o].a1;
    a2 = OrderAxes[o].a2;

    if (o & 0x8) {
        mat->m[a0][a0] = cj;
        mat->m[a1][a0] = BR_MUL(sj, si);
        mat->m[a2][a0] = BR_MUL(sj, ci);
        mat->m[a0][a1] = BR_MUL(sj, sh);
        mat->m[a1][a1] = -BR_MUL(cj, ss) + cc;
        mat->m[a2][a1] = -BR_MUL(cj, cs) - sc;
        mat->m[a0][a2] = -BR_MUL(sj, ch);
        mat->m[a1][a2] = BR_MUL(cj, sc) + cs;
        mat->m[a2][a2] = BR_MUL(cj, cc) - ss;
    } else {
        mat->m[a0][a0] = BR_MUL(cj, ch);
        mat->m[a1][a0] = BR_MUL(sj, sc) - cs;
        mat->m[a2][a0] = BR_MUL(sj, cc) + ss;
        mat->m[a0][a1] = BR_MUL(cj, sh);
        mat->m[a1][a1] = BR_MUL(sj, ss) + cc;
        mat->m[a2][a1] = BR_MUL(sj, cs) - sc;
        mat->m[a0][a2] = -sj;
        mat->m[a1][a2] = BR_MUL(cj, si);
        mat->m[a2][a2] = BR_MUL(cj, ci);
    }

    mat->m[3][0] = mat->m[3][1] = mat->m[3][2] = 0.0f;

    return mat;
}

// FUNCTION: CARMA2_HW 0x005320d0
// FUNCTION: CARMA2_SW 0x0052d770
// FUNCTION: CARMA2_CHEAT 0x00537cc0
br_euler* C2_HOOK_CDECL BrMatrix34ToEuler(br_euler* euler, const br_matrix34* mat) {
    br_uint_8 o;
    int a0;
    int a1;
    int a2;

    o = euler->order;

    a0 = OrderAxes[o].a0;
    a1 = OrderAxes[o].a1;
    a2 = OrderAxes[o].a2;

    if (o & 0x8) {
        br_scalar sy;

        sy = BR_LENGTH2(mat->m[a1][a0], mat->m[a2][a0]);

        if (sy > BR_MUL(16, BR_SCALAR_EPSILON)) {
            euler->a = BR_ATAN2( mat->m[a1][a0],  mat->m[a2][a0]);
            euler->b = BR_ATAN2( sy,              mat->m[a0][a0]);
            euler->c = BR_ATAN2( mat->m[a0][a1], -mat->m[a0][a2]);
        } else {
            euler->a = BR_ATAN2(-mat->m[a2][a1],  mat->m[a1][a1]);
            euler->b = BR_ATAN2( sy,              mat->m[a0][a0]);
            euler->c = 0;
        }
    } else {
        br_scalar cy;

        cy = BR_LENGTH2(mat->m[a0][a0], mat->m[a0][a1]);

        if (cy > BR_MUL(16, BR_SCALAR_EPSILON)) {
            euler->a = BR_ATAN2( mat->m[a1][a2], mat->m[a2][a2]);
            euler->b = BR_ATAN2(-mat->m[a0][a2], cy);
            euler->c = BR_ATAN2( mat->m[a0][a1], mat->m[a0][a0]);
        } else {
            euler->a = BR_ATAN2(-mat->m[a2][a1], mat->m[a1][a1]);
            euler->b = BR_ATAN2(-mat->m[a0][a2], cy);
            euler->c = 0;
        }
    }

    if (o & 4) {
        euler->a = -euler->a;
        euler->b = -euler->b;
        euler->c = -euler->c;
    }

    if (o & 0x10) {
        br_angle t;

        t  = euler->a;
        euler->a = euler->c;
        euler->c = t;
    }

    return euler;
}

// FUNCTION: CARMA2_HW 0x00532320
// FUNCTION: CARMA2_SW 0x0052d9c0
// FUNCTION: CARMA2_CHEAT 0x00537f10
br_matrix4* C2_HOOK_CDECL BrEulerToMatrix4(br_matrix4* mat, const br_euler* euler) {
    br_matrix34 tmp;

    BrEulerToMatrix34(&tmp, euler);
    BrMatrix4Copy34(mat, &tmp);
    return mat;
}

// FUNCTION: CARMA2_HW 0x00532350
// FUNCTION: CARMA2_SW 0x0052d9f0
// FUNCTION: CARMA2_CHEAT 0x00537f40
br_euler* C2_HOOK_CDECL BrMatrix4ToEuler(br_euler* dest, const br_matrix4* mat) {
    br_matrix34 tmp;

    BrMatrix34Copy4(&tmp, mat);
    return BrMatrix34ToEuler(dest, &tmp);
}

// FUNCTION: CARMA2_HW 0x00532380
// FUNCTION: CARMA2_SW 0x0052da20
// FUNCTION: CARMA2_CHEAT 0x00537f70
br_quat* C2_HOOK_CDECL BrEulerToQuat(br_quat* q, const br_euler* euler) {
    br_uint_8 o;
    br_angle ti;
    br_angle tj;
    br_angle th;
    br_scalar ci;
    br_scalar cj;
    br_scalar ch;
    br_scalar si;
    br_scalar sj;
    br_scalar sh;
    br_scalar cc;
    br_scalar cs;
    br_scalar sc;
    br_scalar ss;
    int a0;
    int a1;
    int a2;

    o = euler->order;
    if (o & 0x10) {
        ti = euler->c / 2;
        tj = euler->b / 2;
        th = euler->a / 2;
    } else {
        ti = euler->a / 2;
        tj = euler->b / 2;
        th = euler->c / 2;
    }
    if (o & 0x4) {
        tj = -tj;
    }

    ci = BR_COS(ti);
    cj = BR_COS(tj);
    ch = BR_COS(th);

    si = BR_SIN(ti);
    sj = BR_SIN(tj);
    sh = BR_SIN(th);

    cc = BR_MUL(ci, ch);
    cs = BR_MUL(ci, sh);
    sc = BR_MUL(si, ch);
    ss = BR_MUL(si, sh);

    a0 = OrderAxes[o].a0;
    a1 = OrderAxes[o].a1;
    a2 = OrderAxes[o].a2;

    if (o & 8) {
        ((br_scalar*)q)[a0] = BR_MUL(cj, (cs + sc));
        ((br_scalar*)q)[a1] = BR_MUL(sj, (cc + ss));
        ((br_scalar*)q)[a2] = BR_MUL(sj, (cs - sc));
        q->w = BR_MUL(cj, (cc - ss));
    } else {
        ((br_scalar*)q)[a0] = BR_MUL(cj, sc) - BR_MUL(sj, cs);
        ((br_scalar*)q)[a1] = BR_MUL(cj, ss) + BR_MUL(sj, cc);
        ((br_scalar*)q)[a2] = BR_MUL(cj, cs) - BR_MUL(sj, sc);
        q->w = BR_MUL(cj, cc) + BR_MUL(sj, ss);
    }
    if (o & 4) {
        ((br_scalar*)q)[a1] = -((br_scalar*)q)[a1];
    }
    return q;
}

// FUNCTION: CARMA2_HW 0x005325a0
// FUNCTION: CARMA2_SW 0x0052dc40
// FUNCTION: CARMA2_CHEAT 0x00538190
br_euler* C2_HOOK_CDECL BrQuatToEuler(br_euler* euler, const br_quat* q) {
    br_matrix34 mat;

    BrQuatToMatrix34(&mat, q);
    return BrMatrix34ToEuler(euler, &mat);
}
