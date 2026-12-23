/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "transfrm.h"

#include "angles.h"
#include "matrix34.h"
#include "matrix4.h"
#include "quat.h"
#include "vector.h"

#include "brender/br_inline_funcs.h"

#define M34 BR_TRANSFORM_MATRIX34
#define MLP BR_TRANSFORM_MATRIX34_LP
#define QUT BR_TRANSFORM_QUAT
#define EUL BR_TRANSFORM_EULER
#define LUP BR_TRANSFORM_LOOK_UP
#define TRA BR_TRANSFORM_TRANSLATION
#define IDT BR_TRANSFORM_IDENTITY

// GLOBAL: CARMA2_HW 0x0066cb68
// GLOBAL: CARMA2_SW 0x006672f8
// GLOBAL: CARMA2_CHEAT 0x00674418
const br_uint_8 _CombineTransforms[7][7] = {

    /* M34 */ {
        M34,
        M34,
        M34,
        M34,
        M34,
        M34,
        M34,
    },
    /* MLP */ {
        M34,
        MLP,
        MLP,
        MLP,
        MLP,
        MLP,
        MLP,
    },
    /* QUT */ {
        M34,
        MLP,
        MLP,
        MLP,
        MLP,
        QUT,
        QUT,
    },
    /* EUL */ {
        M34,
        MLP,
        MLP,
        MLP,
        MLP,
        EUL,
        EUL,
    },
    /* LUP */ {
        M34,
        MLP,
        MLP,
        MLP,
        MLP,
        LUP,
        LUP,
    },
    /* TRA */ {
        M34,
        MLP,
        QUT,
        EUL,
        LUP,
        TRA,
        TRA,
    },
    /* IDT */ {
        M34,
        MLP,
        QUT,
        EUL,
        LUP,
        TRA,
        IDT,
    },
};

// FUNCTION: CARMA2_HW 0x00531870
// FUNCTION: CARMA2_SW 0x0052cf10
// FUNCTION: CARMA2_CHEAT 0x00537460
void C2_HOOK_CDECL BrTransformToMatrix34(br_matrix34* mat, const br_transform* xform) {

    switch (xform->type) {
    case BR_TRANSFORM_MATRIX34:
    case BR_TRANSFORM_MATRIX34_LP:
        *mat = xform->t.mat;
        break;

    case BR_TRANSFORM_QUAT:

        BrQuatToMatrix34(mat, &xform->t.quat.q);

        mat->m[V_W][V_X] = xform->t.quat.t.v[V_X];
        mat->m[V_W][V_Y] = xform->t.quat.t.v[V_Y];
        mat->m[V_W][V_Z] = xform->t.quat.t.v[V_Z];
        break;

    case BR_TRANSFORM_EULER:

        BrEulerToMatrix34(mat, &xform->t.euler.e);

        mat->m[V_W][V_X] = xform->t.euler.t.v[V_X];
        mat->m[V_W][V_Y] = xform->t.euler.t.v[V_Y];
        mat->m[V_W][V_Z] = xform->t.euler.t.v[V_Z];

        break;

    case BR_TRANSFORM_TRANSLATION:
        BrMatrix34Translate(mat,
            xform->t.look_up.t.v[V_X],
            xform->t.look_up.t.v[V_Y],
            xform->t.look_up.t.v[V_Z]);

        break;

    case BR_TRANSFORM_LOOK_UP: {
        /*
			 * 1) Normalise Lookat vector to get Z component of matrix
			 * 2) Cross with up vector and normalise to get X component
			 * 3) Cross X & Z to get Y
			 */
        br_vector3 vx, vy, vz;

        BrVector3Normalise(&vz, &xform->t.look_up.look);
        BrVector3Negate(&vz, &vz);
        BrVector3Cross(&vx, &xform->t.look_up.up, &vz);
        BrVector3Normalise(&vx, &vx);
        BrVector3Cross(&vy, &vz, &vx);

        mat->m[V_X][V_X] = vx.v[V_X];
        mat->m[V_X][V_Y] = vx.v[V_Y];
        mat->m[V_X][V_Z] = vx.v[V_Z];
        mat->m[V_Y][V_X] = vy.v[V_X];
        mat->m[V_Y][V_Y] = vy.v[V_Y];
        mat->m[V_Y][V_Z] = vy.v[V_Z];
        mat->m[V_Z][V_X] = vz.v[V_X];
        mat->m[V_Z][V_Y] = vz.v[V_Y];
        mat->m[V_Z][V_Z] = vz.v[V_Z];

        mat->m[V_W][V_X] = xform->t.look_up.t.v[V_X];
        mat->m[V_W][V_Y] = xform->t.look_up.t.v[V_Y];
        mat->m[V_W][V_Z] = xform->t.look_up.t.v[V_Z];
    } break;

    case BR_TRANSFORM_IDENTITY:
        BrMatrix34Identity(mat);
        break;
    }
}

