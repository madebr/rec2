/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "matrix23.h"

#include "c2_math.h"

#define A(x, y) A->m[x][y]
#define B(x, y) B->m[x][y]
#define C(x, y) C->m[x][y]
#define M(x, y) mat->m[x][y]


// GLOBAL: CARMA2_HW 0x006b0a20
// GLOBAL: CARMA2_SW 0x006aa1a8
// GLOBAL: CARMA2_CHEAT 0x006b80b0
br_matrix23 mattmp1_23;

// GLOBAL: CARMA2_HW 0x006b0a38
// GLOBAL: CARMA2_SW 0x006aa1c0
// GLOBAL: CARMA2_CHEAT 0x006b80c8
br_matrix23 mattmp2_23;

// FUNCTION: CARMA2_HW 0x00534ae0
// FUNCTION: CARMA2_SW 0x00530180
// FUNCTION: CARMA2_CHEAT 0x0053a6d0
void C2_HOOK_CDECL BrMatrix23Copy(br_matrix23* A, const br_matrix23* B) {

    A(0, 0) = B(0, 0);
    A(0, 1) = B(0, 1);
    A(1, 0) = B(1, 0);
    A(1, 1) = B(1, 1);
    A(2, 0) = B(2, 0);
    A(2, 1) = B(2, 1);
}

// FUNCTION: CARMA2_HW 0x00534b10
// FUNCTION: CARMA2_SW 0x005301b0
// FUNCTION: CARMA2_CHEAT 0x0053a700
void C2_HOOK_CDECL BrMatrix23Mul(br_matrix23* A, const br_matrix23* B, const br_matrix23* C) {

    A(0, 0) = BR_MAC2(B(0, 0), C(0, 0), B(0, 1), C(1, 0));
    A(0, 1) = BR_MAC2(B(0, 0), C(0, 1), B(0, 1), C(1, 1));
    A(1, 0) = BR_MAC2(B(1, 0), C(0, 0), B(1, 1), C(1, 0));
    A(1, 1) = BR_MAC2(B(1, 0), C(0, 1), B(1, 1), C(1, 1));
    A(2, 0) = BR_MAC2(B(2, 0), C(0, 0), B(2, 1), C(1, 0)) + C(2, 0);
    A(2, 1) = BR_MAC2(B(2, 0), C(0, 1), B(2, 1), C(1, 1)) + C(2, 1);
}

// FUNCTION: CARMA2_HW 0x00534ba0
// FUNCTION: CARMA2_SW 0x00530240
// FUNCTION: CARMA2_CHEAT 0x0053a790
void C2_HOOK_CDECL BrMatrix23Identity(br_matrix23* mat) {

    M(0, 0) = 1.f;
    M(0, 1) = 0.f;
    M(1, 0) = 0.f;
    M(1, 1) = 1.f;
    M(2, 0) = 0.f;
    M(2, 1) = 0.f;
}

// FUNCTION: CARMA2_HW 0x00534bc0
// FUNCTION: CARMA2_SW 0x00530260
// FUNCTION: CARMA2_CHEAT 0x0053a7b0
void C2_HOOK_CDECL BrMatrix23Rotate(br_matrix23* mat, br_angle rz) {
    br_scalar s;
    br_scalar c;

    c = BR_COS(rz);
    s = BR_SIN(rz);

    M(0, 0) = c;
    M(0, 1) = s;
    M(1, 0) = -s;
    M(1, 1) = c;
    M(2, 0) = BR_SCALAR(0.f);
    M(2, 1) = BR_SCALAR(0.f);
}

// FUNCTION: CARMA2_HW 0x00534c20
// FUNCTION: CARMA2_SW 0x005302c0
// FUNCTION: CARMA2_CHEAT 0x0053a810
void C2_HOOK_CDECL BrMatrix23Translate(br_matrix23* mat, br_scalar dx, br_scalar dy) {

    M(0, 0) = BR_SCALAR(1.0f);
    M(0, 1) = BR_SCALAR(0.0f);
    M(1, 0) = BR_SCALAR(0.0f);
    M(1, 1) = BR_SCALAR(1.0f);
    M(2, 0) = dx;
    M(2, 1) = dy;
}

// FUNCTION: CARMA2_HW 0x00534c50
// FUNCTION: CARMA2_SW 0x005302f0
// FUNCTION: CARMA2_CHEAT 0x0053a840
void C2_HOOK_CDECL BrMatrix23Scale(br_matrix23* mat, br_scalar sx, br_scalar sy) {

    M(0, 0) = sx;
    M(0, 1) = BR_SCALAR(0.0f);
    M(1, 0) = BR_SCALAR(0.0f);
    M(1, 1) = sy;
    M(2, 0) = BR_SCALAR(0.0f);
    M(2, 1) = BR_SCALAR(0.0f);
}

