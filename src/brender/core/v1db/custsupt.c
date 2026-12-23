/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "custsupt.h"

#include "dbsetup.h"

#include "core/math/fixed.h"
#include "core/math/matrix4.h"

// Carmageddon 2 adaptation

// GLOBAL: CARMA2_HW 0x0079feb4
// GLOBAL: CARMA2_SW 0x00796454
// GLOBAL: CARMA2_CHEAT 0x007a7554
br_scalar gScreenZOffset;

// GLOBAL: CARMA2_HW 0x00670530
// GLOBAL: CARMA2_SW 0x0066acc0
const float gScreenZOffsetPresetChoices[7] = {
     0.0f,
    -1.5f,
    -3.0f,
    -4.5f,
    -6.0f,
    -7.5f,
    -9.0f,
};

// FUNCTION: CARMA2_HW 0x00540560
// FUNCTION: CARMA2_SW 0x0053bc00
// FUNCTION: CARMA2_CHEAT 0x00546150
void C2_HOOK_CDECL BrSetScreenZOffset(br_uint_32 pOffset) {

    C2_HOOK_BUG_ON(BR_ASIZE(gScreenZOffsetPresetChoices) != 7);

    if (pOffset < BR_ASIZE(gScreenZOffsetPresetChoices)) {
        gScreenZOffset = gScreenZOffsetPresetChoices[pOffset];
    } else {
        gScreenZOffset = 0.f;
    }
}

#define OUTCODE_POINT(outcode, screen)          \
    do {                                        \
        if ((screen)->v[0] >= (screen)->v[3]) { \
            (outcode) ^= 0x00020002;            \
        }                                       \
        if ((screen)->v[0] < -(screen)->v[3]) { \
            (outcode) ^= 0x00010001;            \
        }                                       \
        if ((screen)->v[1] >= (screen)->v[3]) { \
            (outcode) ^= 0x00040004;            \
        }                                       \
        if ((screen)->v[1] < -(screen)->v[3]) { \
            (outcode) ^= 0x00080008;            \
        }                                       \
        if ((screen)->v[2] >= (screen)->v[3]) { \
            (outcode) ^= 0x00100010;            \
        }                                       \
        if ((screen)->v[2] < -(screen)->v[3]) { \
            (outcode) ^= 0x00200020;            \
        }                                       \
    } while (0)

// FUNCTION: CARMA2_HW 0x005269f0
// FUNCTION: CARMA2_SW 0x00522090
// FUNCTION: CARMA2_CHEAT 0x0052c5e0
void C2_HOOK_CDECL BrModelToScreenQuery(br_matrix4* dest) {
    br_uint_32 dummy;
    br_matrix4 v2s;
    br_matrix34 m2v;

    v1db.renderer->dispatch->_partQueryBuffer(v1db.renderer, BRT_MATRIX, 0, &dummy, (br_uint_32*)&v2s, sizeof(v2s), BRT_VIEW_TO_SCREEN_M4_F);
    v1db.renderer->dispatch->_partQueryBuffer(v1db.renderer, BRT_MATRIX, 0, &dummy, (br_uint_32*)&m2v, sizeof(m2v), BRT_MODEL_TO_VIEW_M34_F);
    BrMatrix4Mul34(dest, &m2v, &v2s);
}

// FUNCTION: CARMA2_HW 0x00526a60
// FUNCTION: CARMA2_SW 0x00522100
// FUNCTION: CARMA2_CHEAT 0x0052c650
void C2_HOOK_CDECL BrModelToViewQuery(br_matrix34* dest) {
    br_uint_32 dummy;

    v1db.renderer->dispatch->_partQueryBuffer(v1db.renderer, BRT_MATRIX, 0, &dummy, (br_uint_32*)dest, sizeof(*dest), BRT_MODEL_TO_VIEW_M34_F);
}

