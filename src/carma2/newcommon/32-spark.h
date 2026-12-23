/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef GUARD_32_SPARK_H
#define GUARD_32_SPARK_H

#include "c2_hooks.h"
#include "rec2_types.h"

#ifdef REC2_HW
extern int gShade_list[16];
extern int* gShade_table;
#endif
#ifdef REC2_SW
extern br_pixelmap* gShade_list[16];
extern br_pixelmap** gShade_table;
#endif
extern tSmash_vertex gSmash_glass_fragments[200];
extern int gNum_dust_tables;
extern int gSpark_flags;
extern br_pixelmap* gIt_shade_table;
extern int gAFE_color_cycle;
extern int gSmoke_flags;
extern int gSmoke_num;
extern tSmoke gSmoke[25];
extern br_material* gBlack_material;
extern tSmashable_environment_name* gSmashable_noncars;
extern int gCount_smashable_noncars;
extern tBRender_smoke* gBR_smoke_pointers[35];
extern int gN_BR_smoke_structs;
extern int gColumn_flags;
extern int gNext_column;
extern int gShrapnel_flags;
extern br_model* gShrapnel_model[2];
extern br_pixelmap* gFlame_map[20];
extern br_model* gLollipop_model;
extern tShrapnel gShrapnel[30];
extern tSmoke_column gSmoke_column[10];
extern tSpark gSparks[32];
extern br_matrix4 gCameraToScreen;
extern br_camera* gSpark_cam;
extern tCar_spec* gCar_of_material;
extern int gNum_splash_types;
extern tSplash gSplash[32];
extern int gSplash_flags;
extern br_material* gSplash_material[20];
extern br_model* gSplash_model;
extern br_pixelmap* gFog_shade_table;
extern br_pixelmap* gAcid_shade_table;

extern void C2_HOOK_FASTCALL DrawDot(br_scalar z, tU8* scr_ptr, tU16* depth_ptr, tU8* shade_ptr);

// SetWorldToScreen

// DrawLine3DThroughBRender

extern int C2_HOOK_FASTCALL DrawLine3D(const br_vector3* pStart, const br_vector3* pEnd, br_pixelmap* pScreen, br_pixelmap* pDepth, br_pixelmap* pShade);

extern int C2_HOOK_FASTCALL DrawLine2D(br_vector3* pStart, br_vector3* pEnd, br_pixelmap* pScreen, br_pixelmap* pDepth, br_scalar pBrightness, br_pixelmap* pShade);

extern void C2_HOOK_FASTCALL SetLineModelCols(tU8 pCol);

// ReplaySparks

// RenderSparks

// CreateSingleSpark

// CreateSparks

// CreateSparkShower

extern void C2_HOOK_FASTCALL AdjustSpark(int pSpark_num, br_vector3* pPos, br_vector3* pLength);

extern void C2_HOOK_FASTCALL AdjustShrapnel(int pShrapnel_num, br_vector3* pPos, tU16 pAge, br_material* pMaterial);

extern void C2_HOOK_FASTCALL ResetSparks(void);

extern void C2_HOOK_FASTCALL ResetShrapnel(void);

extern void C2_HOOK_FASTCALL CreateShrapnelShower2(const br_vector3* pPosition, const br_vector3* pVelocity, const br_vector3* pDirection, br_scalar pStrength, tCar_spec* pCar1, tCar_spec* pCar2, int pMaterialCount, br_material** pMaterials);

extern void C2_HOOK_FASTCALL CreateShrapnelShowerWorld(const br_vector3* pPosition, const br_vector3* pVelocity, const br_vector3* pDirection, br_scalar pStrength, int pMaterialCount, br_material** pMaterials);

extern void C2_HOOK_FASTCALL CreateShrapnelShower(const br_vector3* pPosition, const br_vector3* pVelocity, const br_vector3* pDirection, br_scalar pStrength, tCar_spec* pCar1, tCar_spec* pCar2);

// random

extern void C2_HOOK_FASTCALL InitShrapnel(void);

extern void C2_HOOK_FASTCALL LoadInShrapnel(void);

// KillShrapnel

extern void C2_HOOK_FASTCALL DisposeShrapnel(void);

// ReplayShrapnel

extern intptr_t C2_HOOK_CDECL ActorFunks(br_actor* pActor, void* pContext);