// FUNCTION: CARMA2_HW 0x00531b60
// FUNCTION: CARMA2_SW 0x0052d200
// FUNCTION: CARMA2_CHEAT 0x00537750
void C2_HOOK_CDECL BrMatrix34PreTransform(br_matrix34* mat, const br_transform* xform) {
    br_matrix34 tmp;

    if (xform->type == BR_TRANSFORM_IDENTITY) {
        return;
    }

    BrTransformToMatrix34(&tmp, xform);
    BrMatrix34Pre(mat, &tmp);
}

// FUNCTION: CARMA2_HW 0x00531ba0
// FUNCTION: CARMA2_SW 0x0052d240
// FUNCTION: CARMA2_CHEAT 0x00537790
void C2_HOOK_CDECL BrMatrix34PostTransform(br_matrix34* mat, const br_transform* xform) {
    br_matrix34 tmp;

    if (xform->type == BR_TRANSFORM_IDENTITY) {
        return;
    }

    BrTransformToMatrix34(&tmp, xform);
    BrMatrix34Post(mat, &tmp);
}

// FUNCTION: CARMA2_HW 0x00531be0
// FUNCTION: CARMA2_SW 0x0052d280
// FUNCTION: CARMA2_CHEAT 0x005377d0
void C2_HOOK_CDECL BrMatrix4PreTransform(br_matrix4* mat, const br_transform* xform) {
    br_matrix34 tmp;

    if (xform->type != BR_TRANSFORM_IDENTITY) {
        BrTransformToMatrix34(&tmp, xform);
        BrMatrix4Pre34(mat, &tmp);
    }
}

// FUNCTION: CARMA2_HW 0x00531c20
// FUNCTION: CARMA2_SW 0x0052d2c0
// FUNCTION: CARMA2_CHEAT 0x00537810
void C2_HOOK_CDECL BrMatrix34ToTransform(br_transform* xform, const br_matrix34* mat) {

    switch (xform->type) {
    case BR_TRANSFORM_MATRIX34:
        xform->t.mat = *mat;
        break;
    case BR_TRANSFORM_MATRIX34_LP:
        xform->t.mat = *mat;
        BrMatrix34LPNormalise(&xform->t.mat, &xform->t.mat);
        break;
    case BR_TRANSFORM_QUAT:
        BrMatrix34ToQuat(&xform->t.quat.q, mat);
        xform->t.quat.t.v[0] = mat->m[3][0];
        xform->t.quat.t.v[1] = mat->m[3][1];
        xform->t.quat.t.v[2] = mat->m[3][2];
        break;
    case BR_TRANSFORM_EULER:
        BrMatrix34ToEuler(&xform->t.euler.e, mat);
        xform->t.euler.t.v[0] = mat->m[3][0];
        xform->t.euler.t.v[1] = mat->m[3][1];
        xform->t.euler.t.v[2] = mat->m[3][2];
        break;
    case BR_TRANSFORM_TRANSLATION:
        xform->t.translate.t.v[0] = mat->m[3][0];
        xform->t.translate.t.v[1] = mat->m[3][1];
        xform->t.translate.t.v[2] = mat->m[3][2];
        break;
    case BR_TRANSFORM_LOOK_UP:
        xform->t.look_up.look.v[0] = mat->m[2][0];
        xform->t.look_up.look.v[1] = mat->m[2][1];
        xform->t.look_up.look.v[2] = mat->m[2][2];
        BrVector3Negate(&xform->t.look_up.look, &xform->t.look_up.look);
        if (xform->t.look_up.up.v[0] == 0.0f && xform->t.look_up.up.v[1] == 0.0f && xform->t.look_up.up.v[2] == 0.0f) {
            BrVector3Set(&xform->t.look_up.up, 0.0f, 1.0f, 0.0f);
        }
        xform->t.look_up.t.v[0] = mat->m[3][0];
        xform->t.look_up.t.v[1] = mat->m[3][1];
        xform->t.look_up.t.v[2] = mat->m[3][2];
        break;
    case BR_TRANSFORM_IDENTITY:
        break;
    }
}

// FUNCTION: CARMA2_HW 0x00531d70
// FUNCTION: CARMA2_SW 0x0052d410
// FUNCTION: CARMA2_CHEAT 0x00537960
void C2_HOOK_CDECL BrTransformToTransform(br_transform* dest, const br_transform* src) {
    br_matrix34 temp;

    if (dest->type == src->type) {
        *dest = *src;
        return;
    }
    if (dest->type <= BR_TRANSFORM_MATRIX34_LP) {
        BrTransformToMatrix34(&dest->t.mat, src);
        if (src->type == BR_TRANSFORM_MATRIX34) {
            BrMatrix34LPNormalise(&dest->t.mat, &dest->t.mat);
        }
        return;
    }
    BrTransformToMatrix34(&temp, src);
    BrMatrix34ToTransform(dest, &temp);
}
