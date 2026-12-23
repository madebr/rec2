/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "quat.h"

#include "matrix34.h"
#include "matrix4.h"

#include "c2_math.h"

#define M(x, y) mat->m[x][y]

#define lX (l->x)
#define lY (l->y)
#define lZ (l->z)
#define lW (l->w)

#define rX (r->x)
#define rY (r->y)
#define rZ (r->z)
#define rW (r->w)

#define qX (q->x)
#define qY (q->y)
#define qZ (q->z)
#define qW (q->w)

#define tX (t.x)
#define tY (t.y)
#define tZ (t.z)
#define tW (t.w)

#define qqX (qq->x)
#define qqY (qq->y)
#define qqZ (qq->z)
#define qqW (qq->w)
#define M_DIAG(x) (((br_scalar*)mat->m)[4*(x)])
#define Q_EL(e) (((br_scalar*)&(q->x))[(e)])

// FUNCTION: CARMA2_HW 0x005355e0
// FUNCTION: CARMA2_SW 0x00530c80
// FUNCTION: CARMA2_CHEAT 0x0053b1d0
br_quat* C2_HOOK_CDECL BrQuatMul(br_quat* q, const br_quat* l, const br_quat* r) {
    br_scalar x1, x2, x3, x4, x5, x6, x7, x8;
    br_scalar s, t;

    x1 = BR_MUL((lZ - lY), (rY - rZ));
    x2 = BR_MUL((lW + lX), (rW + rX));
    x3 = BR_MUL((lW - lX), (rY + rZ));
    x4 = BR_MUL((lZ + lY), (rW - rX));

    x5 = BR_MUL((lZ - lX), (rX - rY));
    x6 = BR_MUL((lZ + lX), (rX + rY));
    x7 = BR_MUL((lW + lY), (rW - rZ));
    x8 = BR_MUL((lW - lY), (rW + rZ));

    s = x6 + x7 + x8;
    t = BR_CONST_DIV(x5 + s, 2);

    qW = x1 + t - x6;
    qX = x2 + t - s;
    qY = x3 + t - x8;
    qZ = x4 + t - x7;
    return q;
}

// FUNCTION: CARMA2_HW 0x00535710
// FUNCTION: CARMA2_SW 0x00530db0
// FUNCTION: CARMA2_CHEAT 0x0053b300
br_quat* C2_HOOK_CDECL BrQuatNormalise(br_quat* q, const br_quat* qq) {
    br_scalar s = BR_DIV(1.0f, BR_LENGTH4(qqX, qqY, qqZ, qqW));

    qX = BR_MUL(qqX, s);
    qY = BR_MUL(qqY, s);
    qZ = BR_MUL(qqZ, s);
    qW = BR_MUL(qqW, s);
    return q;
}

// FUNCTION: CARMA2_HW 0x00535790
// FUNCTION: CARMA2_SW 0x00530e30
// FUNCTION: CARMA2_CHEAT 0x0053b380
br_quat* C2_HOOK_CDECL BrQuatInvert(br_quat* q, const br_quat* qq) {

    qX = -qqX;
    qY = -qqY;
    qZ = -qqZ;
    qW = qqW;
    return q;
}

// FUNCTION: CARMA2_HW 0x005357c0
// FUNCTION: CARMA2_SW 0x00530e60
// FUNCTION: CARMA2_CHEAT 0x0053b3b0
br_quat* C2_HOOK_CDECL BrQuatSlerp(br_quat* q, const br_quat* l, const br_quat* r, br_scalar a, br_int_16 spins) {
    int omega;
    int omega_spin;
    br_scalar s_omega;
    br_scalar c_omega;
    br_scalar scale_l;
    br_scalar scale_r;
    br_quat t;

    // Animating rotation with quaternion curves, Ken Shoemake,SIGGRAPH Computer Graphics, 19(3):245–254, 1985. doi:10.1145/325165.325242.
    c_omega = BR_MAC4(lX, rX, lY, rY, lZ, rZ, lW, rW);
    if (c_omega < 0) {
        tX = -rX;
        tY = -rY;
        tZ = -rZ;
        tW = -rW;
        c_omega = -c_omega;
    } else {
        tX = rX;
        tY = rY;
        tZ = rZ;
        tW = rW;
    }
    if ((1.0f - c_omega) > BR_SCALAR_EPSILON) {
        omega = BR_ACOS(c_omega);
        omega_spin = omega + spins * BR_ANGLE_RAD(PI);
        s_omega = BR_SIN((br_angle)omega);
        scale_l = BR_DIV(BR_SIN((br_angle)(omega - BR_MUL(a, omega_spin))), s_omega);
        scale_r = BR_DIV(BR_SIN((br_angle)BR_MUL(a, omega_spin)), s_omega);
    } else {
        scale_l = 1.0f - a;
        scale_r = a;
    }
    qX = BR_MAC2(scale_l, lX, scale_r, tX);
    qY = BR_MAC2(scale_l, lY, scale_r, tY);
    qZ = BR_MAC2(scale_l, lZ, scale_r, tZ);
    qW = BR_MAC2(scale_l, lW, scale_r, tW);
    return q;
}