extern void C2_HOOK_FASTCALL MasterDisableCarFunks(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL MasterEnableCarFunks(tCar_spec* pCar_spec);

extern int C2_HOOK_FASTCALL SetPixelmap(br_material* pMaterial);

extern void C2_HOOK_FASTCALL DoCamouflageThing(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL DoSolidGraniteThing(tCar_spec* pCar);

#ifdef REC2_HW
extern void C2_HOOK_CDECL DoTrueColModelThing(br_actor* pActor, br_model* pModel, br_material* pMaterial, void* pArg4, br_uint_8 pArg5, int pArg6);

extern int C2_HOOK_FASTCALL SetFoxModelCallback(br_model* pModel);

extern int C2_HOOK_FASTCALL ResetFoxModelCallback(br_model* pModel);

extern int C2_HOOK_FASTCALL ResetFoxLighting(br_material* pMaterial);

extern void C2_HOOK_FASTCALL CancelAlternateFoxEffect(tCar_spec* pCar_spec);

extern int C2_HOOK_FASTCALL SetFoxLighting(br_material* pMaterial);

extern void C2_HOOK_FASTCALL SetupAlternateFoxEffect(tCar_spec* pCar_spec);
#endif

#ifdef REC2_SW
extern void C2_HOOK_CDECL DoModelThing(br_actor* pActor, br_model* pModel, br_material* pMaterial, void* pArg4, br_uint_8 pArg5, int pArg6);

extern void C2_HOOK_FASTCALL SetModelShade(br_model* pModel, br_pixelmap* pIndex_shade, int pArg3);
#endif

extern int C2_HOOK_FASTCALL RestorePixelmap(br_material* pMaterial);

extern void C2_HOOK_FASTCALL RestoreCarPixelmaps(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL MungeShrapnel(tU32 pTime);

extern void C2_HOOK_FASTCALL DrMatrix34Rotate(br_matrix34* mat, br_angle r, const br_vector3* a);

extern int C2_HOOK_CDECL CmpSmokeZ(const void* p1, const void* p2);

extern void C2_HOOK_FASTCALL InitSmokeStuff(void);

extern void C2_HOOK_FASTCALL DustRotate(void);

extern void C2_HOOK_FASTCALL RenderRecordedSmokeCircles(void);

// RecordSmokeCircle

// SmokeCircle3D

// ReplaySmoke

extern void C2_HOOK_FASTCALL GenerateContinuousSmoke(tCar_spec* pCar, int pWheel, tU32 pTime);

// RenderSmoke

extern void C2_HOOK_FASTCALL CreatePuffOfSmoke(br_vector3* pPos, br_vector3* pV, float pStrength, float pDecay_factor, int pType);

extern void C2_HOOK_FASTCALL ResetSmoke(void);

extern void C2_HOOK_FASTCALL AdjustSmoke(int pIndex, tU8 pType, br_vector3* pPos, br_scalar pRadius, br_scalar pStrength);

// ActorError

extern void C2_HOOK_FASTCALL AdjustSmokeColumn(int pIndex, const tSmoke_column_core* pCore, int pVertex, int pColour);

extern void C2_HOOK_FASTCALL CreateSmokeColumn2(int pType, br_actor* pActor, tCar_spec* pCar, tPhysics_object* pObject, int pColour, int pVertex_index, tU32 pLifetime);

extern void C2_HOOK_FASTCALL CreateSmokeColumn(tCar_spec *pCar, br_colour pColour, int pVertex_index, tU32 pLifetime);

extern void C2_HOOK_FASTCALL GenerateSmokeShades(void);

extern void C2_HOOK_FASTCALL GenerateItFoxShadeTable(void);

extern void C2_HOOK_FASTCALL AdjustFlame(int pIndex, int pFrame_count, br_scalar pScale_x, br_scalar pScale_y, br_scalar pOffset_x, br_scalar pOffset_z);

extern void C2_HOOK_FASTCALL ReplayFlame(tSmoke_column* pColumn, br_actor* pActor);

extern void C2_HOOK_FASTCALL FlameAnimate(int pColumn, const br_vector3* pPos, tU32 pTime);

// DoSmokeColumn

// ReplaySmokeColumn

// MungeSmokeColumn

extern void C2_HOOK_FASTCALL DisposeFlame(void);

extern void C2_HOOK_FASTCALL InitFlame(void);

extern void C2_HOOK_FASTCALL InitSplash(FILE* pF);

extern void C2_HOOK_FASTCALL DisposeSplash(void);

// DrawTheGlow

extern void C2_HOOK_FASTCALL PipeInstantUnSmudge(tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL SmudgeCar(tCar_spec* pCar, int pFire_point);

extern void C2_HOOK_FASTCALL ResetSmokeColumns(void);

extern void C2_HOOK_FASTCALL SetSmokeOn(int pSmoke_on);

extern void C2_HOOK_FASTCALL ReallySetSmokeOn(int pSmoke_on);

extern int C2_HOOK_FASTCALL GetSmokeOn(void);

extern void C2_HOOK_FASTCALL StopCarSmoking(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL StopCarSmokingInstantly(tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL StopObjectSmokingInstantly(tPhysics_object* pObject);

extern void C2_HOOK_FASTCALL ConditionalSmokeColumn(tCar_spec* pCar, int pFire_point, int pColour);

// SingleSplash

extern void C2_HOOK_FASTCALL GeneralCreateSplash(tPhysics_object* pObject, const br_vector3* pVelocity, const br_vector3* pOmega, const br_vector3* pNormal, br_scalar pWater_distance, const br_bounds3* pBounds, const br_matrix34* pMatrix, tU32 pTime);

extern void C2_HOOK_FASTCALL CreateSplash(tPhysics_object* pObject, tU32 pTime);

extern void C2_HOOK_FASTCALL GetVelocitiesFromMatrices(br_vector3* pVel, br_vector3* pRot, br_matrix34* pMat_now, br_matrix34* pMat_prev, tU32 pTime);

// MungeSplash

extern void C2_HOOK_FASTCALL GetSmokeShadeTables(FILE* pF);

extern void C2_HOOK_FASTCALL FreeSmokeShadeTables(void);

extern void C2_HOOK_FASTCALL LoadInKevStuff(FILE* pF);

extern void C2_HOOK_FASTCALL DisposeKevStuff(void);

extern void C2_HOOK_FASTCALL DisposeKevStuffCar(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL MakeCarIt(tCar_spec* pCar);

#ifdef REC2_SW
extern void C2_HOOK_FASTCALL FoxifyModel(br_model *pModel);

extern intptr_t C2_HOOK_CDECL FoxifyModelCB(br_actor* pActor, void* pContext);
#endif

extern void C2_HOOK_FASTCALL StopCarBeingIt(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ForEveryModelMaterial(br_model* pModel, tMaterialMaybeUpdate_cbfn* pCallback);

extern intptr_t C2_HOOK_CDECL ForEveryActorMaterial(br_actor* pActor, void* pContext);

extern intptr_t C2_HOOK_CDECL ForEveryActorMaterialNoGrooves(br_actor* pActor, void* pContext);

#ifdef REC2_SW
extern void C2_HOOK_FASTCALL UnFoxifyModel(br_model *pModel);

extern intptr_t C2_HOOK_CDECL UnFoxifyModelCB(br_actor* pActor, void* pContext);
#endif

extern void C2_HOOK_FASTCALL ForEveryCarMaterial(tCar_spec* pCar_spec, tMaterialMaybeUpdate_cbfn* pCallback, int pGrooves);

// ForEveryCarModelCB

extern intptr_t C2_HOOK_CDECL ForEveryCarModelCB(br_actor* pActor, void *pContext);

extern void C2_HOOK_FASTCALL ForEveryCarModel(tCar_spec* pCar_spec, int (C2_HOOK_FASTCALL* pCallback)(br_model*), int pGrooves);

extern int C2_HOOK_FASTCALL MightBlendifyMaterial(br_material* pMaterial, int pBlend_factor);

extern int C2_HOOK_FASTCALL BlendifyMaterialCB(br_material* pMaterial);

extern void C2_HOOK_FASTCALL BlendifyCar(tCar_spec* pCar);

extern int C2_HOOK_FASTCALL UnBlendifyMaterialCB(br_material* pMaterial);

extern void C2_HOOK_FASTCALL UnBlendifyCar(tCar_spec* pCar);

extern int C2_HOOK_FASTCALL IsCarSmoking(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ClearSplashReplay(uintptr_t pObject);

extern void* C2_HOOK_FASTCALL GetSplashIndex(tPhysics_object* pObject);

extern void C2_HOOK_FASTCALL ClearSplashes(tPhysics_object* pObject);

extern void C2_HOOK_FASTCALL AdjustSplashReplay(void* pObject, int pType, float pWater_density, br_vector3* pNormal, br_bounds3* pBounds);

extern void C2_HOOK_FASTCALL InitReplaySplashes(void);

#endif // GUARD_32_SPARK_H
