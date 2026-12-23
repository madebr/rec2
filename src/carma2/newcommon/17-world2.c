/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "17-world2.h"

#include "37-brucetrk.h"
#include "41-utility.h"
#include "42-input.h"
#include "globvars.h"
#include "rec2_macros.h"

#include "c2_string.h"

// GLOBAL: CARMA2_HW 0x00591374
// GLOBAL: CARMA2_SW 0x0058c354
// GLOBAL: CARMA2_CHEAT 0x00597ccc
tCar_texturing_level gCar_texturing_level = eCTL_full;

// GLOBAL: CARMA2_HW 0x0059136c
// GLOBAL: CARMA2_SW 0x0058c34c
// GLOBAL: CARMA2_CHEAT 0x00597cc4
tRoad_texturing_level gRoad_texturing_level = eRTL_full;

// GLOBAL: CARMA2_HW 0x00591370
// GLOBAL: CARMA2_SW 0x0058c350
// GLOBAL: CARMA2_CHEAT 0x00597cc8
tWall_texturing_level gWall_texturing_level = eWTL_full;

// GLOBAL: CARMA2_HW 0x006793a8
// GLOBAL: CARMA2_SW 0x00673b18
// GLOBAL: CARMA2_CHEAT 0x00680c58
tU32 gWild_start;

// GLOBAL: CARMA2_HW 0x006793ac
// GLOBAL: CARMA2_SW 0x00673b1c
// GLOBAL: CARMA2_CHEAT 0x00680c5c
tU32 gQuite_wild_start;

// GLOBAL: CARMA2_HW 0x006793b0
// GLOBAL: CARMA2_SW 0x00673b20
// GLOBAL: CARMA2_CHEAT 0x00680c60
tU32 gQuite_wild_end;

// GLOBAL: CARMA2_HW 0x006793b4
// GLOBAL: CARMA2_SW 0x00673b24
// GLOBAL: CARMA2_CHEAT 0x00680c64
tU32 gOn_me_wheels_start;

// GLOBAL: CARMA2_HW 0x006793b8
// GLOBAL: CARMA2_SW 0x00673b28
// GLOBAL: CARMA2_CHEAT 0x00680c68
tU32 gWoz_upside_down_at_all;

// GLOBAL: CARMA2_HW 0x006793d8
// GLOBAL: CARMA2_SW 0x00673b48
// GLOBAL: CARMA2_CHEAT 0x00680c88
int gCar_simplification_level;

// GLOBAL: CARMA2_HW 0x00591368
// GLOBAL: CARMA2_SW 0x0058c348
// GLOBAL: CARMA2_CHEAT 0x00597cc0
int gRendering_accessories = 1;

// GLOBAL: CARMA2_HW 0x006a22c0
// GLOBAL: CARMA2_SW 0x0069c318
// GLOBAL: CARMA2_CHEAT 0x006a9e38
int gCount_extra_renders;

// GLOBAL: CARMA2_HW 0x006a22c8
// GLOBAL: CARMA2_SW 0x0069c320
// GLOBAL: CARMA2_CHEAT 0x006a9e40
tExtra_render gExtra_renders[6];

// GLOBAL: CARMA2_HW 0x00704e40
// GLOBAL: CARMA2_SW 0x006fbb20
// GLOBAL: CARMA2_CHEAT 0x0070c4e0
int gMirror_on__graphics;

// GLOBAL: CARMA2_HW 0x0065cf30
// GLOBAL: CARMA2_SW 0x00657848
// GLOBAL: CARMA2_CHEAT 0x00664528
br_colour gRGB_colours[9] = {
    0x000000,   0xffffff,   0xff0000,   0x00ff00,
    0x0000ff,   0xffff00,   0x00ffff,   0xff00ff,
    0xd04702,
};

// GLOBAL: CARMA2_HW 0x0074a620
// GLOBAL: CARMA2_SW 0x007410e0
// GLOBAL: CARMA2_CHEAT 0x00751cc0
br_colour gColours[9];

// FUNCTION: CARMA2_HW 0x004e5cb0
// FUNCTION: CARMA2_SW 0x004e1cd0
// FUNCTION: CARMA2_CHEAT 0x004eb9c0
void C2_HOOK_FASTCALL InitialiseExtraRenders(void) {

    gCount_extra_renders = 0;
}