// FUNCTION: CARMA2_HW 0x00526a90
// FUNCTION: CARMA2_SW 0x00522130
// FUNCTION: CARMA2_CHEAT 0x0052c680
br_uint_8 C2_HOOK_CDECL BrOriginToScreenXY(br_vector2* screen) {

    if (!v1db.model_to_screen_valid) {
        BrModelToScreenQuery(&v1db.model_to_screen);
        v1db.model_to_screen_valid = 1;
    }

    screen->v[0] = v1db.vp_ox + v1db.vp_width * v1db.model_to_screen.m[3][0] / v1db.model_to_screen.m[3][3];
    screen->v[1] = v1db.vp_oy + v1db.vp_height * v1db.model_to_screen.m[3][1] / v1db.model_to_screen.m[3][3];

    return v1db.model_to_screen.m[3][2] > 0.0f;
}

// FUNCTION: CARMA2_HW 0x00526b70
// FUNCTION: CARMA2_SW 0x00522210
// FUNCTION: CARMA2_CHEAT 0x0052c760
br_uint_32 C2_HOOK_CDECL BrOriginToScreenXYZO(br_vector3* screen) {
    br_uint_32 outcode = 0x0fff0000;

    if (!v1db.model_to_screen_valid) {
        BrModelToScreenQuery(&v1db.model_to_screen);
        v1db.model_to_screen_valid = 1;
    }

    OUTCODE_POINT(outcode, (br_vector4*)v1db.model_to_screen.m[3]);

    if (!(outcode & 0x00000fff)) {
        screen->v[0] = v1db.vp_ox + v1db.vp_width * v1db.model_to_screen.m[3][0] / v1db.model_to_screen.m[3][3];
        screen->v[1] = v1db.vp_oy + v1db.vp_height * v1db.model_to_screen.m[3][1] / v1db.model_to_screen.m[3][3];
        screen->v[2] = (br_scalar)(gScreenZOffset - (32767.0 * v1db.model_to_screen.m[3][2] / v1db.model_to_screen.m[3][3]));
    }
    return outcode;
}

// FUNCTION: CARMA2_HW 0x00526cf0
// FUNCTION: CARMA2_SW 0x00522390
// FUNCTION: CARMA2_CHEAT 0x0052c8e0
br_uint_8 C2_HOOK_CDECL BrPointToScreenXY(br_vector2* screen, const br_vector3* point) {
    br_vector4 sp;

    if (!v1db.model_to_screen_valid) {
        BrModelToScreenQuery(&v1db.model_to_screen);
        v1db.model_to_screen_valid = 1;
    }
    BrMatrix4ApplyP(&sp, point, &v1db.model_to_screen);
    screen->v[0] = v1db.vp_ox + sp.v[0] * v1db.vp_width / sp.v[3];
    screen->v[1] = v1db.vp_oy + sp.v[1] * v1db.vp_height / sp.v[3];

    return sp.v[2] > 0.f;
}

// FUNCTION: CARMA2_HW 0x00526df0
// FUNCTION: CARMA2_SW 0x00522490
// FUNCTION: CARMA2_CHEAT 0x0052c9e0
br_uint_32 C2_HOOK_CDECL BrPointToScreenXYZO(br_vector3* screen, const br_vector3* point) {
    br_vector4 sp;
    br_uint_32 outcode = 0x0fff0000;

    if (!v1db.model_to_screen_valid) {
        BrModelToScreenQuery(&v1db.model_to_screen);
        v1db.model_to_screen_valid = 1;
    }
    BrMatrix4ApplyP(&sp, point, &v1db.model_to_screen);

    OUTCODE_POINT(outcode, &sp);

    if (!(outcode & 0x00000fff)) {
        screen->v[0] = v1db.vp_ox + v1db.vp_width * sp.v[0] / sp.v[3];
        screen->v[1] = v1db.vp_oy + v1db.vp_height * sp.v[1] / sp.v[3];
        screen->v[2] = (br_scalar)(gScreenZOffset - (32767.0 * sp.v[2] / sp.v[3]));
    }
    return outcode;
}

