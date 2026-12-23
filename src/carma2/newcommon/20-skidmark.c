/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "20-skidmark.h"

#include "41-utility.h"
#include "52-errors.h"
#include "63-loading3.h"
#include "globvars.h"
#include "rec2_macros.h"
#include "c2_string.h"


// GLOBAL: CARMA2_HW 0x0065fe08
// GLOBAL: CARMA2_SW 0x0065a748
// GLOBAL: CARMA2_CHEAT 0x00667650
const char* gBoring_material_names[2] = { "OILSMEAR.MAT", "ROBSMEAR.MAT" };

// GLOBAL: CARMA2_HW 0x0065fe10
// GLOBAL: CARMA2_SW 0x0065a750
// GLOBAL: CARMA2_CHEAT 0x00667658
const char* gMaterial_names[2] = { "OILSMEAR.MAT", "GIBSMEAR.MAT" };

// GLOBAL: CARMA2_HW 0x0065fe88
// GLOBAL: CARMA2_SW 0x0065a7c8
// GLOBAL: CARMA2_CHEAT 0x006676d0
const char* gSmashable_item_mode_names[6] = { "nochange", "decal", "texturechange", "remove", "replacemodel", "crush" };

// GLOBAL: CARMA2_HW 0x0065fea0
// GLOBAL: CARMA2_SW 0x0065a7e0
// GLOBAL: CARMA2_CHEAT 0x006676e8
const char* gSmashable_collision_type_names[3] = { "solid", "passthrough", "edges" };

// GLOBAL: CARMA2_HW 0x0065feb0
// GLOBAL: CARMA2_SW 0x0065a7f0
// GLOBAL: CARMA2_CHEAT 0x006676f8
const char* gRepeatability_names[4] = { "none", "singleshot", "repeated", "doitregardless" };

// GLOBAL: CARMA2_HW 0x0065fec0
// GLOBAL: CARMA2_SW 0x0065a800
// GLOBAL: CARMA2_CHEAT 0x00667708
const char* gShrapnel_type_names[4] = { "abstract", "shards", "ghostparts", "noncars" };

// GLOBAL: CARMA2_HW 0x0065fed0
// GLOBAL: CARMA2_SW 0x0065a810
// GLOBAL: CARMA2_CHEAT 0x00667718
const char* gInitial_position_type_names[3] = { "sphereclumped", "boxclumped", "actorbased" };

// GLOBAL: CARMA2_HW 0x0065fee0
// GLOBAL: CARMA2_SW 0x0065a820
// GLOBAL: CARMA2_CHEAT 0x00667728
const char* gInitial_position_sphere_where[2] = { "impact", "model" };

// GLOBAL: CARMA2_HW 0x0065fee8
// GLOBAL: CARMA2_SW 0x0065a828
const char* gExplosion_rotate_names[2] = {
    "norotate",
    "randomrotate",
};

// GLOBAL: CARMA2_HW 0x0065fef0
// GLOBAL: CARMA2_SW 0x0065a830
// GLOBAL: CARMA2_CHEAT 0x00667738
const char* gSmash_side_effect_direction_names[3] = { "parallel", "toward", "away" };

// GLOBAL: CARMA2_HW 0x0065ff00
// GLOBAL: CARMA2_SW 0x0065a840
// GLOBAL: CARMA2_CHEAT 0x00667748
const char* gPosition_type_names[2] = { "relative", "absolute" };

// GLOBAL: CARMA2_HW 0x006a27f0
// GLOBAL: CARMA2_SW 0x0069c848
// GLOBAL: CARMA2_CHEAT 0x006aa368
tSkid gSkids[100] = { 0 };

// GLOBAL: CARMA2_HW 0x006a32e0
// GLOBAL: CARMA2_SW 0x0069d338
int gINT_006a32e0 = 0;

// GLOBAL: CARMA2_HW 0x006a27e8
// GLOBAL: CARMA2_SW 0x0069c840
int gCurrent_skid;

