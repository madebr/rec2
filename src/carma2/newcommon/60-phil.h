/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef GUARD_60_PHIL_H
#define GUARD_60_PHIL_H

#include "c2_hooks.h"
#include "rec2_types.h"

#define NET_OBJECT_HIERARCHY_DEFAULT_SIZE 72

extern int gPHIL_disabled;
extern br_scalar gPHIL_enter_water_drag;
extern br_scalar gPHIL_leave_water_drag;
extern tPhysics_object* gPHIL_list_collision_infos;
extern tU32 gPHIL_last_physics_tick;
extern int gPHIL_count_list_collision_infos;
extern int gPHIL_object_added;
extern const tPhysics_callbacks* gPHIL_callbacks;
extern tPHIL_queued_objects gPhil_queued_objects;
extern int gPHIL_count_queued_objects_for_removal;
extern int gPHIL_count_queued_objects;

extern tU16 C2_HOOK_FASTCALL ScalarToFraction(br_scalar pValue, br_scalar pMin, br_scalar pMax);

extern br_scalar C2_HOOK_FASTCALL FractionToScalar(tU16 pFixed, br_scalar pMin, br_scalar pMax);

extern void C2_HOOK_FASTCALL GetOrientationFromMatrix(tFixed_quat* pOrientation, const br_matrix34* pMatrix);

extern void C2_HOOK_FASTCALL GetMatrixFromOrientation(br_matrix34* pMatrix, const tFixed_quat* pOrientation);

extern tU16 C2_HOOK_FASTCALL OmegaCompScalarTo16(br_scalar pOmega);

// OmegaComp16ToScalar

extern void C2_HOOK_FASTCALL GetOmega16FromOmega(tFixed_vec3* pOmega16, const br_vector3* pOmega);

// GetOmegaFromOmega16

extern int C2_HOOK_FASTCALL GetObjectNetworkStuff(tPhysics_object* pObject, tU8* pBuffer, tU32 pSize);

// GetVelocityAndPosition

extern int C2_HOOK_FASTCALL SizeOfObjectNetworkStuff(tPhysics_joint_type pType);

// WriteObjectNetworkStuff

extern int C2_HOOK_FASTCALL GetHierarchyNetworkStuff(tPhysics_object* pObject, tU8* pBuffer, int pSize);

// FindObject

extern int C2_HOOK_FASTCALL WriteHierarchyNetworkStuff(tU8* pBuffer, tPhysics_object* pObject, int pArg3);

extern int C2_HOOK_FASTCALL GetHierarchyNetworkSize(tPhysics_object* pObject);

extern int C2_HOOK_FASTCALL GetNetworkDataSize(tU8* pNet_data);

// GetSingleMatrixFromNetworkData

extern int C2_HOOK_FASTCALL PHILInit(void);

extern void C2_HOOK_FASTCALL PHILDisable(void);

extern int C2_HOOK_FASTCALL PHILAddObject(tPhysics_object* pObject);

#ifdef REC2_CHEAT
extern void C2_HOOK_FASTCALL PHILVerify(void);
#else
#define PHILVerify() do {} while(0)
#endif

extern int C2_HOOK_FASTCALL PHILRemoveObject(tPhysics_object* pObject);

extern tPhysics_object* C2_HOOK_FASTCALL PHILGetFirstObject(void);

extern tPhysics_object* C2_HOOK_FASTCALL PHILGetNextObject(tPhysics_object* pObject);

extern tU32 C2_HOOK_FASTCALL PHILReturnObjectStatus(tPhysics_object* pObject);

extern int C2_HOOK_FASTCALL PHILMakeObjectPassive(tPhysics_object* pObject);

extern int C2_HOOK_FASTCALL PHILMakeObjectActive(tPhysics_object* pObject, const br_vector3* pVelocity, const br_vector3* pOmega, int pFlag);

extern int C2_HOOK_FASTCALL PHILSetPassiveObjectsMatrix(tPhysics_object* pObject, const br_matrix34* pMatrix);

extern int C2_HOOK_FASTCALL PHILAddActiveObject(tPhysics_object* pInfo, const br_matrix34* pArg2, const br_vector3* pArg3, const br_vector3* pArg4);

extern int C2_HOOK_FASTCALL PHILAddObjectImmediately(tPhysics_object* pObject);

extern int C2_HOOK_FASTCALL PHILAddActiveObjectImmediately(tPhysics_object* pObject, const br_matrix34* pMatrix, const br_vector3* pVelocity, const br_vector3* pOmega);

extern int C2_HOOK_CDECL PHILSetObjectProperty(tPhysics_object* pCollision_info, int pParam, ...);

extern float C2_HOOK_FASTCALL PHILGetObjectProperty(tPhysics_object* pObject, int pProperty);

extern void C2_HOOK_FASTCALL FlushQueuedAddsAndRemoves(void);

extern void C2_HOOK_FASTCALL ChangedObjectsCallbacks(tPhysics_object* pObjects, const tPhysics_callbacks* pCallbacks, tU32 pPeriod);

extern void C2_HOOK_FASTCALL ProcessDrag2(tPHIL_queued_header* pObject_info, tPhysics_object* pObject, br_scalar pDrag, int pFlags, tSpecial_volume* pVolume);

extern void C2_HOOK_FASTCALL ProcessDrag(tPHIL_queued_header* pObject_info, tPhysics_object* pObject, br_scalar pDrag);

extern void C2_HOOK_FASTCALL MarkObjectAndChildrenAsPassive(tPhysics_object* pObject);

extern void C2_HOOK_FASTCALL SetStandardGravity(br_vector3* pV, br_scalar pGravity);

extern void C2_HOOK_FASTCALL ProcessGravity(tPHIL_queued_header* pObject_info, tPhysics_object* pObject, br_scalar pGravity);

extern void C2_HOOK_FASTCALL LevelOutOnSurface(tPhysics_object* pObject);

extern void C2_HOOK_FASTCALL PHILMungeObjects(tPhysics_object* pObjects);

extern void C2_HOOK_FASTCALL PHILActivatePassive(tPhysics_object* pObject, void* pContext);

extern void C2_HOOK_FASTCALL PHILInterpolateObjects(tPhysics_object* pObjects, tU32 pTime);

extern void C2_HOOK_FASTCALL PHILDoPhysics(const tPhysics_callbacks* pCallbacks, tU32 pLast_tick_time, tU32 pFrame_period);

extern void C2_HOOK_FASTCALL PHILApplyPHILObject(tPhysics_object* pObject, const br_matrix34* pMatrix);

#endif // GUARD_60_PHIL_H