// FUNCTION: CARMA2_HW 0x00534c70
// FUNCTION: CARMA2_SW 0x00530310
// FUNCTION: CARMA2_CHEAT 0x0053a860
void C2_HOOK_CDECL BrMatrix23ShearX(br_matrix23* mat, br_scalar sy) {

    M(0, 0) = BR_SCALAR(1.f);
    M(0, 1) = sy;
    M(1, 0) = BR_SCALAR(0.f);
    M(1, 1) = BR_SCALAR(1.f);
    M(2, 0) = BR_SCALAR(0.f);
    M(2, 1) = BR_SCALAR(0.f);
}

// FUNCTION: CARMA2_HW 0x00534ca0
// FUNCTION: CARMA2_SW 0x00530340
// FUNCTION: CARMA2_CHEAT 0x0053a890
void C2_HOOK_CDECL BrMatrix23ShearY(br_matrix23* mat, br_scalar sx) {

    M(0, 0) = BR_SCALAR(1.0f);
    M(0, 1) = BR_SCALAR(0.0f);
    M(1, 0) = sx;
    M(1, 1) = BR_SCALAR(1.0f);
    M(2, 0) = BR_SCALAR(0.0f);
    M(2, 1) = BR_SCALAR(0.0f);
}

#define PRECISION_LIMIT BR_SCALAR(1e-15)

// FUNCTION: CARMA2_HW 0x00534cd0
// FUNCTION: CARMA2_SW 0x00530370
// FUNCTION: CARMA2_CHEAT 0x0053a8c0
br_scalar C2_HOOK_CDECL BrMatrix23Inverse(br_matrix23* B, const br_matrix23* A) {
    br_scalar det;
    br_scalar idet;
    br_scalar pos = BR_SCALAR(0.0f);
    br_scalar neg = BR_SCALAR(0.0f);

    det = BR_MUL(A(0, 0), A(1, 1));
    if (det >= BR_SCALAR(0.0f)) {
        pos += det;
    } else {
        neg += det;
    }

    det = BR_MUL(-A(1, 0), A(0, 1));
    if (det >= BR_SCALAR(0.0f)) {
        pos += det;
    } else {
        neg += det;
    }

    det = pos + neg;

    if ((br_scalar)fabs(det) <= BR_SCALAR_EPSILON * 2) {
        return BR_SCALAR(0.0f);
    }

    if (det / (pos - neg) < PRECISION_LIMIT) {
        return BR_SCALAR(0.0f);
    }

    idet = BR_RCP(det);

    B(0, 0) = BR_MUL(A(1, 1), idet);
    B(0, 1) = -BR_MUL(A(0, 1), idet);
    B(1, 0) = -BR_MUL(A(1, 0), idet);
    B(1, 1) = BR_MUL(A(0, 0), idet);
    B(2, 0) = BR_MUL(BR_MUL(A(1, 0), A(2, 1)) - BR_MUL(A(1, 1), A(2, 0)), idet);
    B(2, 1) = BR_MUL(BR_MUL(A(0, 1), A(2, 0)) - BR_MUL(A(0, 0), A(2, 1)), idet);

    return det;
}

// FUNCTION: CARMA2_HW 0x00534de0
// FUNCTION: CARMA2_SW 0x00530480
// FUNCTION: CARMA2_CHEAT 0x0053a9d0
void C2_HOOK_CDECL BrMatrix23LPInverse(br_matrix23* B, const br_matrix23* A) {

    B(0, 0) = A(1, 1);
    B(0, 1) = -A(0, 1);
    B(1, 0) = -A(1, 0);
    B(1, 1) = A(0, 0);
    B(2, 0) = BR_MUL(A(1, 0), A(2, 1)) - BR_MUL(A(1, 1), A(2, 0));
    B(2, 1) = BR_MUL(A(0, 1), A(2, 0)) - BR_MUL(A(0, 0), A(2, 1));
}