// FUNCTION: CARMA2_HW 0x004ea2c0
// FUNCTION: CARMA2_SW 0x004e6060
// FUNCTION: CARMA2_CHEAT 0x004eff60
void C2_HOOK_FASTCALL StretchMark(tSkid* pMark, br_vector3* pFrom, br_vector3* pTo, br_scalar pTexture_start, br_scalar pTexture_step) {
    br_vector3 temp;
    br_vector3* rows;
    br_scalar len;
    br_model* model;

    rows = (br_vector3*)&pMark->actor->t.t.mat.m;
    BrVector3Sub(&temp, pTo, pFrom);
    len = BrVector3Length(&temp);
    if (len < 0.001f) {
        BrMatrix34Scale(&pMark->actor->t.t.mat, 0.001f, 1.0f, 0.001f);
    } else {
        BrVector3Copy(&rows[1], &pMark->normal);
        BrVector3Cross(&rows[2], &temp, &pMark->normal);
        BrVector3Scale(&rows[2], &rows[2], pTexture_step / len);
        BrVector3Scale(&rows[0], &temp, len / len);
        // FIXME: BrVector3Add(&temp, pFrom, pTo); BrVector3Scale(&pMark->pos, &temp, 0.5f);
        temp.v[0] = pFrom->v[0] + pTo->v[0];
        temp.v[1] = pFrom->v[1] + pTo->v[1];
        temp.v[2] = pFrom->v[2] + pTo->v[2];
        pMark->pos.v[0] = temp.v[0] * 0.5f;
        pMark->pos.v[1] = temp.v[1] * 0.5f;
        pMark->pos.v[2] = temp.v[2] * 0.5f;
        rows[3] = pMark->pos;

        model = pMark->actor->model;
        model->vertices[1].map.v[0] = pTexture_start / pTexture_step;
        model->vertices[0].map.v[0] = model->vertices[1].map.v[0];
        model->vertices[3].map.v[0] = (pTexture_start + len) / pTexture_step;
        model->vertices[2].map.v[0] = model->vertices[3].map.v[0];
        BrModelUpdate(model, BR_MODU_VERTEX_MAPPING);
    }
}

// MaterialFromIndex

// FUNCTION: CARMA2_HW 0x004e9be0
// FUNCTION: CARMA2_SW 0x004e59a0
// FUNCTION: CARMA2_CHEAT 0x004ef880
void C2_HOOK_FASTCALL AdjustSkid(int pSkid_num, br_matrix34* pMatrix, br_material* pMaterial) {
    gSkids[pSkid_num].actor->t.t.mat = *pMatrix;
    gSkids[pSkid_num].pos = *(br_vector3*)pMatrix->m[3];
    gSkids[pSkid_num].actor->material = pMaterial;
    gSkids[pSkid_num].actor->render_style = BR_RSTYLE_DEFAULT;
}

// FarFromLine2D

// Reflex2D