// FUNCTION: CARMA2_HW 0x004e5cc0
// FUNCTION: CARMA2_SW 0x004e1ce0
// FUNCTION: CARMA2_CHEAT 0x004eb9d0
void C2_HOOK_FASTCALL AddExtraRender(br_actor* pActor, br_material* pMaterial) {

    gExtra_renders[gCount_extra_renders].actor = pActor;
    gExtra_renders[gCount_extra_renders].material = pMaterial;
    gCount_extra_renders += 1;
}

// FUNCTION: CARMA2_HW 0x004e5ce0
// FUNCTION: CARMA2_SW 0x004e1d00
// FUNCTION: CARMA2_CHEAT 0x004eb9f0
int C2_HOOK_FASTCALL PointOutOfSight(const br_vector3* pPoint, br_scalar pMax_distance) {
    br_vector3 distance_vector;
    int i;

#define CAMERA_MAX_DISTANCE(A) ((pMax_distance != 0.f) ? pMax_distance : REC2_SQR(((br_camera*)(A)->type_data)->yon_z))

    if (gMirror_on__graphics) {
        BrVector3Sub(&distance_vector, pPoint, (br_vector3*)gRearview_camera_to_world.m[3]);
        if (BrVector3LengthSquared(&distance_vector) < CAMERA_MAX_DISTANCE(gRearview_camera)
                && BrVector3Dot(&distance_vector, (br_vector3*)gRearview_camera_to_world.m[2]) < 0.f) {

            return 0;
        }
    }

    for (i = 0; i < gCount_extra_renders; i++) {
        br_actor* a = gExtra_renders[i].actor;

        BrVector3Sub(&distance_vector, pPoint, &a->t.t.translate.t);
        if (BrVector3LengthSquared(&distance_vector) < CAMERA_MAX_DISTANCE(a)) {

            return 0;
        }
    }

    BrVector3Sub(&distance_vector, pPoint, (br_vector3*)gCamera_to_world.m[3]);
    if (BrVector3LengthSquared(&distance_vector) >= CAMERA_MAX_DISTANCE(gCamera)) {
        return 1;
    }
    if (BrVector3Dot(&distance_vector, (br_vector3*)gCamera_to_world.m[2]) >= 0.f) {

        return 1;
    }
#undef CAMERA_MAX_DISTANCE
    return 0;
}

// FUNCTION: CARMA2_HW 0x004e5ef0
// FUNCTION: CARMA2_SW 0x004e1f10
// FUNCTION: CARMA2_CHEAT 0x004ebc00
void C2_HOOK_FASTCALL CancelificateClipulatingPlaneyThings(void) {

    // empty
}

// FUNCTION: CARMA2_HW 0x004e5f00
// FUNCTION: CARMA2_SW 0x004e1f20
// FUNCTION: CARMA2_CHEAT 0x004ebc10
void C2_HOOK_FASTCALL FixificateClipulatingPlaneyThings(void) {

    // empty
}

// FUNCTION: CARMA2_HW 0x004472c0
// FUNCTION: CARMA2_SW 0x004476e0
// FUNCTION: CARMA2_CHEAT 0x004477e0
void C2_HOOK_FASTCALL ProcessModelFaceMaterials(br_model* pModel, tPMFMCB* pCallback) {
    tU16 f;
    br_material* possible_mat;
    br_material* new_mat = NULL;

    for (f = 0; f < pModel->nfaces; f++) {

        if (pModel->faces[f].material == NULL) {
            continue;
        }
        possible_mat = pCallback(pModel, f);
        if (possible_mat == NULL) {
            continue;
        }
        pModel->faces[f].material = possible_mat;
        new_mat = possible_mat;
    }
    if (new_mat != NULL) {
        BrModelUpdate(pModel, BR_MODU_ALL);
    }
}

