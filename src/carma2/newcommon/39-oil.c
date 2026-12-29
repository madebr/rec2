/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "39-oil.h"

#include "01-network.h"
#include "41-utility.h"
#include "63-loading3.h"
#include "globvars.h"
#include "rec2_macros.h"

// GLOBAL: CARMA2_HW 0x0065a398
// GLOBAL: CARMA2_SW 0x00654cb0
// GLOBAL: CARMA2_CHEAT 0x00660d14
const char* gOil_pixie_names[1] = {
    "OIL.PIX",
};

// GLOBAL: CARMA2_HW 0x00690c88
// GLOBAL: CARMA2_SW 0x0068ace0
// GLOBAL: CARMA2_CHEAT 0x00698528
br_pixelmap* gOil_pixies[1];

// GLOBAL: CARMA2_HW 0x00690c90
// GLOBAL: CARMA2_SW 0x0068ace8
// GLOBAL: CARMA2_CHEAT 0x00698530
tOil_spill_info gOily_spills[32] = { 0 };

// GLOBAL: CARMA2_HW 0x00691710
// GLOBAL: CARMA2_SW 0x0068b768
// GLOBAL: CARMA2_CHEAT 0x00698fb0
int gNext_oil_pixie = 0;

// GLOBAL: CARMA2_HW 0x00691714
// GLOBAL: CARMA2_SW 0x0068b76c
// GLOBAL: CARMA2_CHEAT 0x00698fbc
int gBig_bang = 0;

// GLOBAL: CARMA2_HW 0x0074a68c
// GLOBAL: CARMA2_SW 0x0074114c
// GLOBAL: CARMA2_CHEAT 0x00751d2c
br_material* oily_material;

// FUNCTION: CARMA2_HW 0x004a6a10
// FUNCTION: CARMA2_SW 0x004a2b90
// FUNCTION: CARMA2_CHEAT 0x004a7d20
void C2_HOOK_FASTCALL InitOilSpills(void) {
    int i;
    br_model* the_model;

    C2_HOOK_BUG_ON(sizeof(tOil_spill_info) != 0x54);

    for (i = 0; i < (int)REC2_ASIZE(gOil_pixie_names); i++) {
        gOil_pixies[i] = LoadPixelmap(gOil_pixie_names[i]);
        BrMapAdd(gOil_pixies[i]);
    }

    for (i = 0; i < (int)REC2_ASIZE(gOily_spills); i++) {
        oily_material = BrMaterialAllocate(NULL);
        BrMaterialAdd(oily_material);
        oily_material->flags |= BR_MATF_LIGHT;
        oily_material->flags |= BR_MATF_PERSPECTIVE;
        oily_material->flags |= BR_MATF_SMOOTH;
        oily_material->ka = 0.99f;
        oily_material->kd = 0.0f;
        oily_material->ks = 0.0f;
        oily_material->power = 0.0f;
        oily_material->index_base = 0;
        oily_material->index_range = 0;
        oily_material->colour_map = gOil_pixies[0];
        BrMatrix23Identity(&oily_material->map_transform);
        oily_material->index_shade = BrTableFind("IDENTITY.TAB");
#ifdef REC2_HW
        GlorifyMaterial(&oily_material, 1, kRendererShadingType_Specular);
#endif
        BrMaterialUpdate(oily_material, BR_MATU_ALL);
        the_model = BrModelAllocate(NULL, 4, 2);
        the_model->flags |= BR_MODF_KEEP_ORIGINAL;

        the_model->faces[0].vertices[0] = 2;
        the_model->faces[0].vertices[1] = 1;
        the_model->faces[0].vertices[2] = 0;
        the_model->faces[0].material = NULL;
        the_model->faces[0].smoothing = 1;

        the_model->faces[1].vertices[0] = 3;
        the_model->faces[1].vertices[1] = 2;
        the_model->faces[1].vertices[2] = 0;
        the_model->faces[1].material = NULL;
        the_model->faces[1].smoothing = 1;

        BrVector3Set(&the_model->vertices[0].p, -1.f, 0.f, -1.f);
        BrVector2Set(&the_model->vertices[0].map, 0.f, 1.f);
        BrVector3Set(&the_model->vertices[1].p, 1.f, 0.f, 1.f);
        BrVector2Set(&the_model->vertices[1].map, 0.f, 0.f);
        BrVector3Set(&the_model->vertices[2].p, 1.f, 0.f, -1.f);
        BrVector2Set(&the_model->vertices[2].map, 1.f, 0.f);
        BrVector3Set(&the_model->vertices[3].p, -1.f, 0.f, 1.f);
        BrVector2Set(&the_model->vertices[3].map, 1.f, 1.f);
        gOily_spills[i].actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
        gOily_spills[i].actor->model = the_model;
        gOily_spills[i].actor->render_style = BR_RSTYLE_NONE;
        gOily_spills[i].actor->material = oily_material;
        BrActorAdd(gOther_selfs[2], gOily_spills[i].actor);
    }
}

