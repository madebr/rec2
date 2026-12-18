/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "29-raycast.h"

#include "16-graphics1.h"
#include "32-spark.h"
#include "37-brucetrk.h"
#include "globvars.h"
#include "rec2_macros.h"

// GLOBAL: CARMA2_HW 0x006a20d0
// GLOBAL: CARMA2_SW 0x0069c128
// GLOBAL: CARMA2_CHEAT 0x006a9c48
br_actor* gY_picking_camera;

// GLOBAL: CARMA2_HW 0x006a20d4
// GLOBAL: CARMA2_SW 0x0069c12c
// GLOBAL: CARMA2_CHEAT 0x006a9c4c
br_model* gBelow_model;

// GLOBAL: CARMA2_HW 0x006a20d8
// GLOBAL: CARMA2_SW 0x0069c130
// GLOBAL: CARMA2_CHEAT 0x006a9c50
int gBelow_face_index;

// GLOBAL: CARMA2_HW 0x006a20dc
// GLOBAL: CARMA2_SW 0x0069c134
// GLOBAL: CARMA2_CHEAT 0x006a9c54
float gLowest_y_above;

// GLOBAL: CARMA2_HW 0x006a20e0
// GLOBAL: CARMA2_SW 0x0069c138
// GLOBAL: CARMA2_CHEAT 0x006a9c58
float gCurrent_y;

// GLOBAL: CARMA2_HW 0x006a20e4
// GLOBAL: CARMA2_SW 0x0069c13c
// GLOBAL: CARMA2_CHEAT 0x006a9c5c
br_model* gAbove_model;

// GLOBAL: CARMA2_HW 0x006a20e8
// GLOBAL: CARMA2_SW 0x0069c140
// GLOBAL: CARMA2_CHEAT 0x006a9c60
int gAbove_face_index;

// GLOBAL: CARMA2_HW 0x006a20f0
// GLOBAL: CARMA2_SW 0x0069c148
// GLOBAL: CARMA2_CHEAT 0x006a9c68
br_matrix34 gPick_model_to_view__raycast;

// GLOBAL: CARMA2_HW 0x006a2120
// GLOBAL: CARMA2_SW 0x0069c178
// GLOBAL: CARMA2_CHEAT 0x006a9c98
float gHighest_y_below;

inline int C2_HOOK_FASTCALL DRActorToRoot(br_actor* a, br_actor* world, br_matrix34* m) {

    if (a == world) {
        BrMatrix34Identity(m);
        return 1;
    } else {
        BrTransformToMatrix34(m, &a->t);
        for (a = a->parent; a != NULL && a != world; a = a->parent) {
            if (a->t.type != BR_TRANSFORM_IDENTITY) {
                BrMatrix34PostTransform(m, &a->t);
            }
        }
        return a == world;
    }
}

// FUNCTION: CARMA2_HW 0x004e3660
// FUNCTION: CARMA2_SW 0x004df9f0
// FUNCTION: CARMA2_CHEAT 0x004e91e0
void C2_HOOK_FASTCALL InitRayCasting(void) {
    br_camera* camera_ptr;

    gY_picking_camera = BrActorAllocate(BR_ACTOR_CAMERA, NULL);
    camera_ptr = gY_picking_camera->type_data;
    camera_ptr->type = BR_CAMERA_PERSPECTIVE_FOV;
    camera_ptr->field_of_view = BrDegreeToAngle(70.0f);
    camera_ptr->hither_z = 0.001f;
    camera_ptr->yon_z = 1000.0f;
    camera_ptr->aspect = 1.0f;
    gY_picking_camera->t.t.mat.m[0][0] =  1.0f;
    gY_picking_camera->t.t.mat.m[0][1] =  0.0f;
    gY_picking_camera->t.t.mat.m[0][2] =  0.0f;
    gY_picking_camera->t.t.mat.m[1][0] =  0.0f;
    gY_picking_camera->t.t.mat.m[1][1] =  0.0f;
    gY_picking_camera->t.t.mat.m[1][2] = -1.0f;
    gY_picking_camera->t.t.mat.m[2][0] =  0.0f;
    gY_picking_camera->t.t.mat.m[2][1] =  1.0f;
    gY_picking_camera->t.t.mat.m[2][2] =  0.0f;
}

inline int C2_HOOK_FASTCALL BadDiv__raycast(br_scalar a, br_scalar b) {

    return (float)fabs(b) < 1.0f && (float)fabs(a) > (float)fabs(b) * BR_SCALAR_MAX;
}

