/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2027 rec2 developers
 */

#ifndef GUARD_34_FINTERAY_H
#define GUARD_34_FINTERAY_H

#include "c2_hooks.h"
#include "rec2_types.h"

extern int gPling_materials;
extern int gActorBoxPick_StopGroovidelics;
extern tFace_ref* gPling_face;
extern br_scalar gNearest_T;
extern int gTemp_group;

extern br_actor* gNearest_actor;
extern int gNearest_face;
extern int gNearest_face_group;
extern br_model* gNearest_model;
extern br_matrix34 gPick_model_to_view__finteray;

extern int C2_HOOK_FASTCALL BadDiv__finteray(br_scalar a, br_scalar b);

extern void C2_HOOK_FASTCALL DRVector2AccumulateScale__finteray(br_vector2* a, br_vector2* b, br_scalar s);

extern int C2_HOOK_FASTCALL PickBoundsTestRay_finteray(br_bounds* pBounds, const br_vector3* pRay_pos, const br_vector3* pRay_dir, br_scalar pT_near, br_scalar pT_far, br_scalar* pNew_t_near, br_scalar* pNew_t_far);

extern int C2_HOOK_FASTCALL ActorRayPick2D(br_actor* pActor, const br_vector3* pPosition, const br_vector3* pDir, br_model* pModel, br_material* pMaterial, dr_pick2d_cbfn* pCallback);

// DRSceneRayPick2D

extern int C2_HOOK_FASTCALL DRModelPick2D_finteray(br_model* pModel, br_material* pMaterial, br_actor* pActor, const br_vector3* pRay_pos, const br_vector3* pRay_dir, br_scalar pT_near, br_scalar pT_far, dr_modelpick2d_cbfn* pCallback, void* pArg);

extern int C2_HOOK_CDECL FindHighestPolyCallBack(br_model* pModel, br_actor* pActor, br_material* pMaterial, const br_vector3* pRay_pos, const br_vector3* pRay_dir, float pT, int pF, int pE, int pV, br_vector3* pPoint, br_vector2* pMap, void* pData);

extern int C2_HOOK_CDECL FindHighestCallBack(br_actor* pActor, br_model* pModel, br_material* pMaterial, const br_vector3* pRay_pos, const br_vector3* pRay_dir, br_scalar pT_near, br_scalar pT_far, void* pArg);

extern void C2_HOOK_FASTCALL ActorFindFace(const br_vector3* pPosition, const br_vector3* pDir, br_actor* pWorld, br_vector3* pNormal, br_scalar* pT, br_material** pMaterial, br_actor** pActor);

extern void C2_HOOK_FASTCALL EnablePlingMaterials(void);

extern void C2_HOOK_FASTCALL DisablePlingMaterials(void);

extern void C2_HOOK_FASTCALL StationarySphereEdgeCollide(const br_vector3* pPoint, const br_vector3* pSphere_center, br_scalar pRadius, br_vector3* pNormal, br_scalar* pCollision_t);

// StationarySphereSphereCollide

// SphereSphereCollide

// StationarySphereEdgeCollide

// PointSphereCollision

// SphereEdgeCollide

// SpherePolyFaceCollide

// SphereBoxFaceCollide

// SphereFaceCollide

extern void C2_HOOK_FASTCALL CheckSingleFace(tFace_ref* pFace, br_vector3* ray_pos, br_vector3* ray_dir, br_vector3* normal, br_scalar* rt, br_vector3* coll_pos);

extern void C2_HOOK_FASTCALL MultiRayCheckSingleFace(int pNum_rays, tFace_ref* pFace, br_vector3* ray_pos, br_vector3* ray_dir, br_vector3* normal, br_scalar* rt);

extern void C2_HOOK_FASTCALL GetNewBoundingBox(br_bounds* b2, const br_bounds* b1, const br_matrix34* m);

extern void C2_HOOK_FASTCALL FillInBounds(tBounds* pBounds);

extern int C2_HOOK_FASTCALL ActorBoxPick(tBounds* bnds, br_actor* ap, br_model* model, br_material* material, tFace_ref* face_list, int max_face, br_matrix34* pMat, const tWorld_callbacks* pWorld_callbacks);

extern int C2_HOOK_FASTCALL ModelPickBox(br_actor* actor, tBounds* bnds, br_model* model, br_material* model_material, tFace_ref* face_list, int max_face, br_matrix34* pMat);

extern void C2_HOOK_FASTCALL ClipToPlaneGE(br_scalar limit, br_vector3* p, int* nv, int i);

extern void C2_HOOK_FASTCALL ClipToPlaneLE(br_scalar limit, br_vector3* p, int* nv, int i);

// BoundsOverlapTest

extern int C2_HOOK_FASTCALL BoundsTransformTest(br_bounds* b1, br_bounds* b2, br_matrix34* M);

extern int C2_HOOK_FASTCALL LineBoxColl(const br_vector3* pStart, const br_vector3* pEnd, const br_bounds* pBounds, br_vector3* pPoint, br_scalar* pT);

extern int C2_HOOK_FASTCALL SphereBoxIntersection(const br_bounds* pBounds, const br_vector3* pCenter, br_scalar pRadius_squared, br_vector3* pClosest);

extern int C2_HOOK_FASTCALL LineBoxCollWithSphere(const br_vector3* pStart, const br_vector3* pEnd, const br_bounds* pBounds, br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT);

extern int C2_HOOK_FASTCALL LineSphereColl(const br_vector3* pStart, const br_vector3* pEnd, const tCollision_shape_sphere_data* pSphere, br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT);

extern int C2_HOOK_FASTCALL LineSphereCollWithSphere(br_vector3* pStart, br_vector3* pEnd, tCollision_shape_sphere_data* pSphere, br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT);

extern int C2_HOOK_FASTCALL LinePolyColl(br_vector3* pStart, br_vector3* pEnd, tCollision_shape_polyhedron_data* pPoly, br_vector3* pPoint, br_scalar pRadius, br_scalar* pT);

extern int C2_HOOK_FASTCALL SpherePolyIntersection(tCollision_shape_polyhedron_data* pPoly, br_vector3* pCenter, br_scalar pRadius, br_vector3* pPoint, br_vector3* pNormal);

extern int C2_HOOK_FASTCALL LinePolyCollWithSphere(br_vector3* pStart, br_vector3* pEnd, tCollision_shape_polyhedron* pShape, br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT);

extern int C2_HOOK_FASTCALL ShapeRayCast(br_vector3* pStart, br_vector3* pEnd, tPhysics_shape* pShape, br_vector3* pPoint, br_scalar* pT, br_vector3* pNormal);

extern int C2_HOOK_FASTCALL ShapeRayCastWithSphere(br_vector3* pStart, br_vector3* pEnd, tPhysics_shape* pShape, br_vector3* pPoint, br_vector3* pNormal, br_scalar* pT);

extern tFace_ref* C2_HOOK_FASTCALL CastRayDownThruFaces(br_vector3* pPosition, tFace_ref* pFaces, int pCount, br_scalar pOffset, br_vector3* pCollision_position);

#endif // GUARD_34_FINTERAY_H