// FUNCTION: CARMA2_HW 0x004a6c50
// FUNCTION: CARMA2_SW 0x004a2dc0
// FUNCTION: CARMA2_CHEAT 0x004a7f60
void C2_HOOK_FASTCALL ResetOilSpills(void) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gOily_spills); i++) {
        gOily_spills[i].actor->render_style = BR_RSTYLE_NONE;
        gOily_spills[i].car = NULL;
        gOily_spills[i].car_actor = NULL;
        gOily_spills[i].stop_time = 0;
    }
}

// FUNCTION: CARMA2_HW 0x004a6c80
// FUNCTION: CARMA2_SW 0x004a2df0
// FUNCTION: CARMA2_CHEAT 0x004a7f90
void C2_HOOK_FASTCALL QueueOilSpill2(tCar_spec* pCar, br_actor* pCar_actor, br_model* pCar_model, tU32 pTime_delay, br_scalar pMin_size, br_scalar pMax_size, br_scalar pMin_grow_rate, br_scalar pMax_grow_rate, br_scalar pInitial_size, br_scalar pField_0x48, br_scalar pField_0x4c, br_scalar pField_0x40, br_scalar pField_0x44, br_material* pMaterial, br_material* pField_0x50) {
    int i;
    int oily_index;
    int oldest_one;
    tU32 the_time;
    tU32 oldest_time;

    oldest_one = 0;
    oily_index = -1;
    the_time = GetTotalTime();
    oldest_time = GetTotalTime();

    for (i = 0; i < (int)REC2_ASIZE(gOily_spills); i++) {
        if (pCar != NULL && gOily_spills[i].car_actor == pCar_actor && the_time < gOily_spills[i].spill_time + 5000) {
            return;
        }
    }

    for (i = 0; i < (int)REC2_ASIZE(gOily_spills); i++) {
        if (gOily_spills[i].car_actor != NULL) {
            if (gOily_spills[i].spill_time < oldest_time) {
                oldest_time = gOily_spills[i].spill_time;
                oldest_one = i;
            }
        } else {
            oily_index = i;
            break;
        }
    }

    if (oily_index < 0) {
        oily_index = oldest_one;
    }
    gOily_spills[oily_index].actor->material = pMaterial;
    gOily_spills[oily_index].car = pCar;
    gOily_spills[oily_index].car_actor = pCar_actor;
    gOily_spills[oily_index].car_model = pCar_model;
    gOily_spills[oily_index].spill_time = the_time + pTime_delay;
    gOily_spills[oily_index].field_0x20 = pInitial_size;
    gOily_spills[oily_index].full_size = SRandomBetween(pMin_size, pMax_size);
    gOily_spills[oily_index].grow_rate = SRandomBetween(pMin_grow_rate, pMax_grow_rate);
    gOily_spills[oily_index].current_size = pInitial_size;
    gOily_spills[oily_index].actor->render_style = BR_RSTYLE_NONE;
    gOily_spills[oily_index].field_0x40 = pField_0x40;
    gOily_spills[oily_index].field_0x44 = pField_0x44;
    gOily_spills[oily_index].field_0x48 = pField_0x48;
    gOily_spills[oily_index].field_0x4c = pField_0x4c;
    gOily_spills[oily_index].field_0x50 = pField_0x50;
}

// FUNCTION: CARMA2_HW 0x004a6dd0
// FUNCTION: CARMA2_SW 0x004a2f40
// FUNCTION: CARMA2_CHEAT 0x004a80e0
void C2_HOOK_FASTCALL QueueOilSpill(tCar_spec* pCar) {
    QueueOilSpill2(pCar, pCar->car_master_actor, pCar->car_actor->model, 500,
        0.35f, 0.6f, 0.00003f, 0.0001f, 0.1f, 1.5f, 2.5f, 0.01f, 0.15f,
        oily_material, NULL);
}

// OKToSpillOil

void C2_HOOK_FASTCALL MungeOilsHeightAboveGround(tOil_spill_info* pOil) {

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tOil_spill_info, actor, 0x0);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tOil_spill_info, position, 0x34);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_actor, t, 0x28);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_transform, t, 0x4);

    pOil->actor->t.t.translate.t = pOil->position;
}