// FUNCTION: CARMA2_HW 0x00448fd0
// FUNCTION: CARMA2_SW 0x004493f0
// FUNCTION: CARMA2_CHEAT 0x004494e0
void C2_HOOK_FASTCALL ProcessModelFaceMaterials2(br_model* pModel, material_cbfn* pCallback) {
    tU16 i;
    tU16 j;

    if (pModel->faces == NULL && pModel->prepared != NULL) {
        for (i = 0; i < pModel->prepared->ngroups; i++) {

            /* FIXME: can this inner loop be removed? */
            for (j = 0; j < pModel->prepared->groups[i].nfaces; j++) {
                if (*pModel->prepared->groups[i].face_colours.materials != NULL) {
                    pCallback(*pModel->prepared->groups[i].face_colours.materials);
                }
            }
        }
    } else if (pModel->faces != NULL) {
        for (i = 0; i < pModel->nfaces; i++) {
            if (pModel->faces[i].material != NULL) {
                pCallback(pModel->faces[i].material);
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x00448850
// FUNCTION: CARMA2_SW 0x00448c70
// FUNCTION: CARMA2_CHEAT 0x00448d60
intptr_t C2_HOOK_CDECL ProcessFaceMaterials(br_actor* pActor, void* pData) {

    if (pActor->identifier != NULL && pActor->identifier[0] == '&') {
        return 0;
    }
    if (pActor->type == BR_ACTOR_MODEL && pActor->model != NULL) {
        ProcessModelFaceMaterials(pActor->model, (tPMFMCB*)pData);
    }
    return BrActorEnum(pActor, ProcessFaceMaterials, pData);
}

// FUNCTION: CARMA2_HW 0x004475c0
// FUNCTION: CARMA2_SW 0x004479e0
// FUNCTION: CARMA2_CHEAT 0x00447ae0
int C2_HOOK_FASTCALL DRPixelmapHasZeros(br_pixelmap* pm) {
    int x;
    int y;
    tU8* row_ptr;
    tU8* pp;

    if (pm->flags & BR_PMF_NO_ACCESS) {
        return 1;
    }
    row_ptr = (tU8*)pm->pixels + pm->base_x + pm->base_y * pm->row_bytes;
    for (y = 0; y < pm->height; y++) {
        pp = row_ptr;
        for (x = 0; x < pm->width; x++, pp++) {
            if (*pp == '\0') {
                return 1;
            }
        }
        row_ptr += pm->row_bytes;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004479c0
// FUNCTION: CARMA2_SW 0x00447de0
// FUNCTION: CARMA2_CHEAT 0x00447ee0
int C2_HOOK_FASTCALL StorageContainsPixelmap(tBrender_storage* pStorage, br_pixelmap* pMap) {
    int i;

    for (i = 0; i < pStorage->pixelmaps_count; i++) {

        if (pStorage->pixelmaps[i] == pMap) {
            break;
        }
    }
    return i != pStorage->pixelmaps_count;
}

// FUNCTION: CARMA2_HW 0x004479f0
// FUNCTION: CARMA2_SW 0x00447e10
// FUNCTION: CARMA2_CHEAT 0x00447f10
void C2_HOOK_FASTCALL HideStoredOpaqueTextures(tBrender_storage* pStorage) {
    int i;

    for (i = 0; i < pStorage->materials_count; i++) {
        br_pixelmap* colour_map;

        colour_map = pStorage->materials[i]->colour_map;

        if (colour_map != NULL && StorageContainsPixelmap(pStorage, colour_map) && !DRPixelmapHasZeros(colour_map)) {
            pStorage->materialProps[i] = colour_map;
            pStorage->materials[i]->colour_map = NULL;
            pStorage->materials[i]->flags &= ~BR_MATF_PRELIT;
            BrMaterialUpdate(pStorage->materials[i], BR_MATU_ALL);
        }
    }
}

// FUNCTION: CARMA2_HW 0x00447b00
// FUNCTION: CARMA2_SW 0x00447f20
// FUNCTION: CARMA2_CHEAT 0x00448020
void C2_HOOK_FASTCALL RevealStoredTransparentTextures(tBrender_storage* pStorage) {
    int i;

    for (i = 0; i < pStorage->materials_count; i++) {

        if (pStorage->materialProps[i] != NULL && DRPixelmapHasZeros(pStorage->materialProps[i])) {
            pStorage->materials[i]->colour_map = pStorage->materialProps[i];
            pStorage->materialProps[i] = NULL;
            pStorage->materials[i]->flags |= BR_MATF_PRELIT;
            BrMaterialUpdate(pStorage->materials[i], BR_MATU_ALL);
        }
    }
}

// FUNCTION: CARMA2_HW 0x00447be0
// FUNCTION: CARMA2_SW 0x00448000
// FUNCTION: CARMA2_CHEAT 0x00448100
void C2_HOOK_FASTCALL HideStoredTextures(tBrender_storage* pStorage) {
    int i;

    for (i = 0; i < pStorage->materials_count; i++) {

        if (pStorage->materials[i]->colour_map != NULL && StorageContainsPixelmap(pStorage, pStorage->materials[i]->colour_map)) {
            pStorage->materialProps[i] = pStorage->materials[i]->colour_map;
            pStorage->materials[i]->colour_map = NULL;
            pStorage->materials[i]->flags &= ~BR_MATF_PRELIT;
            BrMaterialUpdate(pStorage->materials[i], BR_MATU_ALL);
        }
    }
}

void C2_HOOK_FASTCALL RevealStoredTextures(tBrender_storage* pStorage) {
    int i;
    br_pixelmap* colour_map;

    for (i = 0; i < pStorage->materials_count; i++) {

        colour_map = pStorage->materialProps[i];

        if (colour_map != NULL) {
            pStorage->materials[i]->colour_map = colour_map;
            pStorage->materialProps[i] = NULL;
            pStorage->materials[i]->flags |= BR_MATF_PRELIT;
            BrMaterialUpdate(pStorage->materials[i], BR_MATU_ALL);
        }
    }
}

// FUNCTION: CARMA2_HW 0x00447350
// FUNCTION: CARMA2_SW 0x00447770
// FUNCTION: CARMA2_CHEAT 0x00447870
void C2_HOOK_FASTCALL SetCarStorageTexturingLevel(tBrender_storage* pStorage, tCar_texturing_level pNew, tCar_texturing_level pOld) {

    switch (pNew) {
    case eCTL_full:
        RevealStoredTextures(pStorage);
        break;
    case eCTL_none:
        HideStoredTextures(pStorage);
        break;
    case eCTL_transparent:
        switch (pOld) {
        case eCTL_full:
            HideStoredOpaqueTextures(pStorage);
            break;
        case eCTL_none:
            RevealStoredTransparentTextures(pStorage);
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }
}

// FUNCTION: CARMA2_HW 0x00447640
// FUNCTION: CARMA2_SW 0x00447a60
// FUNCTION: CARMA2_CHEAT 0x00447b60
tCar_texturing_level C2_HOOK_FASTCALL GetCarTexturingLevel(void) {

    return gCar_texturing_level;
}

// FUNCTION: CARMA2_HW 0x00447650
// FUNCTION: CARMA2_SW 0x00447a70
// FUNCTION: CARMA2_CHEAT 0x00447b70
void C2_HOOK_FASTCALL SetCarTexturingLevel(tCar_texturing_level pLevel) {

    if (gCar_texturing_level != pLevel) {
        if (gOur_car_storage_space.models_count != 0) {
            SetCarStorageTexturingLevel(&gOur_car_storage_space, pLevel, gCar_texturing_level);
        }
        if (gTheir_cars_storage_space.models_count != 0) {
            SetCarStorageTexturingLevel(&gTheir_cars_storage_space, pLevel, gCar_texturing_level);
        }
        if (gNet_cars_storage_space.models_count != 0) {
            // FIXME: wrong BRender storage?
            SetCarStorageTexturingLevel(&gTheir_cars_storage_space, pLevel, gCar_texturing_level);
        }
    }
    gCar_texturing_level = pLevel;
}

// FUNCTION: CARMA2_HW 0x00448ce0
// FUNCTION: CARMA2_SW 0x00449100
// FUNCTION: CARMA2_CHEAT 0x004491f0
int C2_HOOK_FASTCALL HasThisSuffix(const char* pIdent, const char* pSuffix) {
    size_t len_ident;
    size_t len_suffix;

    len_ident = strlen(pIdent);
    len_suffix = strlen(pSuffix);
    if (pIdent == NULL) {
        return 0;
    }
    if (len_ident < len_suffix) {
        return 0;
    }
    return strcmp(pIdent + len_ident - len_suffix, pSuffix) == 0;
}

// FUNCTION: CARMA2_HW 0x00448d70
// FUNCTION: CARMA2_SW 0x00449190
// FUNCTION: CARMA2_CHEAT 0x00449280
br_material* C2_HOOK_FASTCALL UnsuffixedMaterial(const char* pOld_ident, const char* pSuffix) {
    br_material* result;
    int unsuffixed_len;
    char* new_id;

    unsuffixed_len = strlen(pOld_ident) - strlen(pSuffix);
    new_id = BrMemAllocate(unsuffixed_len + 1, kMem_new_mat_id);
    sprintf(new_id, "%.*s", unsuffixed_len, pOld_ident);
    result = BrMaterialFind(new_id);
    BrMemFree(new_id);
    return result;
}

// FUNCTION: CARMA2_HW 0x00447c60
// FUNCTION: CARMA2_SW 0x00448080
// FUNCTION: CARMA2_CHEAT 0x00448180
br_material* C2_HOOK_FASTCALL RoadUntexToPersp(br_model* pModel, tU16 pFace) {
    br_material* old_mat;
    br_material* new_mat;

    old_mat = pModel->faces[pFace].material;
    if (HasThisSuffix(old_mat->identifier, ".road")) {
        new_mat = UnsuffixedMaterial(old_mat->identifier, ".road");
    } else {
        new_mat = NULL;
    }
    return new_mat;
}

inline br_material* C2_HOOK_FASTCALL SuffixedMaterial(br_material* pOld, const char* pSuffix) {
    br_material* new_mat;
    char* new_id;

    new_id = BrMemAllocate(strlen(pOld->identifier) + strlen(pSuffix) + 1, kMem_new_mat_id);
    sprintf(new_id, "%s%s", pOld->identifier, pSuffix);
    new_mat = BrMaterialFind(new_id);
    if (new_mat != NULL) {
        BrMemFree(new_id);
    } else {
        new_mat = BrMaterialAllocate(NULL);
        MaterialCopy(new_mat, pOld);
        new_mat->identifier = new_id;
        BrMaterialAdd(new_mat);
    }
    return new_mat;
}

// FUNCTION: CARMA2_HW 0x00447d50
// FUNCTION: CARMA2_SW 0x00448170
// FUNCTION: CARMA2_CHEAT 0x00448270
br_material* C2_HOOK_FASTCALL WallLinearToUntex(br_model* pModel, tU16 pFace) {
    br_material* old_mat;
    br_material* new_mat;

    old_mat = pModel->faces[pFace].material;
    if (HasThisSuffix(old_mat->identifier, ".pwall")) {
        if (old_mat->colour_map != NULL) {
            old_mat->colour_map = NULL;
            BrMaterialUpdate(old_mat, BR_MATU_ALL);
        }
        return old_mat;
    } else if (!FaceIsRoad(pModel, pFace) && old_mat->identifier != NULL && old_mat->colour_map != NULL) {
        new_mat = SuffixedMaterial(old_mat, ".lwall");
        if (new_mat->colour_map != NULL) {
            new_mat->colour_map = NULL;
            BrMaterialUpdate(new_mat, BR_MATU_ALL);
        }
        return new_mat;
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x00447ef0
// FUNCTION: CARMA2_SW 0x00448310
// FUNCTION: CARMA2_CHEAT 0x00448400
int C2_HOOK_FASTCALL FaceIsRoad(br_model* pModel, tU16 pFace) {
    br_vector3 v0;
    br_vector3 v1;
    br_vector3 cross;

    BrVector3Sub(&v0, &pModel->vertices[pModel->faces[pFace].vertices[0]].p, &pModel->vertices[pModel->faces[pFace].vertices[1]].p);
    BrVector3Sub(&v1, &pModel->vertices[pModel->faces[pFace].vertices[1]].p, &pModel->vertices[pModel->faces[pFace].vertices[2]].p);
    BrVector3Cross(&cross, &v0, &v1);
    return 0.7f * cross.v[1] > sqrt(cross.v[0] * cross.v[0] + cross.v[2] * cross.v[2]);
}

// FUNCTION: CARMA2_HW 0x00448000
// FUNCTION: CARMA2_SW 0x00448420
// FUNCTION: CARMA2_CHEAT 0x00448510
br_material* C2_HOOK_FASTCALL WallUntexToLinear(br_model* pModel, tU16 pFace) {
    br_material* old_mat;
    br_material* new_mat;

    old_mat = pModel->faces[pFace].material;
    if (HasThisSuffix(old_mat->identifier, ".lwall")) {
        new_mat = UnsuffixedMaterial(old_mat->identifier, ".lwall");
    } else if (HasThisSuffix(old_mat->identifier, ".pwall")) {
        new_mat = UnsuffixedMaterial(old_mat->identifier, ".pwall");
        old_mat->colour_map = new_mat->colour_map;
        old_mat->flags &= ~BR_MATF_PERSPECTIVE;
        BrMaterialUpdate(old_mat, BR_MATU_ALL);
        new_mat = NULL;
    } else {
        new_mat = NULL;
    }
    return new_mat;
}

// FUNCTION: CARMA2_HW 0x004481d0
// FUNCTION: CARMA2_SW 0x004485f0
// FUNCTION: CARMA2_CHEAT 0x004486e0
br_material* C2_HOOK_FASTCALL WallUntexToPersp(br_model* pModel, tU16 pFace) {
    br_material* old_mat;
    br_material* new_mat;

    old_mat = pModel->faces[pFace].material;
    if (HasThisSuffix(old_mat->identifier, ".lwall")) {
        new_mat = UnsuffixedMaterial(old_mat->identifier, ".lwall");
    } else if (HasThisSuffix(old_mat->identifier, ".pwall")) {
        new_mat = UnsuffixedMaterial(old_mat->identifier, ".pwall");
    } else {
        new_mat = NULL;
    }
    return new_mat;
}

// FUNCTION: CARMA2_HW 0x00448390
// FUNCTION: CARMA2_SW 0x004487b0
// FUNCTION: CARMA2_CHEAT 0x004488a0
br_material* C2_HOOK_FASTCALL WallLinearToPersp(br_model* pModel, tU16 pFace) {
    br_material* old_mat;
    br_material* new_mat;

    old_mat = pModel->faces[pFace].material;
    if (HasThisSuffix(old_mat->identifier, ".pwall")) {
        new_mat = UnsuffixedMaterial(old_mat->identifier, ".pwall");
    } else {
        new_mat = NULL;
    }
    return new_mat;
}

// FUNCTION: CARMA2_HW 0x00448480
// FUNCTION: CARMA2_SW 0x004488a0
// FUNCTION: CARMA2_CHEAT 0x00448990
br_material* C2_HOOK_FASTCALL RoadPerspToUntex(br_model* pModel, tU16 pFace) {
    br_material* old_mat;
    br_material* new_mat;

    old_mat = pModel->faces[pFace].material;
    if (old_mat->colour_map != NULL && FaceIsRoad(pModel, pFace)) {
        new_mat = SuffixedMaterial(old_mat, ".road");
        if (new_mat->colour_map != NULL) {
            new_mat->colour_map = NULL;
            BrMaterialUpdate(new_mat, BR_MATU_ALL);
        }
        return new_mat;
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x00448560
// FUNCTION: CARMA2_SW 0x00448980
// FUNCTION: CARMA2_CHEAT 0x00448a70
br_material* C2_HOOK_FASTCALL WallPerspToLinear(br_model* pModel, tU16 pFace) {
    br_material* old_mat;
    br_material* new_mat;

    old_mat = pModel->faces[pFace].material;
    if (old_mat->colour_map != NULL && (old_mat->flags & BR_MATF_PERSPECTIVE) && !FaceIsRoad(pModel, pFace)) {
        new_mat = SuffixedMaterial(old_mat, ".pwall");
        if (new_mat->flags & BR_MATF_PERSPECTIVE) {
            new_mat->flags &= ~BR_MATF_PERSPECTIVE;
            BrMaterialUpdate(new_mat, BR_MATU_ALL);
        }
        return new_mat;
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x00448650
// FUNCTION: CARMA2_SW 0x00448a70
// FUNCTION: CARMA2_CHEAT 0x00448b60
br_material* C2_HOOK_FASTCALL WallPerspToUntex(br_model* pModel, tU16 pFace) {
    br_material* old_mat;
    br_material* new_mat;

    old_mat = pModel->faces[pFace].material;
    if (old_mat->colour_map != NULL && !FaceIsRoad(pModel, pFace)) {
        if (old_mat->flags & BR_MATF_PERSPECTIVE) {
            new_mat = SuffixedMaterial(old_mat, ".pwall");
        } else {
            new_mat = SuffixedMaterial(old_mat, ".lwall");
        }
        if (new_mat->colour_map != NULL) {
            new_mat->colour_map = NULL;
            BrMaterialUpdate(new_mat, BR_MATU_ALL);
        }
        return new_mat;
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x00448770
// FUNCTION: CARMA2_SW 0x00448b90
// FUNCTION: CARMA2_CHEAT 0x00448c80
tRoad_texturing_level C2_HOOK_FASTCALL GetRoadTexturingLevel(void) {

    return gRoad_texturing_level;
}

// FUNCTION: CARMA2_HW 0x00448780
// FUNCTION: CARMA2_SW 0x00448ba0
// FUNCTION: CARMA2_CHEAT 0x00448c90
void C2_HOOK_FASTCALL SetRoadTexturingLevel(tRoad_texturing_level pLevel) {

    gRoad_texturing_level = pLevel;
}

// FUNCTION: CARMA2_HW 0x004488f0
// FUNCTION: CARMA2_SW 0x00448d10
// FUNCTION: CARMA2_CHEAT 0x00448e00
tWall_texturing_level C2_HOOK_FASTCALL GetWallTexturingLevel(void) {

    return gWall_texturing_level;
}

// FUNCTION: CARMA2_HW 0x00448900
// FUNCTION: CARMA2_SW 0x00448d20
// FUNCTION: CARMA2_CHEAT 0x00448e10
void C2_HOOK_FASTCALL SetWallTexturingLevel(tWall_texturing_level pLevel) {

    gWall_texturing_level = pLevel;
}

// FUNCTION: CARMA2_HW 0x00448910
// FUNCTION: CARMA2_SW 0x00448d30
// FUNCTION: CARMA2_CHEAT 0x00448e20
void C2_HOOK_FASTCALL ReallySetWallTexturingLevel(tWall_texturing_level pLevel) {
    // GLOBAL: CARMA2_HW 0x00591378
    // GLOBAL: CARMA2_SW 0x0058c358
    // GLOBAL: CARMA2_CHEAT 0x00597cd0
    static tPMFMCB* tweaker[3][3] = {
        { NULL, WallUntexToLinear, WallUntexToPersp },
        { WallLinearToUntex, NULL, WallLinearToPersp },
        { WallPerspToUntex, WallPerspToLinear, NULL },
    };

    if (gWall_texturing_level != pLevel) {
        ProcessFaceMaterials(gProgram_state.track_spec.the_actor, tweaker[gWall_texturing_level][pLevel]);
    }
}

// FUNCTION: CARMA2_HW 0x00448dd0
// FUNCTION: CARMA2_SW 0x004491f0
// FUNCTION: CARMA2_CHEAT 0x004492e0
br_material* C2_HOOK_FASTCALL DisposeSuffixedMaterials(br_model* pModel, tU16 pFace) {
    size_t max_suffix_len;
    br_material* mat;
    br_material* victim;
    // GLOBAL: CARMA2_HW 0x005913a0
    // GLOBAL: CARMA2_SW 0x0058c380
    // GLOBAL: CARMA2_CHEAT 0x00597cf8
    static const char* suffixes[3] = {
        ".road",
        ".pwall",
        ".lwall",
    };
    int s;
    char* id;

    mat = pModel->faces[pFace].material;
    if (mat->identifier != NULL) {
        max_suffix_len = 0;
        for (s = 0; s < REC2_ASIZE(suffixes); s++) {
            if (max_suffix_len < strlen(suffixes[s])) {
                max_suffix_len = strlen(suffixes[s]);
            }
        }
        id = BrMemAllocate(strlen(mat->identifier) + max_suffix_len + 1, kMem_new_mat_id);
        for (s = 0; s < REC2_ASIZE(suffixes); s++) {
            sprintf(id, "%s%s", mat->identifier, suffixes[s]);
            victim = BrMaterialFind(id);
            if (victim != NULL) {
                BrMaterialRemove(victim);
                BrMaterialFree(victim);
            }
        }
#ifdef REC2_FIX_BUGS
        BrMemFree(id);
#endif
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x004489d0
// FUNCTION: CARMA2_SW 0x00448df0
// FUNCTION: CARMA2_CHEAT 0x00448ee0
void C2_HOOK_FASTCALL DisposeTexturingMaterials(void) {

    if (gWall_texturing_level == eWTL_linear) {
        ProcessFaceMaterials(gProgram_state.track_spec.the_actor, (void*)WallLinearToPersp);
    } else if (gWall_texturing_level == eWTL_none) {
        ProcessFaceMaterials(gProgram_state.track_spec.the_actor, (void*)WallUntexToPersp);
    }
    if (gRoad_texturing_level == eRTL_none) {
        ProcessFaceMaterials(gProgram_state.track_spec.the_actor, (void*)RoadUntexToPersp);
    }
    if (gWall_texturing_level != eWTL_full || gRoad_texturing_level != eRTL_full) {
        ProcessFaceMaterials(gProgram_state.track_spec.the_actor, (void*)DisposeSuffixedMaterials);
    }
}

// FUNCTION: CARMA2_HW 0x00448ea0
// FUNCTION: CARMA2_SW 0x004492c0
// FUNCTION: CARMA2_CHEAT 0x004493b0
intptr_t C2_HOOK_CDECL SetAccessoryRenderingCB(br_actor* pActor, void* pFlag) {

    if (pActor->identifier != NULL && pActor->identifier[0] == '&') {
        pActor->render_style = *(br_uint_8*)pFlag;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00448ec0
// FUNCTION: CARMA2_SW 0x004492e0
// FUNCTION: CARMA2_CHEAT 0x004493d0
void C2_HOOK_FASTCALL SetAccessoryRendering(int pOn) {
    int style;

    if (gTrack_actor != NULL)  {
        if (pOn) {
            style = BR_RSTYLE_FACES;
        } else {
            style = BR_RSTYLE_NONE;
        }
        DRActorEnumRecurse(gTrack_actor, SetAccessoryRenderingCB, &style);
    }
    gRendering_accessories = pOn;
}

// FUNCTION: CARMA2_HW 0x00448f00
// FUNCTION: CARMA2_SW 0x00449320
// FUNCTION: CARMA2_CHEAT 0x00449410
int C2_HOOK_FASTCALL GetAccessoryRendering(void) {

    return gRendering_accessories;
}

// FUNCTION: CARMA2_HW 0x00448f10
// FUNCTION: CARMA2_SW 0x00449330
// FUNCTION: CARMA2_CHEAT 0x00449420
void C2_HOOK_FASTCALL SetCarSimplificationLevel(int pLevel) {

    gCar_simplification_level = pLevel;
}

// FUNCTION: CARMA2_HW 0x00448f20
// FUNCTION: CARMA2_SW 0x00449340
// FUNCTION: CARMA2_CHEAT 0x00449430
int C2_HOOK_FASTCALL GetCarSimplificationLevel(void) {

    return gCar_simplification_level;
}

// FUNCTION: CARMA2_HW 0x00448f30
// FUNCTION: CARMA2_SW 0x00449350
// FUNCTION: CARMA2_CHEAT 0x00449440
void C2_HOOK_FASTCALL ToggleEdges(void) {
    br_actor* track;

    if (KeyIsDown(0)) {
        gRender_alternative_track_actors = !gRender_alternative_track_actors;
    } else {
        track = gTrack_actor;
        if (track->render_style == BR_RSTYLE_DEFAULT) {
            track->render_style = BR_RSTYLE_FACES;
        }
        DRActorEnumRecurse(track, ToggleEdgesCB, NULL);
    }
}

// FUNCTION: CARMA2_HW 0x00448f70
// FUNCTION: CARMA2_SW 0x00449390
// FUNCTION: CARMA2_CHEAT 0x00449480
intptr_t C2_HOOK_CDECL ToggleEdgesCB(br_actor* pActor, void* pData) {

    if (pActor->render_style == BR_RSTYLE_FACES) {
        pActor->render_style = BR_RSTYLE_EDGES;
    } else if (pActor->render_style == BR_RSTYLE_EDGES) {
        pActor->render_style = BR_RSTYLE_FACES;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00448f90
// FUNCTION: CARMA2_SW 0x004493b0
// FUNCTION: CARMA2_CHEAT 0x004494a0
intptr_t C2_HOOK_CDECL ProcessMaterials(br_actor* pActor, void* pContext) {
    material_cbfn* callback = pContext;

    if (pActor->material != NULL) {
        callback(pActor->material);
    }
    if (pActor->type == BR_ACTOR_MODEL && pActor->model != NULL) {
        ProcessModelFaceMaterials2(pActor->model, callback);
    }
    return BrActorEnum(pActor, ProcessMaterials, callback);
}

// FUNCTION: CARMA2_HW 0x004b4ed0
// FUNCTION: CARMA2_SW 0x004b1040
// FUNCTION: CARMA2_CHEAT 0x004ba7a0
void C2_HOOK_FASTCALL BuildColourTable(br_pixelmap* pPalette) {
    int i;
    int j;
    int nearest_index;
    int red;
    int green;
    int blue;
    float nearest_distance;
    float distance;
    double sum;

    for (i = 0; i < (int)REC2_ASIZE(gRGB_colours); i++) {
        nearest_distance = (float)(3 * REC2_SQR(256));
        red = (gRGB_colours[i] >> 16) & 0xFF;
        green = (gRGB_colours[i] >> 8) & 0xFF;
        blue = gRGB_colours[i] & 0xFF;
        for (j = 0; j < 256; j++) {
            // FIXME: big endian incompatible
            sum = sqr((double)(signed int)(*((br_uint_8*)pPalette->pixels + 4 * j + 2) - red));
#if defined(REC2_HW) && !defined(REC2_CHEAT)
            sum += sqr((double)(signed int)(*((br_uint_8*)pPalette->pixels + 4 * j) - blue));
            sum += sqr((double)(signed int)(*((br_uint_8*)pPalette->pixels + 4 * j + 1) - green));
#else
            sum += sqr((double)(signed int)(*((br_uint_8*)pPalette->pixels + 4 * j + 1) - green));
            sum += sqr((double)(signed int)(*((br_uint_8*)pPalette->pixels + 4 * j) - blue));
#endif
            distance = (float)sum;
            if (distance < nearest_distance) {
                nearest_index = j;
                nearest_distance = distance;
            }
        }
        gColours[i] = nearest_index;
    }
}