// FUNCTION: CARMA2_HW 0x00534e30
// FUNCTION: CARMA2_SW 0x005304d0
// FUNCTION: CARMA2_CHEAT 0x0053aa20
void C2_HOOK_CDECL BrMatrix23LPNormalise(br_matrix23* A, const br_matrix23* B) {

    br_scalar norm = (br_scalar)sqrt(BR_MAC2(B(1, 0), B(1, 0), B(1, 1), B(1,1)));
    if (norm > (1.f / 2048.f / 2048.f)) {
        A(1, 0) = B(1, 0) * BR_SCALAR(1.0 / norm);
        A(1, 1) = B(1, 1) * BR_SCALAR(1.0 / norm);
    } else {
        A(1, 0) = BR_SCALAR(1.f);
        A(1, 1) = BR_SCALAR(0.f);
    }
    A(0, 0) = A(1, 1);
    A(0, 1) = -A(1, 0);
    A(2, 0) = B(2, 0);
    A(2, 1) = B(2, 1);
}

// FUNCTION: CARMA2_HW 0x00534eb0
// FUNCTION: CARMA2_SW 0x00530550
// FUNCTION: CARMA2_CHEAT 0x0053aaa0
void C2_HOOK_CDECL BrMatrix23ApplyP(br_vector2* A, const br_vector2* B, const br_matrix23* C) {

    A->v[0] = BR_MAC2(B->v[0], C(0, 0), B->v[1], C(1, 0)) + C(2, 0);
    A->v[1] = BR_MAC2(B->v[0], C(0, 1), B->v[1], C(1, 1)) + C(2, 1);
}

// FUNCTION: CARMA2_HW 0x00534ef0
// FUNCTION: CARMA2_SW 0x00530590
// FUNCTION: CARMA2_CHEAT 0x0053aae0
void C2_HOOK_CDECL BrMatrix23ApplyV(br_vector2* A, const br_vector2* B, const br_matrix23* C) {

    A->v[0] = BR_MAC2(B->v[0], C(0, 0), B->v[1], C(1, 0));
    A->v[1] = BR_MAC2(B->v[0], C(0, 1), B->v[1], C(1, 1));
}

// FUNCTION: CARMA2_HW 0x00534f30
// FUNCTION: CARMA2_SW 0x005305d0
// FUNCTION: CARMA2_CHEAT 0x0053ab20
void C2_HOOK_CDECL BrMatrix23TApplyP(br_vector2* A, const br_vector2* B, const br_matrix23* C) {

    A->v[0] = BR_MAC2(B->v[0], C(0, 0), B->v[1], C(0, 1));
    A->v[1] = BR_MAC2(B->v[0], C(1, 0), B->v[1], C(1, 1));
}

// FUNCTION: CARMA2_HW 0x00534f70
// FUNCTION: CARMA2_SW 0x00530610
// FUNCTION: CARMA2_CHEAT 0x0053ab60
void C2_HOOK_CDECL BrMatrix23TApplyV(br_vector2* A, const br_vector2* B, const br_matrix23* C) {

    A->v[0] = BR_MAC2(B->v[0], C(0, 0), B->v[1], C(0, 1));
    A->v[1] = BR_MAC2(B->v[0], C(1, 0), B->v[1], C(1, 1));
}

// FUNCTION: CARMA2_HW 0x00534fb0
// FUNCTION: CARMA2_SW 0x00530650
// FUNCTION: CARMA2_CHEAT 0x0053aba0
void C2_HOOK_CDECL BrMatrix23Pre(br_matrix23* mat, const br_matrix23* A) {

    BrMatrix23Mul(&mattmp1_23, A, mat);
    mat->m[0][0] = mattmp1_23.m[0][0];
    mat->m[0][1] = mattmp1_23.m[0][1];
    mat->m[1][0] = mattmp1_23.m[1][0];
    mat->m[1][1] = mattmp1_23.m[1][1];
    mat->m[2][0] = mattmp1_23.m[2][0];
    mat->m[2][1] = mattmp1_23.m[2][1];
}

// FUNCTION: CARMA2_HW 0x00535000
// FUNCTION: CARMA2_SW 0x005306a0
// FUNCTION: CARMA2_CHEAT 0x0053abf0
void C2_HOOK_CDECL BrMatrix23Post(br_matrix23* mat, const br_matrix23* A) {

    BrMatrix23Mul(&mattmp1_23, mat, A);
    BrMatrix23Copy(mat, &mattmp1_23);
}

// FUNCTION: CARMA2_HW 0x00535050
// FUNCTION: CARMA2_SW 0x005306f0
// FUNCTION: CARMA2_CHEAT 0x0053ac40
void C2_HOOK_CDECL BrMatrix23PreRotate(br_matrix23* mat, br_angle rz) {

    BrMatrix23Rotate(&mattmp2_23, rz);
    BrMatrix23Mul(&mattmp1_23, &mattmp2_23, mat);
    BrMatrix23Copy(mat, &mattmp1_23);
}