// FUNCTION: CARMA2_HW 0x00526f80
// FUNCTION: CARMA2_SW 0x00522620
// FUNCTION: CARMA2_CHEAT 0x0052cb70
void C2_HOOK_CDECL BrPointToScreenXYMany(br_vector2* screens, const br_vector3* points, br_uint_32 npoints) {
    br_vector4 sp;
    br_uint_32 i;

    if (!v1db.model_to_screen_valid) {
        BrModelToScreenQuery(&v1db.model_to_screen);
        v1db.model_to_screen_valid = 1;
    }

    for (i = 0; i < npoints; i++, points++, screens++) {
        BrMatrix4ApplyP(&sp, points, &v1db.model_to_screen);

        screens->v[0] = v1db.vp_ox + sp.v[0] * v1db.vp_width / sp.v[3];
        screens->v[1] = v1db.vp_oy + sp.v[1] * v1db.vp_height / sp.v[3];
    }
}

// FUNCTION: CARMA2_HW 0x00527070
// FUNCTION: CARMA2_SW 0x00522710
// FUNCTION: CARMA2_CHEAT 0x0052cc60
void C2_HOOK_CDECL BrPointToScreenXYZOMany(br_vector3* screens, br_uint_32* outcodes, br_vector3* points, br_uint_32 npoints) {
    br_vector4 sp;
    br_uint_32 i;
    br_uint_32 outcode = 0x0fff0000;

    if (!v1db.model_to_screen_valid) {
        BrModelToScreenQuery(&v1db.model_to_screen);
        v1db.model_to_screen_valid = 1;
    }

    for (i = 0; i < npoints; i++, screens++, points++, outcodes++) {
        BrMatrix4ApplyP(&sp, points, &v1db.model_to_screen);

        /* FIXME: outcode is not reset between points (BRender does the same) */
        OUTCODE_POINT(outcode, &sp);
        *outcodes = outcode;

        if (outcode & 0x00000fff) {
            continue;
        }

        screens->v[0] = v1db.vp_ox + v1db.vp_width * sp.v[0] / sp.v[3];
        screens->v[1] = v1db.vp_oy + v1db.vp_height * sp.v[1] / sp.v[3];
        screens->v[2] = (br_scalar)(gScreenZOffset - (32767.0 * sp.v[2] / sp.v[3]));
    }
}

// FUNCTION: CARMA2_HW 0x00527240
// FUNCTION: CARMA2_SW 0x005228e0
// FUNCTION: CARMA2_CHEAT 0x0052ce30
br_scalar C2_HOOK_CDECL BrZbDepthToScreenZ(br_uint_32 depth_z, br_camera* camera) {

    return BrFixedToScalar((br_int_32)BrFixedNeg(depth_z));
}

// FUNCTION: CARMA2_HW 0x00527260
// FUNCTION: CARMA2_SW 0x00522900
// FUNCTION: CARMA2_CHEAT 0x0052ce50
br_uint_32 C2_HOOK_CDECL BrZbScreenZToDepth(br_scalar sz, br_camera* camera) {
    br_uint_32 depth;

    depth = BrScalarToFixed(sz) ^ 0x80000000;
    if (sz <= -32768.0f) {
        return 0;
    } else if (sz >= 32768.0f) {
        return -1;
    } else {
        return depth;
    }
}

// FUNCTION: CARMA2_HW 0x005272b0
// FUNCTION: CARMA2_SW 0x00522950
// FUNCTION: CARMA2_CHEAT 0x0052cea0
br_scalar C2_HOOK_CDECL BrZsDepthToScreenZ(br_scalar depth_z, br_camera* camera) {
    br_scalar hither;
    br_scalar yon;

    hither = camera->hither_z;
    yon = camera->yon_z;

    if (depth_z <= hither) {
        return -32768.0f;
    }
    if (depth_z >= yon) {
        return 32768.0f;
    }
    return 2 * ((2 * depth_z - yon - hither) * 16384.0f / (yon - hither));
}