// FUNCTION: CARMA2_HW 0x004a6e20
// FUNCTION: CARMA2_SW 0x004a2f90
// FUNCTION: CARMA2_CHEAT 0x004a8130
void C2_HOOK_FASTCALL MungeIndexedOilsHeightAboveGround(int pIndex) {

    C2_HOOK_BUG_ON(sizeof(tOil_spill_info) != 0x54);

    MungeOilsHeightAboveGround(&gOily_spills[pIndex]);
}

// FUNCTION: CARMA2_HW 0x004a7460
// FUNCTION: CARMA2_SW 0x004a35d0
void C2_HOOK_FASTCALL SetInitialOilStuff(tOil_spill_info* pOil, br_model* pModel) {
    /* Resize the spill in the ground plane without changing vertex heights. */
    pModel->vertices[0].p.v[0] = -pOil->field_0x20;
    pModel->vertices[0].p.v[2] = -pOil->field_0x20;
    pModel->vertices[1].p.v[0] = pOil->field_0x20;
    pModel->vertices[1].p.v[2] = -pOil->field_0x20;
    pModel->vertices[2].p.v[0] = pOil->field_0x20;
    pModel->vertices[2].p.v[2] = pOil->field_0x20;
    pModel->vertices[3].p.v[0] = -pOil->field_0x20;
    pModel->vertices[3].p.v[2] = pOil->field_0x20;
    pOil->actor->render_style = BR_RSTYLE_FACES;
    BrMaterialUpdate(pOil->actor->material, BR_MATU_ALL);
    BrModelUpdate(pModel, BR_MODU_ALL);
}

// STUB: CARMA2_HW 0x004a6e50
// STUB: CARMA2_SW 0x004a2fc0
// STUB: CARMA2_CHEAT 0x004a8160
void C2_HOOK_FASTCALL ProcessOilSpills(tU32 pFrame_period) {

    NOT_IMPLEMENTED();
}

// FUNCTION: CARMA2_HW 0x004a74e0
// FUNCTION: CARMA2_SW 0x004a3650
// FUNCTION: CARMA2_CHEAT 0x004a87f0
int C2_HOOK_FASTCALL GetOilSpillCount(void) {
    return (int)REC2_ASIZE(gOily_spills);
}