// FUNCTION: CARMA2_HW 0x00535110
// FUNCTION: CARMA2_SW 0x005307b0
// FUNCTION: CARMA2_CHEAT 0x0053ad00
void C2_HOOK_CDECL BrMatrix23PostRotate(br_matrix23* mat, br_angle rz) {

    BrMatrix23Rotate(&mattmp2_23, rz);
    BrMatrix23Mul(&mattmp1_23, mat, &mattmp2_23);
    BrMatrix23Copy(mat, &mattmp1_23);
}

// FUNCTION: CARMA2_HW 0x005351d0
// FUNCTION: CARMA2_SW 0x00530870
// FUNCTION: CARMA2_CHEAT 0x0053adc0
void C2_HOOK_CDECL BrMatrix23PreTranslate(br_matrix23* mat, br_scalar x, br_scalar y) {

    BrMatrix23Translate(&mattmp2_23, x, y);
    BrMatrix23Mul(&mattmp1_23, &mattmp2_23, mat);
    BrMatrix23Copy(mat, &mattmp1_23);
}

// FUNCTION: CARMA2_HW 0x00535260
// FUNCTION: CARMA2_SW 0x00530900
// FUNCTION: CARMA2_CHEAT 0x0053ae50
void C2_HOOK_CDECL BrMatrix23PostTranslate(br_matrix23* A, br_scalar x, br_scalar y) {

    A(2, 0) += x;
    A(2, 1) += y;
}

// FUNCTION: CARMA2_HW 0x00535280
// FUNCTION: CARMA2_SW 0x00530920
// FUNCTION: CARMA2_CHEAT 0x0053ae70
void C2_HOOK_CDECL BrMatrix23PreScale(br_matrix23* mat, br_scalar sx, br_scalar sy) {

    BrMatrix23Scale(&mattmp2_23, sx, sy);
    BrMatrix23Mul(&mattmp1_23, &mattmp2_23, mat);
    BrMatrix23Copy(mat, &mattmp1_23);
}

// FUNCTION: CARMA2_HW 0x00535310
// FUNCTION: CARMA2_SW 0x005309b0
// FUNCTION: CARMA2_CHEAT 0x0053af00
void C2_HOOK_CDECL BrMatrix23PostScale(br_matrix23* mat, br_scalar sx, br_scalar sy) {

    BrMatrix23Scale(&mattmp2_23, sx, sy);
    BrMatrix23Mul(&mattmp1_23, mat, &mattmp2_23);
    BrMatrix23Copy(mat, &mattmp1_23);
}

// FUNCTION: CARMA2_HW 0x005353a0
// FUNCTION: CARMA2_SW 0x00530a40
// FUNCTION: CARMA2_CHEAT 0x0053af90
void C2_HOOK_CDECL BrMatrix23PreShearX(br_matrix23* mat, br_scalar sy) {

    BrMatrix23ShearX(&mattmp2_23, sy);
    BrMatrix23Mul(&mattmp1_23, &mattmp2_23, mat);
    BrMatrix23Copy(mat, &mattmp1_23);
}

// FUNCTION: CARMA2_HW 0x00535430
// FUNCTION: CARMA2_SW 0x00530ad0
// FUNCTION: CARMA2_CHEAT 0x0053b020
void C2_HOOK_CDECL BrMatrix23PostShearX(br_matrix23* mat, br_scalar sy) {

    BrMatrix23ShearX(&mattmp2_23, sy);
    BrMatrix23Mul(&mattmp1_23, mat, &mattmp2_23);
    BrMatrix23Copy(mat, &mattmp1_23);
}

// FUNCTION: CARMA2_HW 0x005354c0
// FUNCTION: CARMA2_SW 0x00530b60
// FUNCTION: CARMA2_CHEAT 0x0053b0b0
void C2_HOOK_CDECL BrMatrix23PreShearY(br_matrix23* mat, br_scalar sx) {

    BrMatrix23ShearY(&mattmp2_23, sx);
    BrMatrix23Mul(&mattmp1_23, &mattmp2_23, mat);
    BrMatrix23Copy(mat, &mattmp1_23);
}

// FUNCTION: CARMA2_HW 0x00535550
// FUNCTION: CARMA2_SW 0x00530bf0
// FUNCTION: CARMA2_CHEAT 0x0053b140
void C2_HOOK_CDECL BrMatrix23PostShearY(br_matrix23* mat, br_scalar sx) {

    BrMatrix23ShearY(&mattmp2_23, sx);
    BrMatrix23Mul(&mattmp1_23, mat, &mattmp2_23);
    BrMatrix23Copy(mat, &mattmp1_23);
}
