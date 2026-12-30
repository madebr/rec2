/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "51-smash.h"

#include "60-phil.h"
#include "00-car.h"
#include "01-network.h"
#include "07-structur.h"
#include "08-loading1.h"
#include "09-funks.h"
#include "15-displays.h"
#include "16-graphics1.h"
#include "17-world2.h"
#include "20-skidmark.h"
#include "23-piping.h"
#include "27-powerup.h"
#include "28-world3.h"
#include "30-opponent.h"
#include "32-spark.h"
#include "33-depth.h"
#include "34-finteray.h"
#include "37-brucetrk.h"
#include "39-oil.h"
#include "41-utility.h"
#include "49-physics.h"
#include "52-errors.h"
#include "54-runtime.h"
#include "59-camera.h"
#include "61-pedestrn-phys.h"
#include "62-graphics3.h"
#include "69-sound.h"

#include "globvars.h"
#include "globvrpb.h"
#include "platform.h"
#include "rec2_types.h"
#include "rec2_macros.h"

#include "c2_string.h"

#include <stdio.h>

// GLOBAL: CARMA2_HW 0x006a8298
// GLOBAL: CARMA2_SW 0x006a22f8
// GLOBAL: CARMA2_CHEAT 0x006afe10
int gAllow_material_adapt;

// GLOBAL: CARMA2_HW 0x006a3340
// GLOBAL: CARMA2_CHEAT 0x006aaeb8
br_material* gMaterials_to_adapt[200];

// GLOBAL: CARMA2_HW 0x006a3660
// GLOBAL: CARMA2_SW 0x0069d6c0
// GLOBAL: CARMA2_CHEAT 0x006ab1d8
tSmashable_item_spec gUnknown_smashable_006a3660;

// GLOBAL: CARMA2_HW 0x006a3940
// GLOBAL: CARMA2_SW 0x0069d9a0
// GLOBAL: CARMA2_CHEAT 0x006ab4b8
tQueued_net_smash gQueued_net_smashes[50] = { 0 };

// GLOBAL: CARMA2_HW 0x006a4430
// GLOBAL: CARMA2_SW 0x0069e490
// GLOBAL: CARMA2_CHEAT 0x006abfa8
tPowerup_queue_item gPowerup_queue[50] = { 0 };

// GLOBAL: CARMA2_HW 0x006a3330
// GLOBAL: CARMA2_SW 0x0069d390
// GLOBAL: CARMA2_CHEAT 0x006aaea8
int gCapacity_track_smashable_environment_specs;

// GLOBAL: CARMA2_HW 0x006a3334
// GLOBAL: CARMA2_SW 0x0069d394
// GLOBAL: CARMA2_CHEAT 0x006aaeac
int gINT_006a3334;

// GLOBAL: CARMA2_HW 0x006a4688
// GLOBAL: CARMA2_SW 0x0069e6e8
// GLOBAL: CARMA2_CHEAT 0x006ac200
br_vector3 gVector3_006a4688;

// GLOBAL: CARMA2_HW 0x006a52d0
// GLOBAL: CARMA2_SW 0x0069f330
// GLOBAL: CARMA2_CHEAT 0x006ace48
tSmashable_item_spec gPowerup_pickup_smashable;

// GLOBAL: CARMA2_HW 0x006b78a0
// GLOBAL: CARMA2_SW 0x006ae580
// GLOBAL: CARMA2_CHEAT 0x006bef40
br_vector3 gVector3_006b78a0[4] = { { { 0.f } } };

// GLOBAL: CARMA2_HW 0x006b78d0
// GLOBAL: CARMA2_SW 0x006ae5b0
int gINT_006b78d0 = 0;

// GLOBAL: CARMA2_HW 0x006b78e0
// GLOBAL: CARMA2_SW 0x006ae5c0
// GLOBAL: CARMA2_CHEAT 0x006bef80
tSmash_vertex gSmash_glass_fragments[200] = { { 0 } };

// GLOBAL: CARMA2_HW 0x006ba4a0
// GLOBAL: CARMA2_SW 0x006b1180
// GLOBAL: CARMA2_CHEAT 0x006c1b40
tSmashable_item_spec* gSmashable_track_indexable_triggers[100] = { 0 };

// GLOBAL: CARMA2_HW 0x006a3338
// GLOBAL: CARMA2_SW 0x0069d398
// GLOBAL: CARMA2_CHEAT 0x006aaeb0
int gShrapnel_child_count;

// GLOBAL: CARMA2_HW 0x006a5138
// GLOBAL: CARMA2_SW 0x0069f198
// GLOBAL: CARMA2_CHEAT 0x006accb0
tSmashable_item_spec* gTrack_smashable_environment_specs;

// GLOBAL: CARMA2_HW 0x006a5140
// GLOBAL: CARMA2_SW 0x0069f1a0
// GLOBAL: CARMA2_CHEAT 0x006accb8
br_actor* gSmashable_noncar_shrapnel_actors[100];

// GLOBAL: CARMA2_HW 0x006a55b0
// GLOBAL: CARMA2_SW 0x0069f610
// GLOBAL: CARMA2_CHEAT 0x006ad128
int gCount_smashable_noncar_shrapnel_actors;

// GLOBAL: CARMA2_HW 0x006a55b4
// GLOBAL: CARMA2_SW 0x0069f614
// GLOBAL: CARMA2_CHEAT 0x006ad12c
int gCount_track_smashable_environment_specs;

// GLOBAL: CARMA2_HW 0x006a55b8
// GLOBAL: CARMA2_SW 0x0069f618
// GLOBAL: CARMA2_CHEAT 0x006ad130
const char* gSmashable_track_environment_path;

// GLOBAL: CARMA2_HW 0x006a55bc
// GLOBAL: CARMA2_SW 0x0069f61c
// GLOBAL: CARMA2_CHEAT 0x006ad134
int gSize_powerup_queue;

// GLOBAL: CARMA2_HW 0x006a55c0
// GLOBAL: CARMA2_SW 0x0069f620
// GLOBAL: CARMA2_CHEAT 0x006ad138
tStored_smash* gNet_host_smashes;

// GLOBAL: CARMA2_HW 0x006a55c8
// GLOBAL: CARMA2_SW 0x0069f628
// GLOBAL: CARMA2_CHEAT 0x006ad140
tExplosion gExplosions[50] = { 0 };

// GLOBAL: CARMA2_HW 0x006a6d38
// GLOBAL: CARMA2_SW 0x006a0d98
// GLOBAL: CARMA2_CHEAT 0x006ae8b0
int gMaterials_to_adapt_count = 0;

// GLOBAL: CARMA2_HW 0x006a6d3c
// GLOBAL: CARMA2_SW 0x006a0d9c
// GLOBAL: CARMA2_CHEAT 0x006ae8b4
int gCount_host_smashes = 0;

// GLOBAL: CARMA2_HW 0x006a6d40
// GLOBAL: CARMA2_SW 0x006a0da0
// GLOBAL: CARMA2_CHEAT 0x006ae8b8
tSmash_explosion gSmash_explosions[20] = { 0 };

// GLOBAL: CARMA2_HW 0x006a7ce0
// GLOBAL: CARMA2_SW 0x006a1d40
// GLOBAL: CARMA2_CHEAT 0x006af858
tSmashable_item_spec gPowerup_respawn_smashable = { 0 };

// GLOBAL: CARMA2_HW 0x006a7fc8
// GLOBAL: CARMA2_SW 0x006a2028
// GLOBAL: CARMA2_CHEAT 0x006afb40
tRepair_animation gRepair_animations[25] = { 0 };

#ifdef REC2_MATCHING
// GLOBAL: CARMA2_HW 0x006a80f4
// GLOBAL: CARMA2_SW 0x006a2154
// GLOBAL: CARMA2_CHEAT 0x006afc6c
int gINT_006a80f4 = 0;
#endif

// GLOBAL: CARMA2_HW 0x006a80f8
// GLOBAL: CARMA2_SW 0x006a2158
// GLOBAL: CARMA2_CHEAT 0x006afc70
tDecal gDecals[50] = { 0 };

// GLOBAL: CARMA2_HW 0x006a8288
// GLOBAL: CARMA2_SW 0x006a22e8
// GLOBAL: CARMA2_CHEAT 0x006afe00
int gCount_track_smashable_environment_specs_2 = 0;

// GLOBAL: CARMA2_HW 0x006a828c
// GLOBAL: CARMA2_SW 0x006a22ec
// GLOBAL: CARMA2_CHEAT 0x006afe04
int gCount_queued_smashes = 0;

// GLOBAL: CARMA2_HW 0x006a8290
// GLOBAL: CARMA2_SW 0x006a22f0
// GLOBAL: CARMA2_CHEAT 0x006afe08
int gSmash_environment_count = 0;

// GLOBAL: CARMA2_HW 0x006a8294
// GLOBAL: CARMA2_SW 0x006a22f4
// GLOBAL: CARMA2_CHEAT 0x006afe0c
int gDoing_net_smash = 0;

// GLOBAL: CARMA2_HW 0x006a4698
// GLOBAL: CARMA2_SW 0x0069e6f8
// GLOBAL: CARMA2_CHEAT 0x006ac210
tQueued_smash gQueued_smashes[20];

// GLOBAL: CARMA2_HW 0x006a829c
// GLOBAL: CARMA2_SW 0x006a22fc
// GLOBAL: CARMA2_CHEAT 0x006afe14
int gShrapnel_counter = 0;

// GLOBAL: CARMA2_HW 0x006abee8
// GLOBAL: CARMA2_SW 0x006a5438
// GLOBAL: CARMA2_CHEAT 0x006b3578
br_vector3 gZero_vector__smash;

int C2_HOOK_FASTCALL PointOutOfSightNotAR(const br_vector3* pPos, br_scalar pMax_distance) {

    return !gAction_replay_mode && PointOutOfSight(pPos, pMax_distance);
}

// FUNCTION: CARMA2_HW 0x004ea760
// FUNCTION: CARMA2_SW 0x004e6500
// FUNCTION: CARMA2_CHEAT 0x004f0400
void C2_HOOK_FASTCALL InitFogificateMaterials(void) {

    gMaterials_to_adapt_count = 0;
}

// FUNCTION: CARMA2_HW 0x004ea770
// FUNCTION: CARMA2_SW 0x004e6510
// FUNCTION: CARMA2_CHEAT 0x004f0410
void C2_HOOK_FASTCALL FogificateMaterials(tRendererShadingType pShading_type) {

#ifdef REC2_HW
    int i;

    for (i = 0; i < gMaterials_to_adapt_count; i++) {
        if (gMaterials_to_adapt[i] != NULL) {
            GlorifyMaterial(&gMaterials_to_adapt[i], 1, pShading_type);
            FogAccordingToGPSCDE(gMaterials_to_adapt[i]);
        }
    }
    InitFogificateMaterials();
#endif
}

// FUNCTION: CARMA2_HW 0x004ea7c0
// FUNCTION: CARMA2_SW 0x004e6520
// FUNCTION: CARMA2_CHEAT 0x004f0460
void C2_HOOK_FASTCALL AutoFogificateMaterials(tRendererShadingType pShading_type) {

#ifdef REC2_HW
    if (gAllow_material_adapt) {
        FogificateMaterials(pShading_type);
    }
#endif
}

// FUNCTION: CARMA2_HW 0x004ea820
// FUNCTION: CARMA2_SW 0x004e6530
// FUNCTION: CARMA2_CHEAT 0x004f04c0
void C2_HOOK_FASTCALL AddFogificateMaterial(br_material* pMaterial) {

#ifdef REC2_HW
    int count = gMaterials_to_adapt_count;

    if (count < (int)REC2_ASIZE(gMaterials_to_adapt)) {
        gMaterials_to_adapt[count] = pMaterial;
        gMaterials_to_adapt_count = count + 1;
    }
#endif
}

// FUNCTION: CARMA2_HW 0x004ea840
// FUNCTION: CARMA2_SW 0x004e6540
// FUNCTION: CARMA2_CHEAT 0x004f04e0
void C2_HOOK_FASTCALL EnableAutoFogification(void) {
    gAllow_material_adapt = 1;
}

// FUNCTION: CARMA2_HW 0x004ea850
// FUNCTION: CARMA2_SW 0x004e6550
// FUNCTION: CARMA2_CHEAT 0x004f04f0
void C2_HOOK_FASTCALL DisableAutoFogification(void) {
    gAllow_material_adapt = 0;
}

// FUNCTION: CARMA2_HW 0x004ea860
// FUNCTION: CARMA2_SW 0x004e6560
// FUNCTION: CARMA2_CHEAT 0x004f0500
void C2_HOOK_FASTCALL RemoveMaterialFromFogification(br_material* pMaterial) {
    int count = gMaterials_to_adapt_count;
    int i;

    for (i = 0; i < count; i++) {
        if (pMaterial == gMaterials_to_adapt[i]) {
            gMaterials_to_adapt[i] = NULL;
        }
    }
}

// FUNCTION: CARMA2_HW 0x004ea880
// FUNCTION: CARMA2_SW 0x004e6570
// FUNCTION: CARMA2_CHEAT 0x004f0520
void C2_HOOK_FASTCALL InitExplosions(void) {
    int i;
    int capacity;
    tExplosion* explosion;

    capacity = (int)REC2_ASIZE(gExplosions);
    for (i = 0, explosion = gExplosions; i < capacity; explosion++, i++) {

        explosion->actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

        explosion->actor->model = BrModelAllocate(NULL, 4, 2);
        explosion->actor->model->faces[0].vertices[0] = 0;
        explosion->actor->model->faces[0].vertices[1] = 2;
        explosion->actor->model->faces[0].vertices[2] = 1;
        explosion->actor->model->faces[0].material = NULL;
        explosion->actor->model->faces[0].smoothing = 1;
        explosion->actor->model->faces[1].vertices[0] = 0;
        explosion->actor->model->faces[1].vertices[1] = 3;
        explosion->actor->model->faces[1].vertices[2] = 2;
        explosion->actor->model->faces[1].material = NULL;
        explosion->actor->model->faces[1].smoothing = 1;
        BrVector3Set(&explosion->actor->model->vertices[0].p, -.5f, -.5f, 0.f);
        BrVector2Set(&explosion->actor->model->vertices[0].map, 0.f, 1.f);
        BrVector3Set(&explosion->actor->model->vertices[1].p, -.5f, .5f, 0.f);
        BrVector2Set(&explosion->actor->model->vertices[1].map, 0.f, 0.f);
        BrVector3Set(&explosion->actor->model->vertices[2].p, .5f, .5f, 0.f);
        BrVector2Set(&explosion->actor->model->vertices[2].map, 1.f, 0.f);
        BrVector3Set(&explosion->actor->model->vertices[3].p, .5f, -.5f, 0.f);
        BrVector2Set(&explosion->actor->model->vertices[3].map, 1.f, 1.f);
        BrModelAdd(explosion->actor->model);

        explosion->actor->material = BrMaterialAllocate("BANG!");
        explosion->actor->material->flags &= ~BR_MATF_LIGHT;
        explosion->actor->material->flags |= BR_MATF_ALWAYS_VISIBLE;
        explosion->actor->material->colour_map = gBack_screen;
        GlorifyMaterial(&explosion->actor->material, 1, kRendererShadingType_AmbientOnly);
        BrMaterialAdd(explosion->actor->material);
        explosion->actor->render_style = BR_RSTYLE_FACES;

        explosion->start = 0;
    }
}

// FUNCTION: CARMA2_HW 0x004eaac0
// FUNCTION: CARMA2_SW 0x004e6790
// FUNCTION: CARMA2_CHEAT 0x004f0760
void C2_HOOK_FASTCALL ResetExplosions(void) {
    int i;

    C2_HOOK_BUG_ON(REC2_ASIZE(gExplosions) != 50);
    C2_HOOK_BUG_ON(sizeof(gExplosions[0]) != 0x78);
    C2_HOOK_BUG_ON(REC2_ASIZE(gSmash_explosions) != 20);
    C2_HOOK_BUG_ON(sizeof(gSmash_explosions[0]) != 0xc8);

    for (i = 0; i < (int)REC2_ASIZE(gExplosions); i++) {
        gExplosions[i].start = 0;
        gExplosions[i].finished = 0;
    }
    for (i = 0; i < (int)REC2_ASIZE(gSmash_explosions); i++) {
        gSmash_explosions[i].active = 0;
    }
}

void C2_HOOK_FASTCALL RemoveAllExplosionettes(void) {
    int i;
    tExplosion* explosion;

    for (i = REC2_ASIZE(gExplosions), explosion = gExplosions; i != 0; i--, explosion++) {
        if (explosion->actor->parent != NULL) {
            BrActorRemove(explosion->actor);
        }
    }
}