// FUNCTION: CARMA2_HW 0x005359a0
// FUNCTION: CARMA2_SW 0x00531040
// FUNCTION: CARMA2_CHEAT 0x0053b590
br_matrix34* C2_HOOK_CDECL BrQuatToMatrix34(br_matrix34* mat, const br_quat* q) {
    br_scalar xs, ys, zs;
    br_scalar wx, wy, wz;
    br_scalar xx, xy, xz;
    br_scalar yy, yz, zz;

    xs = BR_CONST_MUL(qX, 2);
    ys = BR_CONST_MUL(qY, 2);
    zs = BR_CONST_MUL(qZ, 2);

    wx = BR_MUL(qW, xs);
    wy = BR_MUL(qW, ys);
    wz = BR_MUL(qW, zs);
    xx = BR_MUL(qX, xs);
    xy = BR_MUL(qX, ys);
    xz = BR_MUL(qX, zs);
    yy = BR_MUL(qY, ys);
    yz = BR_MUL(qY, zs);
    zz = BR_MUL(qZ, zs);

    M(0, 0) = 1.0f - (yy + zz);
    M(1, 0) = xy - wz;
    M(2, 0) = xz + wy;

    M(0, 1) = xy + wz;
    M(1, 1) = 1.0f - (xx + zz);
    M(2, 1) = yz - wx;

    M(0, 2) = xz - wy;
    M(1, 2) = yz + wx;
    M(2, 2) = 1.0f - (xx + yy);

    M(3, 0) = 0.0f;
    M(3, 1) = 0.0f;
    M(3, 2) = 0.0f;

    return mat;
}

// FUNCTION: CARMA2_HW 0x00535ae0
// FUNCTION: CARMA2_SW 0x00531180
// FUNCTION: CARMA2_CHEAT 0x0053b6d0
br_quat* C2_HOOK_CDECL BrMatrix34ToQuat(br_quat* q, const br_matrix34* mat) {
    br_scalar tr;
    br_scalar s;
    int i;
    int j;
    int k;

    tr = M(0, 0) + M(1, 1) + M(2, 2);
    if (tr >= 0.0f) {
        s = BR_SQRT(tr + 1.0f);
        qW = BR_CONST_DIV(s, 2);
        s = BR_DIV(0.5f, s);
        qX = BR_MUL(M(1, 2) - M(2, 1), s);
        qY = BR_MUL(M(2, 0) - M(0, 2), s);
        qZ = BR_MUL(M(0, 1) - M(1, 0), s);
    } else {
        // GLOBAL: CARMA2_HW 0x0066cc20
        // GLOBAL: CARMA2_SW 0x006673b0
        // GLOBAL: CARMA2_CHEAT 0x006744d0
        static int n[] = { 1, 2, 0 };

        i = 0;
        if (M(1, 1) > M(0, 0)) {
            i = 1;
        }
        if (M(2, 2) > M(i, i)) {
            i = 2;
        }
        j = n[i];
        k = n[j];
        s = BR_SQRT(M(i, i) - (M(j, j) + M(k, k)) + 1.0f);
        Q_EL(i) = BR_CONST_DIV(s, 2);
        s = BR_DIV(0.5f, s);
        qW = BR_MUL(M(j, k) - M(k, j), s);
        Q_EL(j) = BR_MUL(M(i, j) + M(j, i), s);
        Q_EL(k) = BR_MUL(M(i, k) + M(k, i), s);
    }
    return q;
}

// FUNCTION: CARMA2_HW 0x00535c70
// FUNCTION: CARMA2_SW 0x00531310
// FUNCTION: CARMA2_CHEAT 0x0053b860
br_matrix4* C2_HOOK_CDECL BrQuatToMatrix4(br_matrix4* mat, const br_quat* q) {
    br_matrix34 tmp;

    BrQuatToMatrix34(&tmp, q);
    BrMatrix4Copy34(mat, &tmp);
    return mat;
}

// FUNCTION: CARMA2_HW 0x00535ca0
// FUNCTION: CARMA2_SW 0x00531340
// FUNCTION: CARMA2_CHEAT 0x0053b890
br_quat* C2_HOOK_CDECL BrMatrix4ToQuat(br_quat* q, const br_matrix4* mat) {
    br_matrix34 tmp;

    BrMatrix34Copy4(&tmp, mat);
    return BrMatrix34ToQuat(q, &tmp);
}