// FUNCTION: CARMA2_HW 0x00527320
// FUNCTION: CARMA2_SW 0x005229c0
// FUNCTION: CARMA2_CHEAT 0x0052cf10
br_scalar C2_HOOK_CDECL BrZsScreenZToDepth(br_scalar sz, br_camera* camera) {
    br_scalar hither;
    br_scalar yon;
    br_scalar depth;

    hither = camera->hither_z;
    yon = camera->yon_z;
    depth = (((sz / 2.0f) * (yon - hither) / 16384.0f) + (yon + hither)) / 2.0f;
    if (sz <= -32768.0f) {
        return hither;
    } else if (sz >= 32768.0f) {
        return yon;
    }
    return depth;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x005273a0
// FUNCTION: CARMA2_SW 0x00522a40
// FUNCTION: CARMA2_CHEAT 0x0052cf90
br_scalar C2_HOOK_CDECL BrScreenZToCamera(br_actor* camera, br_scalar sz) {
    br_camera* data;
    br_scalar hither;
    br_scalar yon;

    data = camera->type_data;
    hither = data->hither_z;
    yon = data->yon_z;
    if (sz <= -32768.0f) {
        return -hither;
    }
    if (sz >= 32768.0f) {
        return -yon;
    }
    switch (data->type) {
    case BR_CAMERA_PARALLEL:
        return BR_SUB(BR_MUL(BR_MUL(BR_SCALAR(0.5), sz), BR_MUL(BR_SCALAR(0.5), BR_SUB(hither, yon))) / BR_SCALAR(16384.0), BR_MUL(BR_ADD(yon, hither), BR_SCALAR(0.5)));
    case BR_CAMERA_PERSPECTIVE_FOV:
        return BR_MUL(BR_SCALAR(2.0), BR_DIV(BR_MUL(yon, hither), BR_SUB(BR_DIV(BR_MUL(BR_MUL(sz, BR_SCALAR(0.5)), BR_SUB(yon, hither)), BR_SCALAR(16384.0)), BR_ADD(yon, hither))));
    default:
        return 0.0f;
    }
}
#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif


// FUNCTION: CARMA2_HW 0x00527480
// FUNCTION: CARMA2_SW 0x00522b20
// FUNCTION: CARMA2_CHEAT 0x0052d070
void C2_HOOK_CDECL BrScreenXYZToCamera(br_vector3* point, br_actor* camera, br_pixelmap* screen_buffer, br_int_16 x, br_int_16 y, br_scalar sz) {
    br_scalar hx;
    br_scalar hy;
    br_scalar vz;
    br_camera* data;
    br_angle fov;
    br_scalar scale;

    data = camera->type_data;

    vz = BrScreenZToCamera(camera, sz);

    hx = BR_DIV(BrIntToScalar(screen_buffer->width - 2 * (x + screen_buffer->origin_x)), BrIntToScalar(screen_buffer->width));
    hy = BR_DIV(BrIntToScalar(2 * (y + screen_buffer->origin_y) - screen_buffer->height), BrIntToScalar(screen_buffer->height));

    switch (data->type) {
    case BR_CAMERA_PARALLEL:
        point->v[0] = BR_CONST_DIV(BR_MUL(BR_NEG(hx), BR_MUL(data->width, data->aspect)), 2);
        point->v[1] = BR_CONST_DIV(BR_MUL(BR_NEG(hy), data->height), 2);
        point->v[2] = vz;
        break;
    case BR_CAMERA_PERSPECTIVE_FOV:
        fov = (br_angle)(data->field_of_view / 2);
        scale = BR_DIV(BR_COS(fov), BR_SIN(fov));
        point->v[0] = BR_MULDIV(BR_MUL(hx, data->aspect), vz, scale);
        point->v[1] = BR_MULDIV(hy, vz, scale);
        point->v[2] = vz;
        break;
    default:
        break;
    }
}