// FUNCTION: CARMA2_HW 0x004eaaf0
// FUNCTION: CARMA2_SW 0x004e67c0
// FUNCTION: CARMA2_CHEAT 0x004f0790
void C2_HOOK_FASTCALL MungeExplosions(void) {
    int i;
    int frame;
    int now;
    br_vector3 tv;
    tExplosion* explosion;
    int prev_frame;

    now = GetTotalTime();
    for (i = 0, explosion = gExplosions; i < (int)REC2_ASIZE(gExplosions); i++, explosion++) {
        if (explosion->start == 0) {
            continue;
        }
        frame = (now - (int)explosion->start) / (int)explosion->period;
        prev_frame = explosion->field_0x8;
        if (now < (int)explosion->start) {
            if (explosion->actor->parent != NULL) {
                BrActorRemove(explosion->actor);
            }
        } else if (frame >= explosion->count_frames) {
            if (explosion->actor->parent != NULL) {
                BrActorRemove(explosion->actor);
            }
            explosion->finished = 1;
        } else {
            if (!PointOutOfSightNotAR(&explosion->collision_actor->t.t.translate.t, 0.0f)) {
                explosion->field_0x8 = frame;
                if (explosion->actor->parent == NULL) {
                    BrActorAdd(gNon_track_actor, explosion->actor);
                }
                if (frame != prev_frame) {
                    explosion->actor->material->colour_map = explosion->frames[frame].map;
#ifdef REC2_SW
                    BlendifyMaterial(explosion->actor->material, (int)explosion->frames[frame].opacity);
#endif
                    BrMaterialUpdate(explosion->actor->material, BR_MATU_ALL);
                }
                if (explosion->actor->material->colour_map == NULL) {
                    if (explosion->actor->parent != NULL) {
                        BrActorRemove(explosion->actor);
                    }
                } else {
                    explosion->actor->t.t.mat = gCamera->t.t.mat;
                    BrMatrix34ApplyV(&tv, &explosion->field_0x1c, &explosion->collision_actor->t.t.mat);
                    BrVector3Add(&explosion->actor->t.t.translate.t, &explosion->collision_actor->t.t.translate.t, &tv);
                    BrMatrix34PreScale(&explosion->actor->t.t.mat,
                        (float)explosion->actor->material->colour_map->width * explosion->field_0x14 / 128.0f,
                        (float)explosion->actor->material->colour_map->height * explosion->field_0x14 / 128.0f,
                        1.0f);
                    BrMatrix34PreRotateZ(&explosion->actor->t.t.mat, explosion->angle);
                }
            } else {
                if (explosion->actor->parent != NULL) {
                    BrActorRemove(explosion->actor);
                }
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x004eace0
// FUNCTION: CARMA2_SW 0x004e69c0
// FUNCTION: CARMA2_CHEAT 0x004f0980
void C2_HOOK_FASTCALL CopyExplosionData(int pIndex, tExplosion* pExplosion) {
    C2_HOOK_BUG_ON(sizeof(tExplosion) != 0x78);

    gExplosions[pIndex] = *pExplosion;
}

// DoExplosionette

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x004ead00
// STUB: CARMA2_SW 0x004e69e0
// STUB: CARMA2_CHEAT 0x004f09a0
void C2_HOOK_FASTCALL Explode(tExplosion_animation *pExplosion_animation,br_actor *pActor, const br_bounds3* pBounds, const br_vector3* pPos) {
    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004eb020
// FUNCTION: CARMA2_SW 0x004e6d00
// FUNCTION: CARMA2_CHEAT 0x004f0cc0
void C2_HOOK_FASTCALL RemoveExplosions(tCar_spec* pCar_spec) {
    int i;
    tExplosion* explosion;

    for (i = REC2_ASIZE(gExplosions), explosion = gExplosions; i > 0; i--, explosion++) {
        if (explosion->start != 0 && explosion->collision_actor == pCar_spec->collision_info->actor) {
            if (explosion->actor->parent != NULL) {
                BrActorRemove(explosion->actor);
            }
            explosion->finished = 1;
        }
    }
}

inline void C2_HOOK_FASTCALL CalcRandomPointBetween(br_vertex* pDest, const br_vertex* pA, const br_vertex* pB) {
    int i;
    br_scalar t;

    t = FRandomBetween(0.2f, 0.8f);
    for (i = 0; i < 3; i++) {
        pDest->p.v[i] = (pB->p.v[i] - pA->p.v[i]) * t + pA->p.v[i];
    }
    for (i = 0; i < 2; i++) {
        pDest->map.v[i] = (pB->map.v[i] - pA->map.v[i]) * t + pA->map.v[i];
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x004eb180
// STUB: CARMA2_SW 0x004e6e60
// STUB: CARMA2_CHEAT 0x004f0e20
void C2_HOOK_FASTCALL ApplyInitialMovement(tMovement_spec* pSpeed_info, const br_vector3* pImpactee_velocity, br_vector3* pVelocity, br_vector3* pOmega, float pScale, const br_vector3* pNormal, const br_vector3* pSource_position, const br_vector3* pPosition) {
    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// ApplyTimeSpec

// FUNCTION: CARMA2_HW 0x004eb070
// FUNCTION: CARMA2_SW 0x004e6d50
// FUNCTION: CARMA2_CHEAT 0x004f0d10
tSmash_vertex* C2_HOOK_FASTCALL FindShrapnelFragment(br_model* pModel, tU32 pId, int pPriority) {
    int i;
    int lowest_priority;
    tSmash_vertex* fragment;
    tSmash_vertex* lowest_priority_fragment;

    C2_HOOK_BUG_ON(REC2_ASIZE(gSmash_glass_fragments) != 200);

    lowest_priority = 10000;
    for (i = 0, fragment = gSmash_glass_fragments; i < (int)REC2_ASIZE(gSmash_glass_fragments); i++, fragment++) {
        if (fragment->end_time == 0) {
            i = -1;
            break;
        }
        if (fragment->priority < lowest_priority) {
            lowest_priority = fragment->priority;
            lowest_priority_fragment = fragment;
        }
    }
    if (i >= 0) {
        if (lowest_priority < pPriority) {
            fragment = lowest_priority_fragment;
        } else {
            return NULL;
        }
    }
    if (pModel != NULL) {
        fragment->actor->model = pModel;
    } else {
        fragment->actor->model = fragment->model;
    }
    if (fragment->actor->parent == NULL) {
        BrActorAdd(gNon_track_actor, fragment->actor);
    }
    fragment->priority = (tU8)pPriority;
    fragment->field_0x18 = pId;
    fragment->field_0xc = GetTotalTime();
    fragment->field_0x34 = 1;
    return fragment;
}

// FUNCTION: CARMA2_HW 0x004eb120
// FUNCTION: CARMA2_SW 0x004e6e00
// FUNCTION: CARMA2_CHEAT 0x004f0dc0
void C2_HOOK_FASTCALL SetShrapnelFragment(tSmash_vertex* pFragment, tMovement_spec* pSpeed_info, const br_vector3* pImpactee_velocity, float pScale, tShrapnel_time_info* pTime_spec, tU32 pTime, const br_vector3* pNormal, const br_vector3* pSource_position, const br_vector3* pPosition) {

    ApplyInitialMovement(pSpeed_info, pImpactee_velocity, &pFragment->v, &pFragment->omega, pScale, pNormal, pSource_position, pPosition);
    pFragment->field_0xc = pTime;
    pFragment->time_last_move = pTime;
    pFragment->end_time = pTime + pTime_spec->max_time;
    pFragment->field_0x10 = pTime + IRandomBetween(pTime_spec->min_time, pTime_spec->max_time);
}

// FUNCTION: CARMA2_HW 0x004ec370
// FUNCTION: CARMA2_SW 0x004e8040
// FUNCTION: CARMA2_CHEAT 0x004f2010
void C2_HOOK_FASTCALL ShatterObject(int pSeed, const br_vector3* pImpactee_velocity, br_actor* pActor, tU32 pTime, int pCount_faces, tCar_crush_vertex_data* pFaces, int pCount_vertices, tU16* pVertex_indices, br_material* pMaterial, tU32 pFlags, float pMin_size_squared, tMovement_spec* pSpeed_info, tShrapnel_time_info* pTime_spec, tU32 pId, const br_matrix34* pMatrix) {
    int i;
    int j;
    int old_seed;
    int count_faces;
    int count_vertices;
    const int* split;
    int k;
    br_vertex* v[5];
    br_vertex vertices[200];
    br_face faces[200];
    br_face* face;
    br_scalar d01;
    br_scalar d02;
    br_scalar d12;
    br_scalar size;
    br_scalar scale;
    br_vector3 tv;
    br_vector3 centre;
    br_vector3 fragment_centre;
    tSmash_vertex* fragment;
    br_model* model;
    // GLOBAL: CARMA2_HW 0x0065ff08
    // GLOBAL: CARMA2_SW 0x0065a848
    // GLOBAL: CARMA2_CHEAT 0x00667750
    static const int split_orders[3][2][3] = {
        { { 0, 1, 2 }, { 0, 2, 1 } },
        { { 1, 0, 2 }, { 1, 2, 0 } },
        { { 2, 0, 1 }, { 2, 1, 0 } },
    };

    if (pCount_faces == 0 || pFaces == NULL || pCount_vertices == 0 || pVertex_indices == NULL) {
        return;
    }
    old_seed = rand();
    srand(pSeed);
    memset(vertices, 0, sizeof(vertices));
    for (i = 0; i < pCount_vertices; i++) {
        vertices[i] = pActor->model->vertices[pVertex_indices[i]];
    }
    memset(faces, 0, sizeof(faces));
    for (i = 0; i < pCount_faces; i++) {
        memcpy(faces[i].vertices, pFaces[i].field_0x0, sizeof(faces[i].vertices));
        faces[i].material = pMaterial;
        faces[i].flags = 0;
    }
    count_faces = pCount_faces;
    count_vertices = pCount_vertices;
    for (i = 0; i < count_faces && count_faces < (int)REC2_ASIZE(faces) - 1 && count_vertices < (int)REC2_ASIZE(vertices) - 1; i++) {
        face = &faces[i];
        for (j = 0; j < 4 && count_faces < (int)REC2_ASIZE(faces) - 1 && count_vertices < (int)REC2_ASIZE(vertices) - 1; j++) {
            for (k = 0; k < 3; k++) {
                v[k] = &vertices[face->vertices[k]];
            }
            /* FIXME: Vector3DistanceSquared */
            d01 = (v[0]->p.v[0] - v[1]->p.v[0]) * (v[0]->p.v[0] - v[1]->p.v[0]) + (v[0]->p.v[1] - v[1]->p.v[1]) * (v[0]->p.v[1] - v[1]->p.v[1]) + (v[0]->p.v[2] - v[1]->p.v[2]) * (v[0]->p.v[2] - v[1]->p.v[2]);
            d02 = (v[0]->p.v[0] - v[2]->p.v[0]) * (v[0]->p.v[0] - v[2]->p.v[0]) + (v[0]->p.v[1] - v[2]->p.v[1]) * (v[0]->p.v[1] - v[2]->p.v[1]) + (v[0]->p.v[2] - v[2]->p.v[2]) * (v[0]->p.v[2] - v[2]->p.v[2]);
            d12 = (v[2]->p.v[0] - v[1]->p.v[0]) * (v[2]->p.v[0] - v[1]->p.v[0]) + (v[2]->p.v[1] - v[1]->p.v[1]) * (v[2]->p.v[1] - v[1]->p.v[1]) + (v[2]->p.v[2] - v[1]->p.v[2]) * (v[2]->p.v[2] - v[1]->p.v[2]);
            if (d01 < pMin_size_squared && d02 < pMin_size_squared && d12 < pMin_size_squared && !PercentageChance(0)) {
                break;
            }
            if (d01 < d02 && d01 < d12) {
                split = split_orders[2][IRandomBetween(0, 1)];
            } else if (d12 < d02 && d12 < d01) {
                split = split_orders[0][IRandomBetween(0, 1)];
            } else {
                split = split_orders[1][IRandomBetween(0, 1)];
            }
            v[3] = &vertices[count_vertices];
            v[4] = &vertices[count_vertices + 1];
            CalcRandomPointBetween(v[3], v[split[0]], v[split[1]]);
            CalcRandomPointBetween(v[4], v[split[0]], v[split[2]]);
            faces[count_faces].material = pMaterial;
            faces[count_faces].flags = 0;
            faces[count_faces].vertices[0] = face->vertices[split[1]];
            faces[count_faces].vertices[1] = count_vertices;
            faces[count_faces].vertices[2] = count_vertices + 1;
            faces[count_faces + 1].material = pMaterial;
            faces[count_faces + 1].flags = 0;
            faces[count_faces + 1].vertices[0] = face->vertices[split[1]];
            faces[count_faces + 1].vertices[1] = face->vertices[split[2]];
            faces[count_faces + 1].vertices[2] = count_vertices + 1;
            face->vertices[split[1]] = count_vertices;
            face->vertices[split[2]] = count_vertices + 1;
            count_faces += 2;
            count_vertices += 2;
        }
    }
    BrVector3Set(&centre, 0.0f, 0.0f, 0.0f);
    for (i = 0; i < count_vertices; i++) {
        BrMatrix34ApplyP(&tv, &vertices[i].p, pMatrix);
        BrVector3Copy(&vertices[i].p, &tv);
        if (pFlags & 0x1) {
            BrVector3Accumulate(&centre, &tv);
        }
    }
    centre.v[0] /= count_vertices;
    centre.v[1] /= count_vertices;
    centre.v[2] /= count_vertices;
    for (i = 0; i < count_faces; i++) {
        fragment = FindShrapnelFragment(NULL, pId, 3);
        if (fragment == NULL) {
            break;
        }
        face = &faces[i];
        BrVector3Set(&fragment_centre, 0.0f, 0.0f, 0.0f);
        BrVector3Copy(&fragment->actor->model->vertices[0].p, &vertices[face->vertices[0]].p);
        BrVector3Accumulate(&fragment_centre, &fragment->actor->model->vertices[0].p);
        fragment->actor->model->vertices[0].map.v[0] = vertices[face->vertices[0]].map.v[0];
        fragment->actor->model->vertices[0].map.v[1] = vertices[face->vertices[0]].map.v[1];
        fragment->actor->model->faces[0].material = face->material;
        BrVector3Copy(&fragment->actor->model->vertices[1].p, &vertices[face->vertices[1]].p);
        BrVector3Accumulate(&fragment_centre, &fragment->actor->model->vertices[1].p);
        fragment->actor->model->vertices[1].map.v[0] = vertices[face->vertices[1]].map.v[0];
        fragment->actor->model->vertices[1].map.v[1] = vertices[face->vertices[1]].map.v[1];
        BrVector3Copy(&fragment->actor->model->vertices[2].p, &vertices[face->vertices[2]].p);
        BrVector3Accumulate(&fragment_centre, &fragment->actor->model->vertices[2].p);
        fragment->actor->model->vertices[2].map.v[0] = vertices[face->vertices[2]].map.v[0];
        fragment->actor->model->vertices[2].map.v[1] = vertices[face->vertices[2]].map.v[1];
        fragment_centre.v[0] /= fragment->actor->model->nvertices;
        fragment_centre.v[1] /= fragment->actor->model->nvertices;
        fragment_centre.v[2] /= fragment->actor->model->nvertices;
        for (j = 0; j < fragment->actor->model->nvertices; j++) {
            fragment->actor->model->vertices[j].p.v[0] -= fragment_centre.v[0];
            fragment->actor->model->vertices[j].p.v[1] -= fragment_centre.v[1];
            fragment->actor->model->vertices[j].p.v[2] -= fragment_centre.v[2];
        }
        BrMatrix34Identity(&fragment->actor->t.t.mat);
        for (j = 0; j < 3; j++) {
            if (pFlags & 0x1) {
                fragment->actor->t.t.translate.t.v[j] = FRandomPosNeg(0.04f) + centre.v[j];
            } else {
                fragment->actor->t.t.translate.t.v[j] = FRandomPosNeg(0.015f) + fragment_centre.v[j];
            }
        }
        BrModelUpdate(fragment->actor->model, BR_MODU_VERTEX_POSITIONS | BR_MODU_VERTEX_MAPPING | BR_MODU_PRIMITIVE_MATERIALS);
        model = fragment->actor->model;
        size = 0.0f;
        for (j = 0; j < 3; j++) {
            size += model->bounds.max.v[j] - model->bounds.min.v[j];
        }
        if (size < 0.1) {
            scale = (br_scalar)((0.2 - size) / 0.2);
        } else {
            scale = 0.5f;
        }
        SetShrapnelFragment(fragment, pSpeed_info, pImpactee_velocity, scale, pTime_spec, pTime,
            (br_vector3*)&model->prepared->groups->faces->eqn, NULL, NULL);
    }
    srand(old_seed);
}

void C2_HOOK_FASTCALL MungeInternalCarGlass(tCar_spec* pCar_spec) {

    if (pCar_spec == &gProgram_state.current_car && gAction_replay_camera_mode == kActionReplayCameraMode_Internal) {
        MungeCarMaterials(pCar_spec, 1);
    }
}

// FUNCTION: CARMA2_HW 0x004ed2b0
// FUNCTION: CARMA2_SW 0x004e8f80
// FUNCTION: CARMA2_CHEAT 0x004f2f50
void C2_HOOK_FASTCALL ActuallySmashPart(tCar_spec* pCar_spec, tCar_crush_smashable_part* pSmash, int pLevel) {
    int i;
    int flags;
    br_pixelmap* texture;
    br_scalar temp;

    texture = NULL;
    if (pCar_spec != NULL) {
        for (i = 0; i < (int)REC2_ASIZE(gRepair_animations); i++) {
            if (gRepair_animations[i].field_0x0 == pSmash) {
                gRepair_animations[i].field_0x0 = NULL;
                break;
            }
        }
    }
    if (pSmash->levels[pLevel].count_pixelmaps != 0) {
        texture = pSmash->levels[pLevel].pixelmaps[IRandomBetween(0, pSmash->levels[pLevel].count_pixelmaps - 1)];
    }
    PipeSingleSmashTextureChange(pCar_spec, pSmash->funk_material, texture);
    pSmash->funk_material->user = texture;
    if (pCar_spec == NULL || pCar_spec->field_0x1960 == NULL) {
        pSmash->funk_material->colour_map = texture;
    }
    pSmash->field_0x4c = pLevel;
    flags = pSmash->levels[pLevel].flags;
    if (pCar_spec == NULL || (flags & 0x1c)) {
        if ((flags & 0x4) && PercentageChance(50)) {
            pSmash->funk_material->map_transform.m[0][0] *= -1.0f;
        }
        if ((flags & 0x8) && PercentageChance(50)) {
            pSmash->funk_material->map_transform.m[1][1] *= -1.0f;
        }
        if (flags & 0x10) {
            switch (IRandomBetween(0, 3)) {
            case 0:
                pSmash->funk_material->map_transform.m[0][0] *= -1.0f;
                pSmash->funk_material->map_transform.m[1][1] *= -1.0f;
                break;
            case 1:
                temp = pSmash->funk_material->map_transform.m[0][0];
                pSmash->funk_material->map_transform.m[0][0] = pSmash->funk_material->map_transform.m[0][1];
                pSmash->funk_material->map_transform.m[0][1] = temp;
                temp = pSmash->funk_material->map_transform.m[1][0];
                pSmash->funk_material->map_transform.m[1][0] = -pSmash->funk_material->map_transform.m[0][1];
                pSmash->funk_material->map_transform.m[1][1] = -temp;
                break;
            case 2:
                temp = pSmash->funk_material->map_transform.m[0][0];
                pSmash->funk_material->map_transform.m[0][0] = -pSmash->funk_material->map_transform.m[0][1];
                pSmash->funk_material->map_transform.m[0][1] = -temp;
                temp = pSmash->funk_material->map_transform.m[1][0];
                pSmash->funk_material->map_transform.m[1][0] = pSmash->funk_material->map_transform.m[0][1];
                pSmash->funk_material->map_transform.m[1][1] = temp;
                break;
            }
        }
    } else {
        BrMatrix23Identity(&pSmash->funk_material->map_transform);
    }
    BrMaterialUpdate(pSmash->funk_material, BR_MATU_ALL);
    MungeInternalCarGlass(pCar_spec);
    if (pSmash->funk >= 0) {
        DisableFunkotronic(pSmash->funk);
    }
}

inline void C2_HOOK_FASTCALL MakeSmashSound(const tConnotations* pConnotations, const br_vector3* pPos) {

    if (pConnotations->count_sounds != 0) {
        DRS3StartSound3D(gCar_outlet, pConnotations->sounds[IRandomBetween(0, pConnotations->count_sounds - 1)], pPos, &gZero_v__car, 1, 255, IRandomBetween(S3_FIXED_INT(0.875f), S3_FIXED_INT(1.125f)), S3_FIXED_INT(1));
    }
}

inline void C2_HOOK_FASTCALL MungeSmokeFire(br_actor* pActor, tNon_car_spec* pNon_car, tSmoke_fire_chance* pSmoke_fire_chance) {
    int i;
    int type;

    if (PercentageChance(pSmoke_fire_chance->probability_fire)) {
        for (i = 0; i < pSmoke_fire_chance->count_fire_columns; i++) {
            if (pNon_car != NULL) {
                type = 2;
            } else {
                type = 0;
            }
            /* FIXME: CreateSmokeColumn2 takes the tNon_car_spec in its pCar argument for type 2 */
            CreateSmokeColumn2(type, pActor, (tCar_spec*)pNon_car, NULL,
                IRandomBetween(pSmoke_fire_chance->min_smokiness, pSmoke_fire_chance->max_smokiness),
                IRandomBetween(0, pActor->model->prepared->groups->nvertices), 10000000);
        }
    }
}

// FUNCTION: CARMA2_HW 0x004eb6a0
// FUNCTION: CARMA2_SW 0x004e7370
// FUNCTION: CARMA2_CHEAT 0x004f1340
void C2_HOOK_FASTCALL Random34Matrix(br_matrix34* pMatrix) {

    BrVector3Set((br_vector3*)pMatrix->m[3], 0.0f, 0.0f, 0.0f);
    pMatrix->m[1][0] = FRandomPosNeg(1.0f);
    pMatrix->m[1][1] = FRandomPosNeg(1.0f);
    pMatrix->m[1][2] = FRandomPosNeg(1.0f);
    pMatrix->m[2][0] = FRandomPosNeg(1.0f);
    pMatrix->m[2][1] = FRandomPosNeg(1.0f);
    pMatrix->m[2][2] = FRandomPosNeg(1.0f);
    BrVector3Normalise((br_vector3*)pMatrix->m[2], (br_vector3*)pMatrix->m[2]);
    BrVector3Cross((br_vector3*)pMatrix->m[0], (br_vector3*)pMatrix->m[1], (br_vector3*)pMatrix->m[2]);
    BrVector3Normalise((br_vector3*)pMatrix->m[0], (br_vector3*)pMatrix->m[0]);
    BrVector3Cross((br_vector3*)pMatrix->m[1], (br_vector3*)pMatrix->m[2], (br_vector3*)pMatrix->m[0]);
    if (BrVector3LengthSquared((br_vector3*)pMatrix->m[1]) < 0.9) {
        BrMatrix34Identity(pMatrix);
    }
}

// FUNCTION: CARMA2_HW 0x004eb4a0
// FUNCTION: CARMA2_SW 0x004e7170
// FUNCTION: CARMA2_CHEAT 0x004f1140
br_scalar C2_HOOK_FASTCALL SetInitPosition(br_actor* pActor, tSmashable_initial_position_spec* pInitial_position, br_actor* pSource_actor, const br_vector3* pPosition, const br_vector3* pAlternate_position, br_actor* pReference_actor, const br_bounds3* pBounds, const br_matrix34* pMatrix) {
    int i;
    br_scalar scale;
    br_scalar distance;
    br_vector3 tv;
    br_vector3 tv2;
    const br_vector3* pos;
    br_scalar x;
    br_scalar y;
    br_scalar z;
    br_scalar len;

    scale = 1.0f;
    switch (pInitial_position->type) {
    case kInitialSmashablePosition_ActorBased:
        if (pMatrix != NULL) {
            pActor->t.t.mat = pSource_actor->t.t.mat;
            BrMatrix34Post(&pActor->t.t.mat, pMatrix);
        } else {
            pActor->t.t.mat = pSource_actor->t.t.mat;
            BrMatrix34Post(&pActor->t.t.mat, &pReference_actor->t.t.mat);
        }
        break;
    case kInitialSmashablePosition_BoxClumped:
        Random34Matrix(&pActor->t.t.mat);
        for (i = 0; i < 3; i++) {
            tv.v[i] = pInitial_position->position.box.v[i] * (pBounds != NULL ? FRandomBetween(pBounds->min.v[i], pBounds->max.v[i]) : 0.0f);
        }
        BrMatrix34ApplyV(&tv2, &tv, &pReference_actor->t.t.mat);
        BrVector3Add(&pActor->t.t.translate.t, pPosition, &tv2);
        break;
    case kInitialSmashablePosition_SphereClumped:
        Random34Matrix(&pActor->t.t.mat);
        if (!pInitial_position->position.sphere.where) {
            pos = pAlternate_position;
        } else {
            pos = pPosition;
        }
        pActor->t.t.translate.t = *pos;
        x = FRandomPosNeg(1.0f);
        y = FRandomPosNeg(1.0f);
        z = FRandomPosNeg(1.0f);
        distance = FRandomBetween(0.0f, pInitial_position->position.sphere.radius);
        scale = distance / pInitial_position->position.sphere.radius;
        len = distance / BR_LENGTH3(x, y, z);
        pActor->t.t.translate.t.v[0] = x * len + pos->v[0];
        pActor->t.t.translate.t.v[1] = y * len + pos->v[1];
        pActor->t.t.translate.t.v[2] = z * len + pos->v[2];
        break;
    }
    return scale;
}


inline void C2_HOOK_FASTCALL DoGhostPartShrapnel(tShrapnel_spec* pShrapnel, int pSeed, const br_vector3* pVelocity, const br_vector3* pPosition, const br_vector3* pAlternate_position, br_actor* pActor, tU32 pTime, uintptr_t pId, const br_bounds3* pBounds, br_matrix34* pMatrix, const br_vector3* pSource_position) {
    int i;
    int count;
    int use_all;
    int old_seed;
    br_actor* actor;
    tSmash_vertex* fragment;
    br_scalar scale;
    br_scalar size_x;
    br_scalar size_y;
    br_matrix34 scale_mat;
    br_matrix34 mat;

    old_seed = rand();
    srand(pSeed);
    use_all = pShrapnel->type_info.ghost.field_0x0 < 0;
    if (use_all) {
        count = pShrapnel->type_info.ghost.count_actors;
    } else {
        count = IRandomBetween(pShrapnel->type_info.ghost.field_0x0, pShrapnel->type_info.ghost.field_0x4);
    }
    if (pMatrix != NULL && pShrapnel->type_info.ghost.bounds_dx != 0.0f && pShrapnel->type_info.ghost.bounds_dy != 0.0f) {
        size_x = (br_scalar)sqrt(Vector3DistanceSquared(&gVector3_006b78a0[1], &gVector3_006b78a0[0]));
        size_y = (br_scalar)sqrt(Vector3DistanceSquared(&gVector3_006b78a0[2], &gVector3_006b78a0[0]));
        if (size_x < 0.001 || size_y < 0.001) {
            return;
        }
        BrMatrix34Scale(&scale_mat, size_x / pShrapnel->type_info.ghost.bounds_dx, size_y / pShrapnel->type_info.ghost.bounds_dy, 1.0f);
        BrMatrix34Mul(&mat, &scale_mat, pMatrix);
        pMatrix = &mat;
    }
    for (i = 0; i < count; i++) {
        if (use_all) {
            actor = pShrapnel->type_info.ghost.actors[i];
        } else {
            actor = pShrapnel->type_info.ghost.actors[IRandomBetween(0, pShrapnel->type_info.ghost.count_actors - 1)];
        }
        fragment = FindShrapnelFragment(actor->model, pId, 4);
        if (fragment == NULL) {
            break;
        }
        scale = SetInitPosition(fragment->actor, &pShrapnel->initial_pos, actor, pPosition, pAlternate_position, pActor, pBounds, pMatrix);
        SetShrapnelFragment(fragment, &pShrapnel->initial_speed, pVelocity, scale, &pShrapnel->time_info, pTime,
            &gZero_vector__smash, pSource_position, &fragment->actor->t.t.translate.t);
    }
    srand(old_seed);
}

inline void C2_HOOK_FASTCALL DoNonCarShrapnel(tShrapnel_spec* pShrapnel, const br_vector3* pVelocity, const br_vector3* pPosition, const br_vector3* pAlternate_position, br_actor* pActor, const br_bounds3* pBounds, const br_matrix34* pMatrix, const br_vector3* pSource_position) {
    int i;
    int count;
    int use_all;
    int seed;
    int old_seed;
    br_actor* actor;
    br_actor* clone;
    tNon_car_spec* non_car;
    tNet_message* message;
    br_scalar scale;
    br_vector3 v;
    br_vector3 omega;

    message = NULL;
    if (gNet_mode == eNet_mode_client && !gDoing_net_smash) {
        return;
    }
    use_all = pShrapnel->type_info.noncar.amount_min < 0;
    if (use_all) {
        count = pShrapnel->type_info.noncar.count_actors;
    } else {
        count = IRandomBetween(pShrapnel->type_info.noncar.amount_min, pShrapnel->type_info.noncar.amount_max);
    }
    for (i = 0; i < count; i++) {
        seed = rand();
        if (gProgram_state.track_spec.count_non_cars >= gMax_count_non_cars) {
            break;
        }
        if (gNet_mode == eNet_mode_host) {
            message = NetBuildGuaranteedMessage(eNet_message_chunk_type_smash_shraps, 0);
            message->contents.smash_shraps.seed = seed;
            message->contents.smash_shraps.index = gProgram_state.track_spec.count_non_cars;
        }
        if (use_all) {
            actor = pShrapnel->type_info.noncar.actors[i];
        } else {
            actor = pShrapnel->type_info.noncar.actors[IRandomBetween(0, pShrapnel->type_info.noncar.count_actors - 1)];
        }
        if (gNet_mode == eNet_mode_host) {
            memcpy(message->contents.smash_shraps.shrapnel_id, actor->identifier + 1, sizeof(message->contents.smash_shraps.shrapnel_id));
        }
        clone = CloneActor(actor);
        sprintf(clone->identifier + 4, "%04d.ACT", gProgram_state.track_spec.count_non_cars);
        gProgram_state.track_spec.non_car_list[gProgram_state.track_spec.count_non_cars] = clone;
        gProgram_state.track_spec.count_non_cars++;
        BrActorAdd(gDont_render_actor, clone);
        scale = SetInitPosition(clone, &pShrapnel->initial_pos, clone, pPosition, pAlternate_position, pActor, pBounds, pMatrix);
        if (clone->type_data != NULL || (non_car = DoPullActorFromWorld(clone)) == NULL) {
            BrActorRemove(clone);
            BrActorFree(clone);
            gProgram_state.track_spec.count_non_cars--;
            break;
        }
        old_seed = rand();
        ApplyInitialMovement(&pShrapnel->initial_speed, pVelocity, &v, &omega, scale, &gZero_vector__smash, pSource_position, &clone->t.t.translate.t);
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'br_scalar ', possible loss of data
#endif
        BrVector3Scale(&non_car->collision_info->v, &v, 1.0 / WORLD_SCALE_D);
        BrVector3Scale(&non_car->collision_info->omega, &omega, REC2_TAU);
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
        non_car->collision_info->disable_move_rotate = 0;
        srand(seed);
        MungeSmokeFire(clone, non_car, &pShrapnel->type_info.noncar.smoke_fire_change);
        if (gNet_mode == eNet_mode_host) {
            BrMatrix34Copy(&message->contents.smash_shraps.mat, &clone->t.t.mat);
            BrVector3Copy(&message->contents.smash_shraps.v, &non_car->collision_info->v);
            BrVector3Copy(&message->contents.smash_shraps.omega, &non_car->collision_info->omega);
            message->contents.smash_shraps.smoke_fire_chance = pShrapnel->type_info.noncar.smoke_fire_change;
        }
        PipeSingleNonCarCreation(gProgram_state.track_spec.count_non_cars - 1);
        if (gNet_mode == eNet_mode_host) {
            NetGuaranteedSendMessageToAllPlayers(gCurrent_net_game, message, NULL);
        }
        srand(old_seed);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004eb8f0
// FUNCTION: CARMA2_SW 0x004e75c0
// FUNCTION: CARMA2_CHEAT 0x004f1590
void C2_HOOK_FASTCALL DoShrapnel(tCar_crush_smashable_part* pSmashable, tShrapnel_spec* pShrapnel, int pSeed, const br_vector3* pVelocity, const br_vector3* pPosition, const br_vector3* pAlternate_position, br_actor* pActor, tU32 pTime, uintptr_t pId, const br_matrix34* pMat, const br_bounds3* pBounds, const br_vector3* pDirection, float pForce, const br_vector3* pSource_position, int pArg15) {
    br_matrix34 mat;
    br_vector3 tv;

    if (gAction_replay_mode) {
        BrMatrix34Copy(&mat, pMat);
    } else if ((pShrapnel->type == kShrapnelType_GhostParts || pShrapnel->type == kShrapnelType_NonCars)
            && pShrapnel->initial_pos.type == kInitialSmashablePosition_ActorBased
            && gINT_006a3334) {
        BrVector3Sub(&tv, &gVector3_006b78a0[1], &gVector3_006b78a0[0]);
        BrVector3Normalise((br_vector3*)mat.m[0], &tv);
        BrVector3Sub(&tv, &gVector3_006b78a0[2], &gVector3_006b78a0[0]);
        BrVector3Normalise((br_vector3*)mat.m[1], &tv);
        BrVector3Normalise((br_vector3*)mat.m[2], &gVector3_006a4688);
        BrVector3Copy((br_vector3*)mat.m[3], &gVector3_006b78a0[1]);
    }
    switch (pShrapnel->type) {
    case kShrapnelType_Abstract:
        if (!PointOutOfSightNotAR(pAlternate_position, gYon_squared)) {
            if (pDirection == NULL) {
                pDirection = &gBR_VECTOR3_00661678;
            }
            CreateShrapnelShowerWorld(pAlternate_position, &gZero_vector__smash, pDirection, (br_scalar)sqrt(pForce) * 10.0f,
                pShrapnel->type_info.abstract.count_materials, pShrapnel->type_info.abstract.materials);
        }
        break;
    case kShrapnelType_Shards:
        if (!PointOutOfSightNotAR(pAlternate_position, gYon_squared)) {
            ShatterObject(pSeed, pVelocity, pActor, pTime,
                pSmashable != NULL ? pSmashable->field_0x74 : 0,
                pSmashable != NULL ? pSmashable->field_0x78 : NULL,
                pSmashable != NULL ? pSmashable->field_0x6c : 0,
                pSmashable != NULL ? pSmashable->field_0x70 : NULL,
                pShrapnel->type_info.shard.material, pShrapnel->type_info.shard.field_0x8, pShrapnel->type_info.shard.field_0x4,
                &pShrapnel->initial_speed, &pShrapnel->time_info, pId, pMat);
        }
        break;
    case kShrapnelType_GhostParts:
        if (!PointOutOfSightNotAR(pAlternate_position, gYon_squared)) {
            DoGhostPartShrapnel(pShrapnel, pSeed, pVelocity, pPosition, pAlternate_position, pActor, pTime, pId, pBounds,
                gINT_006a3334 ? &mat : NULL, pSource_position);
        }
        break;
    case kShrapnelType_NonCars:
        DoNonCarShrapnel(pShrapnel, pVelocity, pPosition, pAlternate_position, pActor, pBounds,
            gINT_006a3334 ? &mat : NULL, pSource_position);
        break;
    }
    if (pShrapnel->type == kShrapnelType_GhostParts) {
        /* FIXME: the original passes the matrix in the bounds argument for ghost parts */
        PipeSingleShrapnelShower(pId, pTime, pSeed, pSmashable, pVelocity, pDirection, pForce, pPosition, pAlternate_position,
            pShrapnel, (br_bounds3*)pMat, pActor, &mat, pSource_position, gVector3_006b78a0);
        gShrapnel_counter++;
    } else if (pShrapnel->type == kShrapnelType_Shards) {
        PipeSingleShrapnelShower(pId, pTime, pSeed, pSmashable, pVelocity, pDirection, pForce, pPosition, pAlternate_position,
            pShrapnel, pBounds, pActor, pMat, pSource_position, gVector3_006b78a0);
        gShrapnel_counter++;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

inline void C2_HOOK_FASTCALL DoAward(tPhysics_object* pObject, tAward_info* pAward, float pForce_magnitude) {
    tCar_spec* car;

    if (pObject != NULL && pObject->owner != NULL && pObject->flags_0x238 == 1) {
        car = pObject->owner;
    } else {
        car = NULL;
    }
    if ((car != NULL
            && (pAward->frequency == kRepeatability_Repeated || (pAward->frequency == kRepeatability_SingleShot && !pAward->field_0x14))
            && car->driver == eDriver_local_human)
        || pAward->frequency == kRepeatability_DoItRegardless) {
        pAward->field_0x14 = 1;
        if (pAward->field_0x4 > 0.0f) {
            EarnCredits((int)pAward->field_0x4);
        } else {
            EarnCredits100((int)MIN(-(pForce_magnitude * pAward->field_0x4), 20000.0f));
        }
        if (pAward->field_0x8 > 0.0f) {
            AwardTime((tU32)pAward->field_0x8);
        } else {
            AwardTime5((tU32)MIN(-(pForce_magnitude * pAward->field_0x8), 60.0f));
        }
        if (pAward->field_0xc != 0) {
            NewTextHeadupSlot2(4, 0, 3000, -4, GetMiscString(pAward->field_0xc), 0);
        }
        if (pAward->field_0x10 != 0) {
            DoFancyHeadup(pAward->field_0x10);
        }
    }
}

// FUNCTION: CARMA2_HW 0x004ecc40
// FUNCTION: CARMA2_SW 0x004e8910
// FUNCTION: CARMA2_CHEAT 0x004f28e0
void C2_HOOK_FASTCALL DoSpillage(tSlick_spec* pSlick, br_actor* pActor) {
    QueueOilSpill2(NULL, pActor, pActor->model, pSlick->field_0x0,
        pSlick->field_0x4, pSlick->field_0x8, pSlick->field_0xc, pSlick->field_0x10,
        pSlick->field_0x14, pSlick->field_0x20, pSlick->field_0x24, pSlick->field_0x18,
        pSlick->field_0x1c, pSlick->material, pSlick->material2);
}

inline void C2_HOOK_FASTCALL DoSpecial(tSpecial_effects_spec* pSpecial, br_actor* pActor, const br_bounds3* pBounds) {

    if (!PointOutOfSightNotAR(&pActor->t.t.translate.t, gYon_squared) && pSpecial->explosion_animation.count_groups != 0) {
        Explode(&pSpecial->explosion_animation, pActor, pBounds, NULL);
    }
    if (pSpecial->slick.material != NULL) {
        DoSpillage(&pSpecial->slick, pActor);
    }
}

// FUNCTION: CARMA2_HW 0x004edb20
// FUNCTION: CARMA2_SW 0x004e97f0
// FUNCTION: CARMA2_CHEAT 0x004f37c0
intptr_t C2_HOOK_CDECL GiveNonCarsAShove(br_actor* pActor, void* pContext) {
    tNon_car_shove_context* context;

    context = pContext;
    if (pActor->identifier != NULL && pActor->identifier[0] == '&') {
        if (pActor->t.t.translate.t.v[0] >= context->bounds->min.v[0]
            && pActor->t.t.translate.t.v[1] >= context->bounds->min.v[1]
            && pActor->t.t.translate.t.v[2] >= context->bounds->min.v[2]
            && pActor->t.t.translate.t.v[0] <= context->bounds->max.v[0]
            && pActor->t.t.translate.t.v[1] <= context->bounds->max.v[1]
            && pActor->t.t.translate.t.v[2] <= context->bounds->max.v[2]
            && pActor->identifier[1] >= '0' && pActor->identifier[1] <= '9'
            && (context->number < 0 || context->number == (pActor->identifier[1] - '0') * 10 + (pActor->identifier[2] - '0'))) {
            if (context->count_actors >= (int)REC2_ASIZE(context->actors)) {
                return -1;
            }
            context->actors[context->count_actors] = pActor;
            context->count_actors++;
        }
    }
    return 0;
}

inline void C2_HOOK_FASTCALL QueueDelayedSideEffect(int pType, void* pData, int pSize, tPhysics_object* pObject) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gSmash_explosions); i++) {
        if (gSmash_explosions[i].active == NULL) {
            gSmash_explosions[i].type = pType;
            gSmash_explosions[i].active = pObject;
            memcpy(&gSmash_explosions[i].what, pData, pSize);
            break;
        }
    }
}

inline void C2_HOOK_FASTCALL DoDelayedNonCar(tU32 pTime, tDelayed_non_car* pDelayed_non_car) {
    int i;
    int number_started;
    tDelayed_non_car_actor_item* read_action;
    tDelayed_non_car_actor_item* write_action;
    tNon_car_spec* non_car;
    br_vector3 speed;
    br_vector3 omega;

    number_started = 0;
    write_action = pDelayed_non_car->actor_time_actions;
    for (i = 0, read_action = write_action; i < pDelayed_non_car->count_actions; i++, read_action++) {
        if (pTime >= read_action->time) {
            if (read_action->actor->type_data == NULL) {
                non_car = DoPullActorFromWorld(read_action->actor);
                if (non_car != NULL) {
                    if (non_car->flags & 0x10000) {
                        MakeLiftGoUp(non_car);
                    } else {
                        ApplyInitialMovement(pDelayed_non_car->field_0x18, &pDelayed_non_car->field_0x0, &speed, &omega, 1.0f,
                            &gZero_vector__smash, &pDelayed_non_car->field_0xc, &read_action->actor->t.t.translate.t);
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'br_scalar ', possible loss of data
#endif
                        BrVector3Scale(&non_car->collision_info->v, &speed, 1.0 / WORLD_SCALE_D);
                        BrVector3Scale(&non_car->collision_info->omega, &omega, REC2_TAU / 65.536);
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
                    }
                    non_car->collision_info->disable_move_rotate = 0;
                }
            }
            number_started++;
        } else {
            *write_action = *read_action;
            write_action++;
        }
    }
    pDelayed_non_car->count_actions -= number_started;
}

inline void C2_HOOK_FASTCALL DoDelayedSmash(tDelayed_smash* pDelayed_smash) {

    if (pDelayed_smash->field_0x88 == 1
        && pDelayed_smash->field_0x38.a->identifier[0] == '&'
        && pDelayed_smash->field_0x38.a->identifier[1] >= '0'
        && pDelayed_smash->field_0x38.a->identifier[1] <= '9') {
        DoPullActorFromWorld(pDelayed_smash->field_0x38.a);
        pDelayed_smash->field_0x38.a->identifier[3] = '!';
        BashObject(pDelayed_smash->field_0x90, pDelayed_smash->field_0x38.a, pDelayed_smash->field_0x8c,
            &pDelayed_smash->field_0xc, &pDelayed_smash->field_0x0, &pDelayed_smash->field_0x1c, 1, 0);
    } else {
        SmashEnvironment(pDelayed_smash->field_0x90, &pDelayed_smash->field_0x38, pDelayed_smash->field_0x8c,
            &pDelayed_smash->field_0xc, &pDelayed_smash->field_0x0, &pDelayed_smash->field_0x1c, 1, 0);
    }
}

// FUNCTION: CARMA2_HW 0x004ecc80
// FUNCTION: CARMA2_SW 0x004e8950
// FUNCTION: CARMA2_CHEAT 0x004f2920
void C2_HOOK_FASTCALL MungeDelayedSideEffects(void) {
    int i;
    tU32 the_time;
    tSmash_explosion* delayed_effect;

    the_time = GetTotalTime();
    for (i = 0; i < (int)REC2_ASIZE(gSmash_explosions); i++) {
        delayed_effect = &gSmash_explosions[i];
        if (delayed_effect->active) {
            switch (delayed_effect->type) {
            case 0:
                DoDelayedNonCar(the_time, &delayed_effect->what.non_car);
                if (delayed_effect->what.non_car.count_actions == 0) {
                    delayed_effect->active = 0;
                }
                break;
            case 1:
                if (the_time >= delayed_effect->what.smash.field_0x18) {
                    DoDelayedSmash(&delayed_effect->what.smash);
                    delayed_effect->active = 0;
                }
                break;
            }
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004ed860
// FUNCTION: CARMA2_SW 0x004e9530
// FUNCTION: CARMA2_CHEAT 0x004f3500
void C2_HOOK_FASTCALL ActivateNonCarSideEffects(br_actor* pActor, const tNon_car_cuboid_activations* pActivations, tPhysics_object* pObject) {
    int i;
    int j;
    int x;
    int z;
    tU32 the_time;
    br_matrix34* mat;
    tNon_car_cuboid_activation* activation;
    br_bounds3 bounds;
    tNon_car_shove_context context;
    tDelayed_non_car delayed;
    tU8 x_min;
    tU8 z_min;
    tU8 x_max;
    tU8 z_max;
    br_scalar tmp;

    the_time = GetTotalTime();
    if (pActor != NULL && pActor->identifier != NULL && pActor->identifier[0] == '&') {
        mat = &pActor->t.t.mat;
    } else {
        mat = &pObject->transform_matrix;
    }
    for (i = 0, activation = pActivations->activations; i < pActivations->count_activations; i++, activation++) {
        context.count_actors = 0;
        if (activation->field_0x4 == 1) {
            bounds = activation->bounds;
        } else {
            BrMatrix34ApplyP(&bounds.min, &activation->bounds.min, mat);
            BrMatrix34ApplyP(&bounds.max, &activation->bounds.max, mat);
            for (j = 0; j < 3; j++) {
                if (bounds.min.v[j] > bounds.max.v[j]) {
                    tmp = bounds.min.v[j];
                    bounds.min.v[j] = bounds.max.v[j];
                    bounds.max.v[j] = tmp;
                }
            }
        }
        context.bounds = &bounds;
        context.number = activation->field_0x8;
        XZToColumnXZ(&x_min, &z_min, bounds.min.v[0], bounds.min.v[2], &gProgram_state.track_spec);
        XZToColumnXZ(&x_max, &z_max, bounds.max.v[0], bounds.max.v[2], &gProgram_state.track_spec);
        for (x = x_min; x <= x_max; x++) {
            for (z = z_min; z <= z_max; z++) {
                if (gProgram_state.track_spec.columns[z][x].actor_0x0 != NULL
                    && DRActorEnumRecurse(gProgram_state.track_spec.columns[z][x].actor_0x0, GiveNonCarsAShove, &context) != 0) {
                    break;
                }
            }
        }
        delayed.field_0x0 = pObject->v;
        BrVector3Copy(&delayed.field_0xc, (br_vector3*)mat->m[3]);
        delayed.field_0x18 = &activation->speed_info;
        delayed.count_actions = context.count_actors;
        for (j = 0; j < delayed.count_actions; j++) {
            delayed.actor_time_actions[j].actor = context.actors[j];
            delayed.actor_time_actions[j].time = the_time + IRandomBetween(activation->field_0x0, activation->field_0x2);
        }
        QueueDelayedSideEffect(0, &delayed, sizeof(delayed), pObject);
    }
}

// FUNCTION: CARMA2_HW 0x004edbe0
// FUNCTION: CARMA2_SW 0x004e98b0
// FUNCTION: CARMA2_CHEAT 0x004f3880
void C2_HOOK_FASTCALL ActivateSmashSideEffects(tSmashable_item_spec* pSpec, tPhysics_object* pObject, const tShrapnel_side_effects* pSide_effects, const br_vector3* pForce, float pForce_magnitude) {
    int i;
    int j;
    int k;
    int count_faces;
    int type;
    tU32 the_time;
    tSmash_side_effect* side_effect;
    tFace_ref* face;
    tSmashable_item_spec* spec;
    char* identifier;
    tSmash_explosion* explosion;
    tBounds bounds;
    tDelayed_smash smash;
    br_vector3 direction;
    br_vector3 position;
    br_scalar tmp;
    tFace_ref faces[400];

    the_time = GetTotalTime();
    for (i = 0, side_effect = pSide_effects->side_effects; i < pSide_effects->count_side_effects; i++, side_effect++) {
        if (side_effect->field_0x4 == 1) {
            bounds.original_bounds = side_effect->bounds;
        } else {
            BrMatrix34ApplyP(&bounds.original_bounds.min, &side_effect->bounds.min, &pObject->transform_matrix);
            BrMatrix34ApplyP(&bounds.original_bounds.max, &side_effect->bounds.max, &pObject->transform_matrix);
            for (j = 0; j < 3; j++) {
                if (bounds.original_bounds.min.v[j] > bounds.original_bounds.max.v[j]) {
                    tmp = bounds.original_bounds.min.v[j];
                    bounds.original_bounds.min.v[j] = bounds.original_bounds.max.v[j];
                    bounds.original_bounds.max.v[j] = tmp;
                }
            }
        }
        bounds.mat = &gTrack_actor->t.t.mat;
        count_faces = FindFacesInBox(&bounds, faces, REC2_ASIZE(faces), NULL);
        if (side_effect->field_0x44 == 0) {
#ifdef REC2_FIX_BUGS
            BrVector3Copy(&direction, pForce);
#endif
            /* FIXME: BrVector3InvScale(&direction, &direction, pForce_magnitude) */
            direction.v[0] = direction.v[0] / pForce_magnitude;
            direction.v[1] = direction.v[1] / pForce_magnitude;
            direction.v[2] = direction.v[2] / pForce_magnitude;
        }
        for (j = 0, face = faces; j < count_faces; j++, face++) {
            type = -1;
            spec = NULL;
            if (face->material != NULL
                && face->material->identifier != NULL
                && strlen(face->material->identifier) == 11
                && face->material->identifier[5] == '|') {
                if (side_effect->field_0x28 == 0
                        || side_effect->field_0x28 == 1
                        || (side_effect->field_0x28 == 4 && strcmp(face->material->identifier, side_effect->field_0x8) == 0)) {
                    position.v[0] = (face->v[0].v[0] + face->v[1].v[0] + face->v[2].v[0]) / 3.0f;
                    position.v[1] = (face->v[0].v[1] + face->v[1].v[1] + face->v[2].v[1]) / 3.0f;
                    position.v[2] = (face->v[0].v[2] + face->v[1].v[2] + face->v[2].v[2]) / 3.0f;
                    type = 0;
                    spec = &gTrack_smashable_environment_specs[(tU8)face->material->identifier[6] - 1];
                }
            } else if (face->a != NULL) {
                identifier = face->a->identifier;
                if ((identifier != NULL && ((strlen(identifier) == 11 && identifier[5] == '|') || identifier[1] == (char)0xa3))
                        || (identifier != NULL && identifier[0] == '&' && gSmashable_track_indexable_triggers[(identifier[1] - '0') * 10 + (identifier[2] - '0')] != NULL)) {
                    if (identifier[0] == '&' && identifier[1] >= '0' && identifier[1] <= '9') {
                        if (identifier[3] == '!') {
                            continue;
                        }
                        if (side_effect->field_0x28 != 0
                            && side_effect->field_0x28 != 3
                            && (side_effect->field_0x28 != 6 || identifier[1] != side_effect->field_0x8[1] || identifier[2] != side_effect->field_0x8[2])) {
                            continue;
                        }
                    } else if (side_effect->field_0x28 != 0
                            && side_effect->field_0x28 != 2
                            && (side_effect->field_0x28 != 5 || strcmp(identifier, side_effect->field_0x8) != 0)) {
                        continue;
                    }
                    type = 1;
                    position = face->a->t.t.translate.t;
                    spec = &gTrack_smashable_environment_specs[(tU8)identifier[6] - 1];
                }
            }
            if (type == -1) {
                continue;
            }
            for (k = 0, explosion = gSmash_explosions; k < (int)REC2_ASIZE(gSmash_explosions); k++, explosion++) {
                if (explosion->active != NULL && explosion->type == 1) {
                    if (type == 1 && explosion->what.smash.field_0x38.a == face->a) {
                        spec = NULL;
                        break;
                    }
                    if (type == 0
                        && explosion->what.smash.field_0x38.a == face->a
                        && explosion->what.smash.field_0x38.g == face->g
                        && explosion->what.smash.field_0x38.f == face->f) {
                        spec = NULL;
                        break;
                    }
                }
            }
            if (spec == NULL || face->a == pObject->actor) {
                continue;
            }
            smash.field_0x0 = pObject->v;
            smash.field_0x18 = the_time + IRandomBetween(side_effect->field_0x0, side_effect->field_0x2);
            smash.field_0x88 = type;
            switch (side_effect->field_0x44) {
            case 1:
                BrVector3Sub(&direction, (br_vector3*)pObject->transform_matrix.m[3], &position);
                BrVector3Normalise(&direction, &direction);
                break;
            case 2:
                BrVector3Sub(&direction, &position, (br_vector3*)pObject->transform_matrix.m[3]);
                BrVector3Normalise(&direction, &direction);
                break;
            }
            if (side_effect->field_0x48 >= 0.0f) {
                BrVector3Scale(&smash.field_0x1c, &direction, side_effect->field_0x48);
                smash.field_0x8c = side_effect->field_0x48;
            } else {
                smash.field_0x8c = -(pForce_magnitude * side_effect->field_0x48);
                BrVector3Scale(&smash.field_0x1c, &direction, smash.field_0x8c);
            }
            smash.field_0xc = position;
            smash.field_0x38 = *face;
            smash.field_0x34 = spec;
            smash.field_0x90 = pObject;
            QueueDelayedSideEffect(1, &smash, sizeof(smash), pObject);
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

inline void C2_HOOK_FASTCALL DoSideEffects(br_actor* pActor, tSmashable_item_spec* pSpec, tPhysics_object* pObject, const tSide_effects* pSide_effects, const br_vector3* pPosition, float pForce_magnitude, const br_vector3* pForce) {

    if (pSide_effects->activations.count_activations != 0) {
        ActivateNonCarSideEffects(pActor, &pSide_effects->activations, pObject);
    }
    if (pSide_effects->side_effects.count_side_effects != 0) {
        ActivateSmashSideEffects(pSpec, pObject, &pSide_effects->side_effects, pForce, pForce_magnitude);
    }
    if (pSide_effects->room_turn_on_code != 0
        && pObject != NULL
        && pObject->owner != NULL
        && pObject->flags_0x238 == 1
        && ((tCar_spec*)pObject->owner)->driver == eDriver_local_human
        && Vector3DistanceSquared(&pObject->actor->t.t.translate.t, pPosition) < 2.0) {
        HitPowerup(pObject, pSide_effects->room_turn_on_code, 0);
    }
}

inline void C2_HOOK_FASTCALL DoVariableEffects(tVariable_changes* pChanges) {
    int i;
    int delta;
    tSmash_run_time_variable_change* change;

    for (i = 0, change = pChanges->runtime_changes; i < pChanges->count; i++, change++) {
        delta = change->field_0x0;
        if (delta != 9999) {
            AccumulateRuntimeVariable(change->field_0x2, delta);
        } else {
            ToggleRuntimeVariable(change->field_0x2);
        }
    }
    if (gCurrent_race.race_spec->race_type >= kRaceType_Smash
        && GetRuntimeVariable(gCurrent_race.race_spec->options.smash_and_peds.var_smash_number) >= gCurrent_race.race_spec->options.smash_and_peds.var_smash_target) {
        RaceCompleted(eRace_over_3);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

/* FIXME: parameter types and names are guesses (from the call sites) */
// FUNCTION: CARMA2_HW 0x004ed490
// FUNCTION: CARMA2_SW 0x004e9160
// FUNCTION: CARMA2_CHEAT 0x004f3130
void C2_HOOK_FASTCALL DoConnotations(tPhysics_object* pObject, tSmashable_item_spec* pSpec, tCar_crush_smashable_part* pSmashable, tConnotations* pConnotations, int pSeed, const br_vector3* pVelocity, const br_vector3* pPosition, const br_vector3* pSound_position, br_actor* pActor, tU32 pTime, uintptr_t pId, const br_matrix34* pMat, const br_bounds3* pBounds, const br_vector3* pArg14, float pForce_magnitude, const br_vector3* pForce, int pNo_side_effects) {
    int i;

    MakeSmashSound(pConnotations, pSound_position);
    if (!pNo_side_effects) {
        DoSideEffects(pActor, pSpec, pObject, &pConnotations->side_effects, pPosition, pForce_magnitude, pForce);
    }
    for (i = 0; i < pConnotations->count_shrapnel; i++) {
        DoShrapnel(pSmashable, &pConnotations->shrapnel[i], pSeed, pVelocity, pPosition, pSound_position, pActor, pTime, pId, pMat, pBounds,
            pArg14, pForce_magnitude, (br_vector3*)pObject->transform_matrix.m[3], pNo_side_effects);
    }
    if (!pNo_side_effects) {
        DoAward(pObject, &pConnotations->award, pForce_magnitude);
    }
    DoSpecial(&pConnotations->special_effects, pActor, pBounds);
    DoVariableEffects(&pConnotations->variable_changes);
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004ecea0
// FUNCTION: CARMA2_SW 0x004e8b70
// FUNCTION: CARMA2_CHEAT 0x004f2b40
void C2_HOOK_FASTCALL DoPowerupRespawnSmash(br_actor* pActor) {

    MakeSmashSound(&gPowerup_respawn_smashable.mode_data.shrapnel.connotations, &pActor->t.t.translate.t);
    DoSpecial(&gPowerup_respawn_smashable.mode_data.shrapnel.connotations.special_effects, pActor, &pActor->model->bounds);
}

inline void C2_HOOK_FASTCALL DoConnotationsMultiLevel(tPhysics_object* pObject, tSmashable_item_spec* pSpec, tCar_crush_smashable_part* pSmashable, tConnotations* pConnotations, int pSeed, const br_vector3* pVelocity, const br_vector3* pPosition, const br_vector3* pSound_position, br_actor* pActor, tU32 pTime, uintptr_t pId, const br_matrix34* pMat, int pFrom_level, int pTo_level, const br_vector3* pForce, int pNo_side_effects) {
    int i;
    tSmashable_level* level;

    for (i = pFrom_level + 1, level = &pSmashable->levels[pFrom_level + 1]; i <= pTo_level; i++, level++) {
        if (!(level->flags & 0x1) || pTo_level - pFrom_level == 1) {
            DoConnotations(pObject, pSpec, pSmashable, pConnotations, pSeed, pVelocity, pPosition, pSound_position, pActor, pTime, pId, pMat, NULL, NULL, BrVector3Length(pForce), pForce, pNo_side_effects);
        }
    }
}

inline void C2_HOOK_FASTCALL SmashItIntoVerySmallPiecesIndeed(tCar_spec* pCar, tPhysics_object* pObject, br_actor* pActor, tSmashable_item_spec* pSpec, tCar_crush_smashable_part* pSmashable, const br_vector3* pVelocity, const br_vector3* pPosition, int pLevel, const br_vector3* pForce, int pNo_side_effects) {
    tU32 the_time;
    int old_level;
    int seed;
    br_matrix34 mat;

    the_time = GetTotalTime();
    old_level = pSmashable->field_0x4c;
    if (old_level < pSmashable->count_smashable_levels - 1) {
        if (pLevel >= pSmashable->count_smashable_levels) {
            pLevel = pSmashable->count_smashable_levels - 1;
        }
        seed = (uintptr_t)pSmashable ^ the_time;
        BrActorToActorMatrix34(&mat, pActor, gUniverse_actor);
        ActuallySmashPart(pCar, pSmashable, pLevel);
        DoConnotationsMultiLevel(pObject, pSpec, pSmashable, &pSmashable->levels[pLevel].connotations, seed,
            pVelocity, pPosition, pPosition, pActor, the_time, gShrapnel_counter, &mat, old_level, pLevel, pForce, pNo_side_effects);
        if (pSmashable->funk_material != NULL && pSmashable->funk_material->identifier != NULL) {
            switch (pSmashable->levels[pSmashable->field_0x4c].collision_type) {
            case kTextureLevelCollisionChange_Solid:
                pSmashable->funk_material->identifier[0] = 'X';
                break;
            case kTextureLevelCollisionChange_PassThrough:
                pSmashable->funk_material->identifier[0] = '>';
                break;
            case kTextureLevelCollisionChange_Edges:
                pSmashable->funk_material->identifier[0] = '?';
                break;
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x004ecfa0
// FUNCTION: CARMA2_SW 0x004e8c70
// FUNCTION: CARMA2_CHEAT 0x004f2c40
void C2_HOOK_FASTCALL InitSmashQueue(void) {
    gCount_queued_smashes = 0;
}

inline void C2_HOOK_FASTCALL FlushPowerupQueue(void) {
    int i;

    for (i = 0; i < gSize_powerup_queue; i++) {
        GotPowerup(gPowerup_queue[i].car, gPowerup_queue[i].powerup_index);
        MayQueuePowerupRespawn(gPowerup_queue[i].powerup_index, gPowerup_queue[i].actor);
    }
    gSize_powerup_queue = 0;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004ecfb0
// FUNCTION: CARMA2_SW 0x004e8c80
// FUNCTION: CARMA2_CHEAT 0x004f2c50
void C2_HOOK_FASTCALL FlushSmashQueue(int pFlush_powerups) {
    int i;
    int j;
    tQueued_smash* queued_smash;
    br_model* model;

    for (i = 0; i < gCount_queued_smashes; i++) {
        queued_smash = &gQueued_smashes[i];
        if (queued_smash->actor->model != NULL) {
            if (queued_smash->field_0x40 != 0) {
                memcpy(gVector3_006b78a0, queued_smash->field_0x4c, sizeof(gVector3_006b78a0));
                gINT_006a3334 = 1;
                gVector3_006a4688 = queued_smash->field_0x7c;
            } else {
                gINT_006a3334 = 0;
            }
            SmashItIntoVerySmallPiecesIndeed(queued_smash->car, queued_smash->object, queued_smash->actor, queued_smash->field_0x48,
                queued_smash->smashable, &queued_smash->velocity, &queued_smash->position, queued_smash->level,
                &queued_smash->field_0x20, queued_smash->field_0x3c);
        }
    }
    for (i = 0; i < gCount_queued_smashes; i++) {
        if (gQueued_smashes[i].field_0x44 != 0) {
            model = gQueued_smashes[i].actor->model;
            DRModelUpdateAndKevificateMaterials(model, BR_MODU_ALL);
            for (j = i + 1; j < gCount_queued_smashes; j++) {
                if (model == gQueued_smashes[j].actor->model) {
                    gQueued_smashes[i].field_0x44 = 0;
                }
            }
        }
    }
    if (!pFlush_powerups) {
        FlushPowerupQueue();
    }
    InitSmashQueue();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004ee290
// FUNCTION: CARMA2_SW 0x004e9f60
// FUNCTION: CARMA2_CHEAT 0x004f3f30
tSmashable_level* C2_HOOK_FASTCALL QueueSmashIfNecessary3(tCar_spec* pCar, tPhysics_object* pObject, const br_vector3* pPosition, const br_vector3* pNormal, br_actor* pActor, tSmashable_item_spec* pSpec, tCar_crush_smashable_part* pSmashable, float pMagnitude, int pArg9, int pArg10) {
    int i;
    int level;
    tSmashable_level* smash_level;
    tSmashable_level* result;
    tQueued_smash* queued_smash;

    result = NULL;
    level = pSmashable->count_smashable_levels - 1;
    if (pSmashable->field_0x4c < level && gCount_queued_smashes < (int)REC2_ASIZE(gQueued_smashes) && pActor->model != NULL) {
        for (smash_level = &pSmashable->levels[pSmashable->count_smashable_levels - 1]; level > pSmashable->field_0x4c; level--, smash_level--) {
            if (pMagnitude >= smash_level->trigger_threshold) {
                for (i = 0, queued_smash = gQueued_smashes; i < gCount_queued_smashes; i++, queued_smash++) {
                    if (queued_smash->smashable == pSmashable) {
                        if (level <= queued_smash->level) {
                            return NULL;
                        }
                        queued_smash->level = level;
                        result = &pSmashable->levels[queued_smash->level];
                        break;
                    }
                }
                if (result == NULL) {
                    gQueued_smashes[gCount_queued_smashes].car = pCar;
                    gQueued_smashes[gCount_queued_smashes].object = pObject;
                    gQueued_smashes[gCount_queued_smashes].actor = pActor;
                    gQueued_smashes[gCount_queued_smashes].smashable = pSmashable;
                    gQueued_smashes[gCount_queued_smashes].field_0x48 = pSpec;
                    gQueued_smashes[gCount_queued_smashes].level = level;
                    gQueued_smashes[gCount_queued_smashes].position = *pPosition;
                    gQueued_smashes[gCount_queued_smashes].field_0x3c = pArg10;
                    if (gINT_006a3334) {
                        gQueued_smashes[gCount_queued_smashes].field_0x40 = 1;
                        memcpy(gQueued_smashes[gCount_queued_smashes].field_0x4c, gVector3_006b78a0, sizeof(gQueued_smashes[gCount_queued_smashes].field_0x4c));
                        gQueued_smashes[gCount_queued_smashes].field_0x7c = gVector3_006a4688;
                    } else {
                        gQueued_smashes[gCount_queued_smashes].field_0x40 = 0;
                    }
                    if (pNormal != NULL) {
                        gQueued_smashes[gCount_queued_smashes].field_0x20 = *pNormal;
                    } else {
                        gQueued_smashes[gCount_queued_smashes].field_0x20 = gZero_vector__smash;
                    }
                    gQueued_smashes[gCount_queued_smashes].field_0x44 = pArg9;
                    if (pObject != NULL && pObject->owner != NULL && pObject->flags_0x238 == 1) {
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'br_scalar ', possible loss of data
#endif
                        BrVector3Scale(&gQueued_smashes[gCount_queued_smashes].velocity, &pObject->field_0x1b4, WORLD_SCALE_D);
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
                    } else {
                        BrVector3Set(&gQueued_smashes[gCount_queued_smashes].velocity, 0.0f, 0.0f, 0.0f);
                    }
                    gCount_queued_smashes++;
                    result = &pSmashable->levels[level];
                }
                return result;
            }
        }
    }
    return NULL;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004ee250
// FUNCTION: CARMA2_SW 0x004e9f20
// FUNCTION: CARMA2_CHEAT 0x004f3ef0
inline void C2_HOOK_FASTCALL QueueSmashIfNecessary2(tCar_spec* pCar, tPhysics_object* pObject, const br_vector3* pPosition, const br_vector3* pNormal, br_actor* pActor, tSmashable_item_spec* pSpec, tCar_crush_smashable_part* pSmashable, float pMagnitude, int pArg9) {
    gINT_006a3334 = 0;
    QueueSmashIfNecessary3(pCar, pObject, pPosition, pNormal, pActor, pSpec, pSmashable, pMagnitude, pArg9, 0);
}

inline void C2_HOOK_FASTCALL AllocateSmashLevels(tSmashable_level** pSmashable_levels, int pCount_smashable_levels) {
    C2_HOOK_BUG_ON(sizeof(tSmashable_level) != 0x2c4);

    *pSmashable_levels = BrMemAllocate(pCount_smashable_levels * sizeof(tSmashable_level), kMem_smash_levels);
}

void C2_HOOK_FASTCALL ReadSmashSounds(FILE* pF, tConnotations* pConnotations, tBrender_storage* pStorage) {
    int i;

    pConnotations->count_sounds = GetAnInt(pF);
    for (i = 0; i < pConnotations->count_sounds; i++) {
        pConnotations->sounds[i] = LoadSingleSound(pStorage, GetAnInt(pF));
    }
}

// FUNCTION: CARMA2_HW 0x004ee500
// FUNCTION: CARMA2_SW 0x004ea1d0
// FUNCTION: CARMA2_CHEAT 0x004f41a0
void C2_HOOK_FASTCALL ReadShrapnelMovementSpec(FILE* pFile, tMovement_spec* pInitial_speed) {

    /* Min,max speed towards car */
    GetPairOfFloats(pFile, &pInitial_speed->min_speed, &pInitial_speed->max_speed);
    /* Impactee velocity factor */
    pInitial_speed->impactee_velocity_factor = GetAScalar(pFile);
    /* Random velocity (max) */
    pInitial_speed->random_velocity_max = GetAScalar(pFile);
    /* Random up velocity (max) */
    pInitial_speed->random_up_velocity_max = GetAScalar(pFile);
    /* Random normal velocity (max) */
    pInitial_speed->random_normal_velocity_max = GetAScalar(pFile);
    /* Random spin rate (max) */
    pInitial_speed->random_spin_rate_max = GetAScalar(pFile) * 0.1f;
}

// FUNCTION: CARMA2_HW 0x004ee550
// FUNCTION: CARMA2_SW 0x004ea220
// FUNCTION: CARMA2_CHEAT 0x004f41f0
void C2_HOOK_FASTCALL ReadShrapnelInitialPosition(FILE* pF, tSmashable_initial_position_spec* pInitial_pos) {
    pInitial_pos->type = GetALineAndInterpretCommand(pF, gInitial_position_type_names, REC2_ASIZE(gInitial_position_type_names));
    switch (pInitial_pos->type) {
    case kInitialSmashablePosition_SphereClumped:
        /* Sphere radius */
        pInitial_pos->position.sphere.radius = GetAScalar(pF);
        /* Sphere centre */
        pInitial_pos->position.sphere.where = GetALineAndInterpretCommand(pF, gInitial_position_sphere_where, REC2_ASIZE(gInitial_position_sphere_where));
        break;
    case kInitialSmashablePosition_BoxClumped:
        GetThreeFloats(pF, &pInitial_pos->position.box.v[0], &pInitial_pos->position.box.v[1], &pInitial_pos->position.box.v[2]);
        break;
    default:
        break;
    }
}

// FUNCTION: CARMA2_HW 0x004ee5a0
// FUNCTION: CARMA2_SW 0x004ea270
// FUNCTION: CARMA2_CHEAT 0x004f4240
void C2_HOOK_FASTCALL ReadShrapnelTimeInfo(FILE* pF, tShrapnel_time_info* pMin_max_time) {
    float min_time;
    float max_time;

    GetPairOfFloats(pF, &min_time, &max_time);
    pMin_max_time->min_time = (int)(min_time * 1000.0);
    pMin_max_time->max_time = (int)(max_time * 1000.0);
}

// FUNCTION: CARMA2_HW 0x004ef440
// FUNCTION: CARMA2_SW 0x004eb0a0
// FUNCTION: CARMA2_CHEAT 0x004f50e0
intptr_t C2_HOOK_CDECL NoteChildren(br_actor* pActor, void* pData) {
    br_actor** actor_buffer;

    actor_buffer = pData;
    actor_buffer[gShrapnel_child_count] = pActor;
    gShrapnel_child_count += 1;
    return 0;
}

void C2_HOOK_FASTCALL ReadSmokeFireChance(FILE* pF, tSmoke_fire_chance* pSmoke_fire_chance) {
    pSmoke_fire_chance->probability_fire = GetAnInt(pF);
    if (pSmoke_fire_chance->probability_fire != 0) {
        pSmoke_fire_chance->count_fire_columns = GetAnInt(pF);
        GetPairOfInts(pF, &pSmoke_fire_chance->min_smokiness, &pSmoke_fire_chance->max_smokiness);
    }
}

br_actor* C2_HOOK_FASTCALL LoadActorFromRace(const char *pName) {
    tPath_name path;
    PathCat(path, gSmashable_track_environment_path, pName);
    return BrActorLoad(path);
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004ee5e0
// FUNCTION: CARMA2_SW 0x004ea2b0
// FUNCTION: CARMA2_CHEAT 0x004f4280
void C2_HOOK_FASTCALL ReadSpillData(FILE* pF, tSlick_spec* pSlick_spec) {
    char s[256];
    float f1;
    float f2;
    float f3;

    GetAString(pF, s);
    if (strcmp(s, "none") != 0) {
        pSlick_spec->material = BrMaterialFind(s);
        if (pSlick_spec->material == NULL) {
            FatalError(kFatalError_CannotFindSmashMaterial_S, s);
        }
#ifdef REC2_HW
        AddFogificateMaterial(pSlick_spec->material);
#endif
        GetThreeFloats(pF, &f2, &f3, &f1);
        pSlick_spec->field_0x0 = (int)f2;
        pSlick_spec->field_0xc = f3;
        pSlick_spec->field_0x10 = f1;
        GetThreeFloats(pF, &f1, &f3, &f2);
        pSlick_spec->field_0x14 = f1;
        pSlick_spec->field_0x4 = f3;
        pSlick_spec->field_0x8 = f2;
        GetPairOfFloats(pF, &f1, &f2);
        pSlick_spec->field_0x20 = f1;
        pSlick_spec->field_0x24 = f2;
        if (f2 != 0.0f) {
            GetPairOfFloats(pF, &f1, &f3);
            pSlick_spec->field_0x18 = f1;
            pSlick_spec->field_0x1c = f3;
            GetAString(pF, s);
            pSlick_spec->material2 = BrMaterialFind(s);
            if (pSlick_spec->material2 == NULL) {
                FatalError(kFatalError_CannotFindSmashMaterial_S, s);
            }
#ifdef REC2_HW
            AddFogificateMaterial(pSlick_spec->material2);
#endif
        }
    } else {
        pSlick_spec->material = NULL;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004ee780
// FUNCTION: CARMA2_SW 0x004ea420
// FUNCTION: CARMA2_CHEAT 0x004f4420
void C2_HOOK_FASTCALL ReadExplosion(FILE* pF, tExplosion_animation* pAnimation) {
    int i;
    int j;
    char s[256];
    tExplosion_animation_group* group;
    float f1, f2;
    int d1, d2;

    C2_HOOK_BUG_ON(sizeof(tExplosion_animation_group) != 0x44);
    C2_HOOK_BUG_ON(sizeof(tExplosion_animation_frame) != 8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tExplosion_animation_group, count_frames, 0x4);
    C2_HOOK_BUG_ON(REC2_ASIZE(gExplosion_rotate_names) != 2);

    pAnimation->count_groups = GetAnInt(pF);
    if (pAnimation->count_groups == 0) {
        return;
    }
    pAnimation->groups = BrMemAllocate(pAnimation->count_groups * sizeof(tExplosion_animation_group), kMem_explosion_data);
    for (i = 0, group = pAnimation->groups; i < pAnimation->count_groups; i++, group++) {
        GetPairOfInts(pF, &d1, &d2);
        group->min_count = (tU16)d1;
        group->max_count = (tU16)d2;
        GetPairOfFloats(pF, &f1, &f2);
        group->min_start_delay_ms = (tU16)(1000.0f * f1);
        group->max_start_delay_ms = (tU16)(1000.0f * f2);
        GetThreeFloats(pF, &group->offset.v[0], &group->offset.v[1], &group->offset.v[2]);
        GetPairOfFloats(pF, &group->min_xyz_factor.v[0], &group->max_xyz_factor.v[0]);
        GetPairOfFloats(pF, &group->min_xyz_factor.v[1], &group->max_xyz_factor.v[1]);
        GetPairOfFloats(pF, &group->min_xyz_factor.v[2], &group->max_xyz_factor.v[2]);
        GetPairOfFloats(pF, &f1, &f2);
        group->min_frametime_ms = (tU16)(1000.0f / f1);
        group->max_frametime_ms = (tU16)(1000.0f / f2);
        GetPairOfFloats(pF, &group->min_scaling_factor, &group->max_scaling_factor);
        group->rotate_modus = GetALineAndInterpretCommand(pF, gExplosion_rotate_names, REC2_ASIZE(gExplosion_rotate_names));
        group->count_frames = (tS16)GetAnInt(pF);
        group->frames = BrMemAllocate(group->count_frames * sizeof(tExplosion_animation_frame), kMem_explosion_data);
        for (j = 0; j < group->count_frames; j++) {
            group->frames[j].opacity = GetAScalar(pF);
            group->frames[j].opacity = 100.f;
            GetAString(pF, s);
            group->frames[j].map = BrMapFind(s);
            if (group->frames[j].map == NULL) {
                FatalError(kFatalError_CantLoadSmashPix_S, s);
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x004ee950
// FUNCTION: CARMA2_SW 0x004ea5f0
void C2_HOOK_FASTCALL FreeExplosionAnimation(tExplosion_animation* pAnimation) {
    int i;
    tExplosion_animation_group* group;

    if (pAnimation->count_groups != 0) {
        for (i = 0, group = pAnimation->groups; i < pAnimation->count_groups; i++, group++) {
            BrMemFree(group->frames);
        }
        BrMemFree(pAnimation->groups);
    }
}

// FUNCTION: CARMA2_HW 0x004eed70
// FUNCTION: CARMA2_SW 0x004eaa10
// FUNCTION: CARMA2_CHEAT 0x004f4a10
void C2_HOOK_FASTCALL ReadShrapnelSpec(FILE* pF, tShrapnel_spec* pShrapnel_specs, int* pShrapnel_count) {
    char s[256];
    char actor_name[256];
    br_actor* actor_buffer[50];
    br_bounds3 bounds;
    int i;
    int j;
    int k;
    tShrapnel_spec* spec;
    tSmashable_environment_name* noncar_name;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tShrapnel_spec, initial_speed, 0x4);
    C2_HOOK_STATIC_ASSERT_STRUCT_MEMBER_SIZE(tShrapnel_spec, initial_speed, 0x1c);
    C2_HOOK_BUG_ON(sizeof(br_actor*) != 4);
    C2_HOOK_BUG_ON(REC2_ASIZE(gShrapnel_type_names) != 4);
    C2_HOOK_BUG_ON(REC2_ASIZE(gInitial_position_type_names) != 3);
    C2_HOOK_BUG_ON(REC2_ASIZE(gInitial_position_sphere_where) != 2);

    *pShrapnel_count = GetAnInt(pF);
    for (i = 0, spec = pShrapnel_specs; i < *pShrapnel_count; i++, spec++) {
        spec->type = GetALineAndInterpretCommand(pF, gShrapnel_type_names, REC2_ASIZE(gShrapnel_type_names));
        if (spec->type == kShrapnelType_Abstract) {
            spec->type_info.abstract.count_materials = GetAnInt(pF);
            for (j = 0; j < spec->type_info.abstract.count_materials; j++) {
                GetAString(pF, s);
                spec->type_info.abstract.materials[j] = BrMaterialFind(s);
                if (spec->type_info.abstract.materials[j] == NULL) {
                    FatalError(kFatalError_CannotFindSmashMaterial_S, s);
                }
#ifdef REC2_HW
                AddFogificateMaterial(spec->type_info.abstract.materials[j]);
#endif
            }
            continue;
        }
        ReadShrapnelMovementSpec(pF, &spec->initial_speed);
        if (spec->type != kShrapnelType_Shards) {
            ReadShrapnelInitialPosition(pF, &spec->initial_pos);
        }
        if (spec->type != kShrapnelType_NonCars) {
            ReadShrapnelTimeInfo(pF, &spec->time_info);
        }
        switch (spec->type) {
        case kShrapnelType_Shards:
            spec->type_info.shard.field_0x4 = GetAScalar(pF);
            spec->type_info.shard.field_0x8 = GetAnInt(pF);
            GetAString(pF, s);
            spec->type_info.shard.material = BrMaterialFind(s);
            if (spec->type_info.shard.material == NULL) {
                FatalError(kFatalError_CannotFindSmashMaterial_S, s);
            }
#ifdef REC2_HW
            AddFogificateMaterial(spec->type_info.shard.material);
#endif
            spec->type_info.shard.material->flags = BR_MATF_TWO_SIDED;
            BrMatrix23Identity(&spec->type_info.shard.material->map_transform);
            BrMaterialUpdate(spec->type_info.shard.material, BR_MATU_ALL);
            break;
        case kShrapnelType_GhostParts:
            GetPairOfInts(pF, &spec->type_info.ghost.field_0x0, &spec->type_info.ghost.field_0x4);
            spec->type_info.ghost.count_actors = GetAnInt(pF);
            if (spec->type_info.ghost.count_actors > 0) {
                spec->type_info.ghost.actors = BrMemAllocate(spec->type_info.ghost.count_actors * sizeof(*spec->type_info.ghost.actors), kMem_smashable_env_info);
                spec->type_info.ghost.bounds_dx = 0.f;
                spec->type_info.ghost.bounds_dy = 0.f;
                for (j = 0; j < spec->type_info.ghost.count_actors; j++) {
                    GetAString(pF, s);
                    spec->type_info.ghost.actors[j] = LoadActorFromRace(s);
                    if (spec->type_info.ghost.actors[j] == NULL) {
                        FatalError(kFatalError_CannotFindSmashActorModel_S, s);
                    }
                    ProcessMaterials(spec->type_info.ghost.actors[j], AddFogificateMaterial);
                }
            } else {
                br_actor* actor;

                GetAString(pF, s);
                actor = LoadActorFromRace(s);
                if (actor == NULL) {
                    FatalError(kFatalError_CannotFindSmashActorModel_S, s);
                }
                ProcessMaterials(actor, AddFogificateMaterial);
                gShrapnel_child_count = 0;
                BrActorToBounds(&bounds, actor);
                spec->type_info.ghost.bounds_dx = bounds.max.v[0] - bounds.min.v[0];
                spec->type_info.ghost.bounds_dy = bounds.max.v[1] - bounds.min.v[1];
                BrActorEnum(actor, NoteChildren, actor_buffer);
                spec->type_info.ghost.count_actors = gShrapnel_child_count;
                spec->type_info.ghost.actors = BrMemAllocate(gShrapnel_child_count * sizeof(*spec->type_info.ghost.actors), kMem_smashable_env_info);
                for (j = 0; j < spec->type_info.ghost.count_actors; j++) {
                    BrActorRemove(actor_buffer[j]);
                    spec->type_info.ghost.actors[j] = actor_buffer[j];
                }
                BrActorFree(actor);
            }
            break;
        case kShrapnelType_NonCars: {
            br_actor* actor;

            GetPairOfInts(pF, &spec->type_info.noncar.amount_min, &spec->type_info.noncar.amount_max);
            ReadSmokeFireChance(pF, &spec->type_info.noncar.smoke_fire_change);
            GetAString(pF, s);
            actor = LoadActorFromRace(s);
            if (actor == NULL) {
                FatalError(kFatalError_CannotFindSmashActorModel_S, s);
            }
            ProcessMaterials(actor, AddFogificateMaterial);
            spec->type_info.noncar.count_actors = GetAnInt(pF);
            spec->type_info.noncar.actors = BrMemAllocate(spec->type_info.noncar.count_actors * sizeof(*spec->type_info.noncar.actors), kMem_smashable_env_info);
            for (j = 0; j < spec->type_info.noncar.count_actors; j++) {
                br_actor* sep_actor;
                br_actor* match_sep_actor;

                GetAString(pF, s);
                sep_actor = DRActorFindRecurse(actor, s);
                match_sep_actor = sep_actor;
                if (sep_actor == NULL) {
                    FatalError(kFatalError_CannotFindSmashActorModel_S, s);
                }
                for (k = 0; k < gCount_smashable_noncar_shrapnel_actors; k++) {
                    if (strcmp(gSmashable_noncar_shrapnel_actors[j]->identifier, sep_actor->identifier) == 0) {
                        match_sep_actor = gSmashable_noncar_shrapnel_actors[j];
                        break;
                    }
                }
                if (k == gCount_smashable_noncar_shrapnel_actors) {
                    if (gCount_smashable_noncar_shrapnel_actors < (int)REC2_ASIZE(gSmashable_noncar_shrapnel_actors)) {
                        gSmashable_noncar_shrapnel_actors[gCount_smashable_noncar_shrapnel_actors] = match_sep_actor;
                        gCount_smashable_noncar_shrapnel_actors++;
                    }
                    if (match_sep_actor != actor) {
                        BrActorRemove(match_sep_actor);
                    }
                }
                spec->type_info.noncar.actors[j] = match_sep_actor;
                GetAString(pF, s);
                for (k = 0, noncar_name = gSmashable_noncars; k < gCount_smashable_noncars; k++, noncar_name++) {
                    if (strcmp(s, *noncar_name) == 0) {
                        break;
                    }
                }
                if (k == gCount_smashable_noncars) {
                    strcpy(*noncar_name, s);
                    gCount_smashable_noncars++;
                }
                BrResFree(match_sep_actor->identifier);
                sprintf(actor_name, "&%c%c!bbbb.ACT", s[0], s[1]);
                match_sep_actor->identifier = BrResStrDup(match_sep_actor, actor_name);
            }
            if (spec->type_info.noncar.count_actors != 1 || spec->type_info.noncar.actors[0] != actor) {
                BrActorFree(actor);
            }
            break;
        }
        default:
            break;
        }
    }
}

// FUNCTION: CARMA2_HW 0x004ef460
// FUNCTION: CARMA2_SW 0x004eb0c0
// FUNCTION: CARMA2_CHEAT 0x004f5100
void C2_HOOK_FASTCALL LoadMinMax(FILE* pF, br_bounds3* pBounds) {
    float x1, x2;
    float y1, y2;
    float z1, z2;

    GetThreeFloats(pF, &x1, &y1, &z1);
    GetThreeFloats(pF, &x2, &y2, &z2);
    pBounds->min.v[0] = MIN(x1, x2);
    pBounds->min.v[1] = MIN(y1, y2);
    pBounds->min.v[2] = MIN(z1, z2);
    pBounds->max.v[0] = MAX(x1, x2);
    pBounds->max.v[1] = MAX(y1, y2);
    pBounds->max.v[2] = MAX(z1, z2);
}

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x004ef830
// FUNCTION: CARMA2_SW 0x004eb490
void C2_HOOK_FASTCALL FUN_004ef830(tCar_spec* pCar_spec, tCar_crush_smashable_part* pSmashable, undefined4 pArg3, int pLevel) {

    /* Unused */
    ActuallyRepairSmash(pCar_spec, pSmashable, pLevel);
}
#endif

// FreeExplosion

void C2_HOOK_FASTCALL ReadSpecialEffectsSpec(FILE* pF, tSpecial_effects_spec* pSpecial_effects) {

    ReadExplosion(pF, &pSpecial_effects->explosion_animation);
    ReadSpillData(pF, &pSpecial_effects->slick);
}

// ReadBounds

// FUNCTION: CARMA2_HW 0x004efce0
// FUNCTION: CARMA2_SW 0x004eb940
// FUNCTION: CARMA2_CHEAT 0x004f5980
inline void C2_HOOK_FASTCALL ReadNoncarSideEffects(FILE* pF, tNon_car_cuboid_activations* pNon_car_cuboid_activations) {
    int i;
    int time1;
    int time2;

    C2_HOOK_BUG_ON(sizeof(tNon_car_cuboid_activation) != 0x40);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNon_car_cuboid_activation, field_0x2, 0x2);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNon_car_cuboid_activation, field_0x4, 0x4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNon_car_cuboid_activation, field_0x8, 0x8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNon_car_cuboid_activation, bounds, 0xc);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNon_car_cuboid_activation, speed_info, 0x24);
    C2_HOOK_STATIC_ASSERT_STRUCT_MEMBER_SIZE(tNon_car_cuboid_activation, speed_info, 0x1c);
    C2_HOOK_BUG_ON(REC2_ASIZE(gPosition_type_names) != 2);

    pNon_car_cuboid_activations->count_activations = GetAnInt(pF);
    if (pNon_car_cuboid_activations->count_activations != 0) {
        pNon_car_cuboid_activations->activations = BrMemAllocate(pNon_car_cuboid_activations->count_activations * sizeof(tNon_car_cuboid_activation), kMem_smash_side_effects);
        for (i = 0; i < pNon_car_cuboid_activations->count_activations; i++) {
            GetPairOfInts(pF, &time1, &time2);
            pNon_car_cuboid_activations->activations[i].field_0x0 = (tS16)(1000 * time1);
            pNon_car_cuboid_activations->activations[i].field_0x2 = (tS16)(1000 * time2);
            pNon_car_cuboid_activations->activations[i].field_0x4 = GetALineAndInterpretCommand(pF, gPosition_type_names, REC2_ASIZE(gPosition_type_names));
            pNon_car_cuboid_activations->activations[i].field_0x8 = (tS8)GetAnInt(pF);
            LoadMinMax(pF, &pNon_car_cuboid_activations->activations[i].bounds);
            ReadShrapnelMovementSpec(pF, &pNon_car_cuboid_activations->activations[i].speed_info);
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004ef550
// FUNCTION: CARMA2_SW 0x004eb1b0
// FUNCTION: CARMA2_CHEAT 0x004f51f0
void C2_HOOK_FASTCALL ReadSmashSideEffects(FILE* pF, tShrapnel_side_effects* pShrapnel_side_effects) {
    int i;
    int i1;
    int i2;
    char s[256];

    pShrapnel_side_effects->count_side_effects = GetAnInt(pF);
    if (pShrapnel_side_effects->count_side_effects != 0) {
        pShrapnel_side_effects->side_effects = BrMemAllocate(pShrapnel_side_effects->count_side_effects * sizeof(tSmash_side_effect), kMem_smash_side_effects);
        for (i = 0; i < pShrapnel_side_effects->count_side_effects; i++) {
            GetPairOfInts(pF, &i1, &i2);
            pShrapnel_side_effects->side_effects[i].field_0x0 = 1000 * i1;
            pShrapnel_side_effects->side_effects[i].field_0x2 = 1000 * i2;
            GetAString(pF, s);
            strcpy(pShrapnel_side_effects->side_effects[i].field_0x8, s);
            if (strcmp(s, "*") == 0) {
                pShrapnel_side_effects->side_effects[i].field_0x28 = 0;
            } else if (s[0] == '*' && DRStricmp(s + strlen(s) - 4, ".MAT") == 0) {
                pShrapnel_side_effects->side_effects[i].field_0x28 = 1;
            } else if (s[0] == '*' && (DRStricmp(s + strlen(s) - 4, ".DAT") == 0 || DRStricmp(s + strlen(s) - 4, ".ACT") == 0)) {
                pShrapnel_side_effects->side_effects[i].field_0x28 = 2;
            } else if (DRStricmp(s, "&*") == 0) {
                pShrapnel_side_effects->side_effects[i].field_0x28 = 3;
            } else if (s[0] == '&' && s[1] >= '0' && s[1] <= '9') {
                pShrapnel_side_effects->side_effects[i].field_0x28 = 6;
            } else if (DRStricmp(s + strlen(s) - 4, ".MAT") == 0) {
                pShrapnel_side_effects->side_effects[i].field_0x28 = 4;
            } else if (DRStricmp(s + strlen(s) - 4, ".DAT") == 0 || DRStricmp(s + strlen(s) - 4, ".ACT") == 0) {
                pShrapnel_side_effects->side_effects[i].field_0x28 = 5;
            } else {
                pShrapnel_side_effects->side_effects[i].field_0x28 = 0;
            }
            pShrapnel_side_effects->side_effects[i].field_0x4 = GetALineAndInterpretCommand(pF, gPosition_type_names, REC2_ASIZE(gPosition_type_names));
            LoadMinMax(pF, &pShrapnel_side_effects->side_effects[i].bounds);
            pShrapnel_side_effects->side_effects[i].field_0x44 = GetALineAndInterpretCommand(pF, gSmash_side_effect_direction_names, REC2_ASIZE(gSmash_side_effect_direction_names));
            pShrapnel_side_effects->side_effects[i].field_0x48 = GetAScalar(pF);
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

void C2_HOOK_FASTCALL ReadSideEffects(FILE* pF, tSide_effects* pSide_effects) {

    ReadNoncarSideEffects(pF, &pSide_effects->activations);
    ReadSmashSideEffects(pF, &pSide_effects->side_effects);
    pSide_effects->extension_flags = GetAnInt(pF);
    if (pSide_effects->extension_flags & 0x1) {
        ReadLightingInformation(pF, &pSide_effects->extension_arg);
    }
    pSide_effects->room_turn_on_code = GetAnInt(pF);
}

inline void C2_HOOK_FASTCALL ReadLightingInformation(FILE* pF, int* pLighting_information) {
    *pLighting_information = GetAnInt(pF);
}

void C2_HOOK_FASTCALL ReadAward(FILE* pF, tAward_info* pAward_info) {

    pAward_info->frequency = GetALineAndInterpretCommand(pF, gRepeatability_names, REC2_ASIZE(gRepeatability_names));
    if (pAward_info->frequency != kRepeatability_None) {
        pAward_info->field_0x4 = GetAScalar(pF);
        pAward_info->field_0x8 = GetAScalar(pF);
        pAward_info->field_0xc = GetAnInt(pF);
        pAward_info->field_0x10 = GetAnInt(pF);
    }
}

void C2_HOOK_FASTCALL ReadVariableChanges(FILE* pF, tVariable_changes* pVariable_changes) {
    int i;
    int d2;
    int d1;

    pVariable_changes->count = GetAnInt(pF);
    for (i = 0; i < pVariable_changes->count; i++) {
        GetPairOfInts(pF, &d1, &d2);
        pVariable_changes->runtime_changes[i].field_0x2 = d1;
        pVariable_changes->runtime_changes[i].field_0x0 = d2;
    }
}

void C2_HOOK_FASTCALL ReadConnotations(FILE* pF, tConnotations* pConnotations, tBrender_storage* pStorage) {

    ReadSmashSounds(pF, pConnotations, pStorage);
    ReadShrapnelSpec(pF, pConnotations->shrapnel, &pConnotations->count_shrapnel);
    ReadSpecialEffectsSpec(pF, &pConnotations->special_effects);
    ReadSideEffects(pF, &pConnotations->side_effects);
    ReadAward(pF, &pConnotations->award);
    ReadVariableChanges(pF, &pConnotations->variable_changes);
}

// FUNCTION: CARMA2_HW 0x004eea20
// FUNCTION: CARMA2_SW 0x004ea6c0
// FUNCTION: CARMA2_CHEAT 0x004f46c0
void C2_HOOK_FASTCALL ReadSmashLevels(FILE* pF, tSmashable_level** pSmashable_levels, int* pCount_smashable_levels, int pIs_texture_change, tBrender_storage* pBrender_storage) {
    char s[256];
    int i;
    int j;
    tSmashable_level* level;

    C2_HOOK_BUG_ON(REC2_ASIZE(gSmashable_collision_type_names) != 3);

    GetAString(pF, s);
    *pCount_smashable_levels = GetAnInt(pF) + 1;
    AllocateSmashLevels(pSmashable_levels, *pCount_smashable_levels);
    (*pSmashable_levels)[0].pixelmaps[0] = BrMapFind(s);
    if ((*pSmashable_levels)[0].pixelmaps[0] == NULL) {
        FatalError(kFatalError_CantLoadSmashPix_S, s);
    }
    (*pSmashable_levels)[0].connotations.count_shrapnel = 0;
    (*pSmashable_levels)[0].trigger_threshold = 0.0f;
    for (i = 0, level = *pSmashable_levels + 1; i < *pCount_smashable_levels - 1; i++, level++) {
        level->trigger_threshold = GetAScalar(pF);
        level->flags = GetAnInt(pF);
        if (pIs_texture_change) {
            level->collision_type = GetALineAndInterpretCommand(pF, gSmashable_collision_type_names, REC2_ASIZE(gSmashable_collision_type_names));
        }
        ReadConnotations(pF, &level->connotations, pBrender_storage);
        level->count_pixelmaps = GetAnInt(pF);
        for (j = 0; j < level->count_pixelmaps; j++) {
            GetAString(pF, s);
            level->pixelmaps[j] = BrMapFind(s);
            if (level->pixelmaps[j] == NULL) {
                FatalError(kFatalError_CantLoadSmashPix_S, s);
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x004ee990
// FUNCTION: CARMA2_SW 0x004ea630
// FUNCTION: CARMA2_CHEAT 0x004f4630
void C2_HOOK_FASTCALL ReadSmashableData(FILE* pF, tCar_crush_buffer_entry* pCar_crush_buffer_entry, tBrender_storage* pBrender_storage) {
    int i;
    tCar_crush_smashable_part* smashable;

    pCar_crush_buffer_entry->count_smashables = (tU16)GetAnInt(pF);
    C2_HOOK_BUG_ON(sizeof(tCar_crush_smashable_part) != 124);
    pCar_crush_buffer_entry->smashables = BrMemAllocate(pCar_crush_buffer_entry->count_smashables * sizeof(tCar_crush_smashable_part), kMem_smashable_info);
    for (i = 0, smashable = pCar_crush_buffer_entry->smashables; i < pCar_crush_buffer_entry->count_smashables; i++, smashable++) {
        GetAString(pF, smashable->material_name);
        smashable->funk = -1;
        ReadSmashLevels(pF, &smashable->levels, &smashable->count_smashable_levels, 0, pBrender_storage);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004ef840
// FUNCTION: CARMA2_SW 0x004eb4a0
// FUNCTION: CARMA2_CHEAT 0x004f54e0
void C2_HOOK_FASTCALL ActuallyRepairSmash(tCar_spec* pCar_spec, tCar_crush_smashable_part* pSmashable, int pLevel) {
    br_pixelmap* texture;

    pSmashable->field_0x4c = pLevel;
    texture = pSmashable->levels[pLevel].pixelmaps[IRandomBetween(0, pSmashable->levels[pLevel].count_pixelmaps - 1)];
    PipeSingleSmashTextureChange(pCar_spec, pSmashable->funk_material, texture);
    pSmashable->funk_material->user = texture;
    if (pCar_spec->field_0x1960 == NULL) {
        pSmashable->funk_material->colour_map = texture;
    }
    BrMaterialUpdate(pSmashable->funk_material, BR_MATU_COLOURMAP);
    MungeInternalCarGlass(pCar_spec);
    if (pLevel == 0 && pSmashable->funk >= 0) {
        EnableFunkotronic(pSmashable->funk);
    }
    if (pCar_spec != NULL && pCar_spec->driver == eDriver_local_human && gProgram_state.racing) {
        DRS3StartSound(gCar_outlet, eSoundId_SmashRepair);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

inline void C2_HOOK_FASTCALL KillFragment(tSmash_vertex* pFragment) {

    BrActorRemove(pFragment->actor);
    pFragment->end_time = 0;
}

void C2_HOOK_FASTCALL AddRepairAnimationToQueue(tCar_spec* pCar_spec, tCar_crush_smashable_part* pSmashable) {
    int free_index;
    int i;

    free_index = -1;
    for (i = 0; i < (int)REC2_ASIZE(gRepair_animations); i++) {
        if (gRepair_animations[i].field_0x0 == (void*)pSmashable) {
            free_index = i;
            break;
        }
    }
    if (free_index < 0) {
        for (i = 0; i < (int)REC2_ASIZE(gRepair_animations); i++) {
            if (gRepair_animations[i].field_0x0 == NULL) {
                free_index = i;
                break;
            }
        }
    }
    if (free_index >= 0) {
        gRepair_animations[i].field_0x0 = pSmashable;
        gRepair_animations[i].field_0x4 = GetTotalTime();
        gRepair_animations[i].field_0x8 = pCar_spec;
    }
}

// FUNCTION: CARMA2_HW 0x004ef910
// FUNCTION: CARMA2_SW 0x004eb570
// FUNCTION: CARMA2_CHEAT 0x004f55b0
void C2_HOOK_FASTCALL RepairSmash(tCar_spec* pCar_spec, tCar_crush_buffer_entry* pSmash_data) {
    tCar_crush_smashable_part* smashable;
    int i;

    smashable = pSmash_data->smashables;
    for (i = 0; i < pSmash_data->count_smashables; i++, smashable++) {
        if (smashable->field_0x4c != 0) {
            ActuallyRepairSmash(pCar_spec, smashable, smashable->field_0x4c - 1);
            AddRepairAnimationToQueue(pCar_spec, smashable);
        }
    }
}

// FUNCTION: CARMA2_HW 0x004ef9c0
// FUNCTION: CARMA2_SW 0x004eb620
// FUNCTION: CARMA2_CHEAT 0x004f5660
void C2_HOOK_FASTCALL TotallyRepairSmash(tCar_spec* pCar_Spec, tCar_crush_buffer_entry* pSmash_data) {
    tCar_crush_smashable_part* smashable = pSmash_data->smashables;
    int i;

    for (i = 0; i < pSmash_data->count_smashables; i++, smashable++) {
        if (smashable->field_0x4c != 0) {
            ActuallyRepairSmash(pCar_Spec, smashable, 0);
        }
    }
}


static void C2_HOOK_FASTCALL InitGlassFragments(void) {
    int i;
    tSmash_vertex* smash_vertex;

    C2_HOOK_BUG_ON(REC2_ASIZE(gSmash_glass_fragments) != 200);
    C2_HOOK_BUG_ON(REC2_ASIZE(gDecals) != 50);

    for (i = REC2_ASIZE(gSmash_glass_fragments), smash_vertex = gSmash_glass_fragments; i > 0; i--, smash_vertex++) {
        smash_vertex->actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
        smash_vertex->actor->model = BrModelAllocate(NULL, 3, 1);
        smash_vertex->actor->model->faces[0].vertices[0] = 0;
        smash_vertex->actor->model->faces[0].vertices[1] = 1;
        smash_vertex->actor->model->faces[0].vertices[2] = 2;
        smash_vertex->actor->model->flags |= BR_MODF_UPDATEABLE;
        BrModelAdd(smash_vertex->actor->model);
        smash_vertex->model = smash_vertex->actor->model;
        smash_vertex->actor->render_style = BR_RSTYLE_FACES;
        smash_vertex->end_time = 0;
    }
}

static void C2_HOOK_FASTCALL InitDecals(void) {
    int i;
    tDecal* smash_quad;

    for (i = REC2_ASIZE(gDecals), smash_quad = gDecals; i > 0; i--, smash_quad++) {
        smash_quad->actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
        smash_quad->actor->model = BrModelAllocate(NULL, 4, 2);
        smash_quad->actor->model->faces[0].vertices[0] = 0;
        smash_quad->actor->model->faces[0].vertices[1] = 1;
        smash_quad->actor->model->faces[0].vertices[2] = 3;
        smash_quad->actor->model->faces[1].vertices[0] = 0;
        smash_quad->actor->model->faces[1].vertices[1] = 3;
        smash_quad->actor->model->faces[1].vertices[2] = 2;
        smash_quad->actor->model->flags |= BR_MODF_UPDATEABLE;
        BrModelAdd(smash_quad->actor->model);
        smash_quad->actor->render_style = BR_RSTYLE_FACES;
        smash_quad->time = 0;
    }
}

void C2_HOOK_FASTCALL RemoveAllDecals(void) {
    int i;
    tDecal* decal;
    for (i = REC2_ASIZE(gDecals), decal = gDecals; i != 0; i--, decal++) {
        if (decal->time != 0) {
            BrActorRemove(decal->actor);
        }
        decal->time = 0;
    }
}

// FUNCTION: CARMA2_HW 0x004efa00
// FUNCTION: CARMA2_SW 0x004eb660
// FUNCTION: CARMA2_CHEAT 0x004f56a0
void C2_HOOK_FASTCALL ReadPowerupSmash(FILE* pF) {

    memset(&gPowerup_pickup_smashable, 0, sizeof(gPowerup_pickup_smashable));
    ReadConnotations(pF, &gPowerup_pickup_smashable.mode_data.shrapnel.connotations, &gTrack_storage_space);
    gPowerup_pickup_smashable.trigger_type = kSmashableTrigger_Model | kSmashableTrigger_Number;
    gPowerup_pickup_smashable.mode = kSmashableMode_Remove;

    memset(&gPowerup_respawn_smashable, 0, sizeof(gPowerup_respawn_smashable));
    ReadConnotations(pF, &gPowerup_respawn_smashable.mode_data.shrapnel.connotations, &gTrack_storage_space);
    gPowerup_respawn_smashable.trigger_type = kSmashableTrigger_Model | kSmashableTrigger_Number;
    gPowerup_respawn_smashable.mode = kSmashableMode_Remove;

    memset(&gUnknown_smashable_006a3660, 0, sizeof(gUnknown_smashable_006a3660));
    gUnknown_smashable_006a3660.trigger_type = kSmashableTrigger_Model | kSmashableTrigger_Number;
    gUnknown_smashable_006a3660.mode = kSmashableMode_Remove;
}

// FUNCTION: CARMA2_HW 0x004efe00
// FUNCTION: CARMA2_SW 0x004eba60
// FUNCTION: CARMA2_CHEAT 0x004f5aa0
void C2_HOOK_FASTCALL InitSmashing(void) {

    InitGlassFragments();
    InitDecals();
}

inline void C2_HOOK_FASTCALL VerySimpleRotate(br_scalar pDt, br_matrix34* pMatrix, br_vector3* pOmega) {
    br_scalar omega;
    br_vector3 axis;
    br_vector3 pos;

    omega = BrVector3Length(pOmega);
    axis.v[0] = pOmega->v[0] / omega;
    axis.v[1] = pOmega->v[1] / omega;
    axis.v[2] = pOmega->v[2] / omega;
    if (fabs(omega * pDt) >= 0.0001) {
        pos.v[0] = pMatrix->m[3][0];
        pos.v[1] = pMatrix->m[3][1];
        pos.v[2] = pMatrix->m[3][2];
        pMatrix->m[3][0] = 0.0f;
        pMatrix->m[3][1] = 0.0f;
        pMatrix->m[3][2] = 0.0f;
        BrMatrix34PostRotate(pMatrix, BrRadianToAngle(omega * pDt), &axis);
        pMatrix->m[3][0] = pos.v[0];
        pMatrix->m[3][1] = pos.v[1];
        pMatrix->m[3][2] = pos.v[2];
    }
}

// FUNCTION: CARMA2_HW 0x004eff30
// FUNCTION: CARMA2_SW 0x004ebb90
// FUNCTION: CARMA2_CHEAT 0x004f5bd0
void C2_HOOK_FASTCALL DoFragMovement(tSmash_vertex* pFragment, tU32 pTime, float pDelta_time) {
    float f_dt;
    br_vector3 move;

    f_dt = pDelta_time / 1000.0f;
    if (f_dt != 0.0f && pFragment->field_0x34 == 0) {
        move.v[0] = pFragment->v.v[0] * f_dt;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'float ', possible loss of data
#endif
        move.v[1] = pFragment->v.v[1] * f_dt - GRAVITY_D / 2 * gGravity_multiplier * f_dt * f_dt;
        move.v[2] = pFragment->v.v[2] * f_dt;
        pFragment->actor->t.t.translate.t.v[0] += move.v[0] / WORLD_SCALE_D;
        pFragment->actor->t.t.translate.t.v[1] += move.v[1] / WORLD_SCALE_D;
        pFragment->actor->t.t.translate.t.v[2] += move.v[2] / WORLD_SCALE_D;
        pFragment->v.v[1] -= f_dt * gGravity_multiplier * GRAVITY_D;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
        VerySimpleRotate(f_dt, &pFragment->actor->t.t.mat, &pFragment->omega);
    }
    if (pTime >= pFragment->field_0x10) {
        pFragment->actor->render_style = BR_RSTYLE_NONE;
    } else {
        pFragment->actor->render_style = BR_RSTYLE_FACES;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004f0150
// FUNCTION: CARMA2_SW 0x004ebdb0
// FUNCTION: CARMA2_CHEAT 0x004f5df0
void C2_HOOK_FASTCALL MungeGlassFragments2(int pEnd_race) {
    // GLOBAL: CARMA2_HW 0x006a7fc0
    // GLOBAL: CARMA2_SW 0x006a2020
    // GLOBAL: CARMA2_CHEAT 0x006afb38
    static int prev_glass_munge;
    int i;
    int j;
    tU32 the_time;
    float delta;
    tU32 id;
    tSmash_vertex* fragment;
    tSmash_vertex* other;

    the_time = GetTotalTime();
    if (prev_glass_munge != 0) {
        delta = (float)the_time - (float)prev_glass_munge;
        for (i = 0, fragment = gSmash_glass_fragments; i < (int)REC2_ASIZE(gSmash_glass_fragments); i++, fragment++) {
            if (fragment->end_time == 0) {
                continue;
            }
            if (!pEnd_race && (the_time < fragment->end_time || (gAction_replay_mode && ARGetReplayRate() <= 0.0f)) && the_time >= fragment->field_0xc) {
                DoFragMovement(fragment, the_time, delta);
                if (fragment->field_0x34) {
                    fragment->field_0x34 = 0;
                }
                fragment->time_last_move = the_time;
            } else {
                id = fragment->field_0x18;
                if (the_time >= fragment->end_time) {
                    if ((int)id >= 0) {
                        PipeSingleShrapnelShower(id, fragment->time_last_move, 0, 0, NULL, NULL, 0.0f, NULL, NULL, 0, NULL, 0, NULL, NULL, NULL);
                    } else if (id & 0x40000000) {
                        PipeSingleGibShower(id, fragment->time_last_move, 0, 0.0f, 0, NULL, NULL, NULL);
                    } else {
                        PipeSingleBloodSpurt(id, fragment->time_last_move, 0, NULL, NULL, NULL);
                    }
                }
                for (j = 0, other = gSmash_glass_fragments; j < (int)REC2_ASIZE(gSmash_glass_fragments); j++, other++) {
                    if (other->end_time != 0 && other->field_0x18 == id) {
                        KillFragment(other);
                    }
                }
            }
        }
    }
    prev_glass_munge = the_time;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

void C2_HOOK_FASTCALL MungeAnimationRepairs(void) {
    tU32 the_time;
    tRepair_animation* animation;
    tCar_crush_smashable_part* smashable;
    int i;

    the_time = GetTotalTime();
    for (i = 0; i < (int)REC2_ASIZE(gRepair_animations); i++) {
        animation = &gRepair_animations[i];
        if (animation->field_0x0 != NULL && the_time - animation->field_0x4 >= 150) {
            smashable = (tCar_crush_smashable_part*)animation->field_0x0;
            if (smashable->field_0x4c != 0) {
                ActuallyRepairSmash((tCar_spec*)animation->field_0x8, smashable, smashable->field_0x4c - 1);
                animation->field_0x4 += 150;
            }
            if (smashable->field_0x4c == 0) {
                animation->field_0x0 = NULL;
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x004f00f0
// FUNCTION: CARMA2_SW 0x004ebd50
// FUNCTION: CARMA2_CHEAT 0x004f5d90
void C2_HOOK_FASTCALL MungeGlassFragments(void) {

    MungeGlassFragments2(0);
    MungeAnimationRepairs();
}

void C2_HOOK_FASTCALL KillAllGlassFragments(void) {
    MungeGlassFragments2(1);
}

// FUNCTION: CARMA2_HW 0x004f02b0
// FUNCTION: CARMA2_SW 0x004ebf10
// FUNCTION: CARMA2_CHEAT 0x004f5f50
void C2_HOOK_FASTCALL CleanUpSmashStuff(void) {

    KillAllGlassFragments();
    RemoveAllDecals();
    RemoveAllExplosionettes();
}

// FUNCTION: CARMA2_HW 0x004f0310
// FUNCTION: CARMA2_SW 0x004ebf70
// FUNCTION: CARMA2_CHEAT 0x004f5fb0
void C2_HOOK_FASTCALL DisposeSmashData(tCar_crush_buffer_entry* pCrush_data) {
    int i;

    if (pCrush_data->smashables != NULL) {
        for (i = 0; i < pCrush_data->count_smashables; i++) {
            if (pCrush_data->smashables[i].field_0x70 != NULL) {
                BrMemFree(pCrush_data->smashables[i].field_0x70);
            }
            if (pCrush_data->smashables[i].field_0x78 != NULL) {
                BrMemFree(pCrush_data->smashables[i].field_0x78);
            }
            if (pCrush_data->smashables[i].levels != NULL) {
                BrMemFree(pCrush_data->smashables[i].levels);
            }
        }
        BrMemFree(pCrush_data->smashables);
    }
}

/* FIXME: parameter types and names are guesses, see DoShrapnel */
// FUNCTION: CARMA2_HW 0x004f0380
// FUNCTION: CARMA2_SW 0x004ebfe0
// FUNCTION: CARMA2_CHEAT 0x004f6020
void C2_HOOK_FASTCALL DoBackwardShrapnel(tU32 pTime_now, tCar_crush_smashable_part* pSmashable, tShrapnel_spec* pShrapnel, int pArg3, br_vector3* pArg4, br_vector3* pArg5, br_vector3* pArg6, br_actor* pActor, tU32 pTime, uintptr_t pId, br_matrix34* pMat, br_bounds3* pBounds, br_vector3* pArg12, float pArg13, br_vector3* pArg14) {
    int i;
    float dt;
    tSmash_vertex* fragment;

    DoShrapnel(pSmashable, pShrapnel, pArg3, pArg4, pArg5, pArg6, pActor, pTime, pId, pMat, pBounds, pArg12, pArg13, pArg14, 0);
    dt = (float)(pTime_now - pTime);
    for (i = 0, fragment = gSmash_glass_fragments; i < (int)REC2_ASIZE(gSmash_glass_fragments); i++, fragment++) {
        if (fragment->end_time != 0 && fragment->field_0x18 == pId) {
            fragment->field_0x34 = 0;
            DoFragMovement(fragment, GetTotalTime(), dt);
            fragment->field_0x34 = 1;
        }
    }
}

// FUNCTION: CARMA2_HW 0x004f0430
// FUNCTION: CARMA2_SW 0x004ec090
// FUNCTION: CARMA2_CHEAT 0x004f60d0
void C2_HOOK_FASTCALL InitRepairAnimations(void) {
    int i;

    C2_HOOK_BUG_ON(sizeof(tRepair_animation) != 0xc);
    C2_HOOK_BUG_ON(REC2_ASIZE(gRepair_animations) != 25);

    for (i = 0; i < (int)REC2_ASIZE(gRepair_animations); i++) {
        gRepair_animations[i].field_0x0 = NULL;
    }
}

// FUNCTION: CARMA2_HW 0x004f3560
// FUNCTION: CARMA2_SW 0x004ef1c0
// FUNCTION: CARMA2_CHEAT 0x004f9200
void C2_HOOK_FASTCALL SplondificatalizeIdentifier(void* pOwner, char **pIdentifier, int pIndex) {
    char s[64];
    char s2[64];
    int len;

    strcpy(s, *pIdentifier);
    len = (int)strlen(s);
    if (len < 4) {
        sprintf(s, "Smash material %s has a name that is less than 4 characters long", *pIdentifier);
        PDFatalError(s);
    }
    strcpy(s2, &s[len - 4]);
    sprintf(&s[len - 4], "        ");
    sprintf(&s[5], "%cx", '|');
    s[6] = (char)(pIndex + 1);
    strcat(s, s2);
    s[11] = '\0';
    if (strlen(*pIdentifier) < 12) {
        BrResFree(*pIdentifier);
        *pIdentifier = BrResStrDup(pOwner, s);
    } else {
        strcpy(*pIdentifier, s);
    }
}

inline void C2_HOOK_FASTCALL ReadSmashReplace(tSmashReplace* pReplace, FILE* pF) {
    char s[256];

    GetAString(pF, s);
    pReplace->model = BrModelFind(s);
    if (pReplace->model == NULL) {
        FatalError(kFatalError_CannotFindSmashActorModel_S, s);
    }
    ReadSmokeFireChance(pF, &pReplace->smoke_fire_chance);
}

inline void C2_HOOK_FASTCALL ReadSmashTexture(tSmashable_item_spec* pSpec, tSmashable_item_spec_texture_change* pChange, FILE* pF) {
    char s[256];

    pChange->levels = NULL;
#ifdef REC2_FIX_BUGS
    s[0] = '\0';
#endif
    strcpy(pChange->name, s);
    pChange->field_0x40 = -1;
    pChange->trigger = pSpec->trigger_object;
    pChange->field_0x4c = 0;
    pChange->field_0x40 = -1;
    pChange->field_0x6c = 0;
    pChange->field_0x70 = NULL;
    pChange->field_0x74 = 0;
    pChange->field_0x78 = NULL;
    pChange->field_0x54 = 0.0f;
    pChange->field_0x58 = 0.0f;
    pChange->field_0x5c = 0.0f;
    pChange->field_0x60 = 1.0f;
    pChange->field_0x64 = 0.0f;
    pChange->field_0x68 = 0.0f;
    ReadSmashLevels(pF, &pChange->levels, &pChange->count_levels, pSpec->mode == kSmashableMode_TextureChange, &gTrack_storage_space);
}

// FUNCTION: CARMA2_HW 0x004f0450
// FUNCTION: CARMA2_SW 0x004ec0b0
// FUNCTION: CARMA2_CHEAT 0x004f60f0
void C2_HOOK_FASTCALL ReadSmashableEnvironment(FILE* pF, const char* pPath) {
    int i;
    tSmashable_item_spec* spec;
    char s[256];

    gCount_smashable_noncars = 0;
    gCount_smashable_noncar_shrapnel_actors = 0;
    gSmashable_noncars = BrMemAllocate(100 * sizeof(tSmashable_environment_name), kMem_smashable_env_info);
    gCount_track_smashable_environment_specs = GetAnInt(pF);
    gCount_track_smashable_environment_specs_2 = gCount_track_smashable_environment_specs;
    gCapacity_track_smashable_environment_specs = 5 * (gCount_track_smashable_environment_specs + 30);
    gTrack_smashable_environment_specs = BrMemAllocate(gCapacity_track_smashable_environment_specs * sizeof(tSmashable_item_spec), kMem_smashable_env_info);
    gSmashable_track_environment_path = pPath;
    memset(gSmashable_track_indexable_triggers, 0, sizeof(gSmashable_track_indexable_triggers));
    for (i = 0, spec = gTrack_smashable_environment_specs; i < gCount_track_smashable_environment_specs; i++, spec++) {
        spec->flags = GetAnInt(pF);
        spec->field_0x10 = 0;
        GetAString(pF, s);
        if (s[0] == '&' && s[1] >= '0' && s[1] <= '9' && s[3] == '\0') {
            spec->trigger_type = kSmashableTrigger_Number;
        } else if (s[0] == '&' || strstr(s, ".DAT") != NULL || strstr(s, ".dat") != NULL || strstr(s, ".ACT") != NULL || strstr(s, ".act") != NULL) {
            spec->trigger_type = kSmashableTrigger_Model;
        } else {
            spec->trigger_type = kSmashableTrigger_Material;
        }
        switch (spec->trigger_type) {
        case kSmashableTrigger_Material:
            spec->trigger_object.material = BrMaterialFind(s);
            if (spec->trigger_object.material == NULL) {
                FatalError(kFatalError_CannotFindSmashMaterial_S, s);
            }
            break;
        case kSmashableTrigger_Model:
            spec->trigger_object.model = BrModelFind(s);
            if (spec->trigger_object.model == NULL) {
                FatalError(kFatalError_CannotFindSmashModel_S, s);
            }
            break;
        case kSmashableTrigger_Number:
            spec->trigger_object.number.field_0x0 = (s[1] - '0') * 10 + (s[2] - '0');
            spec->trigger_object.number.field_0x1 = GetAnInt(pF);
            gSmashable_track_indexable_triggers[spec->trigger_object.number.field_0x0] = spec;
            break;
        }
        spec->mode = GetALineAndInterpretCommand(pF, gSmashable_item_mode_names, REC2_ASIZE(gSmashable_item_mode_names));
        if (spec->mode == kSmashableMode_Decal || spec->mode == kSmashableMode_TextureChange) {
            ReadSmashTexture(spec, &spec->mode_data.texture_change, pF);
        } else {
            spec->mode_data.shrapnel.removal_threshold = GetAScalar(pF);
            ReadConnotations(pF, &spec->mode_data.shrapnel.connotations, &gTrack_storage_space);
        }
        if (spec->mode != kSmashableMode_Remove && spec->mode == kSmashableMode_ReplaceModel) {
            ReadSmashReplace(&spec->replace, pF);
        }
        GetAnInt(pF);
        GetAnInt(pF);
        GetAnInt(pF);
        GetAnInt(pF);
        spec->field_0x2d8 = 0;
        spec->field_0x2d4 = 0;
        spec->field_0x2dc = 0;
    }
    for (; i < gCapacity_track_smashable_environment_specs; i++, spec++) {
        spec->trigger_type = -1;
    }
}

// FUNCTION: CARMA2_HW 0x004f0940
// FUNCTION: CARMA2_SW 0x004ec5a0
// FUNCTION: CARMA2_CHEAT 0x004f65e0
void C2_HOOK_FASTCALL DisposeSmashEnvNonCars(void) {

    BrMemFree(gSmashable_noncars);
}

// FUNCTION: CARMA2_HW 0x004f0960
// FUNCTION: CARMA2_SW 0x004ec5c0
// FUNCTION: CARMA2_CHEAT 0x004f6600
void C2_HOOK_FASTCALL DisposeSmashableEnvironment(void) {
    int i;
    tSmashable_item_spec* smash;

    C2_HOOK_BUG_ON(sizeof(tSmashable_item_spec) != 0x2e0);

    for (i = 0, smash = gTrack_smashable_environment_specs; i < gCount_track_smashable_environment_specs; i++, smash++) {
        FreeEnvSmash(smash);
    }
    if (gCount_track_smashable_environment_specs != 0) {
        BrMemFree(gTrack_smashable_environment_specs);
    }
    if (gNet_mode == eNet_mode_host) {
        BrMemFree(gNet_host_smashes);
    }
}

// CloneMemory

// CloneEnvSmash

// FUNCTION: CARMA2_HW 0x004f09c0
// FUNCTION: CARMA2_SW 0x004ec620
// FUNCTION: CARMA2_CHEAT 0x004f6660
void C2_HOOK_FASTCALL FreeEnvSmash(tSmashable_item_spec* pSmash) {
    int i;

    C2_HOOK_BUG_ON(sizeof(tSmashable_level) != 0x2c4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tSmashable_level, connotations, 0x14);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tSmashable_item_spec_texture_change, count_levels, 0x48);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tSmashable_item_spec_texture_change, levels, 0x50);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tSmashable_item_spec_texture_change, field_0x70, 0x70);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tSmashable_item_spec_texture_change, field_0x78, 0x78);

    if (pSmash->trigger_type != -1) {
        if ((pSmash->mode == kSmashableMode_Decal || pSmash->mode == kSmashableMode_TextureChange) && pSmash->mode_data.texture_change.levels != NULL) {
            if (pSmash->mode_data.texture_change.field_0x70 != NULL) {
                BrMemFree(pSmash->mode_data.texture_change.field_0x70);
            }
            if (pSmash->mode_data.texture_change.field_0x78 != NULL) {
                BrMemFree(pSmash->mode_data.texture_change.field_0x78);
            }
            for (i = 1; i < pSmash->mode_data.texture_change.count_levels; i++) {
                FreeConnotations(&pSmash->mode_data.texture_change.levels[i].connotations, pSmash->field_0x2dc);
            }
            BrMemFree(pSmash->mode_data.texture_change.levels);
        } else {
            FreeConnotations(&pSmash->mode_data.shrapnel.connotations, pSmash->field_0x2dc);
        }
        if (pSmash->flags & 0x80000000) {
            BrMaterialRemove(pSmash->trigger_object.material);
            BrMaterialFree(pSmash->trigger_object.material);
        }
    }
}

// FUNCTION: CARMA2_HW 0x004f0a80
// FUNCTION: CARMA2_SW 0x004ec6e0
// FUNCTION: CARMA2_CHEAT 0x004f6720
void C2_HOOK_FASTCALL FreeConnotations(tConnotations* pConnotations, int pKeep_actors) {
    int i;
    int j;
    tExplosion_animation_group* group;

    for (i = 0; i < pConnotations->count_shrapnel; i++) {
        if (pConnotations->shrapnel[i].type == kShrapnelType_GhostParts && !pKeep_actors) {
            for (j = 0; j < pConnotations->shrapnel[i].type_info.ghost.count_actors; j++) {
                BrActorFree(pConnotations->shrapnel[i].type_info.ghost.actors[j]);
            }
            BrMemFree(pConnotations->shrapnel[i].type_info.ghost.actors);
        } else if (pConnotations->shrapnel[i].type == kShrapnelType_NonCars && !pKeep_actors) {
            for (j = 0; j < pConnotations->shrapnel[i].type_info.noncar.count_actors; j++) {
                if (pConnotations->shrapnel[i].type_info.noncar.actors[j]->parent == NULL) {
                    BrActorFree(pConnotations->shrapnel[i].type_info.noncar.actors[j]);
                }
            }
            BrMemFree(pConnotations->shrapnel[i].type_info.noncar.actors);
        }
    }
    if (pConnotations->special_effects.explosion_animation.count_groups != 0) {
        for (i = 0, group = pConnotations->special_effects.explosion_animation.groups; i < pConnotations->special_effects.explosion_animation.count_groups; i++, group++) {
            BrMemFree(group->frames);
        }
        BrMemFree(pConnotations->special_effects.explosion_animation.groups);
    }
    if (pConnotations->side_effects.activations.count_activations != 0) {
        BrMemFree(pConnotations->side_effects.activations.activations);
    }
    if (pConnotations->side_effects.side_effects.count_side_effects != 0) {
        BrMemFree(pConnotations->side_effects.side_effects.side_effects);
    }
}

// FUNCTION: CARMA2_HW 0x004f0bc0
// FUNCTION: CARMA2_SW 0x004ec820
// FUNCTION: CARMA2_CHEAT 0x004f6860
void C2_HOOK_FASTCALL MungeSmashMaterialNames(void) {
    int i;
    tSmashable_item_spec* spec;

    i = 0;
    if (i < gCount_track_smashable_environment_specs) {
        spec = gTrack_smashable_environment_specs;
        do {
            if (spec->trigger_type == kSmashableTrigger_Material) {
                SplondificatalizeIdentifier(spec->trigger_object.material, &spec->trigger_object.material->identifier, i);
            }
            i++;
            spec++;
        } while (i < gCount_track_smashable_environment_specs);
    }
}

// FUNCTION: CARMA2_HW 0x004f0d50
// FUNCTION: CARMA2_SW 0x004ec9b0
// FUNCTION: CARMA2_CHEAT 0x004f69f0
int C2_HOOK_FASTCALL PointInFace(const br_vector3* pPoint, const br_vector3* pNormal, br_scalar pD, const br_vector3* pV0, const br_vector3* pV1, const br_vector3* pV2) {
    br_scalar u2;
    int axis;
    int i1;
    br_scalar det;
    br_scalar u1;
    br_scalar v2;
    br_scalar v1;
    int i0;
    br_scalar alpha;
    br_scalar u0;
    br_scalar t;
    br_vector3 p;
    br_scalar beta;

    t = BrVector3Dot(pNormal, pPoint) - pD;
    if (fabs(t) > 0.5) {
        return 0;
    }
    t = -t;
    p.v[0] = (pNormal->v[0] * t) + pPoint->v[0];
    p.v[1] = (pNormal->v[1] * t) + pPoint->v[1];
    p.v[2] = (pNormal->v[2] * t) + pPoint->v[2];
    axis = 0;
    if (fabs(pNormal->v[1]) > fabs(pNormal->v[0])) {
        axis = 1;
    }
    if (fabs(pNormal->v[2]) > fabs(pNormal->v[axis])) {
        axis = 2;
    }
    switch (axis) {
    case 0:
        i0 = 1;
        i1 = 2;
        break;
    case 1:
        i0 = 0;
        i1 = 2;
        break;
    case 2:
        i0 = 0;
        i1 = 1;
        break;
    }
    v1 = pV1->v[i1] - pV0->v[i1];
    u2 = pV2->v[i0] - pV0->v[i0];
    t = p.v[i1] - pV0->v[i1];
    v2 = pV2->v[i1] - pV0->v[i1];
    u1 = pV1->v[i0] - pV0->v[i0];
    u0 = p.v[i0] - pV0->v[i0];
    if (fabs(u1) <= 2 * BR_SCALAR_EPSILON) {
        beta = u0 / u2;
        alpha = (t - beta * v2) / v1;
    } else {
        det = (v2 * u1) - u2 * v1;
        if (det == 0.0f) {
            return 0;
        }
        beta = ((t * u1) - u0 * v1) / det;
        alpha = (u0 - beta * u2) / u1;
    }
    if (alpha >= -0.0001 && beta >= -0.0001 && alpha + beta <= 1.0001) {
        return 1;
    }
    return 0;
}

// ExtrapolateTextureCoordinates

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004f36c0
// FUNCTION: CARMA2_SW 0x004ef320
// FUNCTION: CARMA2_CHEAT 0x004f9360
void C2_HOOK_FASTCALL ExtrapolateGeometryCoordinates(tSmash_quad_mapping* pMapping, br_vector2* pMap, br_vertex* pVertex) {

    if (Vector2DistanceSquared(&pMapping->triangles[1].map_other, pMap) < Vector2DistanceSquared(&pMapping->triangles[0].map_other, pMap)) {
        ExtrapolateGeometryCoordinates2(pMapping, &pMapping->triangles[1], pMap, pVertex);
    } else {
        ExtrapolateGeometryCoordinates2(pMapping, &pMapping->triangles[0], pMap, pVertex);
    }
}

// FUNCTION: CARMA2_HW 0x004f3740
// FUNCTION: CARMA2_SW 0x004ef3a0
// FUNCTION: CARMA2_CHEAT 0x004f93e0
void C2_HOOK_FASTCALL ExtrapolateGeometryCoordinates2(tSmash_quad_mapping* pMapping, tSmash_triangle_mapping* pTriangle, br_vector2* pMap, br_vertex* pVertex) {

    pVertex->p.v[pMapping->axis_0] = (pTriangle->map_from_geometry[1][1] * ((pTriangle->map_from_geometry[0][0] * pTriangle->origin.v[pMapping->axis_0]) + (pMap->v[0] - pTriangle->map_origin.v[0]))
        - pTriangle->map_from_geometry[0][1] * ((pMap->v[1] - pTriangle->map_origin.v[1]) + (pTriangle->map_from_geometry[1][0] * pTriangle->origin.v[pMapping->axis_0])))
        / (pTriangle->map_from_geometry[1][1] * pTriangle->map_from_geometry[0][0] - pTriangle->map_from_geometry[0][1] * pTriangle->map_from_geometry[1][0]);
    pVertex->p.v[pMapping->axis_1] = (((pMap->v[0] - pTriangle->map_origin.v[0]) + (pTriangle->map_from_geometry[0][1] * pTriangle->origin.v[pMapping->axis_1])) * pTriangle->map_from_geometry[1][0]
        - pTriangle->map_from_geometry[0][0] * ((pMap->v[1] - pTriangle->map_origin.v[1]) + (pTriangle->origin.v[pMapping->axis_1] * pTriangle->map_from_geometry[1][1])))
        / (pTriangle->map_from_geometry[0][1] * pTriangle->map_from_geometry[1][0] - pTriangle->map_from_geometry[1][1] * pTriangle->map_from_geometry[0][0]);
    pVertex->p.v[pMapping->axis_2] = (pMapping->d - (pMapping->normal.v[pMapping->axis_0] * pVertex->p.v[pMapping->axis_0]) - pVertex->p.v[pMapping->axis_1] * pMapping->normal.v[pMapping->axis_1]) / pMapping->normal.v[pMapping->axis_2];
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// ExtractDeTiledFaces

// FUNCTION: CARMA2_HW 0x004f3820
// FUNCTION: CARMA2_SW 0x004ef480
// FUNCTION: CARMA2_CHEAT 0x004f94c0
br_actor* C2_HOOK_FASTCALL AddDecal(tFace_ref* pFace, br_vertex* pVertices, br_material* pMaterial, tU16* pFace_points, tU16* pPoint_indices) {
    int i;
    int temp;
    int changed;
    tU32 oldest_time;
    tDecal* decal;
    tDecal* oldest_decal;
    br_model* model;

    changed = 0;
    oldest_time = GetTotalTime();
    oldest_decal = gDecals;
    for (i = 0, decal = gDecals; i < (int)REC2_ASIZE(gDecals); i++, decal++) {
        if (decal->time == 0) {
            break;
        }
        if (decal->time < oldest_time) {
            oldest_time = decal->time;
            oldest_decal = decal;
        }
    }
    if (i >= (int)REC2_ASIZE(gDecals)) {
        decal = oldest_decal;
    }
    model = decal->actor->model;
    model->faces[0].material = pMaterial;
    model->faces[1].material = pMaterial;
    for (i = 0; i < 4; i++) {
        model->vertices[i] = pVertices[i];
        model->vertices[i].p.v[1] -= -10.0f;
    }
    BrModelUpdate(model, BR_MODU_ALL);
    BrActorAdd(gOther_selfs[0], decal->actor);
    for (i = 0; i < 2; i++) {
        if (BrVector3Dot(&pFace->normal, &model->faces[i].n) <= 0.0f) {
            temp = model->faces[i].vertices[0];
            model->faces[i].vertices[0] = model->faces[i].vertices[1];
            model->faces[i].vertices[1] = temp;
            changed = 1;
        }
    }
    if (changed) {
        BrModelUpdate(model, BR_MODU_ALL);
    }
    decal->time = GetTotalTime();
    for (i = 0; i < 4; i++) {
        pPoint_indices[i] = i;
    }
    pFace_points[0] = 0;
    pFace_points[1] = 1;
    pFace_points[2] = 3;
    pFace_points[3] = 0;
    pFace_points[4] = 2;
    pFace_points[5] = 3;
    PipeSingleSmashDecal(2);
    return decal->actor;
}

// FUNCTION: CARMA2_HW 0x004f39a0
// FUNCTION: CARMA2_SW 0x004ef600
// FUNCTION: CARMA2_CHEAT 0x004f9640
int C2_HOOK_FASTCALL InsertQuad(tSmash_quad_mapping* pMapping, br_actor* pActor, br_vertex* pVertices, tU8* pOn_edge, br_vertex** pCorners, br_material* pMaterial, tU16* pFace_points, tU16* pPoint_indices) {
    br_model* model;
    br_vertex* v[12];
    br_vertex temp;
    int max_vertices;
    int max_faces;
    int i;
    int index;
    br_scalar mid_u;
    br_scalar mid_v;
    br_material* old_material;
    br_scalar d1;
    br_scalar d2;
    br_face* face1;
    br_face* face2;

    model = pActor->model;
    pFace_points[0] = 0;
    pFace_points[1] = 1;
    pFace_points[2] = 3;
    pFace_points[3] = 0;
    pFace_points[4] = 3;
    pFace_points[5] = 2;
    memset(v, 0, sizeof(v));
    max_vertices = BrResSize(model->vertices) / sizeof(br_vertex);
    max_faces = BrResSize(model->faces) / sizeof(br_face);
    mid_u = (((pCorners[1]->map.v[0] + pCorners[3]->map.v[0]) + pCorners[2]->map.v[0]) + pCorners[0]->map.v[0]) / 4.0f;
    mid_v = (((pCorners[2]->map.v[1] + pCorners[3]->map.v[1]) + pCorners[1]->map.v[1]) + pCorners[0]->map.v[1]) / 4.0f;
    for (i = 0; i < 4; i++) {
        if (pCorners[i]->map.v[0] < mid_u) {
            index = 0;
        } else {
            index = 1;
        }
        if (pCorners[i]->map.v[1] > mid_v) {
            index |= 0x2;
        }
        v[index] = pCorners[i];
    }
    for (i = 0; i < 4; i++) {
        if (v[i] == NULL) {
            return 0;
        }
    }
    if (pOn_edge[0] & pOn_edge[1] & pOn_edge[2] & pOn_edge[3]) {
        for (i = 0; i < 4; i++) {
            gVector3_006b78a0[i] = v[i]->p;
        }
        gVector3_006a4688 = pMapping->normal;
        gINT_006a3334 = 1;
        for (i = 0; i < 4; i++) {
            pPoint_indices[i] = v[i] - model->vertices;
        }
        pMapping->triangles[0].face->material = pMaterial;
        pMapping->triangles[0].face->flags = 0x0;
        pMapping->triangles[0].face->vertices[0] = v[0] - model->vertices;
        pMapping->triangles[0].face->vertices[1] = v[1] - model->vertices;
        pMapping->triangles[0].face->vertices[2] = v[3] - model->vertices;
        pMapping->triangles[1].face->material = pMaterial;
        pMapping->triangles[1].face->flags = 0x0;
        pMapping->triangles[1].face->vertices[0] = v[0] - model->vertices;
        pMapping->triangles[1].face->vertices[1] = v[3] - model->vertices;
        pMapping->triangles[1].face->vertices[2] = v[2] - model->vertices;
        pMapping->triangles[0].face->flags = BR_FACEF_COPLANAR_2;
        pMapping->triangles[1].face->flags = BR_FACEF_COPLANAR_0;
        return 1;
    }

    if (pOn_edge[0] && pOn_edge[1]) {
        v[4] = v[0];
    } else {
        if (model->nvertices >= max_vertices) {
            return 0;
        }
        v[4] = &model->vertices[model->nvertices++];
        *v[4] = pVertices[0];
    }
    if (pOn_edge[2] && pOn_edge[1]) {
        v[5] = v[1];
    } else {
        if (model->nvertices >= max_vertices) {
            return 0;
        }
        v[5] = &model->vertices[model->nvertices++];
        *v[5] = pVertices[1];
    }
    if (pOn_edge[3] && pOn_edge[0]) {
        v[6] = v[2];
    } else {
        if (model->nvertices >= max_vertices) {
            return 0;
        }
        v[6] = &model->vertices[model->nvertices++];
        *v[6] = pVertices[2];
    }
    if (pOn_edge[2] && pOn_edge[3]) {
        v[7] = v[3];
    } else {
        if (model->nvertices >= max_vertices) {
            return 0;
        }
        v[7] = &model->vertices[model->nvertices++];
        *v[7] = pVertices[3];
    }
    if (pOn_edge[1]) {
        v[8] = v[5];
    } else {
        temp = *v[5];
        temp.map.v[1] = (temp.map.v[0] - v[0]->map.v[0]) / (v[1]->map.v[0] - v[0]->map.v[0]) * (v[1]->map.v[1] - v[0]->map.v[1]) + v[0]->map.v[1];
        ExtrapolateGeometryCoordinates(pMapping, &temp.map, &temp);
        if (model->nvertices >= max_vertices) {
            return 0;
        }
        v[8] = &model->vertices[model->nvertices++];
        *v[8] = temp;
    }
    if (pOn_edge[2]) {
        v[9] = v[7];
    } else {
        temp = *v[7];
        temp.map.v[0] = (temp.map.v[1] - v[1]->map.v[1]) / (v[3]->map.v[1] - v[1]->map.v[1]) * (v[3]->map.v[0] - v[1]->map.v[0]) + v[1]->map.v[0];
        ExtrapolateGeometryCoordinates(pMapping, &temp.map, &temp);
        if (model->nvertices >= max_vertices) {
            return 0;
        }
        v[9] = &model->vertices[model->nvertices++];
        *v[9] = temp;
    }
    if (pOn_edge[3]) {
        v[10] = v[6];
    } else {
        temp = *v[6];
        temp.map.v[1] = (temp.map.v[0] - v[3]->map.v[0]) / (v[2]->map.v[0] - v[3]->map.v[0]) * (v[2]->map.v[1] - v[3]->map.v[1]) + v[3]->map.v[1];
        ExtrapolateGeometryCoordinates(pMapping, &temp.map, &temp);
        if (model->nvertices >= max_vertices) {
            return 0;
        }
        v[10] = &model->vertices[model->nvertices++];
        *v[10] = temp;
    }
    if (pOn_edge[0]) {
        v[11] = v[4];
    } else {
        temp = *v[4];
        temp.map.v[0] = (temp.map.v[1] - v[2]->map.v[1]) / (v[0]->map.v[1] - v[2]->map.v[1]) * (v[0]->map.v[0] - v[2]->map.v[0]) + v[2]->map.v[0];
        ExtrapolateGeometryCoordinates(pMapping, &temp.map, &temp);
        if (model->nvertices >= max_vertices) {
            return 0;
        }
        v[11] = &model->vertices[model->nvertices++];
        *v[11] = temp;
    }
    old_material = pMapping->triangles[0].face->material;
    pMapping->triangles[0].face->material = pMaterial;
    pMapping->triangles[0].face->flags = 0x0;
    pMapping->triangles[0].face->vertices[0] = v[4] - model->vertices;
    pMapping->triangles[0].face->vertices[1] = v[5] - model->vertices;
    pMapping->triangles[0].face->vertices[2] = v[7] - model->vertices;
    pMapping->triangles[1].face->material = pMaterial;
    pMapping->triangles[1].face->flags = 0x0;
    pMapping->triangles[1].face->vertices[0] = v[4] - model->vertices;
    pMapping->triangles[1].face->vertices[1] = v[7] - model->vertices;
    pMapping->triangles[1].face->vertices[2] = v[6] - model->vertices;
    pMapping->triangles[0].face->flags = BR_FACEF_COPLANAR_2;
    pMapping->triangles[1].face->flags = BR_FACEF_COPLANAR_0;
    for (i = 0; i < 4; i++) {
        gVector3_006b78a0[i] = v[i + 4]->p;
    }
    gVector3_006a4688 = pMapping->normal;
    gINT_006a3334 = 1;
    if (!pOn_edge[0]) {
        if (model->nfaces + 1 >= max_faces) {
            return 0;
        }
        face1 = &model->faces[model->nfaces++];
        face2 = &model->faces[model->nfaces++];
        *face1 = model->faces[0];
        *face2 = model->faces[0];
        d1 = (v[11]->p.v[0] - v[10]->p.v[0]) * (v[11]->p.v[0] - v[10]->p.v[0]) + (v[11]->p.v[1] - v[10]->p.v[1]) * (v[11]->p.v[1] - v[10]->p.v[1]) + (v[11]->p.v[2] - v[10]->p.v[2]) * (v[11]->p.v[2] - v[10]->p.v[2]);
        d2 = (v[4]->p.v[0] - v[2]->p.v[0]) * (v[4]->p.v[0] - v[2]->p.v[0]) + (v[4]->p.v[1] - v[2]->p.v[1]) * (v[4]->p.v[1] - v[2]->p.v[1]) + (v[4]->p.v[2] - v[2]->p.v[2]) * (v[4]->p.v[2] - v[2]->p.v[2]);
        if (d1 > d2) {
            face1->flags = 0x0;
            face1->material = old_material;
            face1->vertices[0] = v[11] - model->vertices;
            face1->vertices[1] = v[4] - model->vertices;
            face1->vertices[2] = v[10] - model->vertices;
            face2->material = old_material;
            face2->flags = 0x0;
            face2->vertices[0] = v[11] - model->vertices;
            face2->vertices[1] = v[10] - model->vertices;
            face2->vertices[2] = v[2] - model->vertices;
        } else {
            face1->flags = 0x0;
            face1->material = old_material;
            face1->vertices[0] = v[4] - model->vertices;
            face1->vertices[1] = v[10] - model->vertices;
            face1->vertices[2] = v[2] - model->vertices;
            face2->material = old_material;
            face2->flags = 0x0;
            face2->vertices[0] = v[4] - model->vertices;
            face2->vertices[1] = v[2] - model->vertices;
            face2->vertices[2] = v[11] - model->vertices;
        }
    }
    if (!pOn_edge[1]) {
        if (model->nfaces + 1 >= max_faces) {
            return 0;
        }
        face1 = &model->faces[model->nfaces++];
        face2 = &model->faces[model->nfaces++];
        *face1 = model->faces[0];
        *face2 = model->faces[0];
        d1 = (v[0]->p.v[0] - v[5]->p.v[0]) * (v[0]->p.v[0] - v[5]->p.v[0]) + (v[0]->p.v[1] - v[5]->p.v[1]) * (v[0]->p.v[1] - v[5]->p.v[1]) + (v[0]->p.v[2] - v[5]->p.v[2]) * (v[0]->p.v[2] - v[5]->p.v[2]);
        d2 = (v[8]->p.v[0] - v[11]->p.v[0]) * (v[8]->p.v[0] - v[11]->p.v[0]) + (v[8]->p.v[1] - v[11]->p.v[1]) * (v[8]->p.v[1] - v[11]->p.v[1]) + (v[8]->p.v[2] - v[11]->p.v[2]) * (v[8]->p.v[2] - v[11]->p.v[2]);
        if (d1 > d2) {
            face1->flags = 0x0;
            face1->material = old_material;
            face1->vertices[0] = v[0] - model->vertices;
            face1->vertices[1] = v[8] - model->vertices;
            face1->vertices[2] = v[5] - model->vertices;
            face2->material = old_material;
            face2->flags = 0x0;
            face2->vertices[0] = v[0] - model->vertices;
            face2->vertices[1] = v[5] - model->vertices;
            face2->vertices[2] = v[11] - model->vertices;
        } else {
            face1->flags = 0x0;
            face1->material = old_material;
            face1->vertices[0] = v[8] - model->vertices;
            face1->vertices[1] = v[5] - model->vertices;
            face1->vertices[2] = v[11] - model->vertices;
            face2->material = old_material;
            face2->flags = 0x0;
            face2->vertices[0] = v[8] - model->vertices;
            face2->vertices[1] = v[11] - model->vertices;
            face2->vertices[2] = v[0] - model->vertices;
        }
    }
    if (!pOn_edge[2]) {
        if (model->nfaces + 1 >= max_faces) {
            return 0;
        }
        face1 = &model->faces[model->nfaces++];
        face2 = &model->faces[model->nfaces++];
        *face1 = model->faces[0];
        *face2 = model->faces[0];
        d1 = (v[8]->p.v[0] - v[9]->p.v[0]) * (v[8]->p.v[0] - v[9]->p.v[0]) + (v[8]->p.v[1] - v[9]->p.v[1]) * (v[8]->p.v[1] - v[9]->p.v[1]) + (v[8]->p.v[2] - v[9]->p.v[2]) * (v[8]->p.v[2] - v[9]->p.v[2]);
        d2 = (v[1]->p.v[0] - v[7]->p.v[0]) * (v[1]->p.v[0] - v[7]->p.v[0]) + (v[1]->p.v[1] - v[7]->p.v[1]) * (v[1]->p.v[1] - v[7]->p.v[1]) + (v[1]->p.v[2] - v[7]->p.v[2]) * (v[1]->p.v[2] - v[7]->p.v[2]);
        if (d1 > d2) {
            face1->flags = 0x0;
            face1->material = old_material;
            face1->vertices[0] = v[8] - model->vertices;
            face1->vertices[1] = v[1] - model->vertices;
            face1->vertices[2] = v[9] - model->vertices;
            face2->material = old_material;
            face2->flags = 0x0;
            face2->vertices[0] = v[8] - model->vertices;
            face2->vertices[1] = v[9] - model->vertices;
            face2->vertices[2] = v[7] - model->vertices;
        } else {
            face1->flags = 0x0;
            face1->material = old_material;
            face1->vertices[0] = v[1] - model->vertices;
            face1->vertices[1] = v[9] - model->vertices;
            face1->vertices[2] = v[7] - model->vertices;
            face2->material = old_material;
            face2->flags = 0x0;
            face2->vertices[0] = v[1] - model->vertices;
            face2->vertices[1] = v[7] - model->vertices;
            face2->vertices[2] = v[8] - model->vertices;
        }
    }
    if (!pOn_edge[3]) {
        if (model->nfaces + 1 >= max_faces) {
            return 0;
        }
        face1 = &model->faces[model->nfaces++];
        face2 = &model->faces[model->nfaces++];
        *face1 = model->faces[0];
        *face2 = model->faces[0];
        d1 = (v[6]->p.v[0] - v[3]->p.v[0]) * (v[6]->p.v[0] - v[3]->p.v[0]) + (v[6]->p.v[1] - v[3]->p.v[1]) * (v[6]->p.v[1] - v[3]->p.v[1]) + (v[6]->p.v[2] - v[3]->p.v[2]) * (v[6]->p.v[2] - v[3]->p.v[2]);
        d2 = (v[9]->p.v[0] - v[10]->p.v[0]) * (v[9]->p.v[0] - v[10]->p.v[0]) + (v[9]->p.v[1] - v[10]->p.v[1]) * (v[9]->p.v[1] - v[10]->p.v[1]) + (v[9]->p.v[2] - v[10]->p.v[2]) * (v[9]->p.v[2] - v[10]->p.v[2]);
        if (d1 > d2) {
            face1->flags = 0x0;
            face1->material = old_material;
            face1->vertices[0] = v[6] - model->vertices;
            face1->vertices[1] = v[9] - model->vertices;
            face1->vertices[2] = v[3] - model->vertices;
            face2->material = old_material;
            face2->flags = 0x0;
            face2->vertices[0] = v[6] - model->vertices;
            face2->vertices[1] = v[3] - model->vertices;
            face2->vertices[2] = v[10] - model->vertices;
        } else {
            face1->flags = 0x0;
            face1->material = old_material;
            face1->vertices[0] = v[9] - model->vertices;
            face1->vertices[1] = v[3] - model->vertices;
            face1->vertices[2] = v[10] - model->vertices;
            face2->material = old_material;
            face2->flags = 0x0;
            face2->vertices[0] = v[9] - model->vertices;
            face2->vertices[1] = v[10] - model->vertices;
            face2->vertices[2] = v[6] - model->vertices;
        }
    }
    for (i = 4; i < 8; i++) {
        pPoint_indices[i - 4] = v[i] - model->vertices;
    }
    return 1;
}

// SpawnSmashAndMungeFaces

// DistanceFromFaceND

// FUNCTION: CARMA2_HW 0x004f4c70
// FUNCTION: CARMA2_SW 0x004f08d0
// FUNCTION: CARMA2_CHEAT 0x004fa910
int C2_HOOK_FASTCALL FindFaceWithPoint(tFace_ref* pFace, br_vector3* pPoint, tFace_ref* pNew_face, int pInclude_same_face) {
    br_model* model;
    br_vertex* vertices;
    br_face* face;
    v11group* group;
    fmt_vertex* group_vertices;
    v11face* group_face;
    int nfaces;
    int i;

    *pNew_face = *pFace;
    model = pFace->a->model;
    if (pFace->g < 0) {
        vertices = model->vertices;
        face = model->faces;
        nfaces = model->nfaces;
        for (i = 0; i < nfaces; i++, face++) {
            if (pInclude_same_face || i != (tU16)pFace->f) {
                if (PointInFace(pPoint, &face->n, face->d, &vertices[face->vertices[0]].p, &vertices[face->vertices[1]].p, &vertices[face->vertices[2]].p)) {
                    pNew_face->f = i;
                    memcpy(&pNew_face->normal, &face->n, sizeof(br_vector3));
                    pNew_face->d = face->d;
                    pNew_face->material = face->material;
                    return 1;
                }
            }
        }
    } else {
        group = &model->prepared->groups[pFace->g];
        group_vertices = group->vertices;
        group_face = group->faces;
        nfaces = group->nfaces;
        for (i = 0; i < nfaces; i++, group_face++) {
            if (i != (tU16)pFace->f) {
                /* FIXME: the face plane is a br_vector4, its first three components are the normal */
                if (PointInFace(pPoint, (br_vector3*)&group_face->eqn, group_face->eqn.v[3], &group_vertices[group_face->vertices[0]].p, &group_vertices[group_face->vertices[1]].p, &group_vertices[group_face->vertices[2]].p)) {
                    pNew_face->f = i;
                    memcpy(&pNew_face->normal, &group_face->eqn, sizeof(br_vector3));
                    pNew_face->d = group_face->eqn.v[3];
                    return 1;
                }
            }
        }
    }
    return 0;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

/* FIXME: parameter types and names are guesses (from the call site in SmashEnvironment) */
// STUB: CARMA2_HW 0x004f18d0
// STUB: CARMA2_SW 0x004ed530
// STUB: CARMA2_CHEAT 0x004f7570
float C2_HOOK_FASTCALL ProcessTexture(tPhysics_object* pObject, br_material* pMaterial, br_actor* pActor, tSmashable_item_spec* pSpec, tSmashable_item_spec* pSpec2, tFace_ref* pFace, float pMagnitude, br_vector3* pPosition, br_vector3* pNormal, br_vector3* pForce, int pArg11, int pArg12, int* pSmashed, int pNetwork) {
    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

inline void C2_HOOK_FASTCALL ProcessMesh(tPhysics_object* pObject, br_material* pMaterial, br_actor* pActor, tSmashable_item_spec* pSpec, int* pSmashed) {
    int i;
    int removed;
    br_model* model;
    br_face* face;
    tPipe_remove_face* removed_face;
    tPipe_remove_face removed_faces[256];

    removed = 0;
    *pSmashed = 0;
    if (pSpec->mode == kSmashableMode_Remove && (model = pActor->model) != NULL && (model->flags & BR_MODF_UPDATEABLE)) {
        removed_face = removed_faces;
        for (i = 0, face = model->faces; i < model->nfaces; i++, face++) {
            if (face->material == pMaterial) {
                if (removed_face < &removed_faces[REC2_ASIZE(removed_faces)]) {
                    removed_face->vertices[0] = face->vertices[0];
                    removed_face->vertices[1] = face->vertices[1];
                    removed_face->vertices[2] = face->vertices[2];
                    removed_face->smoothing = face->smoothing;
                    removed_face++;
                }
                memmove(face, face + 1, (model->nfaces - i - 1) * sizeof(br_face));
                model->nfaces--;
                i--;
                face--;
                removed = 1;
            }
        }
        if (removed) {
            *pSmashed = 1;
            if (model->nfaces != 0) {
                DRModelUpdateDeluxTurbo(pActor, model, BR_MODU_ALL);
                PipeSingleSmashRemoveFaces(model, removed_face - removed_faces, removed_faces, pMaterial);
            } else {
                pActor->render_style = BR_RSTYLE_NONE;
                PipeSingleSmashModelChange(pActor, model, NULL);
            }
        }
        pObject->box_face_ref = gFace_num__car - 2;
        pObject->box_face_end = 0;
        pObject->box_face_start = 0;
    } else if (pSpec->mode == kSmashableMode_NoChange) {
        if (pSpec->field_0x10 == 0) {
            *pSmashed = 1;
        } else {
            *pSmashed = 0;
        }
        pSpec->field_0x10 = GetTotalTime();
    }
}

inline void C2_HOOK_FASTCALL ProcessModel(tPhysics_object* pObject, tSmashable_item_spec* pSpec, br_actor* pActor, float pMagnitude, int* pSmashed) {
    br_actor* child;

    *pSmashed = 0;
    gINT_006a3334 = 0;
    switch (pSpec->mode) {
    case kSmashableMode_NoChange:
        *pSmashed = pSpec->field_0x10 == 0;
        pSpec->field_0x10 = GetTotalTime();
        break;
    case kSmashableMode_Remove:
        if (pActor->render_style != BR_RSTYLE_NONE) {
            *pSmashed = 1;
            pActor->render_style = BR_RSTYLE_NONE;
            PipeSingleSmashModelChange(pActor, pActor->model, NULL);
            if (pActor != NULL
                && pActor->identifier != NULL
                && pActor->identifier[0] == '&'
                && gSmashable_track_indexable_triggers[(pActor->identifier[1] - '0') * 10 + (pActor->identifier[2] - '0')] != NULL
                && pActor == pObject->actor) {
                pActor->t.t.translate.t.v[1] = -1000.0f;
                pObject->transform_matrix.m[3][1] = -1000.0f;
            }
        }
        pObject->box_face_ref = gFace_num__car - 2;
        pObject->box_face_end = 0;
        pObject->box_face_start = 0;
        break;
    case kSmashableMode_ReplaceModel:
        if (pActor->model != pSpec->replace.model) {
            *pSmashed = 1;
            PipeSingleSmashModelChange(pActor, pActor->model, pSpec->replace.model);
            pActor->model = pSpec->replace.model;
            MungeSmokeFire(pActor, NULL, &pSpec->replace.smoke_fire_chance);
            for (child = pActor->children; child != NULL; child = child->next) {
                PipeSingleSmashModelChange(child, child->model, NULL);
                child->render_style = BR_RSTYLE_NONE;
            }
            AddChangedPoint(&pActor->t.t.translate.t);
        }
        pObject->box_face_ref = gFace_num__car - 2;
        pObject->box_face_end = 0;
        pObject->box_face_start = 0;
        break;
    default:
        break;
    }
}

// FUNCTION: CARMA2_HW 0x004f4e20
// FUNCTION: CARMA2_SW 0x004f0a80
// FUNCTION: CARMA2_CHEAT 0x004faac0
float C2_HOOK_FASTCALL BashModel(tSmashable_item_spec* pSpec, tPhysics_object* pObject, br_actor* pActor, float pMagnitude, br_vector3* pPosition, br_vector3* pNormal, br_vector3* pForce, int* pSmashed, int pNetwork) {
    int do_connotations;
    int seed;
    float result;
    tU32 the_time;
    br_vector3 velocity;
    br_bounds3 bounds;
    br_matrix34 mat;

    do_connotations = 0;
    result = -1.0f;
    the_time = GetTotalTime();
    gINT_006a3334 = 0;
    *pSmashed = 0;
    if (pMagnitude < pSpec->mode_data.shrapnel.removal_threshold) {
        return -1.0f;
    }
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'br_scalar ', possible loss of data
#endif
    BrVector3Scale(&velocity, &pObject->field_0x1b4, WORLD_SCALE_D);
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
    seed = (int)pForce->v[0] ^ (int)pForce->v[1] ^ (int)pForce->v[2];
    bounds = pActor->model->bounds;
    ProcessModel(pObject, pSpec, pActor, pMagnitude, &do_connotations);
    if (do_connotations) {
        result = pSpec->mode_data.shrapnel.removal_threshold;
        *pSmashed = 1;
        BrActorToActorMatrix34(&mat, pActor, gUniverse_actor);
        DoConnotations(pObject, pSpec, NULL, &pSpec->mode_data.shrapnel.connotations, seed, &velocity, &pActor->t.t.translate.t, pPosition,
            pActor, the_time, gShrapnel_counter, &mat, &bounds, &gZero_vector__smash, pMagnitude, pForce, pNetwork);
    }
    return result;
}

inline int C2_HOOK_FASTCALL CalcCollObjIDFromCarSpec(tCar_spec* pCar) {

    if (pCar == NULL || pCar->driver <= eDriver_5) {
        return -1;
    } else if (gNet_mode != eNet_mode_none) {
        return NetPlayerFromCar(pCar) - gNet_players;
    } else {
        return (tU16)pCar->car_ID;
    }
}

inline int C2_HOOK_FASTCALL CalcCollObjID(tPhysics_object* pObject) {

    if (pObject == NULL || pObject->owner == NULL || pObject->flags_0x238 != 1) {
        return -1;
    } else {
        return CalcCollObjIDFromCarSpec((tCar_spec*)pObject->owner);
    }
}

// FUNCTION: CARMA2_HW 0x004f5110
// FUNCTION: CARMA2_SW 0x004f0d70
// FUNCTION: CARMA2_CHEAT 0x004fadb0
void C2_HOOK_FASTCALL SendNetSmash(tPhysics_object* pObject, tFace_ref* pFace, float pMagnitude, br_vector3* pPosition, br_vector3* pNormal, br_vector3* pForce, int pSnap) {
    br_vector3 pos;
    br_scalar dist;
    tNet_message* message;
    tQueued_net_smash* smash;

    if (gNet_mode == eNet_mode_none) {
        return;
    }
#define OBJECT_CAR(O) (((O) != NULL && (O)->owner != NULL) ? (tCar_spec*)(O)->owner : NULL)
    if (pObject != NULL && pObject->owner != NULL && pObject->flags_0x238 == 1
            && OBJECT_CAR(pObject) != NULL && OBJECT_CAR(pObject)->driver > eDriver_5
            && (OBJECT_CAR(pObject) == NULL || OBJECT_CAR(pObject)->driver != eDriver_local_human)) {
        return;
    }
#undef OBJECT_CAR
    if (pFace != NULL) {
        dist = DistanceFromFace(pPosition, pFace);
        BrVector3Scale(&pos, &pFace->normal, -dist);
        BrVector3Accumulate(&pos, pPosition);
    } else {
        BrVector3Copy(&pos, pPosition);
    }
    message = NetBuildGuaranteedMessage(eNet_message_chunk_type_smash, 0);
    smash = &message->contents.smash;
    smash->field_0x4 = gPHIL_last_physics_tick + 40;
    smash->coll_obj_id = CalcCollObjID(pObject);
    smash->magnitude = pMagnitude;
    BrVector3Copy(&smash->position, &pos);
    smash->normal = *pNormal;
    smash->force = *pForce;
    if (pSnap) {
        smash->flags = 0x2;
    } else {
        smash->flags = 0x0;
    }
    NetGuaranteedSendMessageToAllPlayers(gCurrent_net_game, message, NULL);
    if (gNet_mode == eNet_mode_host && gCount_host_smashes < 1000) {
        memcpy(&gNet_host_smashes[gCount_host_smashes++].smash, smash, sizeof(tQueued_net_smash));
    }
}


// FUNCTION: CARMA2_HW 0x004f0f80
// FUNCTION: CARMA2_SW 0x004ecbe0
// FUNCTION: CARMA2_CHEAT 0x004f6c20
void C2_HOOK_FASTCALL SendAllSmashes(tNet_game_player_info* pPlayer) {
    tNet_message* message;
    int i;
    tU8 size;
    tU8 type;

    message = NetBuildMessage(eNet_message_chunk_type_smash, 0);
    size = message->contents.raw.header.size;
    type = message->contents.raw.header.type;
    for (i = 0; i < gCount_host_smashes; i++) {
        message->contents.smash = gNet_host_smashes[i].smash;
        message->contents.raw.header.size = size;
        message->contents.raw.header.type = type;
        message->contents.smash.flags |= 0x1;
        NetSendMessageToPlayer(gCurrent_net_game, message, pPlayer->ID);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x004f1030
// STUB: CARMA2_SW 0x004ecc90
// STUB: CARMA2_CHEAT 0x004f6cd0
void C2_HOOK_FASTCALL HitPowerup(tPhysics_object* pObject, int pIndex, br_actor* pActor) {
    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004f1140
// FUNCTION: CARMA2_SW 0x004ecda0
// FUNCTION: CARMA2_CHEAT 0x004f6de0
float C2_HOOK_FASTCALL SmashEnvironment(tPhysics_object* pObject, tFace_ref* pFace, float pMagnitude, br_vector3* pPosition, br_vector3* pNormal, br_vector3* pForce, int pSnap, int pNetwork) {
    int smashed;
    int index;
    int seed;
    float result;
    tU32 the_time;
    tSmashable_item_spec* spec;
    br_material* material;
    br_actor* actor;
    br_vector3 velocity;
    br_matrix34 mat;

    result = -1.0f;
    the_time = GetTotalTime();
    gINT_006a3334 = 0;
    smashed = 0;
    seed = (int)pForce->v[2] ^ (int)pForce->v[1] ^ (int)pForce->v[0];
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'br_scalar ', possible loss of data
#endif
    BrVector3Scale(&velocity, &pObject->field_0x1b4, WORLD_SCALE_D);
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
    actor = pFace->a;
    if (actor != NULL && actor->identifier != NULL && actor->identifier[1] == (char)0xa3) {
        if (actor->render_style != BR_RSTYLE_NONE) {
            index = (actor->identifier[2] - '0') * 10 + (actor->identifier[3] - '0');
            HitPowerup(pObject, index, actor);
            if (index == 14) {
                Explode(&gExplosion_pix_animation_groups, pFace->a, &pFace->a->model->bounds, NULL);
                BashModel(&gUnknown_smashable_006a3660, pObject, pFace->a, pMagnitude, pPosition, pNormal, pForce, &smashed, pNetwork);
                DRS3StartSound3D(gCar_outlet, eSoundId_pupXplode, pPosition, &gZero_v__car, 1, 255, S3_FIXED_INT(1), S3_FIXED_INT(1));
            } else {
                BashModel(&gPowerup_pickup_smashable, pObject, pFace->a, pMagnitude, pPosition, pNormal, pForce, &smashed, pNetwork);
            }
            if (smashed && !pNetwork) {
                SendNetSmash(pObject, pFace, pMagnitude, pPosition, pNormal, pForce, pSnap);
            }
        }
        pObject->box_face_ref = gFace_num__car - 2;
        result = 0.0f;
        pObject->box_face_end = 0;
        pObject->box_face_start = 0;
        return result;
    }
    if (actor != NULL && actor->identifier != NULL && actor->identifier[0] == '&' && actor->identifier[1] >= '0' && actor->identifier[1] <= '9') {
        spec = gSmashable_track_indexable_triggers[(actor->identifier[1] - '0') * 10 + (actor->identifier[2] - '0')];
        if (spec != NULL
            && (((spec->trigger_object.number.field_0x1 & 0x1) && actor->identifier[3] != '!')
                || ((spec->trigger_object.number.field_0x1 & 0x4) && actor->identifier[3] == '!'))) {
            result = BashModel(spec, pObject, actor, pMagnitude, pPosition, pNormal, pForce, &smashed, pNetwork);
            if (smashed && !pNetwork) {
                SendNetSmash(pObject, pFace, pMagnitude, pPosition, pNormal, pForce, pSnap);
            }
            return result;
        }
    }
    if (pFace->material != NULL
        && pFace->material->identifier != NULL
        && strlen(pFace->material->identifier) == 11
        && pFace->material->identifier[5] == '|') {
        gSmash_environment_count = 0;
        material = pFace->material;
        spec = &gTrack_smashable_environment_specs[(tU8)material->identifier[6] - 1];
        if ((pSnap && (spec->flags & 0x2)) || (!pSnap && (spec->flags & 0x1))) {
            return -1.0f;
        }
        if (spec->mode == kSmashableMode_Decal || spec->mode == kSmashableMode_TextureChange) {
            result = ProcessTexture(pObject, material, pFace->a, spec, spec, pFace, pMagnitude, pPosition, pNormal, pForce, -1, !spec->field_0x2dc, &smashed, pNetwork);
            if (smashed && !pNetwork) {
                SendNetSmash(pObject, pFace, pMagnitude, pPosition, pNormal, pForce, pSnap);
            }
            return result;
        }
        if (pMagnitude < spec->mode_data.shrapnel.removal_threshold) {
            return -1.0f;
        }
        ProcessMesh(pObject, material, pFace->a, spec, &smashed);
        if (smashed) {
            result = spec->mode_data.shrapnel.removal_threshold;
            BrActorToActorMatrix34(&mat, pFace->a, gUniverse_actor);
            DoConnotations(pObject, spec, NULL, &spec->mode_data.shrapnel.connotations, seed, &velocity, pPosition, pPosition, pFace->a,
                the_time, gShrapnel_counter, &mat, NULL, &pFace->normal, pMagnitude, pForce, pNetwork);
            if (!pNetwork) {
                SendNetSmash(pObject, pFace, pMagnitude, pPosition, pNormal, pForce, pSnap);
            }
        }
        return result;
    }
    if (actor != NULL && actor->identifier != NULL
        && ((strlen(actor->identifier) == 11 && actor->identifier[5] == '|') || actor->identifier[1] == (char)0xa3)) {
        spec = &gTrack_smashable_environment_specs[(tU8)actor->identifier[6] - 1];
        if ((pSnap && (spec->flags & 0x2)) || (!pSnap && (spec->flags & 0x1)) || pMagnitude < spec->mode_data.shrapnel.removal_threshold) {
            return -1.0f;
        }
        result = BashModel(spec, pObject, actor, pMagnitude, pPosition, pNormal, pForce, &smashed, pNetwork);
        if (smashed && !pNetwork) {
            SendNetSmash(pObject, pFace, pMagnitude, pPosition, pNormal, pForce, pSnap);
        }
    }
    return result;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004f52f0
// FUNCTION: CARMA2_SW 0x004f0f50
// FUNCTION: CARMA2_CHEAT 0x004faf90
float C2_HOOK_FASTCALL BashObject(tPhysics_object* pObject, br_actor* pActor, float pMagnitude, br_vector3* pPosition, br_vector3* pNormal, br_vector3* pForce, int pSnap, int pNetwork) {
    tSmashable_item_spec* spec;
    float result;
    int smashed;

    result = -1.f;
    smashed = 0;
    if (pActor != NULL && pActor->identifier != NULL && pActor->identifier[0] == '&') {
        spec = gSmashable_track_indexable_triggers[(pActor->identifier[1] - '0') * 10 + (pActor->identifier[2] - '0')];
        if (spec != NULL) {
            if ((!pSnap && (spec->trigger_object.number.field_0x1 & 0x1) && pActor->identifier[3] != '!')
                    || (!pSnap && (spec->trigger_object.number.field_0x1 & 0x4) && pActor->identifier[3] == '!')
                    || (pSnap && (spec->trigger_object.number.field_0x1 & 0x2))) {
                gINT_006a3334 = 0;
                result = BashModel(spec, pObject, pActor, pMagnitude, pPosition, pNormal, pForce, &smashed, pNetwork);
                if (smashed && !pNetwork) {
                    SendNetSmash(pObject, NULL, pMagnitude, pPosition, pNormal, pForce, 1);
                }
            }
        }
    }
    return result;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004f53e0
// FUNCTION: CARMA2_SW 0x004f1040
// FUNCTION: CARMA2_CHEAT 0x004fb080
void C2_HOOK_FASTCALL NonCarSnapSmashCallback(tPhysics_object* pObject, br_vector3* pPosition, br_vector3* pNormal, br_vector3* pForce) {

    BashObject(pObject, pObject->actor, BrVector3Length(pForce), pPosition, pNormal, pForce, 1, 0);
}

// FUNCTION: CARMA2_HW 0x004f5470
// FUNCTION: CARMA2_SW 0x004f10d0
// FUNCTION: CARMA2_CHEAT 0x004fb110
int C2_HOOK_FASTCALL SmashFaceMustBeUpdateable(br_material* pMaterial, br_model* pModel) {
    int i;

    for (i = 0; i < gCount_track_smashable_environment_specs; i++) {
        tSmashable_item_spec* smash = &gTrack_smashable_environment_specs[i];

        if (smash->trigger_type == kSmashableTrigger_Material && smash->trigger_object.material == pMaterial
                && ((smash->mode_data.texture_change.count_levels > 0 && smash->mode == kSmashableMode_TextureChange)
                || smash->mode == kSmashableMode_Remove
                || smash->mode == kSmashableMode_ReplaceModel)) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004f55d0
// FUNCTION: CARMA2_SW 0x004f1230
// FUNCTION: CARMA2_CHEAT 0x004fb270
intptr_t C2_HOOK_CDECL MungeMaterialCB(br_actor* pActor, void* pData) {
    tMungeMaterialCB_Context* context;
    br_face* face;
    int face_i;
    int i;
    int j;
    int found;

    context = pData;
    if (pActor->model != NULL) {
        for (face_i = 0, face = pActor->model->faces; face_i < pActor->model->nfaces; face_i++, face++) {
            if (face->material == context->material_0x0) {
                face->material = context->material_0x4;
                if (context->indices != NULL && context->count_indices < context->capacity_indices) {
                    for (i = 0; i < (int)REC2_ASIZE(face->vertices); i++) {
                        found = 0;
                        for (j = 0; j < context->count_indices; j++) {
                            if (face->vertices[i] == context->indices[j]) {
                                if (context->vertices != NULL && context->count_vertices < context->capacity_vertices) {
                                    context->vertices[context->count_vertices].field_0x0[i] = (tU16)j;
                                }
                                found = 1;
                                break;
                            }
                        }
                        if (!found) {
                            if (context->count_indices != 0) {
                                BrVector3Accumulate(&context->field_0x20, &face->n);
                            } else {
                                BrVector3Copy(&context->field_0x20, &face->n);
                            }
                            if (context->vertices != NULL && context->count_vertices < context->capacity_vertices) {
                                context->vertices[context->count_vertices].field_0x0[i] = (tU16)context->count_indices;
                            }
                            context->indices[context->count_indices] = face->vertices[i];
                            context->count_indices++;
                        }
                    }
                }
                if (context->vertices != NULL && context->count_vertices < context->capacity_vertices) {
                    context->count_vertices++;
                }
            }
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004f54d0
// FUNCTION: CARMA2_SW 0x004f1130
// FUNCTION: CARMA2_CHEAT 0x004fb170
void C2_HOOK_FASTCALL MungeMaterial(br_actor* pActor, int pRecursive, br_material* pMaterial_1, br_material* pMaterial_2, int pCapacity_indices, tU16* pIndices, int* pCount_indices, int pCapacity_vertices, tCar_crush_vertex_data* pVertices, int* pCount_vertices, br_vector3* pNormal) {
    tMungeMaterialCB_Context munge_material_cb_ctx;

    munge_material_cb_ctx.material_0x0 = pMaterial_1;
    munge_material_cb_ctx.material_0x4 = pMaterial_2;
    munge_material_cb_ctx.capacity_indices = pCapacity_indices;
    munge_material_cb_ctx.indices = pIndices;
    munge_material_cb_ctx.count_indices = 0;
    munge_material_cb_ctx.capacity_vertices = pCapacity_vertices;
    munge_material_cb_ctx.vertices = pVertices;
    munge_material_cb_ctx.count_vertices = 0;

    if (pRecursive) {
        DRActorEnumRecurse(pActor, MungeMaterialCB, &munge_material_cb_ctx);
    } else {
        MungeMaterialCB(pActor, &munge_material_cb_ctx);
    }
    if (munge_material_cb_ctx.count_indices != 0) {
        BrVector3Normalise(pNormal, &munge_material_cb_ctx.field_0x20);
    }
    *pCount_indices = munge_material_cb_ctx.count_indices;
    *pCount_vertices = munge_material_cb_ctx.count_vertices;
}

// FUNCTION: CARMA2_HW 0x004f5750
// FUNCTION: CARMA2_SW 0x004f13b0
// FUNCTION: CARMA2_CHEAT 0x004fb3f0
void C2_HOOK_FASTCALL ReinitSmashing(void) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gSmash_glass_fragments); i++) {
        gSmash_glass_fragments[i].end_time = 0;
    }
    for (i = 0; i < (int)REC2_ASIZE(gDecals); i++) {
        gDecals[i].time = 0;
    }
    for (i = 0; i < (int)REC2_ASIZE(gQueued_net_smashes); i++) {
        gQueued_net_smashes[i].field_0x4 = 0;
    }
    gSize_powerup_queue = 0;
    gCount_host_smashes = 0;
    if (gNet_mode == eNet_mode_host) {
        gNet_host_smashes = BrMemAllocate(1000 * sizeof(tStored_smash), kMem_stored_smash);
    }
}

// FUNCTION: CARMA2_HW 0x004f57c0
// FUNCTION: CARMA2_SW 0x004f1420
// FUNCTION: CARMA2_CHEAT 0x004fb460
void C2_HOOK_FASTCALL LinkSmashies(br_actor* pActor, tCar_crush_buffer_entry* pCrush_data, tModel_detail_vertex_data* pVertex_data) {
    int i;
    int j;
    tCar_crush_smashable_part* smashable;
    tU16 indices[50];
    int count_indices;
    tCar_crush_vertex_data vertices[50];
    int count_vertices;

    smashable = pCrush_data->smashables;
    for (i = 0; i < pCrush_data->count_smashables; i++, smashable++) {

        smashable->funk_material = FindMaterial(smashable->material_name, pActor, 0);
        if (smashable->funk_material == NULL) {
            FatalError(kFatalError_CannotFindSmashMaterial_S, smashable->material_name);
        }
        MungeMaterial(pActor, 0, smashable->funk_material, smashable->funk_material,
            REC2_ASIZE(indices), indices, &count_indices,
            REC2_ASIZE(vertices), vertices, &count_vertices, &smashable->field_0x60);
        for (j = 0; j < count_indices; j++) {
            if (j != 0) {
                BrVector3Accumulate(&smashable->field_0x54, &pActor->model->vertices[indices[j]].p);
            } else {
                BrVector3Copy(&smashable->field_0x54, &pActor->model->vertices[indices[j]].p);
            }
        }
        if (count_indices != 0) {
            smashable->field_0x54.v[0] = (br_scalar)(smashable->field_0x54.v[0] / (double)count_indices);
            smashable->field_0x54.v[1] = (br_scalar)(smashable->field_0x54.v[1] / (double)count_indices);
            smashable->field_0x54.v[2] = (br_scalar)(smashable->field_0x54.v[2] / (double)count_indices);
        }
        smashable->field_0x6c = count_indices;
        if (count_indices != 0) {
            smashable->field_0x70 = BrMemAllocate(count_indices * sizeof(*indices), kMem_smash_poly_array);
            memcpy(smashable->field_0x70, indices, count_indices * sizeof(*indices));
        } else {
            smashable->field_0x70 = NULL;
        }
        smashable->field_0x74 = count_vertices;
        if (count_vertices != 0) {
            smashable->field_0x78 = BrMemAllocate(count_vertices * sizeof(*vertices), kMem_smash_vertex_array);
            memcpy(smashable->field_0x78, vertices, count_vertices * sizeof(*vertices));
        } else {
            smashable->field_0x78 = NULL;
        }
        BrResFree(smashable->funk_material->identifier);
        smashable->funk_material->identifier = NULL;
        smashable->field_0x4c = 0;
        smashable->funk_material->colour_map = smashable->levels->pixelmaps[0];
        BrMaterialUpdate(smashable->funk_material, BR_MATU_COLOURMAP);
    }
}

// FUNCTION: CARMA2_HW 0x004f5a00
// FUNCTION: CARMA2_SW 0x004f1660
// FUNCTION: CARMA2_CHEAT 0x004fb6a0
intptr_t C2_HOOK_FASTCALL RepairAllSmashes(tCar_spec* pCar_spec) {
    return DRActorEnumRecurse(pCar_spec->car_master_actor, RepairModels, pCar_spec);
}

// FUNCTION: CARMA2_HW 0x004f5a10
// FUNCTION: CARMA2_SW 0x004f1670
// FUNCTION: CARMA2_CHEAT 0x004fb6b0
intptr_t C2_HOOK_CDECL RepairModels(br_actor* pActor, void* pUser) {
    tUser_crush_data* user_crush = pActor->user;
    tCar_crush_buffer_entry* crush_data;

    if (user_crush != NULL) {
        crush_data = user_crush->crush_data;
        if (crush_data != NULL) {
            TotallyRepairSmash(pUser, crush_data);
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004f5a70
// FUNCTION: CARMA2_SW 0x004f16d0
// FUNCTION: CARMA2_CHEAT 0x004fb710
intptr_t C2_HOOK_CDECL SmashEverythingCB(br_actor* pActor, void* pContext) {
    tUser_crush_data* user_crush;
    tCar_crush_buffer_entry* crush_data;
    tCar_spec* car;
    int i;

    user_crush = pActor->user;
    if (user_crush == NULL) {
        return 0;
    }
    crush_data = user_crush->crush_data;
    if (crush_data == NULL) {
        return 0;
    }
    for (i = 0; i < crush_data->count_smashables; i++) {
        car = pContext;
        QueueSmashIfNecessary2(car, car->collision_info, &car->pos, NULL, pActor, 0, &crush_data->smashables[i], 1000.0f, 0);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004f5a60
// FUNCTION: CARMA2_SW 0x004f16c0
// FUNCTION: CARMA2_CHEAT 0x004fb700
void C2_HOOK_FASTCALL SmashEverything(tCar_spec* pCar) {
    DRActorEnumRecurse(pCar->car_master_actor, SmashEverythingCB, pCar);
}

// FUNCTION: CARMA2_HW 0x004f5ae0
// FUNCTION: CARMA2_SW 0x004f1740
// FUNCTION: CARMA2_CHEAT 0x004fb780
void C2_HOOK_FASTCALL DetermineTilitudinality(br_model* pModel, int* pArea_1, int* pArea_2) {
    int i;

    *pArea_1 = 0;
    *pArea_2 = 0;

    for (i = 0; i < V11MODEL(pModel)->ngroups; i++) {
        int j;
        fmt_vertex* vertices = V11MODEL(pModel)->groups[i].vertices;
        v11face* v11f = V11MODEL(pModel)->groups[i].faces;

        for (j = V11MODEL(pModel)->groups[i].nfaces; j > 0; j--, v11f++) {
            int k;
            br_vector2 min = {{ 10000.f, 10000.f }};
            br_vector2 max = {{ -10000.f, -10000.f }};
            int dx;
            int dy;
            int area;

            for (k = 0; k < 3; k++) {
                fmt_vertex* vertex = vertices + v11f->vertices[k];

                if (vertex->map.v[0] < min.v[0]) {
                    min.v[0] = vertex->map.v[0];
                }
                if (vertex->map.v[0] > max.v[0]) {
                    max.v[0] = vertex->map.v[0];
                }
                if (vertex->map.v[1] < min.v[1]) {
                    min.v[1] = vertex->map.v[1];
                }
                if (vertex->map.v[1] > max.v[1]) {
                    max.v[1] = vertex->map.v[1];
                }
            }
            /* The originals subtract a negative double-precision constant. */
            dy = (int)(max.v[1] - min.v[1] - -0.9);
            dx = (int)(max.v[0] - min.v[0] - -0.9);
            area = dx * dy;
            *pArea_1 += area;
            *pArea_2 += area;
        }
    }
    *pArea_1 += 50;
    *pArea_2 += 50;
    if (*pArea_1 > 250) {
        *pArea_1 = 250;
    }
    if (*pArea_2 > 250) {
        *pArea_2 = 250;
    }
}

// FUNCTION: CARMA2_HW 0x004f5c70
// FUNCTION: CARMA2_SW 0x004f18d0
// FUNCTION: CARMA2_CHEAT 0x004fb910
void C2_HOOK_FASTCALL GetGlassFragmentCounts(int* pVisible_count, int* pActive_count) {
    tU32 now;
    tSmash_vertex* fragment;
    int i;

    C2_HOOK_BUG_ON(REC2_ASIZE(gSmash_glass_fragments) != 200);

    *pVisible_count = 0;
    *pActive_count = 0;
    now = GetTotalTime();
    fragment = gSmash_glass_fragments;
    for (i = 0; i < (int)REC2_ASIZE(gSmash_glass_fragments); i++) {
        if (fragment->end_time != 0) {
            *pActive_count = *pActive_count + 1;
            if (now < fragment->field_0x10) {
                *pVisible_count = *pVisible_count + 1;
            }
        }
        fragment++;
    }
}

// FUNCTION: CARMA2_HW 0x004f5cb0
// FUNCTION: CARMA2_SW 0x004f1910
// FUNCTION: CARMA2_CHEAT 0x004fb950
void C2_HOOK_FASTCALL SetSmashableModel(br_actor* pActor) {
    int i;
    tSmashable_item_spec* spec;

    C2_HOOK_BUG_ON(sizeof(tSmashable_item_spec) != 0x2e0);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tSmashable_item_spec, mode_data, 0x14);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tSmashable_item_spec_shrapnel, connotations, 0x4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tConnotations, variable_changes, 0x290);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tVariable_changes, runtime_changes, 0x2);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tSmash_run_time_variable_change, field_0x2, 0x2);

    if (pActor->model == NULL || pActor->model->identifier == NULL) {
        return;
    }
    i = 0;
    if (i < gCount_track_smashable_environment_specs) {
        spec = gTrack_smashable_environment_specs;
        do {
            if (spec->trigger_type == kSmashableTrigger_Model
                    && spec->trigger_object.model == pActor->model) {

                SplondificatalizeIdentifier(pActor, &pActor->identifier, i);

                if ((gCurrent_race.race_spec->race_type >= kRaceType_Smash && (tU16)spec->mode_data.shrapnel.connotations.variable_changes.runtime_changes[0].field_0x2 == gCurrent_race.race_spec->options.smash_and_peds.var_smash_number)
                    || (gNet_mode != eNet_mode_none && gCurrent_net_game->type == eNet_game_type_2 && spec->mode_data.shrapnel.connotations.variable_changes.runtime_changes[0].field_0x2 == 1)) {
                    AddSmashTarget(pActor->model, pActor, -1);
                    }
                }
            i++;
            spec++;
        } while (i < gCount_track_smashable_environment_specs);
    }
}

// FUNCTION: CARMA2_HW 0x004f5ec0
// FUNCTION: CARMA2_SW 0x004f1b20
// FUNCTION: CARMA2_CHEAT 0x004fbb60
void C2_HOOK_FASTCALL LoadWastedExplosion(FILE* pF, int* pChance_explosion, int* pExplosion_sound_id, tExplosion_animation* pExplosion_groups) {
    tPath_name the_path;
    char* name;
    char s[256];

    *pChance_explosion = GetAnInt(pF);
    *pExplosion_sound_id = GetAnInt(pF);
    PathCat(the_path, gApplication_path, "COMMON");
    GetALineAndDontArgue(pF, s);
    name = strtok(s, "\t ,/");
    name[strlen(name) - 4] = '\0';
    PathCat(the_path, the_path, name);
    LoadAllImagesInDirectory(&gMisc_storage_space, the_path);
    ReadExplosion(pF, pExplosion_groups);
}

// FUNCTION: CARMA2_HW 0x004f5f60
// FUNCTION: CARMA2_SW 0x004f1bc0
// FUNCTION: CARMA2_CHEAT 0x004fbc00
void C2_HOOK_FASTCALL ChangeSmashModel(br_actor* pActor, br_model* pOld_model, br_model* pNew_model) {
    (void)pOld_model;
    pActor->model = pNew_model;
}

// FUNCTION: CARMA2_HW 0x004f5f70
// FUNCTION: CARMA2_SW 0x004f1bd0
// FUNCTION: CARMA2_CHEAT 0x004fbc10
void C2_HOOK_FASTCALL TurnOnSmashModel(br_actor* pActor) {
    pActor->render_style = BR_RSTYLE_FACES;
}

// FUNCTION: CARMA2_HW 0x004f5f80
// FUNCTION: CARMA2_SW 0x004f1be0
// FUNCTION: CARMA2_CHEAT 0x004fbc20
void C2_HOOK_FASTCALL TurnOffSmashModel(br_actor* pActor) {
    pActor->render_style = BR_RSTYLE_NONE;
}

// FUNCTION: CARMA2_HW 0x004f5f90
// FUNCTION: CARMA2_SW 0x004f1bf0
// FUNCTION: CARMA2_CHEAT 0x004fbc30
void C2_HOOK_FASTCALL SmashRemoveSomeFaces(br_model* pModel, int pCount) {
    pModel->nfaces -= pCount;
    DRModelUpdateAndKevificateMaterials(pModel, BR_MODU_ALL);
}

// FUNCTION: CARMA2_HW 0x004f5fa0
// FUNCTION: CARMA2_SW 0x004f1c00
// FUNCTION: CARMA2_CHEAT 0x004fbc40
void C2_HOOK_FASTCALL SmashRestoreSomeFaces(br_model* pModel, int pFace_count, const tPipe_remove_face* pFace_data, br_material* pMaterial) {
    br_face* face;
    int i;

    face = &pModel->faces[pModel->nfaces];
    for (i = 0; i < pFace_count; i++) {
        face->material = pMaterial;
        face->vertices[0] = pFace_data[i].vertices[0];
        face->vertices[1] = pFace_data[i].vertices[1];
        face->vertices[2] = pFace_data[i].vertices[2];
        face->smoothing = pFace_data[i].smoothing;
        face->flags = 0;
        face++;
    }
    pModel->nfaces += (br_int_16)pFace_count;
    DRModelUpdateAndKevificateMaterials(pModel, BR_MODU_ALL);
}

// FUNCTION: CARMA2_HW 0x004f6020
// FUNCTION: CARMA2_SW 0x004f1c80
// FUNCTION: CARMA2_CHEAT 0x004fbcc0
void C2_HOOK_FASTCALL TurnOnSmashDecal(int pIndex) {
    BrActorAdd(gOther_selfs[0], gDecals[pIndex].actor);
}

// FUNCTION: CARMA2_HW 0x004f6040
// FUNCTION: CARMA2_SW 0x004f1ca0
// FUNCTION: CARMA2_CHEAT 0x004fbce0
void C2_HOOK_FASTCALL TurnOffSmashDecal(int pIndex) {
    BrActorRemove(gDecals[pIndex].actor);
}

// FUNCTION: CARMA2_HW 0x004f6060
// FUNCTION: CARMA2_SW 0x004f1cc0
// FUNCTION: CARMA2_CHEAT 0x004fbd00
void C2_HOOK_FASTCALL ChangeSmashTexture(br_material* pMaterial, tCar_spec* pCar_spec, br_pixelmap* pOld_texture, br_pixelmap* pNew_texture) {

    if (pCar_spec != NULL && pCar_spec->field_0x1960 != NULL) {
        pMaterial->user = pNew_texture;
    } else {
        pMaterial->colour_map = pNew_texture;
    }
    BrMaterialUpdate(pMaterial, BR_MATU_COLOURMAP);
    MungeInternalCarGlass(pCar_spec);
}

inline tCar_spec* C2_HOOK_FASTCALL GetCarSpecFromCollObjID(int pID) {

    if (gNet_mode != eNet_mode_none) {
        if (pID < gNumber_of_net_players) {
            return gNet_players[pID].car;
        } else {
            return NULL;
        }
    } else if ((pID >> 8) == eVehicle_self) {
        return &gProgram_state.current_car;
    } else {
        return GetCarSpec(pID >> 8, pID & 0xff);
    }
}

inline tPhysics_object* C2_HOOK_FASTCALL GetCollObjFromID(int pID) {
    tCar_spec* car;

    if (pID != -1) {
        car = GetCarSpecFromCollObjID(pID);
        if (car != NULL) {
            return car->collision_info;
        } else {
            return NULL;
        }
    } else {
        return NULL;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004f6130
// FUNCTION: CARMA2_SW 0x004f1d90
// FUNCTION: CARMA2_CHEAT 0x004fbdd0
void C2_HOOK_FASTCALL DoNetSmash(tQueued_net_smash* pSmash) {
    tPhysics_object* object;
    tBounds bounds;
    br_matrix34 mat;
    tFace_ref faces[20];
    tFace_ref* face;
    int count;
    int i;

    object = GetCollObjFromID(pSmash->coll_obj_id);
    if (object == NULL) {
        return;
    }
    bounds.mat = &mat;
    BrMatrix34Identity(&mat);
    BrVector3Copy((br_vector3*)mat.m[3], &pSmash->position);
    BrVector3Set(&bounds.original_bounds.min, -0.05f, -0.05f, -0.05f);
    BrVector3Set(&bounds.original_bounds.max, 0.05f, 0.05f, 0.05f);
    FillInBounds(&bounds);
    count = FindFacesInBox(&bounds, faces, REC2_ASIZE(faces), &gWorld_callbacks);
    for (i = 0, face = faces; i < count; i++, face++) {
        if (PointInFace(&pSmash->position, &face->normal, face->d, &face->v[0], &face->v[1], &face->v[2])) {
            gDoing_net_smash = pSmash->flags & 0x1;
            SmashEnvironment(object, face, pSmash->magnitude, &pSmash->position, &pSmash->normal, &pSmash->force, (pSmash->flags >> 1) & 0x1, 1);
            FlushSmashQueue(0);
            gDoing_net_smash = 0;
            return;
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004f60b0
// FUNCTION: CARMA2_SW 0x004f1d10
// FUNCTION: CARMA2_CHEAT 0x004fbd50
void C2_HOOK_FASTCALL ReceivedSmashEnvironment(tQueued_net_smash* pSmash) {
    int i;
    tQueued_net_smash* queued;

    if (gPHIL_last_physics_tick != 0 && gPHIL_last_physics_tick < pSmash->field_0x4) {
        for (i = 0, queued = gQueued_net_smashes; i < (int)REC2_ASIZE(gQueued_net_smashes); i++, queued++) {
            if (queued->field_0x4 == 0) {
                *queued = *pSmash;
                if (gNet_mode == eNet_mode_host && gCount_host_smashes < 1000) {
                    queued = &gNet_host_smashes[gCount_host_smashes].smash;
                    gCount_host_smashes++;
                    *queued = *pSmash;
                }
                return;
            }
        }
    } else {
        DoNetSmash(pSmash);
    }
}

// FUNCTION: CARMA2_HW 0x004f62e0
// FUNCTION: CARMA2_SW 0x004f1f40
// FUNCTION: CARMA2_CHEAT 0x004fbf80
void C2_HOOK_FASTCALL DoQueuedNetSmashes(void) {
    int i;
    tQueued_net_smash* queued;

    if (gNet_mode != eNet_mode_none) {
        for (i = 0, queued = gQueued_net_smashes; i < (int)REC2_ASIZE(gQueued_net_smashes); i++, queued++) {
            if (queued->field_0x4 != 0 && gPHIL_last_physics_tick >= queued->field_0x4) {
                queued->field_0x4 = 0;
                DoNetSmash(queued);
            }
        }
    }
}

inline br_actor* C2_HOOK_FASTCALL FindTheBastard(const char* pShrapnel_id) {
    int i;

    for (i = 0; i < gCount_smashable_noncar_shrapnel_actors; i++) {
        if (gSmashable_noncar_shrapnel_actors[i]->identifier[1] == pShrapnel_id[0]
                && gSmashable_noncar_shrapnel_actors[i]->identifier[2] == pShrapnel_id[1]) {
            return gSmashable_noncar_shrapnel_actors[i];
        }
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x004f6320
// FUNCTION: CARMA2_SW 0x004f1f80
// FUNCTION: CARMA2_CHEAT 0x004fbfc0
void C2_HOOK_FASTCALL ReceivedSmashShraps(tNet_message_chunk_smash_shraps* pContents) {
    br_actor* actor;
    tNon_car_spec* non_car;

    actor = FindTheBastard(pContents->shrapnel_id);
    if (actor != NULL && gProgram_state.track_spec.non_car_list[pContents->index] == NULL) {
        actor = CloneActor(actor);
        sprintf(actor->identifier + 4, "%04d.ACT", pContents->index);
        gProgram_state.track_spec.non_car_list[pContents->index] = actor;
        BrActorAdd(gDont_render_actor, actor);
        BrMatrix34Copy(&actor->t.t.mat, &pContents->mat);
        if (actor->type_data == NULL && (non_car = DoPullActorFromWorld(actor)) != NULL) {
            BrVector3Copy(&non_car->collision_info->v, &pContents->v);
            BrVector3Copy(&non_car->collision_info->omega, &pContents->omega);
            srand(pContents->seed);
            MungeSmokeFire(actor, non_car, &pContents->smoke_fire_chance);
            if (gProgram_state.track_spec.count_non_cars < pContents->index + 1) {
                gProgram_state.track_spec.count_non_cars = pContents->index + 1;
            }
        } else {
            BrActorRemove(actor);
            BrActorFree(actor);
            gProgram_state.track_spec.non_car_list[pContents->index] = NULL;
        }
    }
}

// STUB: CARMA2_HW 0x004f64d0
// STUB: CARMA2_SW 0x004f2130
// STUB: CARMA2_CHEAT 0x004fc170
void C2_HOOK_FASTCALL MungeSmashEdgeTriggers(tU32 pTime) {

    NOT_IMPLEMENTED();
}