// FUNCTION: CARMA2_HW 0x004e9c40
// FUNCTION: CARMA2_SW 0x004e5a00
// FUNCTION: CARMA2_CHEAT 0x004ef8e0
void C2_HOOK_FASTCALL InitSkids(void) {
    int skid;
    int mat;
    int sl;
    br_model* square;
    br_pixelmap* pm;
    char* str;
#ifdef REC2_FIX_BUGS
    char name_buf[32];
#endif

    for (mat = 0; mat < (int)REC2_ASIZE(gMaterial_names); mat++) {
        if (gProgram_state.sausage_eater_mode) {
            str = (char*)gBoring_material_names[mat];
        } else {
            str = (char*)gMaterial_names[mat];
        }
        gMaterial[mat] = BrMaterialFind(str);
        if (gMaterial[mat] == NULL) {
            if (gProgram_state.sausage_eater_mode) {
                str = (char*)gBoring_material_names[mat];
            } else {
                str = (char*)gMaterial_names[mat];
            }
#ifdef REC2_FIX_BUGS
            /* The original edits the string literal in place; literals are read-only here */
            strcpy(name_buf, str);
            str = name_buf;
#endif

            str = strtok(str, ".");
            sl = strlen(str);
            strcat(str, ".PIX");
            pm = LoadPixelmap(str);
            if (pm == NULL) {
                FatalError(kFatalError_CantLoadPixelmapFile_S, str);
            }
            BrMapAdd(pm);
            str[sl] = '\0';
            strcat(str, ".MAT");
            gMaterial[mat] = LoadMaterial(str);
            if (gMaterial[mat] == NULL) {
                BrFatal("C:\\Carma2\\Source\\Common\\Skidmark.c", 215, "Couldn't find %s", gMaterial_names[mat]);
            } else {
#ifdef REC2_HW
                GlorifyMaterial(&gMaterial[mat], 1, kRendererShadingType_AmbientOnly);
#endif
#ifdef REC2_SW
                BrMaterialAdd(gMaterial[mat]);
#endif
            }
#ifdef REC2_HW
            BrMaterialAdd(gMaterial[mat]);
#endif
        }
    }

    C2_HOOK_BUG_ON(sizeof(tSkid) != 28);

    for (skid = 0; skid < (int)REC2_ASIZE(gSkids); skid++) {
        gSkids[skid].actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
        BrActorAdd(gOther_selfs[3], gSkids[skid].actor);
        gSkids[skid].actor->render_style = BR_RSTYLE_NONE;
        square = BrModelAllocate(NULL, 4, 2);
        BrVector3Set(&square->vertices[0].p, -0.5f, 0.0f, -0.5f);
        BrVector3Set(&square->vertices[1].p, -0.5f, 0.0f, 0.5f);
        BrVector3Set(&square->vertices[2].p, 0.5f, 0.0f, 0.5f);
        BrVector3Set(&square->vertices[3].p, 0.5f, 0.0f, -0.5f);
        BrVector2Set(&square->vertices[0].map, 0.0f, 0.0f);
        BrVector2Set(&square->vertices[1].map, 0.0f, 1.0f);
        BrVector2Set(&square->vertices[2].map, 1.0f, 1.0f);
        BrVector2Set(&square->vertices[3].map, 1.0f, 0.0f);
        square->faces[0].vertices[0] = 0;
        square->faces[0].vertices[1] = 1;
        square->faces[0].vertices[2] = 2;
        square->faces[0].smoothing = 1;
        square->faces[1].vertices[0] = 0;
        square->faces[1].vertices[1] = 2;
        square->faces[1].vertices[2] = 3;
        square->faces[1].smoothing = 1;
        square->flags |= BR_MODF_KEEP_ORIGINAL;
        BrModelAdd(square);
        gSkids[skid].actor->model = square;
    }
}

// FUNCTION: CARMA2_HW 0x004e9ee0
// FUNCTION: CARMA2_SW 0x004e5c80
// FUNCTION: CARMA2_CHEAT 0x004efb80
void C2_HOOK_FASTCALL HideSkid(int pSkid_num) {

    gSkids[pSkid_num].actor->render_style = BR_RSTYLE_NONE;
}

// FUNCTION: CARMA2_HW 0x004e9f00
// FUNCTION: CARMA2_SW 0x004e5ca0
// FUNCTION: CARMA2_CHEAT 0x004efba0
void C2_HOOK_FASTCALL HideSkids(void) {
    int skid;

    for (skid = 0; skid < (int)REC2_ASIZE(gSkids); skid++) {
        HideSkid(skid);
    }
}

// SkidLen

// UglyWidthChange