inline void C2_HOOK_FASTCALL DRVector2AccumulateScale__raycast(br_vector2* a, br_vector2* b, br_scalar s) {

    a->v[0] += b->v[0] * s;
    a->v[1] += b->v[1] * s;
}

// FUNCTION: CARMA2_HW 0x004e3a30
// FUNCTION: CARMA2_SW 0x004dfdc0
// FUNCTION: CARMA2_CHEAT 0x004e95b0
int C2_HOOK_FASTCALL PickBoundsTestRay__raycast(br_bounds* b, br_vector3* rp, br_vector3* rd, br_scalar t_near, br_scalar t_far, br_scalar* new_t_near, br_scalar* new_t_far) {
    int i;
    br_scalar inverse;
    br_scalar t;

    for (i = 0; i < (int)REC2_ASIZE(rd->v); i++) {
        if (rd->v[i] > 2 * BR_SCALAR_EPSILON) {
            inverse = rd->v[i];
            inverse = 1.0f / inverse;
            t = (rp->v[i] - b->max.v[i]) * inverse;
            if (t > BR_SCALAR_MAX) {
                t_near = BR_SCALAR_MAX;
            } else if (t > t_near) {
                t_near = t;
            }
            t = (rp->v[i] - b->min.v[i]) * inverse;
            if (t < BR_SCALAR_MIN) {
                t_far = BR_SCALAR_MIN;
            } else if (t < t_far) {
                t_far = t;
            }
        } else if (rd->v[i] < -2 * BR_SCALAR_EPSILON) {
            inverse = rd->v[i];
            inverse = 1.0f / inverse;
            t = (rp->v[i] - b->max.v[i]) * inverse;
            if (t < BR_SCALAR_MIN) {
                t_far = BR_SCALAR_MIN;
            } else if (t < t_far) {
                t_far = t;
            }
            t = (rp->v[i] - b->min.v[i]) * inverse;
            if (t > BR_SCALAR_MAX) {
                t_near = BR_SCALAR_MAX;
            } else if (t > t_near) {
                t_near = t;
            }
        } else if (rp->v[i] > b->max.v[i] || rp->v[i] < b->min.v[i]) {
            return 0;
        }
    }
    if (t_near <= t_far) {
        *new_t_near = t_near;
        *new_t_far = t_far;
        return 1;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x004e3840
// FUNCTION: CARMA2_SW 0x004dfbd0
// FUNCTION: CARMA2_CHEAT 0x004e93c0
int C2_HOOK_FASTCALL ActorPick2D(br_actor* pActor, br_model* pModel, br_material* pMaterial, dr_pick2d_cbfn* pCallback, void* pArg) {
    br_actor* a;
    br_model* this_model;
    br_material* this_material;
    br_matrix34 m_to_v;
    br_matrix34 v_to_m;
    br_scalar t_near;
    br_scalar t_far;
    int r;
    br_vector3 dir;

    r = 0;
    if (pActor->model != NULL) {
        this_model = pActor->model;
    } else {
        this_model = pModel;
    }
    if (pActor->material != NULL) {
        this_material = pActor->material;
    } else {
        this_material = pMaterial;
    }
    if (pActor->render_style == BR_RSTYLE_NONE) {
        return 0;
    }
    m_to_v = gPick_model_to_view__raycast;
    BrMatrix34PreTransform(&gPick_model_to_view__raycast, &pActor->t);
    switch (pActor->type) {
    case BR_ACTOR_BOUNDS:
    case BR_ACTOR_BOUNDS_CORRECT:
        BrMatrix34Inverse(&v_to_m, &gPick_model_to_view__raycast);
        if (PickBoundsTestRay__raycast(pActor->type_data, (br_vector3*)v_to_m.m[3], (br_vector3*)v_to_m.m[2], 0.0f, BR_SCALAR_MAX, &t_near, &t_far)) {
            for (a = pActor->children; a != NULL; a = a->next) {
                r = ActorPick2D(a, this_model, this_material, pCallback, pArg);
                if (r != 0) {
                    break;
                }
            }
        }
        break;
    case BR_ACTOR_MODEL:
        if (this_model != NULL) {
            BrMatrix34Inverse(&v_to_m, &gPick_model_to_view__raycast);
            if (PickBoundsTestRay__raycast(&this_model->bounds, (br_vector3*)v_to_m.m[3], (br_vector3*)v_to_m.m[2], 0.0f, BR_SCALAR_MAX, &t_near, &t_far)) {
                BrVector3Negate(&dir, (br_vector3*)v_to_m.m[2]);
                r = pCallback(pActor, this_model, this_material, (br_vector3*)v_to_m.m[3], &dir, t_near, t_far, pArg);
                if (r) {
                    break;
                }
            }
            if (r) {
                break;
            }
        }
    default:
        for (a = pActor->children; a != NULL; a = a->next) {
            r = ActorPick2D(a, this_model, this_material, pCallback, pArg);
            if (r != 0) {
                break;
            }
        }
        break;
    }
    gPick_model_to_view__raycast = m_to_v;
    return r;
}

// DRScenePick2DXY

inline int C2_HOOK_FASTCALL DRScenePick2D(br_actor* world, br_actor* camera, dr_pick2d_cbfn* callback, void* arg) {
    br_matrix34 camera_tfm;
    br_scalar scale;
    br_scalar sin_angle;
    br_scalar cos_angle;
    br_camera* camera_data;
    br_scalar aspect;

    camera_data = camera->type_data;
    DRActorToRoot(camera, world, &camera_tfm);
    BrMatrix34Inverse(&gPick_model_to_view__raycast, &camera_tfm);
    aspect = camera_data->aspect;
    sin_angle = BR_SIN(camera_data->field_of_view / 2);
    cos_angle = BR_COS(camera_data->field_of_view / 2);
    scale = cos_angle / sin_angle;
    BrMatrix34PostScale(&gPick_model_to_view__raycast, scale / aspect, scale, 1.0f);
    return ActorPick2D(world, NULL, gBlack_material, callback, arg);
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004e3d90
// FUNCTION: CARMA2_SW 0x004e0120
// FUNCTION: CARMA2_CHEAT 0x004e9910
int C2_HOOK_FASTCALL DRModelPick2D_raycast(br_model* pModel, br_material* pMaterial, const br_vector3* pRay_pos, const br_vector3* pRay_dir, br_scalar pT_near, br_scalar pT_far, dr_modelpick2d_raycast_cbfn* pCallback, void* pArg) {
    int f;
    int axis_m;
    int axis_0;
    int axis_1;
    int group;
    br_scalar t;
    br_scalar d;
    br_vector3 p;
    float u0;
    double u1;
    double u2;
    float v0;
    double v1;
    double v2;
    double v0i1;
    double v0i2;
    double alpha;
    double beta;
    double f_d;
    double f_n;
    br_scalar s_alpha;
    br_scalar s_beta;
    br_vector2 map;
    int v;
    int e;
    int r;
    br_material* this_material;
    br_scalar numerator;
    v11face* fp;

    pT_near -= 0.001f;
    pT_far += 0.001f;
    for (group = 0; group < V11MODEL(pModel)->ngroups; group++) {
        fp = V11MODEL(pModel)->groups[group].faces;
        for (f = 0; f < V11MODEL(pModel)->groups[group].nfaces; f++, fp++) {
            if (V11MODEL(pModel)->groups[group].face_colours.materials[0] != NULL) {
                this_material = V11MODEL(pModel)->groups[group].face_colours.materials[0];
            } else {
                this_material = pMaterial;
            }
            d = fp->eqn.v[0] * pRay_dir->v[0] + fp->eqn.v[1] * pRay_dir->v[1] + fp->eqn.v[2] * pRay_dir->v[2];
            if ((float)fabs(d) < 2 * BR_SCALAR_EPSILON) {
                continue;
            }
            if ((this_material == NULL || (this_material->flags & (BR_MATF_TWO_SIDED | BR_MATF_ALWAYS_VISIBLE)) == 0) && d > 0.0f) {
                continue;
            }
            numerator = BrVector3Dot(&fp->eqn, pRay_pos) - fp->eqn.v[3];
            if (BadDiv__raycast(numerator, d)) {
                continue;
            }
            t = -(numerator / d);
            if (t < pT_near || t > pT_far) {
                continue;
            }
            BrVector3Scale(&p, pRay_dir, t);
            BrVector3Accumulate(&p, pRay_pos);
            axis_m = 0;
            if ((float)fabs(fp->eqn.v[1]) > (float)fabs(fp->eqn.v[0])) {
                axis_m = 1;
            }
            if ((float)fabs(fp->eqn.v[2]) > (float)fabs(fp->eqn.v[axis_m])) {
                axis_m = 2;
            }
            if (axis_m == 0) {
                axis_0 = 1;
                axis_1 = 2;
            } else if (axis_m == 1) {
                axis_0 = 0;
                axis_1 = 2;
            } else if (axis_m == 2) {
                axis_0 = 0;
                axis_1 = 1;
            }
            v0 = V11MODEL(pModel)->groups[group].vertices[fp->vertices[0]].p.v[axis_0];
            v1 = V11MODEL(pModel)->groups[group].vertices[fp->vertices[1]].p.v[axis_0] - v0;
            v0i1 = p.v[axis_0] - v0;
            v2 = V11MODEL(pModel)->groups[group].vertices[fp->vertices[2]].p.v[axis_0] - v0;
            u0 = V11MODEL(pModel)->groups[group].vertices[fp->vertices[0]].p.v[axis_1];
            u1 = V11MODEL(pModel)->groups[group].vertices[fp->vertices[1]].p.v[axis_1] - u0;
            v0i2 = p.v[axis_1] - u0;
            u2 = V11MODEL(pModel)->groups[group].vertices[fp->vertices[2]].p.v[axis_1] - u0;
            if (fabs(v1) > 2 * BR_SCALAR_EPSILON) {
                f_d = v0i2 * v1 - u1 * v0i1;
                f_n = u2 * v1 - u1 * v2;
                if (f_n == 0.0) {
                    continue;
                }
                beta = f_d / f_n;
                alpha = (v0i1 - beta * v2) / v1;
            } else {
                beta = v0i1 / v2;
                alpha = (v0i2 - beta * u2) / u1;
            }
            if (alpha < 0.0 || beta < 0.0 || beta + alpha > 1.0) {
                continue;
            }
            s_alpha = (br_scalar)alpha;
            s_beta = (br_scalar)beta;
            BrVector2Scale(&map, &V11MODEL(pModel)->groups[group].vertices[fp->vertices[1]].map, s_alpha);
            DRVector2AccumulateScale__raycast(&map, &V11MODEL(pModel)->groups[group].vertices[fp->vertices[2]].map, s_beta);
            DRVector2AccumulateScale__raycast(&map, &V11MODEL(pModel)->groups[group].vertices[fp->vertices[0]].map, 1.0f - (s_alpha + s_beta));
            v = 0;
            e = 1;
            if (s_alpha > s_beta) {
                if (1.0f - s_beta * 2.0f > s_alpha) {
                    e = 2;
                }
                if (0.5f - s_beta / 2.0f < s_alpha) {
                    v = 2;
                }
            } else {
                if (0.5f - s_beta / 2.0f > s_alpha) {
                    e = 0;
                }
                if (1.0f - s_beta * 2.0f < s_alpha) {
                    v = 1;
                }
            }
            r = pCallback(pModel, this_material, pRay_pos, pRay_dir, t, f, e, v, &p, &map, pArg);
            if (r != 0) {
                return r;
            }
        }
    }
    return 0;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004e4300
// FUNCTION: CARMA2_SW 0x004e0690
// FUNCTION: CARMA2_CHEAT 0x004e9e80
int C2_HOOK_CDECL FindHighestPolyCallBack__raycast(br_model* pModel, br_material* pMaterial, const br_vector3* pRay_pos, const br_vector3* pRay_dir, br_scalar pT, int pF, int pE, int pV, br_vector3* pPoint, br_vector2* pMap, void* pArg) {
    br_scalar the_y;

    the_y = pPoint->v[1];
    if (the_y <= gCurrent_y) {
        if (the_y > gHighest_y_below) {
            gHighest_y_below = the_y;
            gBelow_face_index = pF;
            gBelow_model = pModel;
        }
    } else {
        if (the_y < gLowest_y_above) {
            gLowest_y_above = the_y;
            gAbove_face_index = pF;
            gAbove_model = pModel;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004e3d50
// FUNCTION: CARMA2_SW 0x004e00e0
// FUNCTION: CARMA2_CHEAT 0x004e98d0
int C2_HOOK_CDECL FindHighestCallBack__raycast(br_actor* pActor, br_model* pModel, br_material* pMaterial, const br_vector3* pRay_pos, const br_vector3* pRay_dir, br_scalar pT_near, br_scalar pT_far, void* pArg) {

    if (gProgram_state.current_car.car_actor != pActor) {
        DRModelPick2D_raycast(pModel, pMaterial, pRay_pos, pRay_dir, pT_near, pT_far, FindHighestPolyCallBack__raycast, pArg);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004e3bc0
// FUNCTION: CARMA2_SW 0x004dff50
// FUNCTION: CARMA2_CHEAT 0x004e9740
void C2_HOOK_FASTCALL FindBestY(br_vector3* pPosition, br_actor* pWorld, br_scalar pStarting_height, br_scalar* pNearest_y_above, br_scalar* pNearest_y_below, br_model** pNearest_above_model, br_model** pNearest_below_model, int* pNearest_above_face_index, int* pNearest_below_face_index) {

    gLowest_y_above = 30000.0f;
    gHighest_y_below = -30000.0f;
    gCurrent_y = pPosition->v[1] + 1 / (1.28f * 65536.0f);
    gY_picking_camera->t.t.translate.t = *pPosition;
    gY_picking_camera->t.t.translate.t.v[1] += pStarting_height;
    DRScenePick2D(pWorld, gY_picking_camera, FindHighestCallBack__raycast, NULL);
    *pNearest_y_above = gLowest_y_above;
    *pNearest_y_below = gHighest_y_below;
    *pNearest_above_model = gAbove_model;
    *pNearest_below_model = gBelow_model;
    *pNearest_above_face_index = gAbove_face_index;
    *pNearest_below_face_index = gBelow_face_index;
}

// FUNCTION: CARMA2_HW 0x004e45b0
// FUNCTION: CARMA2_SW 0x004e0940
// FUNCTION: CARMA2_CHEAT 0x004ea130
int C2_HOOK_CDECL FindYVerticallyBelowPolyCallBack(br_model* pModel, br_material* pMaterial, const br_vector3* pRay_pos, const br_vector3* pRay_dir, float pT, int pF, int pE, int pV, br_vector3* pPoint, br_vector2* pMap, void* pContext) {
    br_scalar the_y;

    if (pMaterial != NULL && pMaterial->identifier != NULL
            && (pMaterial->identifier[0] == '!' || pMaterial->identifier[0] == '>')) {
        return 0;
    }
    the_y = pPoint->v[1];
    if (the_y > gHighest_y_below) {
        gHighest_y_below = the_y;
        gMaterial_below = pMaterial;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004e4570
// FUNCTION: CARMA2_SW 0x004e0900
// FUNCTION: CARMA2_CHEAT 0x004ea0f0
int C2_HOOK_CDECL FindYVerticallyBelowCallBack(br_actor* pActor, br_model* pModel, br_material* pMaterial, const br_vector3* pRay_pos, const br_vector3* pRay_dir, float pT_near, float pT_far, void* pArg) {

    if (gProgram_state.current_car.car_actor != pActor) {
        DRModelPick2D_raycast(pModel, pMaterial, pRay_pos, pRay_dir, pT_near, pT_far, FindYVerticallyBelowPolyCallBack, pArg);
    }
    return 0;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004e4370
// FUNCTION: CARMA2_SW 0x004e0700
// FUNCTION: CARMA2_CHEAT 0x004e9ef0
br_scalar C2_HOOK_FASTCALL FindYVerticallyBelow(br_vector3* pPosition) {
    tTrack_spec* track_spec;
    tU8 z;
    tU8 x;
    tU8 cz;
    tU8 cx;

    track_spec = &gProgram_state.track_spec;
    XZToColumnXZ(&cx, &cz, pPosition->v[0], pPosition->v[2], track_spec);
    gHighest_y_below = BR_SCALAR_MIN;
    gY_picking_camera->t.t.translate.t = *pPosition;
    for (x = MAX(0, cx - 1); x < MIN(track_spec->ncolumns_x, cx + 2); x++) {
        for (z = MAX(0, cz - 1); z < MIN(track_spec->ncolumns_z, cz + 2); z++) {
            if (track_spec->columns[z][x].actor_0x0 != NULL) {
                DRScenePick2D(track_spec->columns[z][x].actor_0x0, gY_picking_camera, FindYVerticallyBelowCallBack, NULL);
            }
        }
    }
    return gHighest_y_below;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004e4600
// FUNCTION: CARMA2_SW 0x004e0990
// FUNCTION: CARMA2_CHEAT 0x004ea180
br_scalar C2_HOOK_FASTCALL FindYVerticallyBelow2(br_vector3* pCast_point) {
    br_scalar result;
    int number_of_attempts;
    br_vector3 cast_point;

    number_of_attempts = 0;
    BrVector3Copy(&cast_point, pCast_point);
    do {
        result = FindYVerticallyBelow(&cast_point);
        cast_point.v[1] += .2f;
    } while (result < -100.f && number_of_attempts++ < 10);
    return result;
}