// FUNCTION: CARMA2_HW 0x004a74f0
// FUNCTION: CARMA2_SW 0x004a3660
// FUNCTION: CARMA2_CHEAT 0x004a8800
void C2_HOOK_FASTCALL GetOilSpillDetails(int pIndex, br_actor** pActor, br_scalar* pSize) {
    if (gOily_spills[pIndex].car_actor != NULL) {
        *pActor = gOily_spills[pIndex].actor;
        *pSize = gOily_spills[pIndex].full_size;
    } else {
        *pActor = NULL;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x004a77d0
// STUB: CARMA2_SW 0x004a3940
int C2_HOOK_FASTCALL PointInSpill(const br_vector3* pPoint, int pIndex) {

    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004a7530
// FUNCTION: CARMA2_SW 0x004a36a0
void C2_HOOK_FASTCALL GetOilFrictionFactors(tCar_spec* pCar, br_scalar* pFl_factor, br_scalar* pFr_factor, br_scalar* pRl_factor, br_scalar* pRr_factor) {
    int i;
    br_vector3 wheel_world;

    *pFl_factor = 1.0f;
    *pFr_factor = 1.0f;
    *pRl_factor = 1.0f;
    *pRr_factor = 1.0f;

    if (pCar != NULL && pCar->driver > eDriver_5) {
        if (pCar->shadow_intersection_flags != 0) {
            for (i = 0; i < (int)REC2_ASIZE(gOily_spills); i++) {
                float oil_min = gOily_spills[i].field_0x48;
                float oil_max = gOily_spills[i].field_0x4c;
                if (oil_max != 0.0f && ((1 << i) & pCar->shadow_intersection_flags)) {
                    float friction_min = gOily_spills[i].field_0x40;
                    float friction_max = gOily_spills[i].field_0x44;
                    BrMatrix34ApplyP(&wheel_world, &pCar->wpos[2], &pCar->car_master_actor->t.t.mat);
                    if (PointInSpill(&wheel_world, i)) {
                        pCar->oil_remaining[2] = SRandomBetween(oil_min, oil_max);
                        pCar->oil_wheel_friction[2] = SRandomBetween(friction_min, friction_max);
                        pCar->field_0x16fc[2] = gOily_spills[i].field_0x50;
                    }
                    BrMatrix34ApplyP(&wheel_world, &pCar->wpos[3], &pCar->car_master_actor->t.t.mat);
                    if (PointInSpill(&wheel_world, i)) {
                        pCar->oil_remaining[3] = SRandomBetween(oil_min, oil_max);
                        pCar->oil_wheel_friction[3] = SRandomBetween(friction_min, friction_max);
                        pCar->field_0x16fc[3] = gOily_spills[i].field_0x50;
                    }
                    BrMatrix34ApplyP(&wheel_world, &pCar->wpos[0], &pCar->car_master_actor->t.t.mat);
                    if (PointInSpill(&wheel_world, i)) {
                        pCar->oil_remaining[0] = SRandomBetween(oil_min, oil_max);
                        pCar->oil_wheel_friction[0] = SRandomBetween(friction_min, friction_max);
                        pCar->field_0x16fc[0] = gOily_spills[i].field_0x50;
                    }
                    BrMatrix34ApplyP(&wheel_world, &pCar->wpos[1], &pCar->car_master_actor->t.t.mat);
                    if (PointInSpill(&wheel_world, i)) {
                        pCar->oil_remaining[1] = SRandomBetween(oil_min, oil_max);
                        pCar->oil_wheel_friction[1] = SRandomBetween(friction_min, friction_max);
                        pCar->field_0x16fc[1] = gOily_spills[i].field_0x50;
                    }
                }
            }
        }
        if (pCar->oil_remaining[2] != 0.0f) {
            *pFl_factor = pCar->oil_wheel_friction[2];
        }
        if (pCar->oil_remaining[3] != 0.0f) {
            *pFr_factor = pCar->oil_wheel_friction[3];
        }
        if (pCar->oil_remaining[0] != 0.0f) {
            *pRl_factor = pCar->oil_wheel_friction[0];
        }
        if (pCar->oil_remaining[1] != 0.0f) {
            *pRr_factor = pCar->oil_wheel_friction[1];
        }
    }
}

// FUNCTION: CARMA2_HW 0x004a7860
// FUNCTION: CARMA2_SW 0x004a39d0
// FUNCTION: CARMA2_CHEAT 0x004a8b70
void C2_HOOK_FASTCALL AdjustOilSpill(int pIndex, br_matrix34* pMat, br_scalar pFull_size, br_scalar pGrow_rate, tU32 pSpill_time, tU32 pStop_time, tCar_spec* pCar, br_vector3* pOriginal_pos, br_pixelmap* pPixelmap) {

    BrMatrix34Copy(&gOily_spills[pIndex].actor->t.t.mat, pMat);
    gOily_spills[pIndex].full_size = pFull_size;
    gOily_spills[pIndex].grow_rate = pGrow_rate;
    gOily_spills[pIndex].spill_time = pSpill_time;
    gOily_spills[pIndex].stop_time = 0;
    gOily_spills[pIndex].car = pCar;
    BrVector3Copy(&gOily_spills[pIndex].original_pos, pOriginal_pos);
    gOily_spills[pIndex].actor->render_style = BR_RSTYLE_NONE;
}

// FUNCTION: CARMA2_HW 0x004a78e0
// FUNCTION: CARMA2_SW 0x004a3a50
// FUNCTION: CARMA2_CHEAT 0x004a8bf0
void C2_HOOK_FASTCALL ReceivedOilSpill(tNet_message_chunk* pContents) {
    tCar_spec* car;

    car = NetCarFromPlayerID(pContents->oil_spill.player);
    if (car == NULL) {
        return;
    }
    QueueOilSpill2(car, car->car_master_actor, car->car_actor->model, 500,
        0.35f, 0.6f, 0.00003f, 0.0001f, 0.1f, 1.5f, 2.5f, 0.01f, 0.15f,
        oily_material, NULL);
}

// FUNCTION: CARMA2_HW 0x004a7940
// FUNCTION: CARMA2_SW 0x004a3ab0
// FUNCTION: CARMA2_CHEAT 0x004a8c50
void C2_HOOK_FASTCALL RemoveCarsOilSlicks(tCar_spec* pCar) {
    int i;

    C2_HOOK_BUG_ON(sizeof(tOil_spill_info) != 0x54);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tOil_spill_info, car_actor, 0x4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tOil_spill_info, car, 0xc);

    for (i = 0; i < (int)REC2_ASIZE(gOily_spills); i++) {
        if (gOily_spills[i].car_actor != NULL && gOily_spills[i].car == pCar) {
            gOily_spills[i].car = NULL;
            gOily_spills[i].car_actor = NULL;
        }
    }
}