// GenericSkidSection

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x004e9f20
// STUB: CARMA2_SW 0x004e5cc0
int C2_HOOK_FASTCALL SkidSection(tS16* pSkid_id, br_vector3* pSkid_start, br_vector3* pSkid_end, br_material* pMaterial, br_vector3* pPos, br_vector3* pNorm, br_vector3* pPrev_pos, br_vector3* pPrev_norm, br_scalar pTexture_start, br_scalar pTexture_step) {

    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004ea490
// FUNCTION: CARMA2_SW 0x004e6230
// FUNCTION: CARMA2_CHEAT 0x004f0130
void C2_HOOK_FASTCALL SkidMark(tCar_spec* pCar_spec, int pWheel_num) {
    br_material* material;
    int skid_mask;
    br_vector3 disp;
    br_scalar dist;
    int on_ground;

    on_ground = pCar_spec->oldd[pWheel_num] < pCar_spec->susp_height[pWheel_num >> 1];
    material = gCurrent_race.material_modifiers[pCar_spec->material_index[pWheel_num]].skid_mark_material;
    if (pCar_spec->oil_remaining[pWheel_num] != 0.0f && on_ground) {
        pCar_spec->new_skidding |= 1 << pWheel_num;
        if (pCar_spec->field_0x16fc[pWheel_num] != NULL) {
            material = pCar_spec->field_0x16fc[pWheel_num];
        } else {
            material = gMaterial[0];
        }
    }
    if (material == NULL) {
        pCar_spec->old_skidding &= ~(1 << pWheel_num);
        return;
    }
    skid_mask = 1 << pWheel_num;
    if (!(pCar_spec->new_skidding & skid_mask) && !(pCar_spec->old_skidding & skid_mask)) {
        return;
    }
    if (pCar_spec->new_skidding & skid_mask) {
        if (skid_mask & pCar_spec->old_skidding) {
            BrVector3Sub(&disp, &pCar_spec->special_start[pWheel_num], &pCar_spec->prev_skid_pos[pWheel_num]);
            dist = BrVector3Length(&disp);
            if (dist < 0.05f) {
                return;
            }
            if (SkidSection(&pCar_spec->old_skid[pWheel_num],
                    &pCar_spec->field_0x160c[pWheel_num],
                    &pCar_spec->field_0x163c[pWheel_num],
                    material,
                    &pCar_spec->special_start[pWheel_num],
                    &pCar_spec->nor[pWheel_num],
                    &pCar_spec->prev_skid_pos[pWheel_num],
                    &pCar_spec->prev_nor[pWheel_num],
                    pCar_spec->total_length[pWheel_num],
                    0.05f)) {
                pCar_spec->old_skidding &= ~skid_mask;
            }
            pCar_spec->total_length[pWheel_num] += dist;
            pCar_spec->oil_remaining[pWheel_num] -= dist;
            if (pCar_spec->oil_remaining[pWheel_num] < 0.0f) {
                pCar_spec->oil_remaining[pWheel_num] = 0.0f;
            }
        } else {
            pCar_spec->old_skidding |= skid_mask;
            pCar_spec->total_length[pWheel_num] = 0.0f;
            pCar_spec->old_skid[pWheel_num] = -1;
        }
    } else {
        pCar_spec->old_skidding &= ~skid_mask;
    }
    pCar_spec->prev_skid_pos[pWheel_num] = pCar_spec->special_start[pWheel_num];
    pCar_spec->prev_nor[pWheel_num] = pCar_spec->nor[pWheel_num];
}

// FUNCTION: CARMA2_HW 0x004ea700
// FUNCTION: CARMA2_SW 0x004e64a0
// FUNCTION: CARMA2_CHEAT 0x004f03a0
void C2_HOOK_FASTCALL InitCarSkidStuff(tCar_spec* pCar) {
    int wheel;

    pCar->old_skidding = 0;
    for (wheel = 0; wheel < (int)REC2_ASIZE(pCar->oil_remaining); wheel++) {
        pCar->oil_remaining[wheel] = 0.0f;
    }
}

// FUNCTION: CARMA2_HW 0x004ea720
// FUNCTION: CARMA2_SW 0x004e64c0
// FUNCTION: CARMA2_CHEAT 0x004f03c0
void C2_HOOK_FASTCALL SkidsPerFrame(void) {
    int skid;

    for (skid = 0; skid < (int)REC2_ASIZE(gSkids); skid++) {
        if (gSkids[skid].actor->render_style != BR_RSTYLE_NONE) {
            gSkids[skid].actor->t.t.translate.t = gSkids[skid].pos;
        }
    }
}

