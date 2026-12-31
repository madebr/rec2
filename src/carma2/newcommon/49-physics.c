/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "49-physics.h"

#include "00-car.h"
#include "09-funks.h"
#include "16-graphics1.h"
#include "22-replay.h"
#include "28-world3.h"
#include "32-spark.h"
#include "34-finteray.h"
#include "37-brucetrk.h"
#include "52-errors.h"
#include "60-phil.h"
#include "57-drone.h"
#include "65-hull.h"
#include "globvars.h"
#include "globvrpb.h"
#include "platform.h"
#include "rec2_macros.h"
#include "c2_math.h"
#include "c2_string.h"
#include "c2_stdlib.h"

#include <stddef.h>

#define PHYSICS_BUFFER_PART_SIZE 40000
#define PHYSICS_BUFFER_OTHER_SIZE 50000

/* FIXME: name is a guess; nothing in the exe writes it. */
// GLOBAL: CARMA2_HW 0x006923d8
// GLOBAL: CARMA2_SW 0x0068c430
// GLOBAL: CARMA2_CHEAT 0x00699dc0
tPhysics_object* gTest_object;

// GLOBAL: CARMA2_HW 0x00692dc8
// GLOBAL: CARMA2_SW 0x0068ce20
// GLOBAL: CARMA2_CHEAT 0x0069a940
int gINT_00692dc8;

// GLOBAL: CARMA2_HW 0x00692dcc
// GLOBAL: CARMA2_SW 0x0068ce24
// GLOBAL: CARMA2_CHEAT 0x0069a944
int gPrepared_objects;

// GLOBAL: CARMA2_HW 0x00692dd0
// GLOBAL: CARMA2_SW 0x0068ce28
// GLOBAL: CARMA2_CHEAT 0x0069a948
br_scalar gPhysics_bounds_max_x;

// GLOBAL: CARMA2_HW 0x00692dd4
// GLOBAL: CARMA2_SW 0x0068ce2c
// GLOBAL: CARMA2_CHEAT 0x0069a94c
br_scalar gPhysics_bounds_min_x;

// GLOBAL: CARMA2_HW 0x00692ddc
// GLOBAL: CARMA2_SW 0x0068ce34
// GLOBAL: CARMA2_CHEAT 0x0069a954
int gCount_friction_forces;

// GLOBAL: CARMA2_HW 0x00692de0
// GLOBAL: CARMA2_SW 0x0068ce38
// GLOBAL: CARMA2_CHEAT 0x0069a958
tPhysics_joint_force gFriction_forces[50];

// GLOBAL: CARMA2_HW 0x006940a0
// GLOBAL: CARMA2_SW 0x0068e0f8
// GLOBAL: CARMA2_CHEAT 0x0069bc18
int gPHIL_collision_group;

// GLOBAL: CARMA2_HW 0x006940a4
// GLOBAL: CARMA2_SW 0x0068e0fc
// GLOBAL: CARMA2_CHEAT 0x0069bc1c
int gInter_group_hit_count;

// GLOBAL: CARMA2_HW 0x006940c0
// GLOBAL: CARMA2_SW 0x0068e118
// GLOBAL: CARMA2_CHEAT 0x0069bc38
tPhysicsError_cbfn* gPhysics_error_cb;

// GLOBAL: CARMA2_HW 0x00744818
// GLOBAL: CARMA2_SW 0x0073b2d8
// GLOBAL: CARMA2_CHEAT 0x0074beb8
void* gPhysics_buffer1_ptr;

// GLOBAL: CARMA2_HW 0x00744814
// GLOBAL: CARMA2_SW 0x0073b2d4
// GLOBAL: CARMA2_CHEAT 0x0074beb4
void* gPhysics_buffer2_ptr;

// GLOBAL: CARMA2_HW 0x0074480c
// GLOBAL: CARMA2_SW 0x0073b2cc
// GLOBAL: CARMA2_CHEAT 0x0074beac
int gTotal_count_smash_peds;

// GLOBAL: CARMA2_HW 0x00744810
// GLOBAL: CARMA2_SW 0x0073b2d0
// GLOBAL: CARMA2_CHEAT 0x0074beb0
int gImmortal_peds;

// GLOBAL: CARMA2_HW 0x00744804
// GLOBAL: CARMA2_SW 0x0073b2c4
// GLOBAL: CARMA2_CHEAT 0x0074bea4
int gBOOL_00744804;

// GLOBAL: CARMA2_HW 0x00744800
// GLOBAL: CARMA2_SW 0x0073b2c0
// GLOBAL: CARMA2_CHEAT 0x0074bea0
float gPed_head_scale;

// GLOBAL: CARMA2_HW 0x00744808
// GLOBAL: CARMA2_SW 0x0073b2c8
// GLOBAL: CARMA2_CHEAT 0x0074bea8
tPedestrian* gPedestrian_array;

// GLOBAL: CARMA2_HW 0x0074a5e0
// GLOBAL: CARMA2_SW 0x007410a0
// GLOBAL: CARMA2_CHEAT 0x00751c80
void* gPhysics_buffer3_ptr;

// GLOBAL: CARMA2_HW 0x0074a5e4
// GLOBAL: CARMA2_SW 0x007410a4
// GLOBAL: CARMA2_CHEAT 0x00751c84
int gPHIL_mechanics_time_sync;

// GLOBAL: CARMA2_HW 0x0074a5e8
// GLOBAL: CARMA2_SW 0x007410a8
// GLOBAL: CARMA2_CHEAT 0x00751c88
int gPHIL_munging_objects;

// GLOBAL: CARMA2_HW 0x006940c8
// GLOBAL: CARMA2_SW 0x0068e120
// GLOBAL: CARMA2_CHEAT 0x0069bc40
int gPhysics_other_buffer_capacity;

// GLOBAL: CARMA2_HW 0x00694274
// GLOBAL: CARMA2_SW 0x0068e2cc
// GLOBAL: CARMA2_CHEAT 0x0069bdec
tPed_giblet_size_spec* gGiblet_sizes;

// GLOBAL: CARMA2_HW 0x00694278
// GLOBAL: CARMA2_SW 0x0068e2d0
// GLOBAL: CARMA2_CHEAT 0x0069bdf0
br_model* gPed_spurt_model;

// GLOBAL: CARMA2_HW 0x0069427c
// GLOBAL: CARMA2_SW 0x0068e2d4
// GLOBAL: CARMA2_CHEAT 0x0069bdf4
int gPed_spurty_lumps_count;

// GLOBAL: CARMA2_HW 0x00694268
// GLOBAL: CARMA2_SW 0x0068e2c0
// GLOBAL: CARMA2_CHEAT 0x0069bde0
int gPed_times[3];

// GLOBAL: CARMA2_HW 0x00694280
// GLOBAL: CARMA2_SW 0x0068e2d8
// GLOBAL: CARMA2_CHEAT 0x0069bdf8
br_actor* gPed_limbed_actors[30];

// GLOBAL: CARMA2_HW 0x006942f8
// GLOBAL: CARMA2_SW 0x0068e350
// GLOBAL: CARMA2_CHEAT 0x0069be70
tShrapnel_time_info gPed_spurt_min_max_time;

// GLOBAL: CARMA2_HW 0x006940c4
// GLOBAL: CARMA2_SW 0x0068e11c
// GLOBAL: CARMA2_CHEAT 0x0069bc3c
void* gPhysics_other_buffer;

// GLOBAL: CARMA2_HW 0x006940bc
// GLOBAL: CARMA2_SW 0x0068e114
// GLOBAL: CARMA2_CHEAT 0x0069bc34
void* gPhysics_scratch_ptr;

// GLOBAL: CARMA2_HW 0x006940b0
// GLOBAL: CARMA2_SW 0x0068e108
// GLOBAL: CARMA2_CHEAT 0x0069bc28
int gFace_count;

// GLOBAL: CARMA2_HW 0x00679438
// GLOBAL: CARMA2_SW 0x00673ba8
// GLOBAL: CARMA2_CHEAT 0x00680ce8
int gTesting_sensible_place;

// GLOBAL: CARMA2_HW 0x0079ecbc
// GLOBAL: CARMA2_SW 0x00795248
// GLOBAL: CARMA2_CHEAT 0x007a635c
tPhysics_object* gObject_blocking_sensible_place;

// GLOBAL: CARMA2_HW 0x0065cf78
// GLOBAL: CARMA2_SW 0x006578b0
// GLOBAL: CARMA2_CHEAT 0x00664570
tWorld_callbacks gWorld_callbacks = {
    ProcessForcesCallback,
    ProcessJointForcesCallBack,
    NewFaceListCallBack,
    FindFacesInBox,
    PullActorFromWorld,
    StopGroovidelic,
    GetFrictionFromFace,
    NULL,
};

// count

// FUNCTION: CARMA2_HW 0x004225b0
// FUNCTION: CARMA2_SW 0x00422630
// FUNCTION: CARMA2_CHEAT 0x00422800
void C2_HOOK_FASTCALL DrMatrix34ApplyLPInverse(br_vector3* dest, const br_vector3* source, const br_matrix34* matrix) {
    br_vector3 relative;

    BrVector3Sub(&relative, source, (br_vector3*)matrix->m[3]);
    BrMatrix34TApplyV(dest, &relative, matrix);
}

// AddObjectWallForce

// FUNCTION: CARMA2_HW 0x004268a0
// FUNCTION: CARMA2_SW 0x00426940
int C2_HOOK_FASTCALL AddObjectObjectForce(tPhysics_joint_force* pForces, const br_vector3* pPoint_a, br_scalar pT, const br_vector3* pPoint_b, const br_vector3* pNormal, int pCount, tPhysics_object* pObject_a, tPhysics_object* pObject_b, int pType, void* pUnused, br_scalar pValue) {
    int i;
    int j;
    tPhysics_joint_force* force;

    (void)pUnused;
    if (pCount < 4) {
        pForces[pCount].field_0x0 = 2.f;
        pCount++;
    }
    for (i = 0, force = pForces; i < pCount; i++, force++) {
        if (pT < force->field_0x0) {
            for (j = MIN(3, pCount); j >= i; j--) {
                pForces[j] = pForces[j - 1];
            }
            force->field_0x10 = pValue;
            force->object_a = pObject_a;
            force->object_b = pObject_b;
            BrVector3Sub(&force->point_a, pPoint_a, &pObject_a->cmpos);
            BrVector3Sub(&force->point_b, pPoint_b, &pObject_b->cmpos);
            BrMatrix34TApplyV(&force->direction_a, pNormal, &pObject_a->transform_matrix);
            BrMatrix34TApplyV(&force->direction_b, pNormal, &pObject_b->transform_matrix);
            force->field_0x0 = pT;
            force->type = pType;
            force->field_0xc = NULL;
            return pCount;
        }
    }
    return pCount;
}

// FUNCTION: CARMA2_HW 0x004225f0
// FUNCTION: CARMA2_SW 0x00422670
tFace_ref* C2_HOOK_FASTCALL RayCastThruFaceList(br_vector3* pPosition, br_vector3* pDirection, br_vector3* pNormal, br_scalar* pT, br_vector3* pCollision_position, tFace_ref* pFaces, int pCount) {
    br_vector3 normal;
    br_vector3 collision_position;
    br_scalar t;
    tFace_ref* best;
    int i;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tFace_ref, flags, 0x40);

    *pT = 2.f;
    for (i = 0; i < pCount; i++, pFaces++) {
        if ((pFaces->flags & 0x80) == 0) {
            CheckSingleFace(pFaces, pPosition, pDirection, &normal, &t, &collision_position);
            if (t < *pT) {
                *pT = t;
                BrVector3Copy(pNormal, &normal);
                best = pFaces;
                BrVector3Copy(pCollision_position, &collision_position);
            }
        }
    }
    if (*pT < 2.f) {
        return best;
    } else {
        return NULL;
    }
}

// FUNCTION: CARMA2_HW 0x004226d0
// FUNCTION: CARMA2_SW 0x00422750
// FUNCTION: CARMA2_CHEAT 0x00422920
tFace_ref* C2_HOOK_FASTCALL RayCastThruFaceList2(br_vector3* pPosition, br_vector3* pDirection, br_vector3* pNormal, br_scalar* pT, br_vector3* pCollision_position, tFace_ref* pFaces, int pCount) {
    br_vector3 normal;
    br_vector3 collision_position;
    br_scalar t;
    tFace_ref* best;
    int i;

    *pT = 2.0f;
    for (i = 0; i < pCount; i++, pFaces++) {
        CheckSingleFace(pFaces, pPosition, pDirection, &normal, &t, &collision_position);
        if (t < *pT) {
            *pT = t;
            BrVector3Copy(pNormal, &normal);
            best = pFaces;
            BrVector3Copy(pCollision_position, &collision_position);
        }
    }
    if (*pT < 2.0f) {
        return best;
    } else {
        return NULL;
    }
}

// RayCastInBox

// FaceOffCount2

// FaceOffCount

// FaceOnCount

// EliminateFaces

// GetShapePoint

// GetObjectObjectEdgeIntersections

// GetFaceEdgeIntersection

// GetSphereToFacePoints

// CheckSingleEdgeWithSphere

// GetSphereToEdgePoints

// GetCornerToFacePoints

// CylinderCheck

// CheckTwoEdges

// WorldPointCollision

// CheckSingleEdgeWithObjectEdges

// GetEdgeToEdgePoints

// SetUpWorkspace

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x004228b0
// STUB: CARMA2_SW 0x00422930
// STUB: CARMA2_CHEAT 0x00422a30
int C2_HOOK_FASTCALL GetObjectWallForceInfo(tPhysics_object* pObject, tPhysics_joint_force* pForces, int pCount) {
    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// GetObjectCornerToObjectFacePoints

static int C2_HOOK_FASTCALL TestForNan_physics(const float* f) {

    /* FIXME: copy of TestForNan for inlining in BoundsOverlapTest.
     **/
    if (f != NULL) {
        return ((~*(tU32*)f) & 0x7f800000) == 0;
    } else {
        return 0;
    }
}
#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00425ba0
// FUNCTION: CARMA2_SW 0x00425c40
// FUNCTION: CARMA2_CHEAT 0x00425d30
int C2_HOOK_FASTCALL BoundsOverlapTest(const br_bounds3* pBounds_1, const br_bounds3* pBounds_2) {
    int i;

    if (pBounds_1->min.v[2] > pBounds_2->max.v[2]
            || pBounds_2->min.v[2] > pBounds_1->max.v[2]
            || pBounds_1->min.v[1] > pBounds_2->max.v[1]
            || pBounds_2->min.v[1] > pBounds_1->max.v[1]
            || pBounds_1->min.v[0] > pBounds_2->max.v[0]
            || pBounds_2->min.v[0] > pBounds_1->max.v[0]) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        if (TestForNan_physics(&pBounds_1->min.v[i])
                || TestForNan_physics(&pBounds_1->max.v[i])
                || TestForNan_physics(&pBounds_2->min.v[i])
                || TestForNan_physics(&pBounds_2->max.v[i])) {
            return 0;
        }
    }
    return 1;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// GetObjectObjectEdgePoints

// GetSphereNonSphereForceInfo

// GetSphereSphereForceInfo

// GetSphereShapeForceInfo

// GetNonSphereNonSphereForceInfo

// GetNonSphereShapeForceInfo

// GetObjectObjectForceInfo

// FUNCTION: CARMA2_HW 0x00428480
// FUNCTION: CARMA2_SW 0x00428510
void C2_HOOK_FASTCALL GetShapePoint(br_vector3* pPoint, tPhysics_shape* pShape, tU32 pIndex) {
    switch (pShape->common.type) {
    case kCollisionShapeType_Box:
        BrVector3Set(pPoint,
            (pIndex & 0x2) ? pShape->common.bb.min.v[0] : pShape->common.bb.max.v[0],
            (pIndex & 0x1) ? pShape->common.bb.min.v[1] : pShape->common.bb.max.v[1],
            (pIndex & 0x4) ? pShape->common.bb.min.v[2] : pShape->common.bb.max.v[2]);
        break;
    case kCollisionShapeType_Wireframe:
        BrVector3Copy(pPoint, &pShape->wireframe.wireframe.points[pIndex]);
        return;
    case kCollisionShapeType_Polyhedron:
    case kCollisionShapeType_Wireframe_Polyhedron:
        BrVector3Copy(pPoint, &pShape->polyhedron.polyhedron.points[pIndex]);
        return;
    default:
        return;
    }
}

// FUNCTION: CARMA2_HW 0x00428cf0
// FUNCTION: CARMA2_SW 0x00428d80
int C2_HOOK_FASTCALL AddOldForces(tPhysics_joint_force* pForces, int pCount, const tPhysics_joint_force* pOld_forces, int pOld_count) {
    int i;

    for (i = 0; i < pOld_count && pCount < 40; i++) {
        if (pOld_forces[i].type != 9) {
            pForces[pCount] = pOld_forces[i];
            pCount++;
        }
    }
    return pCount;
}

// FUNCTION: CARMA2_HW 0x00428d40
// FUNCTION: CARMA2_SW 0x00428dd0
// FUNCTION: CARMA2_CHEAT 0x00428ed0
int C2_HOOK_FASTCALL TestObjectOverlap(tPhysics_object* pCollision_1, tPhysics_object* pCollision_2) {
    tPhysics_shape* shape1;
    tPhysics_shape* shape2;

    shape1 = pCollision_1->shape;
    shape2 = pCollision_2->shape;
    if (FlagsAreGo(pCollision_1, pCollision_2)
        && BoundsOverlapTest(&pCollision_1->field_0xf4, &pCollision_2->field_0xf4)) {
        while (shape1 != NULL) {
            while (shape2 != NULL) {
                if (TestShapeEdgeIntersection(pCollision_1, pCollision_2, shape1, shape2)
                    || TestShapeEdgeIntersection(pCollision_2, pCollision_1, shape2, shape1)) {
                    return 1;
                }
                shape2 = shape2->common.next;
            }
            shape1 = shape1->common.next;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00428dc0
// FUNCTION: CARMA2_SW 0x00428e50
// FUNCTION: CARMA2_CHEAT 0x00428f50
int C2_HOOK_FASTCALL TestShapeEdgeIntersection(tPhysics_object* pCollision_info_1, tPhysics_object* pCollision_info_2, tPhysics_shape* pCollision_shape_1, tPhysics_shape* pCollision_shape_2) {
    br_vector3 points[64];
    br_vector3 transformed;
    br_vector3 point;
    br_bounds bounds;
    br_scalar t;
    tPolyhedron_edge_indexes* edges;
    tPolyhedron_edge_indexes* edge;
    int count_edges;
    int i;

    C2_HOOK_BUG_ON(REC2_ASIZE(gDefault_box_collision_wireframe_edges) != 12);

    switch (pCollision_shape_1->common.type) {
    case kCollisionShapeType_Polyhedron:
    case kCollisionShapeType_Wireframe_Polyhedron:
        for (i = 0; i < pCollision_shape_1->polyhedron.polyhedron.count_points; i++) {
            BrMatrix34ApplyP(&transformed, &pCollision_shape_1->polyhedron.polyhedron.points[i], &pCollision_info_1->transform_matrix);
            DrMatrix34ApplyLPInverse(&points[i], &transformed, &pCollision_info_2->transform_matrix);
        }
        edges = pCollision_shape_1->polyhedron.polyhedron.edges;
        count_edges = pCollision_shape_1->polyhedron.polyhedron.count_edges;
        break;
    case kCollisionShapeType_Box:
    case kCollisionShapeType_Wireframe:
    case kCollisionShapeType_Sphere:
        for (i = 0; i < 8; i++) {
            BrVector3Set(&points[i],
                (i & 0x2) ? pCollision_shape_1->common.bb.min.v[0] : pCollision_shape_1->common.bb.max.v[0],
                (i & 0x1) ? pCollision_shape_1->common.bb.min.v[1] : pCollision_shape_1->common.bb.max.v[1],
                (i & 0x4) ? pCollision_shape_1->common.bb.min.v[2] : pCollision_shape_1->common.bb.max.v[2]);
            BrMatrix34ApplyP(&transformed, &points[i], &pCollision_info_1->transform_matrix);
            DrMatrix34ApplyLPInverse(&points[i], &transformed, &pCollision_info_2->transform_matrix);
        }
        edges = gDefault_box_collision_wireframe_edges;
        count_edges = REC2_ASIZE(gDefault_box_collision_wireframe_edges);
        break;
    }
    switch (pCollision_shape_2->common.type) {
    case kCollisionShapeType_Polyhedron:
    case kCollisionShapeType_Wireframe_Polyhedron:
        for (i = 0, edge = edges; i < count_edges; i++, edge++) {
            if (LinePolyColl(&points[edge->index1], &points[edge->index2], &pCollision_shape_2->polyhedron.polyhedron, &point, 0.005f, &t)) {
                return 1;
            }
        }
        break;
    case kCollisionShapeType_Box:
    case kCollisionShapeType_Wireframe:
    case kCollisionShapeType_Sphere:
        BrVector3Set(&bounds.min,
            pCollision_shape_2->common.bb.min.v[0] - 0.005f,
            pCollision_shape_2->common.bb.min.v[1] - 0.005f,
            pCollision_shape_2->common.bb.min.v[2] - 0.005f);
        BrVector3Set(&bounds.max,
            pCollision_shape_2->common.bb.max.v[0] + 0.005f,
            pCollision_shape_2->common.bb.max.v[1] + 0.005f,
            pCollision_shape_2->common.bb.max.v[2] + 0.005f);
        for (i = 0, edge = edges; i < count_edges; i++, edge++) {
            if (LineBoxColl(&points[edge->index1], &points[edge->index2], &bounds, &point, &t)) {
                return 1;
            }
        }
        break;
    }
    return 0;
}

inline int C2_HOOK_FASTCALL TestObjectOverlapIgnoreCloseRelatives(tPhysics_object* pCollision_1, tPhysics_object* pCollision_2) {

    if (pCollision_2 == pCollision_1 || pCollision_1->parent == pCollision_2 || pCollision_2->parent == pCollision_1) {
        return 0;
    }
    return TestObjectOverlap(pCollision_1, pCollision_2);
}

// FUNCTION: CARMA2_HW 0x004293c0
// FUNCTION: CARMA2_SW 0x00429450
// FUNCTION: CARMA2_CHEAT 0x00429550
int C2_HOOK_FASTCALL TestObjectOverlapRecurse(tPhysics_object* pCollision_1, tPhysics_object* pCollision_2) {
    tPhysics_object* child;

    if (TestObjectOverlapIgnoreCloseRelatives(pCollision_1, pCollision_2)) {
        return 1;
    }
    for (child = pCollision_2->child; child != NULL; child = child->next) {
        if (TestObjectOverlapRecurse(pCollision_1, child)) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00429070
// FUNCTION: CARMA2_SW 0x00429100
// FUNCTION: CARMA2_CHEAT 0x00429200
int C2_HOOK_FASTCALL TestForObjectInSensiblePlace(tPhysics_object* pCollision_info_1, tPhysics_object* pCollision_info_2, br_vector3* pVec3, tWorld_callbacks* pCar_callbacks) {
    tPhysics_joint_force forces[8];
    br_vector3 normal;
    int count;
    int i;
    tPhysics_object* object;

    gObject_blocking_sensible_place = NULL;
    GetNewBoundingBox(&pCollision_info_1->field_0xf4, &pCollision_info_1->bb1, &pCollision_info_1->transform_matrix);
    GetFacesNearObject(pCollision_info_1, pCar_callbacks);
    gTesting_sensible_place = 1;
    count = GetObjectWallForceInfo(pCollision_info_1, forces, 0);
    gTesting_sensible_place = 0;
    if (count != 0) {
        BrVector3Copy(&normal, &forces[0].direction_a);
        if (count > 1) {
            for (i = 1; i < count; i++) {
                BrVector3Accumulate(&normal, &forces[i].direction_a);
            }
            BrVector3Normalise(&normal, &normal);
        }
        BrMatrix34ApplyV(pVec3, &normal, &pCollision_info_1->transform_matrix);
        return 0;
    }
    object = pCollision_info_2;
    while (1) {
        if (object == NULL) {
            return -1;
        }
        if (TestObjectOverlapRecurse(pCollision_info_1, object)) {
            BrVector3Add(pVec3, &pCollision_info_1->field_0x10c.min, &pCollision_info_1->field_0x10c.max);
            BrVector3Sub(pVec3, pVec3, &object->field_0x10c.min);
            BrVector3Sub(pVec3, pVec3, &object->field_0x10c.max);
            BrVector3Normalise(pVec3, pVec3);
            gObject_blocking_sensible_place = object;
            return 0;
        }
        object = object->next;
    }
}

// FUNCTION: CARMA2_HW 0x004b7290
// FUNCTION: CARMA2_SW 0x004b39b0
// FUNCTION: CARMA2_CHEAT 0x004bcdc0
br_scalar C2_HOOK_FASTCALL HierarchyCalcEnergy(tPhysics_object* pObject) {
    br_scalar energy;
    br_scalar object_energy;
    int i;

    energy = 0.0f;
    for (; pObject != NULL; pObject = pObject->next) {
        object_energy = 0.0f;
        for (i = 0; i < 3; i++) {
            object_energy += pObject->I.v[i] * REC2_SQR(pObject->omega.v[i]) + pObject->M * REC2_SQR(pObject->v.v[i]);
        }
        energy = HierarchyCalcEnergy(pObject->child) + (object_energy + energy);
    }
    return energy;
}

// CheckCollisionList

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004b77b0
// FUNCTION: CARMA2_SW 0x004b3ed0
// FUNCTION: CARMA2_CHEAT 0x004bd2e0
void C2_HOOK_FASTCALL MakeJointVelocitiesVector(br_scalar* pVelocities, tPhysics_joint_force** pForces, int pCount) {
    tPhysics_object* object;
    br_vector3 v;
    int i;

    for (i = 0; i < pCount; i++) {
        object = pForces[i]->object_a;
        if (pForces[i]->type == 11) {
            pVelocities[i] = -BrVector3Dot(&object->omega, &pForces[i]->direction_a);
            object = pForces[i]->object_b;
            if (object != NULL) {
                pVelocities[i] += BrVector3Dot(&object->omega, &pForces[i]->direction_b);
            }
        } else {
            BrVector3Cross(&v, &object->omega, &pForces[i]->point_a);
            BrVector3Accumulate(&v, &object->velocity_car_space);
            pVelocities[i] = -BrVector3Dot(&pForces[i]->direction_a, &v);
            object = pForces[i]->object_b;
            if (object != NULL) {
                BrVector3Cross(&v, &object->omega, &pForces[i]->point_b);
                BrVector3Accumulate(&v, &object->velocity_car_space);
                pVelocities[i] += BrVector3Dot(&pForces[i]->direction_b, &v);
            }
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x004b7960
// STUB: CARMA2_SW 0x004b4080
// STUB: CARMA2_CHEAT 0x004bd490
void C2_HOOK_FASTCALL ApplySingleForce(tPhysics_joint_force* pForce, br_scalar pAmount) {
    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

inline void C2_HOOK_FASTCALL ApplyJointForces(tPhysics_joint_force** pForces, br_scalar* pAmounts, int pCount) {
    int i;

    for (i = 0; i < pCount; i++) {
        ApplySingleForce(pForces[i], pAmounts[i]);
    }
}

// SkipForces

// ScaleUpObjectMI

// CheckForTwang

// FUNCTION: CARMA2_HW 0x004b8c20
void C2_HOOK_FASTCALL CreateJointForce(tPhysics_object* pObject, tPhysics_object* pPartner, tPhysics_joint_force* pForce, const br_vector3* pDirection) {
    br_vector3 direction;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_joint_force, field_0x0, 0x0);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_joint_force, object_a, 0x4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_joint_force, object_b, 0x8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_joint_force, field_0xc, 0xc);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_joint_force, point_a, 0x14);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_joint_force, point_b, 0x20);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_joint_force, direction_a, 0x2c);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_joint_force, direction_b, 0x38);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_joint_force, type, 0x5c);

    pForce->field_0x0 = 0.f;
    pForce->object_a = pObject;
    pForce->object_b = pPartner;
    pForce->field_0xc = NULL;
    BrVector3Sub(&pForce->point_a, &pObject->physics_joint1->field_0x08, &pObject->cmpos);
    BrVector3Sub(&pForce->point_b, &pObject->physics_joint1->field_0x14, &pPartner->cmpos);
    BrVector3Copy(&pForce->direction_a, pDirection);
    BrMatrix34ApplyV(&direction, pDirection, &pObject->transform_matrix);
    BrMatrix34TApplyV(&pForce->direction_b, &direction, &pPartner->transform_matrix);
    pForce->type = 10;
}

// FUNCTION: CARMA2_HW 0x004b8e10
void C2_HOOK_FASTCALL CreateJointTorque(tPhysics_object* pObject, tPhysics_object* pPartner, tPhysics_joint_force* pForce, const br_vector3* pDirection) {
    br_vector3 direction;

    pForce->field_0x0 = 0.f;
    pForce->object_a = pObject;
    pForce->object_b = pPartner;
    BrVector3Sub(&pForce->point_a, &pObject->physics_joint1->field_0x08, &pObject->cmpos);
    BrVector3Sub(&pForce->point_b, &pObject->physics_joint1->field_0x14, &pPartner->cmpos);
    BrVector3Copy(&pForce->direction_a, pDirection);
    BrMatrix34ApplyV(&direction, &pForce->direction_a, &pObject->transform_matrix);
    BrMatrix34TApplyV(&pForce->direction_b, &direction, &pPartner->transform_matrix);
    pForce->type = 11;
}

inline tPhysics_workspace* C2_HOOK_FASTCALL AllocateObjectWorkspace(int pCount) {
    tPhysics_workspace* workspace;
    int size;

    size = pCount * sizeof(tPhysics_joint_force) + pCount * pCount * 2 * sizeof(br_scalar) + sizeof(tPhysics_workspace);
    workspace = GetPhysicsScratchPointer(size);
    IncreasePhysicsScratchPointer(size);
    workspace->forces = (tPhysics_joint_force*)((tU8*)workspace + sizeof(tPhysics_workspace));
    workspace->count = pCount;
    workspace->field_0x14 = (br_scalar*)(workspace->forces + pCount);
    workspace->field_0x18 = workspace->field_0x14 + pCount * pCount;
    return workspace;
}

// RedoQuickHingeVelocities

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x004b8350
// STUB: CARMA2_SW 0x004b4a70
// STUB: CARMA2_CHEAT 0x004bde80
int C2_HOOK_FASTCALL GetJointForces(tPhysics_object* pObject, tPhysics_joint_force* pForces) {
    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

/* FIXME: pArg6 is never read; its type is a guess. */
// FUNCTION: CARMA2_HW 0x004bd4f0
// FUNCTION: CARMA2_SW 0x004b9c00
// FUNCTION: CARMA2_CHEAT 0x004c3020
void C2_HOOK_FASTCALL GetUniversalRotationAngle(br_matrix34* pMat_1, br_matrix34* pMat_2, br_vector3* pV1, br_vector3* pV2, br_vector3* pV3, undefined4 pArg6, br_vector3* pOut, br_vector3* pAxis) {
    br_vector3 tv;
    br_vector3 tv2;
    br_scalar dot;

    BrMatrix34ApplyV(&tv, pV1, pMat_1);
    BrMatrix34TApplyV(&tv2, &tv, pMat_2);
    BrVector3Add(pAxis, &tv2, pV2);
    BrVector3Normalise(pAxis, pAxis);
    BrMatrix34ApplyV(&tv, pV3, pMat_1);
    BrMatrix34TApplyV(pOut, &tv, pMat_2);
    dot = 2.0f * BrVector3Dot(pOut, pAxis);
    BrVector3Scale(&tv, pAxis, dot);
    BrVector3Sub(pOut, pOut, &tv);
    dot = 2.0f * BrVector3Dot(pOut, pV2);
    BrVector3Scale(&tv, pV2, dot);
    BrVector3Sub(pOut, pOut, &tv);
}

inline tPhysics_object* GetObjectsParent(tPhysics_object* pObject) {
    tPhysics_object* parent;

    parent = pObject->field_0x230;
    if (parent == NULL) {
        PhysicsError(ePhysicsError_NoParent, "");
    }
    return parent;
}

// GetJointLimits

// GetListJointLimits

// GetGroupJointLimits

// LimitOmega

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004c1840
// FUNCTION: CARMA2_SW 0x004bdf70
void C2_HOOK_FASTCALL CapOmega(tPhysics_object* pObject) {
    br_scalar ts = BrVector3LengthSquared(&pObject->omega) * REC2_SQR(0.04f);
    if (ts > (br_scalar)REC2_SQR(1.57)) {
        ts = (br_scalar)sqrt(ts) * (2.0f / 3.14f);
        pObject->omega.v[0] = pObject->omega.v[0] / (2.f * ts);
        pObject->omega.v[1] = pObject->omega.v[1] / (2.f * ts);
        pObject->omega.v[2] = pObject->omega.v[2] / (2.f * ts);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// ListLimitOmega

// GroupLimitOmega

// FUNCTION: CARMA2_HW 0x004b8fe0
// FUNCTION: CARMA2_SW 0x004b5700
void C2_HOOK_FASTCALL PositionWorldJointedObject(tPhysics_object* pObject, br_scalar pDelta_time) {
    br_vector3 axis;
    br_vector3 tv;
    br_scalar ts;

    if (pObject->physics_joint2->type == eJoint_translation) {
        BrMatrix34ApplyV(&axis, &pObject->physics_joint2->hinge_axis, &pObject->transform_matrix);
        ts = BrVector3Dot(&pObject->actor->t.t.translate.t, &axis);
        BrMatrix34ApplyP(&tv, &pObject->physics_joint2->field_0x08, &pObject->actor->t.t.mat);
        BrVector3Sub(&tv, &pObject->field_0x17c, &tv);
        BrVector3Accumulate(&pObject->actor->t.t.translate.t, &tv);
        ts -= BrVector3Dot(&pObject->actor->t.t.translate.t, &axis);
        BrVector3Scale(&tv, &axis, ts);
        BrVector3Accumulate(&pObject->actor->t.t.translate.t, &tv);
        ts = BrVector3Dot(&pObject->v, &axis);
        BrVector3Scale(&pObject->v, &axis, ts);
        TranslateObject(pObject, pDelta_time);
    } else {
        BrMatrix34ApplyP(&tv, &pObject->physics_joint2->field_0x08, &pObject->actor->t.t.mat);
        BrVector3Sub(&tv, &pObject->field_0x17c, &tv);
        BrVector3Accumulate(&pObject->actor->t.t.translate.t, &tv);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004b9230
// FUNCTION: CARMA2_SW 0x004b5950
// FUNCTION: CARMA2_CHEAT 0x004bed60
void C2_HOOK_FASTCALL TranslateAndRotatePartialObject(tPhysics_object* pObject, tPhysics_object** pRoot, br_scalar pDelta_time) {
    tPhysics_object* parent;
    tPhysics_object* child;
    br_matrix34 inverse;
    br_matrix34 relative;
    br_vector3 tv;
    br_vector3 tv2;
    br_vector3 parent_omega;
    br_scalar angle;

    if (pObject->physics_joint1 == NULL || pObject->physics_joint1->type == eJoint_none) {
        if (pObject->physics_joint2 == NULL || pObject->physics_joint2->type == eJoint_none) {
            TranslateObject(pObject, pDelta_time);
            RotateObject(pObject, pDelta_time);
        } else {
            RotateObject(pObject, pDelta_time);
            PositionWorldJointedObject(pObject, pDelta_time);
        }
    } else {
        parent = GetObjectsParent(pObject);
        if (pObject->flags & 0x400) {
            BrMatrix34Mul(&pObject->actor->t.t.mat, &pObject->field_0x1e8, &parent->actor->t.t.mat);
            BrMatrix34TApplyV(&pObject->omega, &parent->rotate_omega, &pObject->field_0x1e8);
            BrVector3Copy(&pObject->rotate_omega, &pObject->omega);
            DrMatrix34ApplyLPInverse(&tv, &parent->cmpos, &pObject->field_0x1e8);
            BrVector3Sub(&tv, &pObject->cmpos, &tv);
            BrVector3Cross(&tv2, &pObject->omega, &tv);
            BrMatrix34ApplyV(&pObject->v, &tv2, &pObject->transform_matrix);
            BrVector3Add(&pObject->v, &parent->v, &pObject->v);
            BrMatrix34TApplyV(&pObject->velocity_car_space, &pObject->v, &pObject->transform_matrix);
        } else {
            switch (pObject->physics_joint1->type) {
            case eJoint_hinge:
            case eJoint_quick_hinge:
                BrMatrix34ApplyV(&tv, &parent->rotate_omega, &parent->transform_matrix);
                BrMatrix34TApplyV(&parent_omega, &tv, &pObject->transform_matrix);
                angle = ((pObject->omega.v[0] - parent_omega.v[0]) * pObject->physics_joint1->hinge_axis.v[0]
                    + (pObject->omega.v[1] - parent_omega.v[1]) * pObject->physics_joint1->hinge_axis.v[1]
                    + (pObject->omega.v[2] - parent_omega.v[2]) * pObject->physics_joint1->hinge_axis.v[2])
                    * pDelta_time;
                BrMatrix34LPInverse(&inverse, &parent->transform_matrix);
                BrMatrix34Mul(&relative, &pObject->transform_matrix, &inverse);
                BrMatrix34Mul(&pObject->actor->t.t.mat, &relative, &parent->actor->t.t.mat);
                BrMatrix34PreRotate(&pObject->actor->t.t.mat, BrRadianToAngle(angle), &pObject->physics_joint1->hinge_axis);
                BrVector3Copy(&pObject->rotate_omega, &pObject->omega);
                BrMatrix34ApplyV(&tv, &pObject->omega, &pObject->transform_matrix);
                BrMatrix34TApplyV(&pObject->omega, &tv, &pObject->actor->t.t.mat);
                break;
            case eJoint_universal:
                RotateObject(pObject, pDelta_time);
                break;
            case eJoint_ball_n_socket:
                RotateObject(pObject, pDelta_time);
                break;
            default:
                PhysicsError(ePhysicsError_UnknownHingeType, NULL);
            }
            BrMatrix34ApplyP(&tv, &pObject->physics_joint1->field_0x08, &pObject->actor->t.t.mat);
            BrMatrix34ApplyP(&tv2, &pObject->physics_joint1->field_0x14, &parent->actor->t.t.mat);
            BrVector3Sub(&tv, &tv2, &tv);
            BrVector3Accumulate(&pObject->actor->t.t.translate.t, &tv);
        }
    }
    for (child = pObject->child; child != NULL; child = child->next) {
        TranslateAndRotatePartialObject(child, pRoot, pDelta_time);
    }
    if (pObject->physics_joint2 != NULL) {
        *pRoot = pObject;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004b8ee0
// FUNCTION: CARMA2_SW 0x004b5600
// FUNCTION: CARMA2_CHEAT 0x004bea10
void C2_HOOK_FASTCALL TranslateAndRotateJointedObject(tPhysics_object* pObject, br_scalar pDelta_time) {
    tPhysics_object* root;
    tPhysics_object* object;
    tPhysics_object* parent;
    br_vector3 pos;
    br_vector3 parent_pos;

    root = NULL;
    TranslateAndRotatePartialObject(pObject, &root, pDelta_time);
    if (root != NULL && root->field_0x230 != NULL) {
        object = root;
        PositionWorldJointedObject(object, pDelta_time);
        do {
            parent = object->field_0x230;
            BrMatrix34ApplyP(&pos, &object->physics_joint1->field_0x08, &object->actor->t.t.mat);
            BrMatrix34ApplyP(&parent_pos, &object->physics_joint1->field_0x14, &parent->actor->t.t.mat);
            BrVector3Sub(&pos, &pos, &parent_pos);
            BrVector3Accumulate(&object->parent->actor->t.t.translate.t, &pos);
            object = object->field_0x230;
        } while (object->field_0x230 != NULL);
        TrialPositionChildren(pObject);
    }
}

#if defined(REC2_MATCHING) && defined(_MSC_VER)
#pragma inline_depth(0)
#endif

// FUNCTION: CARMA2_HW 0x004b9650
// FUNCTION: CARMA2_SW 0x004b5d70
// FUNCTION: CARMA2_CHEAT 0x004bf180
int C2_HOOK_FASTCALL CountJointForces(tPhysics_object* pObject, tPhysics_object* pParent) {
    tPhysics_joint* joint;
    tPhysics_object* child;
    int count;

    joint = pObject->physics_joint1;
    pObject->field_0x230 = pParent;
    pObject->field_0x1e4 = NULL;
    if (joint != NULL && !(pObject->flags & 0x400)) {
        switch (joint->type) {
        case eJoint_none:
            count = 0;
            break;
        case eJoint_universal:
            count = 4;
            break;
        case eJoint_ball_n_socket:
            count = 3;
            break;
        case eJoint_quick_hinge:
            if (pParent->field_0x1e4 == NULL) {
                count = 2;
                pObject->field_0x1e4 = (tPhysics_quick_hinge*)-1;
                pParent->field_0x1e4 = (tPhysics_quick_hinge*)-1;
                break;
            }
            joint->type = eJoint_hinge;
            /* fall through */
        case eJoint_hinge:
            count = 5;
            break;
        default:
            PhysicsError(8, "");
        }
    } else {
        count = 0;
    }
    if (pObject->physics_joint2 != NULL) {
        switch (pObject->physics_joint2->type) {
        case eJoint_universal:
            count += 4;
            break;
        case eJoint_ball_n_socket:
            count += 3;
            break;
        case eJoint_translation:
            count += 2;
            break;
        default:
            break;
        }
    }
    if (!(pObject->flags & 0x400)) {
        pParent = pObject;
    }
    for (child = pObject->child; child != NULL; child = child->next) {
        count += CountJointForces(child, pParent);
    }
    return count;
}

#if defined(REC2_MATCHING) && defined(_MSC_VER)
#pragma inline_depth()
#endif

// FUNCTION: CARMA2_HW 0x004b7510
// FUNCTION: CARMA2_SW 0x004b3c30
// FUNCTION: CARMA2_CHEAT 0x004bd040
void C2_HOOK_FASTCALL MoveJointedObject(tPhysics_object* pObject, float pDelta_time) {
    tPhysics_joint_force* force_list[40];
    br_scalar velocities[100];
    br_scalar amounts[100];
    tPhysics_workspace* workspace;
    tPhysics_joint_force* forces;
    int count;
    int i;

    count = CountJointForces(pObject, NULL);
    if (count != 0) {
        workspace = AllocateObjectWorkspace(count);
        forces = workspace->forces;
        count = GetJointForces(pObject, forces);
        pObject->field_0x218 = workspace;
        for (i = 0; i < count; i++) {
            force_list[i] = forces;
            forces++;
        }
        MakeMatrix(workspace->field_0x18, count, force_list, count);
        MakeJointVelocitiesVector(velocities, force_list, count);
        RQMatrixSolveWithNegatives(workspace->field_0x18, workspace->field_0x14, velocities, amounts, count);
        if (pDelta_time != 0.0f) {
            HierarchyCalcEnergy(pObject);
            ApplyJointForces(force_list, amounts, count);
            HierarchyCalcEnergy(pObject);
            if (pDelta_time > 0.0f) {
                TranslateAndRotateJointedObject(pObject, pDelta_time);
            }
        }
    } else if (pObject->child != NULL) {
        TranslateAndRotateJointedObject(pObject, pDelta_time);
    } else {
        TranslateObject(pObject, pDelta_time);
        RotateObject(pObject, pDelta_time);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004b9750
// FUNCTION: CARMA2_SW 0x004b5e70
// FUNCTION: CARMA2_CHEAT 0x004bf280
void C2_HOOK_FASTCALL TellPhysicsJointsHaveChanged(tPhysics_object* pCollision_info) {

    pCollision_info->field_0x218 = 0;
    MoveJointedObject(pCollision_info, 0.0f);
    gINT_00692dc8 = 1;
}

static inline void C2_HOOK_FASTCALL CombineBounds(br_bounds* pDest, const br_bounds* pBounds) {
    int i;

    for (i = 0; i < 3; i++) {
        if (pBounds->min.v[i] < pDest->min.v[i]) {
            pDest->min.v[i] = pBounds->min.v[i];
        }
        if (pBounds->max.v[i] > pDest->max.v[i]) {
            pDest->max.v[i] = pBounds->max.v[i];
        }
    }
}

void C2_HOOK_FASTCALL GetWorldBoundingBoxForObjects(tPhysics_object* pObject, br_bounds* pBounds) {

    for (; pObject != NULL; pObject = pObject->next) {
        GetWorldBoundingBoxForObject(pObject, pBounds);
    }
}

// FUNCTION: CARMA2_HW 0x004b9ce0
// FUNCTION: CARMA2_SW 0x004b6400
// FUNCTION: CARMA2_CHEAT 0x004bf810
void C2_HOOK_FASTCALL GetWorldBoundingBoxForObject(tPhysics_object* pObject, br_bounds* pBounds) {
    br_bounds bounds;
    tPhysics_object* child;
    br_scalar extent;
    int i;

    GetNewBoundingBox(&pObject->field_0xf4, &pObject->bb1, &pObject->transform_matrix);
    GetNewBoundingBox(&bounds, &pObject->bb1, &pObject->actor->t.t.mat);
    for (i = 0; i < 3; i++) {
        if (pObject->field_0xf4.min.v[i] > bounds.min.v[i]) {
            pObject->field_0xf4.min.v[i] = bounds.min.v[i];
        }
        if (pObject->field_0xf4.max.v[i] < bounds.max.v[i]) {
            pObject->field_0xf4.max.v[i] = bounds.max.v[i];
        }
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4305) // '-=' : truncation from 'double ' to 'br_scalar '
#endif
        pObject->field_0xf4.min.v[i] -= 0.0025;
        pObject->field_0xf4.max.v[i] += 0.0025;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
    }
    pObject->field_0x10c = pObject->field_0xf4;
    for (child = pObject->child; child != NULL; child = child->next) {
        GetWorldBoundingBoxForObject(child, &pObject->field_0x10c);
    }
    if (pBounds != NULL) {
        CombineBounds(pBounds, &pObject->field_0x10c);
    } else {
        extent = pObject->field_0x10c.max.v[0] - pObject->transform_matrix.m[3][0];
        if (gPhysics_bounds_max_x <= extent) {
            gPhysics_bounds_max_x = extent;
        }
        extent = pObject->field_0x10c.min.v[0] - pObject->transform_matrix.m[3][0];
        if (gPhysics_bounds_min_x >= extent) {
            gPhysics_bounds_min_x = extent;
        }
    }
}

int C2_HOOK_FASTCALL MatricesAreIdentical(br_matrix34* pMat1, br_matrix34* pMat2) {
    int i;
    int j;

    for (i = 3; i >= 0; i--) {
        for (j = 0; j < 3; j++) {
            if (pMat1->m[i][j] != pMat2->m[i][j]) {
                return 0;
            }
        }
    }
    return 1;
}

// FUNCTION: CARMA2_HW 0x004b99e0
// FUNCTION: CARMA2_SW 0x004b6100
// FUNCTION: CARMA2_CHEAT 0x004bf510
void C2_HOOK_FASTCALL InternalPrepareObject(tPhysics_object* pObject) {
    br_vector3 offset;

    if (pObject->M == 0.0f) {
        pObject->M = 0.01f;
        BrVector3SetFloat(&pObject->I, 0.01f, 0.01f, 0.01f);
    }
    pObject->field_0x1de = 0;
    pObject->collision_flag = 0;
    pObject->field_0x1dc = 0;
    pObject->field_0x1e4 = 0;
    pObject->flags &= ~0x0200;
    pObject->flags &= ~0x1000;
    pObject->field_0x21c = 1.0f;
    pObject->field183_0x1d8 = pObject;
    pObject->field_0x218 = 0;
    pObject->field_0x1e0 = pObject->disable_move_rotate;
    BrMatrix34TApplyV(&pObject->velocity_car_space, &pObject->v, &pObject->transform_matrix);
    BrVector3Copy(&pObject->field_0x1b4, &pObject->v);
    BrVector3Copy(&pObject->field_0x1cc, &pObject->omega);
    if (pObject->parent != NULL) {
        pObject->disable_move_rotate = pObject->parent->disable_move_rotate;
    }
    if (!pObject->disable_move_rotate && pObject->field_0x1df) {
        pObject->field_0x21c *= 50.0f;
        BrVector3Scale(&pObject->I, &pObject->I, 50.0f);
    }
    if (pObject->disable_move_rotate & (pObject->field_0xf0 != 2)) {
        BrMatrix34Copy(&pObject->actor->t.t.mat, &pObject->transform_matrix);
        if (pObject->child != NULL) {
            PrepareForCollisions(pObject->child);
        }
        if (pObject->parent == NULL) {
            GetWorldBoundingBoxForObject(pObject, NULL);
        }
    } else if (pObject->field_0xf0 == 2) {
        pObject->field_0x230 = pObject->parent;
        BrVector3Sub(&offset, (br_vector3*)pObject->actor->t.t.mat.m[3], (br_vector3*)pObject->transform_matrix.m[3]);
        if (BrVector3LengthSquared(&offset) > 1.0) {
            DumpDronePhysicsState(pObject);
            PhysicsWarning("Stupid trial position");
            BrMatrix34Copy(&pObject->transform_matrix, &pObject->actor->t.t.mat);
        }
        if (!MatricesAreIdentical(&pObject->transform_matrix, &pObject->actor->t.t.mat)) {
            pObject->disable_move_rotate = 0;
        }
        if (pObject->child != NULL) {
            PrepareForCollisions(pObject->child);
        }
        GetWorldBoundingBoxForObject(pObject, NULL);
    } else {
        if (pObject->field_0xf0 != 1) {
            BrMatrix34LPNormalise(&pObject->actor->t.t.mat, &pObject->transform_matrix);
        } else {
            BrMatrix34Copy(&pObject->field_0xbc, &pObject->actor->t.t.mat);
        }
        if (pObject->child != NULL) {
            PrepareForCollisions(pObject->child);
        }
        if (pObject->parent == NULL) {
            MoveJointedObject(pObject, 0.04f);
            GetWorldBoundingBoxForObject(pObject, NULL);
        }
    }
}

// STUB: CARMA2_HW 0x004b9770
// STUB: CARMA2_SW 0x004b5e90
// STUB: CARMA2_CHEAT 0x004bf2a0
void C2_HOOK_FASTCALL PrepareObject(tPhysics_object* pObject, tPhysics_object** pList) {
    NOT_IMPLEMENTED();
}

void C2_HOOK_FASTCALL PrepareForCollisions(tPhysics_object* pObject) {

    for (; pObject != NULL; pObject = pObject->next) {
        InternalPrepareObject(pObject);
    }
}

inline int CheckPointVelocities(tPhysics_object* pObject, br_scalar pMax_velocity_squared) {
    int i;
    br_vector3 point;
    br_vector3 base;
    br_vector3 velocity;

    BrVector3Cross(&base, &pObject->omega, &pObject->cmpos);
    BrVector3Accumulate(&base, &pObject->velocity_car_space);
    for (i = 0; i < 8; i++) {
        if (i & 0x2) {
            point.v[0] = pObject->bb1.min.v[0];
        } else {
            point.v[0] = pObject->bb1.max.v[0];
        }
        if (i & 0x1) {
            point.v[1] = pObject->bb1.min.v[1];
        } else {
            point.v[1] = pObject->bb1.max.v[1];
        }
        if (i & 0x4) {
            point.v[2] = pObject->bb1.min.v[2];
        } else {
            point.v[2] = pObject->bb1.max.v[2];
        }
        BrVector3Cross(&velocity, &pObject->omega, &point);
        BrVector3Accumulate(&velocity, &base);
        if (BrVector3LengthSquared(&velocity) > pMax_velocity_squared) {
            return 0;
        }
    }
    return 1;
}

// FUNCTION: CARMA2_HW 0x004baa00
// FUNCTION: CARMA2_SW 0x004b7120
// FUNCTION: CARMA2_CHEAT 0x004c0530
int C2_HOOK_FASTCALL WriteNewPositions(tPhysics_object* pObject) {
    int all_doing_nothing;
    int doing_nothing;
    br_vector3 tv;
    br_scalar energy;
    br_scalar v_squared;
    br_scalar length;
    br_scalar normal_v;
    br_scalar normal_v2;

    all_doing_nothing = 1;
    for (; pObject != NULL; pObject = pObject->next) {
        if (pObject->field_0x21c != 1.0f) {
            pObject->I.v[0] /= pObject->field_0x21c;
            pObject->I.v[1] /= pObject->field_0x21c;
            pObject->I.v[2] /= pObject->field_0x21c;
        }
        if (pObject->field_0xf0) {
            pObject->field_0xf0 = 0;
            pObject->disable_move_rotate = ((tU32)pObject->flags >> 5) & 0x1;
        }
        doing_nothing = 0;
        pObject->flags = (pObject->flags & ~0x100) | (((tU32)pObject->flags >> 1) & 0x100);
        if (!pObject->disable_move_rotate) {
            if (pObject->field_0x1df && pObject->field183_0x1d8 == pObject) {
                pObject->field_0x1df = 0;
            }
            BrVector3Add(&tv, &pObject->field_0x1cc, &pObject->omega);
            energy = (pObject->I.v[0] * (tv.v[0] * tv.v[0])
                + pObject->I.v[1] * (tv.v[1] * tv.v[1])
                + pObject->I.v[2] * (tv.v[2] * tv.v[2])) / pObject->M;
            if (!pObject->collision_flag && pObject->field_0x1df) {
                v_squared = 0.0f;
            } else {
                v_squared = BrVector3LengthSquared(&pObject->v);
            }
            if (v_squared < 0.001 && energy < 0.03 * 0.003) {
                length = BrVector3Length(&pObject->field_0x54);
                tv.v[0] = pObject->field_0x54.v[0] / length;
                tv.v[1] = pObject->field_0x54.v[1] / length;
                tv.v[2] = pObject->field_0x54.v[2] / length;
                normal_v = -BrVector3Dot(&tv, &pObject->v);
                normal_v2 = -BrVector3Dot(&tv, &pObject->field_0x1b4);
                if (pObject->field_0x1df
                    || (normal_v < 0.012f && length * 0.9f < normal_v - normal_v2 && CheckPointVelocities(pObject, 0.0004f))) {
                    if (pObject->physics_joint2 == NULL || pObject->collision_flag || pObject->transform_matrix.m[1][1] > 0.999) {
                        doing_nothing = 1;
                        BrVector3SetFloat(&pObject->v, 0.0f, 0.0f, 0.0f);
                        BrVector3SetFloat(&pObject->omega, 0.0f, 0.0f, 0.0f);
                        BrVector3SetFloat(&pObject->rotate_omega, 0.0f, 0.0f, 0.0f);
                    }
                }
            }
        }
        pObject->field_0x1df = doing_nothing;
        BrMatrix34Copy(&pObject->transform_matrix, &pObject->actor->t.t.mat);
        BrMatrix34ApplyP(&pObject->pos, &pObject->cmpos, &pObject->transform_matrix);
        if (pObject->child != NULL) {
            doing_nothing = WriteNewPositions(pObject->child);
            if (pObject->field_0x1df) {
                pObject->field_0x1df += doing_nothing * 2;
            }
        } else {
            pObject->field_0x1df *= 3;
        }
        all_doing_nothing &= (pObject->field_0x1df >> 1) & 0x1;
    }
    return all_doing_nothing;
}

// FUNCTION: CARMA2_HW 0x004b9eb0
// FUNCTION: CARMA2_SW 0x004b65d0
// FUNCTION: CARMA2_CHEAT 0x004bf9e0
void C2_HOOK_FASTCALL SetListDoingNothingFlag(tPhysics_object* pObject, int pFlag) {
    while (pObject != NULL) {
        pObject->disable_move_rotate = pFlag;
        pObject->field_0x1df = 0;
        if (pObject->child != NULL) {
            SetListDoingNothingFlag(pObject->child, pFlag);
        }
        pObject = pObject->next;
    }
}

// FUNCTION: CARMA2_HW 0x004b9e40
// FUNCTION: CARMA2_SW 0x004b6560
// FUNCTION: CARMA2_CHEAT 0x004bf970
void C2_HOOK_FASTCALL SetGroupDoingNothingFlag(tPhysics_object* pObject, int pFlag) {
    tPhysics_object* object;

    pObject->disable_move_rotate = pFlag;
    object = pObject;
    do {
        SetHierarchyDoingNothingFlag(object, pFlag);
        object = object->field183_0x1d8;
    } while (object != NULL && object != pObject);
}

// FUNCTION: CARMA2_HW 0x004b9ef0
// FUNCTION: CARMA2_SW 0x004b6610
// FUNCTION: CARMA2_CHEAT 0x004bfa20
void C2_HOOK_FASTCALL SetHierarchyDoingNothingFlag(tPhysics_object* pObject, int pFlag) {
    pObject->disable_move_rotate = pFlag;
    pObject->field_0x1df = 0;
    if (pObject->child != NULL) {
        SetListDoingNothingFlag(pObject->child, pFlag);
    }
}

inline void CheckDoingNothingFlag(tPhysics_object* pObject) {
    tPhysics_object* object;
    tU8 flag;

    for (; pObject != NULL; pObject = pObject->next) {
        if (!pObject->disable_move_rotate && (pObject->field_0x1df & 0x2)) {
            flag = 0x2;
            for (object = pObject->field183_0x1d8; object != pObject; object = object->field183_0x1d8) {
                flag &= object->field_0x1df;
            }
            if (flag & 0x2) {
                SetGroupDoingNothingFlag(pObject, 1);
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x004bae80
// FUNCTION: CARMA2_SW 0x004b75a0
void C2_HOOK_FASTCALL SetGroup(tPhysics_object* pObject, int pGroup) {
    tPhysics_object* child;

    child = pObject->child;
    pObject->field_0x1dc = (tU8)pGroup;
    for (; child != NULL; child = child->next) {
        if (child->physics_joint1 != NULL && child->physics_joint1->type != eJoint_none) {
            SetGroup(child, pGroup);
        }
    }
}

// GroupTogether

// GetPreCalculatedJointForces

// FUNCTION: CARMA2_HW 0x004b9f40
// FUNCTION: CARMA2_SW 0x004b6660
// FUNCTION: CARMA2_CHEAT 0x004bfa70
void C2_HOOK_FASTCALL MakeObjectListDoSomething(tPhysics_object* pObject) {
    while (pObject != NULL) {
        if (pObject->disable_move_rotate) {
            pObject->box_face_ref = gFace_num__car - 2;
            pObject->disable_move_rotate = 0;
        }
        if (pObject->child != NULL) {
            MakeObjectListDoSomething(pObject->child);
        }
        pObject = pObject->next;
    }
}

// CheckForObjectTouchingAnotherObject

// CheckForObjectListTouchingAnotherObject

// CheckForObjectHierachyTouchingAnotherObject

// CheckForObjectHierachyTouchingObjectList

// MakeObjectDoSomething

// GetReducedList

// ReduceReducedList

// FUNCTION: CARMA2_HW 0x004bd9b0
// FUNCTION: CARMA2_SW 0x004ba0d0
// FUNCTION: CARMA2_CHEAT 0x004c34e0
void C2_HOOK_FASTCALL SetObjectTrialPositionType(tPhysics_object* pObject, int pType) {
    tPhysics_object* child;

    child = pObject->child;
    pObject->field_0xf0 = pType;
    for (; child != NULL; child = child->next) {
        SetObjectTrialPositionType(child, pType);
    }
}

// FillInTrialWorkspace

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004ba4f0
// FUNCTION: CARMA2_SW 0x004b6c10
// FUNCTION: CARMA2_CHEAT 0x004c0020
int C2_HOOK_FASTCALL FlagsAreGo(tPhysics_object* pCollision_1, tPhysics_object* pCollision_2) {
    int blocked;

    blocked = (pCollision_1->field_0x1a0 & pCollision_2->field_0x1a4)
        || (pCollision_2->field_0x1a0 & pCollision_1->field_0x1a4)
        || (pCollision_1->flags & 4)
        || (pCollision_2->flags & 4);
    return !blocked;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// CollideObjectWithReducedObjectList

// AddObjectToReducedList

// ReducedFindObjectCollisions

// FindObjectCollisions

// DoRigidJoints

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x004baec0
// STUB: CARMA2_SW 0x004b75e0
// STUB: CARMA2_CHEAT 0x004c09f0
int C2_HOOK_FASTCALL DoInterGroupCollisions(tPhysics_object** pObject_list, tPhysics_object* pObject, tPhysics_joint_force* pForces, tPhysics_joint_force* pOld_forces, int pCount_old_forces, tWorld_callbacks* pCallbacks) {
    /* FIXME: the types of pForces, pOld_forces and pCount_old_forces are guesses */
    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004ba550
// FUNCTION: CARMA2_SW 0x004b6c70
// FUNCTION: CARMA2_CHEAT 0x004c0080
int C2_HOOK_FASTCALL ReduceEffectOfForces(tPhysics_joint_force* pForces, br_scalar* pImpulses, int pCount, const int* pIndices, int pIndex_count, br_scalar pThreshold) {
    int i;
    br_scalar total;

    total = 0.0f;
    for (i = 0; i < pIndex_count; i++) {
        total += pImpulses[pIndices[i]];
    }
    if (total <= pThreshold) {
        return 0;
    }
    pThreshold /= total;
    gINT_00692dc8 = 1;
    for (i = 0; i < pCount; i++) {
        pImpulses[i] = -pImpulses[i];
    }
    for (i = 0; i < pIndex_count; i++) {
        pImpulses[pIndices[i]] *= -pThreshold;
        if (pForces[pIndices[i]].type & 0x100) {
            BrVector3Scale(&pForces[pIndices[i]].field_0x44, &pForces[pIndices[i]].field_0x44,pThreshold);
            if (pForces[pIndices[i]].object_b != NULL) {
                BrVector3Scale(&pForces[pIndices[i]].field_0x44, &pForces[pIndices[i]].field_0x44, pThreshold);
            }
        }
    }
    for (i = 0; i < pCount; i++) {
        if (pImpulses[i] < 0.0f) {
            pImpulses[i] = 0.0f;
        }
        pForces[i].type = 9;
    }
    return 1;
    // }
    // return 0;
}

// FUNCTION: CARMA2_HW 0x004ba6b0
// FUNCTION: CARMA2_SW 0x004b6dd0
// FUNCTION: CARMA2_CHEAT 0x004c01e0
void C2_HOOK_FASTCALL DoCollisions(tPhysics_object** pObject_list, tWorld_callbacks* pCallbacks) {
    tPhysics_joint_force forces_1[40];
    tPhysics_joint_force forces_2[40];
    tPhysics_joint_force* forces;
    tPhysics_joint_force* old_forces;
    tPhysics_joint_force* tmp;
    tPhysics_object* object;
    int count;
    int loops;

    forces = forces_1;
    old_forces = forces_2;
    ClearPhysicsScratchSpace();
    gPHIL_collision_group = 1;
    gCount_friction_forces = 0;
    gPhysics_bounds_max_x = 0.0f;
    gPhysics_bounds_min_x = 0.0f;
    PrepareForCollisions(*pObject_list);
    OrderObjectListOnX(pObject_list);
    do {
        gPrepared_objects = 0;
        for (object = *pObject_list; object != NULL; object = object->next) {
            if (object->field_0x1dc || object->disable_move_rotate) {
                continue;
            }
            if (object->child != NULL && object->child->physics_joint1 != NULL && object->child->physics_joint1->type != eJoint_none) {
                SetGroup(object, gPHIL_collision_group);
                gPHIL_collision_group++;
            }
            loops = 0;
            gInter_group_hit_count = 0;
            count = 0;
            for (;;) {
                count = DoInterGroupCollisions(pObject_list, object, forces, old_forces, count, pCallbacks);
                if (count == 0) {
                    break;
                }
                loops++;
                tmp = forces;
                forces = old_forces;
                old_forces = tmp;
                if (loops >= 30 || gInter_group_hit_count >= 3) {
                    break;
                }
            }
            if (loops >= 30) {
                PhysicsWarning("Too many loops in DoCollisions");
            }
        }
    } while (gPrepared_objects != 0);
    PostAddFriction(pCallbacks);
    WriteNewPositions(*pObject_list);
    CheckDoingNothingFlag(*pObject_list);
    ListDoJointFriction(*pObject_list);
}

// AddDoubleTorqueToMatrix

// DRMatrix33Inverse

// SetUpQuickHingeData

// InitQuickHinge

// CalcQuickHingeData

// FUNCTION: CARMA2_HW 0x004be4b0
// FUNCTION: CARMA2_SW 0x004babd0
void C2_HOOK_FASTCALL SetUpForce(br_vector3* pAngular, br_vector3* pLinear, const br_vector3* pPoint, const br_vector3* pDirection, tPhysics_object* pObject) {
    br_scalar inverse_mass;
    int i;

    if (!(pObject->flags & 0x800)) {
        BrVector3Cross(pAngular, pPoint, pDirection);
        for (i = 0; i < 3; i++) {
            pAngular->v[i] /= pObject->I.v[i];
        }
    } else {
        BrVector3Set(pAngular, 0.0f, 0.0f, 0.f);
    }
    inverse_mass = (br_scalar)(1.0 / pObject->M);
    BrVector3Scale(pLinear, pDirection, inverse_mass);
}

// FUNCTION: CARMA2_HW 0x004be550
// FUNCTION: CARMA2_SW 0x004bac70
// FUNCTION: CARMA2_CHEAT 0x004c4080
tPhysics_object* C2_HOOK_FASTCALL SetUpTorqueHingePartners(br_vector3* pAngular, br_vector3* pLinear, br_vector3* pPartner_angular, br_vector3* pPartner_linear, const br_vector3* pTorque, tPhysics_object* pObject) {
    tPhysics_object* partner;
    tPhysics_joint* joint;
    br_vector3 lever;
    br_vector3 cross;
    br_vector3 rhs;
    br_vector3 response;
    br_vector3 rotated;
    br_vector3 force;
    br_vector3 temp;
    br_scalar factor;
    int i;

    if (pObject->flags & 0x800) {
        BrVector3Set(pAngular, 0.0f, 0.0f, 0.0f);
    } else {
        for (i = 0; i < 3; i++) {
            pAngular->v[i] = pTorque->v[i] / pObject->I.v[i];
        }
    }
    if (pObject->field_0x1e4 == NULL) {
        BrVector3SetFloat(pLinear, 0.0f, 0.0f, 0.0f);
        return NULL;
    }
    partner = pObject->field_0x1e4->partner;
    if (partner == pObject->field_0x230) {
        joint = pObject->physics_joint1;
        BrVector3Sub(&lever, &joint->field_0x08, &pObject->cmpos);
        BrVector3Cross(&cross, pAngular, &lever);
        rhs.v[0] = -BrVector3Dot(&cross, &joint->hinge_axis);
        rhs.v[1] = -BrVector3Dot(&joint->hinge_axis2, pAngular);
        rhs.v[2] = -BrVector3Dot(&joint->hinge_axis3, pAngular);
        BrMatrix34ApplyV(&response, &rhs, &pObject->field_0x1e4->field_0x8);
        factor = response.v[0] / pObject->M;
        BrVector3Scale(pLinear, &joint->hinge_axis, factor);
        factor = -(response.v[0] / partner->M);
        BrVector3Scale(pPartner_linear, &joint->parent_bone_axis, factor);
        for (i = 0; i < 3; i++) {
            rotated.v[i] = joint->hinge_axis2.v[i] * response.v[1] + joint->hinge_axis3.v[i] * response.v[2];
        }
        BrVector3Scale(&force, &joint->hinge_axis, response.v[0]);
        BrVector3Cross(&temp, &lever, &force);
        BrVector3Accumulate(&temp, &rotated);
        for (i = 0; i < 3; i++) {
            pAngular->v[i] += temp.v[i] / pObject->I.v[i];
        }
        BrMatrix34ApplyV(&temp, &rotated, &pObject->transform_matrix);
        BrMatrix34TApplyV(pPartner_angular, &temp, &partner->transform_matrix);
        BrVector3Scale(&force, &joint->parent_bone_axis, response.v[0]);
        BrVector3Sub(&lever, &joint->field_0x14, &partner->cmpos);
        BrVector3Cross(&temp, &lever, &force);
        BrVector3Accumulate(pPartner_angular, &temp);
        for (i = 0; i < 3; i++) {
            pPartner_angular->v[i] = -(pPartner_angular->v[i] / partner->I.v[i]);
        }
        return partner;
    }
    joint = partner->physics_joint1;
    BrVector3Sub(&lever, &joint->field_0x14, &pObject->cmpos);
    BrVector3Cross(&cross, pAngular, &lever);
    rhs.v[0] = BrVector3Dot(&cross, &joint->parent_bone_axis);
    BrMatrix34ApplyV(&rotated, pAngular, &pObject->transform_matrix);
    BrMatrix34TApplyV(&temp, &rotated, &partner->transform_matrix);
    rhs.v[1] = BrVector3Dot(&joint->hinge_axis2, &temp);
    rhs.v[2] = BrVector3Dot(&joint->hinge_axis3, &temp);
    BrMatrix34ApplyV(&response, &rhs, &partner->field_0x1e4->field_0x8);
    factor = response.v[0] / partner->M;
    BrVector3Scale(pPartner_linear, &joint->hinge_axis, factor);
    factor = -(response.v[0] / pObject->M);
    BrVector3Scale(pLinear, &joint->parent_bone_axis, factor);
    for (i = 0; i < 3; i++) {
        pPartner_angular->v[i] = joint->hinge_axis2.v[i] * response.v[1] + joint->hinge_axis3.v[i] * response.v[2];
    }
    BrMatrix34ApplyV(&temp, pPartner_angular, &partner->transform_matrix);
    BrMatrix34TApplyV(&rotated, &temp, &pObject->transform_matrix);
    BrVector3Scale(&force, &joint->parent_bone_axis, response.v[0]);
    BrVector3Cross(&temp, &lever, &force);
    BrVector3Accumulate(&rotated, &temp);
    BrVector3Scale(&force, &joint->hinge_axis, response.v[0]);
    BrVector3Sub(&lever, &joint->field_0x08, &partner->cmpos);
    BrVector3Cross(&temp, &lever, &force);
    BrVector3Accumulate(pPartner_angular, &temp);
    for (i = 0; i < 3; i++) {
        pAngular->v[i] -= rotated.v[i] / pObject->I.v[i];
    }
    Vector3Div(pPartner_angular, pPartner_angular, &partner->I);
    return partner;
}

// FUNCTION: CARMA2_HW 0x004becf0
// FUNCTION: CARMA2_SW 0x004bb400
// FUNCTION: CARMA2_CHEAT 0x004c4820
tPhysics_object* C2_HOOK_FASTCALL SetUpHingePartners(br_vector3* pAngular, br_vector3* pLinear, br_vector3* pPartner_angular, br_vector3* pPartner_linear, tPhysics_object* pObject) {
    tPhysics_object* partner;
    tPhysics_joint* joint;
    br_vector3 lever;
    br_vector3 velocity;
    br_vector3 rhs;
    br_vector3 response;
    br_vector3 rotated;
    br_vector3 force;
    br_vector3 temp;
    br_scalar factor;
    int i;

    partner = pObject->field_0x1e4->partner;
    if (partner == pObject->field_0x230) {
        joint = pObject->physics_joint1;
        BrVector3Sub(&lever, &joint->field_0x08, &pObject->cmpos);
        BrVector3Cross(&velocity, pAngular, &lever);
        BrVector3Accumulate(&velocity, pLinear);
        rhs.v[0] = -BrVector3Dot(&joint->hinge_axis, &velocity);
        rhs.v[1] = -BrVector3Dot(&joint->hinge_axis2, pAngular);
        rhs.v[2] = -BrVector3Dot(&joint->hinge_axis3, pAngular);
        BrMatrix34ApplyV(&response, &rhs, &pObject->field_0x1e4->field_0x8);
        factor = response.v[0] / pObject->M;
        for (i = 0; i < 3; i++) {
            pLinear->v[i] += joint->hinge_axis.v[i] * factor;
        }
        factor = -(response.v[0] / partner->M);
        BrVector3Scale(pPartner_linear, &joint->parent_bone_axis, factor);
        for (i = 0; i < 3; i++) {
            rotated.v[i] = joint->hinge_axis2.v[i] * response.v[1] + joint->hinge_axis3.v[i] * response.v[2];
        }
        BrVector3Scale(&force, &joint->hinge_axis, response.v[0]);
        BrVector3Cross(&temp, &lever, &force);
        BrVector3Accumulate(&temp, &rotated);
        for (i = 0; i < 3; i++) {
            pAngular->v[i] += temp.v[i] / pObject->I.v[i];
        }
        BrMatrix34ApplyV(&temp, &rotated, &pObject->transform_matrix);
        BrMatrix34TApplyV(pPartner_angular, &temp, &partner->transform_matrix);
        BrVector3Scale(&force, &joint->parent_bone_axis, response.v[0]);
        BrVector3Sub(&lever, &joint->field_0x14, &partner->cmpos);
        BrVector3Cross(&temp, &lever, &force);
        BrVector3Accumulate(pPartner_angular, &temp);
        for (i = 0; i < 3; i++) {
            pPartner_angular->v[i] = -(pPartner_angular->v[i] / partner->I.v[i]);
        }
        return partner;
    }
    joint = partner->physics_joint1;
    BrVector3Sub(&lever, &joint->field_0x14, &pObject->cmpos);
    BrVector3Cross(&velocity, pAngular, &lever);
    BrVector3Accumulate(&velocity, pLinear);
    rhs.v[0] = BrVector3Dot(&joint->parent_bone_axis, &velocity);
    BrMatrix34ApplyV(&rotated, pAngular, &pObject->transform_matrix);
    BrMatrix34TApplyV(&temp, &rotated, &partner->transform_matrix);
    rhs.v[1] = BrVector3Dot(&joint->hinge_axis2, &temp);
    rhs.v[2] = BrVector3Dot(&joint->hinge_axis3, &temp);
    BrMatrix34ApplyV(&response, &rhs, &partner->field_0x1e4->field_0x8);
    factor = response.v[0] / partner->M;
    BrVector3Scale(pPartner_linear, &joint->hinge_axis, factor);
    factor = -(response.v[0] / pObject->M);
    for (i = 0; i < 3; i++) {
        pLinear->v[i] += joint->parent_bone_axis.v[i] * factor;
    }
    for (i = 0; i < 3; i++) {
        pPartner_angular->v[i] = joint->hinge_axis2.v[i] * response.v[1] + joint->hinge_axis3.v[i] * response.v[2];
    }
    BrMatrix34ApplyV(&temp, pPartner_angular, &partner->transform_matrix);
    BrMatrix34TApplyV(&rotated, &temp, &pObject->transform_matrix);
    BrVector3Scale(&force, &joint->parent_bone_axis, response.v[0]);
    BrVector3Cross(&temp, &lever, &force);
    BrVector3Accumulate(&rotated, &temp);
    BrVector3Scale(&force, &joint->hinge_axis, response.v[0]);
    BrVector3Sub(&lever, &joint->field_0x08, &partner->cmpos);
    BrVector3Cross(&temp, &lever, &force);
    BrVector3Accumulate(pPartner_angular, &temp);
    for (i = 0; i < 3; i++) {
        pAngular->v[i] -= rotated.v[i] / pObject->I.v[i];
    }
    Vector3Div(pPartner_angular, pPartner_angular, &partner->I);
    return partner;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x004bf490
// STUB: CARMA2_SW 0x004bbbb0
// STUB: CARMA2_CHEAT 0x004c4fc0
void C2_HOOK_FASTCALL MakeMatrix(br_scalar* pMatrix, int pRows, tPhysics_joint_force** pForces, int pColumns) {
    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004c03f0
void C2_HOOK_FASTCALL RestoreListOmega(tPhysics_object* pObject) {

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, rotate_omega, 0x1c0);

    while (pObject != NULL) {
        BrVector3Copy(&pObject->omega, &pObject->rotate_omega);
        if (pObject->child != NULL) {
            RestoreListOmega(pObject->child);
        }
        pObject = pObject->next;
    }
}

// RestoreGroupOmegas

// MakeVelocitiesVector2

// MakeVelocitiesVector

inline void C2_HOOK_FASTCALL NewAddFrictionObjectObject(tPhysics_joint_force* pForce) {
    tPhysics_object* object_a;
    tPhysics_object* object_b;
    br_vector3 velocity;
    br_vector3 velocity_b;
    br_vector3 normal;
    br_vector3 direction_a;
    br_vector3 direction_b;
    br_vector3 angular_a;
    br_vector3 angular_b;
    br_vector3 tv;
    br_vector3 tv2;
    br_scalar friction;
    br_scalar max_impulse;
    br_scalar speed;
    br_scalar d;
    br_scalar impulse;

    object_a = pForce->object_a;
    friction = pForce->field_0x0;
    object_b = pForce->object_b;
    object_a->collision_flag |= 0x2;
    object_b->collision_flag |= 0x2;
    BrVector3Cross(&tv2, &object_a->omega, &pForce->point_a);
    BrVector3Add(&velocity, &tv2, &object_a->velocity_car_space);
    BrVector3Cross(&velocity_b, &object_b->omega, &pForce->point_b);
    BrVector3Accumulate(&velocity_b, &object_b->velocity_car_space);
    BrMatrix34ApplyV(&tv, &velocity_b, &object_b->actor->t.t.mat);
    BrMatrix34TApplyV(&velocity_b, &tv, &object_a->actor->t.t.mat);
    BrVector3Sub(&velocity, &velocity, &velocity_b);
    BrMatrix34ApplyV(&tv, &pForce->direction_a, &object_a->transform_matrix);
    BrMatrix34TApplyV(&normal, &tv, &object_a->actor->t.t.mat);
    d = BrVector3Dot(&velocity, &normal);
    BrVector3Scale(&tv, &normal, d);
    BrVector3Sub(&velocity, &velocity, &tv);
    max_impulse = 0.35f * friction * object_a->object_friction + 0.35f * friction;
    max_impulse = max_impulse * object_b->object_friction + max_impulse;
    speed = BrVector3Length(&velocity);
    if (speed < 0.001f) {
        return;
    }
    BrVector3Scale(&direction_a, &velocity, 1.0f / -speed);
    BrMatrix34ApplyV(&tv, &direction_a, &object_a->actor->t.t.mat);
    BrMatrix34TApplyV(&direction_b, &tv, &object_b->actor->t.t.mat);
    if (!(object_a->flags & 0x800)) {
        BrVector3Cross(&tv, &pForce->point_a, &direction_a);
        Vector3Div(&angular_a, &tv, &object_a->I);
    } else {
        BrVector3Set(&angular_a, 0.0f, 0.0f, 0.0f);
    }
    if (!(object_b->flags & 0x800)) {
        BrVector3Cross(&tv, &pForce->point_b, &direction_b);
        Vector3Div(&angular_b, &tv, &object_b->I);
    } else {
        BrVector3Set(&angular_b, 0.0f, 0.0f, 0.0f);
    }
    BrVector3Cross(&tv, &angular_b, &pForce->point_b);
    BrVector3Cross(&tv2, &angular_a, &pForce->point_a);
    d = 1.0f / object_a->M + 1.0f / object_b->M + BrVector3Dot(&tv2, &direction_a) + BrVector3Dot(&tv, &direction_b);
    if (fabs(d) <= 0.0001f) {
        return;
    }
    impulse = speed / d;
    if (impulse > max_impulse) {
        impulse = max_impulse;
    }
    BrVector3Scale(&direction_a, &direction_a, impulse / object_a->M);
    BrVector3Scale(&direction_b, &direction_b, -(impulse / object_b->M));
    BrVector3Scale(&pForce->field_0x44, &direction_a, object_a->M);
    BrVector3Scale(&pForce->field_0x50, &direction_b, object_b->M);
    pForce->type |= 0x100;
    BrVector3Scale(&angular_a, &angular_a, impulse);
    BrVector3Accumulate(&object_a->omega, &angular_a);
    BrVector3Scale(&angular_b, &angular_b, -impulse);
    BrVector3Accumulate(&object_b->omega, &angular_b);
    BrMatrix34ApplyV(&tv, &direction_a, &object_a->actor->t.t.mat);
    BrVector3Accumulate(&object_a->v, &tv);
    BrVector3Accumulate(&object_a->velocity_car_space, &direction_a);
    BrMatrix34ApplyV(&tv, &direction_b, &object_b->actor->t.t.mat);
    BrVector3Accumulate(&object_b->v, &tv);
    BrVector3Accumulate(&object_b->velocity_car_space, &direction_b);
}

// FUNCTION: CARMA2_HW 0x004c0ac0
// FUNCTION: CARMA2_SW 0x004bd1f0
// FUNCTION: CARMA2_CHEAT 0x004c65e0
void C2_HOOK_FASTCALL NewAddFriction(tPhysics_joint_force* pForce, tWorld_callbacks* pCallbacks) {
    tPhysics_object* object;
    br_vector3 point;
    br_vector3 velocity;
    br_vector3 normal;
    br_vector3 direction;
    br_vector3 angular;
    br_vector3 tv;
    br_scalar friction;
    br_scalar max_impulse;
    br_scalar speed;
    br_scalar d;
    br_scalar impulse;

    object = pForce->object_a;
    if (pForce->object_b != NULL && pForce->type != 14) {
        NewAddFrictionObjectObject(pForce);
        CapOmega(pForce->object_a);
        CapOmega(pForce->object_b);
        return;
    }
    friction = pForce->field_0x0;
    object->collision_flag |= 0x1;
    if (pForce->type == 1) {
        BrVector3Scale(&point, &pForce->point_a, -0.005f);
        BrVector3Accumulate(&point, &pForce->point_a);
        BrVector3Cross(&velocity, &object->omega, &point);
    } else {
        BrVector3Cross(&velocity, &object->omega, &pForce->point_a);
    }
    BrVector3Accumulate(&velocity, &object->velocity_car_space);
    BrMatrix34ApplyV(&tv, &pForce->direction_a, &object->transform_matrix);
    BrMatrix34TApplyV(&normal, &tv, &object->actor->t.t.mat);
    d = BrVector3Dot(&velocity, &normal);
    BrVector3Scale(&tv, &normal, d);
    BrVector3Sub(&velocity, &velocity, &tv);
    if (pCallbacks != NULL && pCallbacks->get_friction_from_face != NULL && pForce->field_0xc != NULL) {
        friction = pCallbacks->get_friction_from_face(pForce->field_0xc) * friction;
    }
    max_impulse = 0.35f * friction * object->world_friction + 0.35f * friction;
    speed = BrVector3Length(&velocity);
    if (speed < 0.001f) {
        return;
    }
    BrVector3Scale(&direction, &velocity, 1.0f / -speed);
    if (!(object->flags & 0x800)) {
        BrVector3Cross(&tv, &pForce->point_a, &direction);
        Vector3Div(&angular, &tv, &object->I);
    } else {
        BrVector3Set(&angular, 0.0f, 0.0f, 0.0f);
    }
    d = BrVector3Dot(&object->omega, &pForce->direction_a);
    if (fabs(d) < 0.1f && BrVector3Dot(&angular, &object->omega) < 0.0f && BrVector3LengthSquared(&object->v) < 0.001) {
        BrVector3Scale(&tv, &pForce->direction_a, d);
        BrVector3Sub(&object->omega, &object->omega, &tv);
        BrVector3SetFloat(&angular, 0.0f, 0.0f, 0.0f);
        speed = BrVector3Length(&object->velocity_car_space);
        if (speed < 0.001f) {
            return;
        }
        BrVector3InvScale(&direction, &object->velocity_car_space, -speed);
    }
    BrVector3Cross(&tv, &angular, &pForce->point_a);
    d = 1.0f / object->M + BrVector3Dot(&tv, &direction);
    if (fabs(d) <= 0.0001f) {
        return;
    }
    impulse = speed / d;
    if (impulse > max_impulse) {
        impulse = max_impulse;
    }
    BrVector3Scale(&angular, &angular, impulse);
    BrVector3Scale(&direction, &direction, impulse / object->M);
    BrVector3Scale(&pForce->field_0x44, &direction, object->M);
    pForce->type |= 0x100;
    BrVector3Accumulate(&object->omega, &angular);
    BrMatrix34ApplyV(&tv, &direction, &object->actor->t.t.mat);
    BrVector3Accumulate(&object->v, &tv);
    BrVector3Accumulate(&object->velocity_car_space, &direction);
    CapOmega(object);
}

// ApplyForces

// FUNCTION: CARMA2_HW 0x004c18d0
// FUNCTION: CARMA2_SW 0x004be000
// FUNCTION: CARMA2_CHEAT 0x004c73f0
void C2_HOOK_FASTCALL DoJointFriction(tPhysics_object* pObject) {
    br_scalar total_sq;
    br_vector3 impulse;
    int j;
    br_vector3 tv;
    int i;
    br_scalar max_impulse_sq;
    br_scalar s;
    br_vector3 rel[3];

    if (pObject->physics_joint1 != NULL && pObject->physics_joint1->friction != 0.0f && pObject->field_0x230 != NULL) {
        total_sq = 0.0f;
        max_impulse_sq = pObject->physics_joint1->friction * 0.04f;
        max_impulse_sq = max_impulse_sq * max_impulse_sq;
        for (i = 0; i < 3; i++) {
            BrMatrix34TApplyV(&tv, (br_vector3*)pObject->transform_matrix.m[i], &pObject->field_0x230->transform_matrix);
            impulse.v[i] = BrVector3Dot(&tv, &pObject->field_0x230->omega) - pObject->omega.v[i];
            for (j = 0; j < 3; j++) {
                rel[i].v[j] = tv.v[j] / pObject->field_0x230->I.v[j];
            }
            impulse.v[i] /= (br_scalar)(1.0 / pObject->I.v[i] + BrVector3Dot(&rel[i], &tv));
            total_sq += impulse.v[i] * impulse.v[i];
        }
        if (total_sq > max_impulse_sq) {
            s = (br_scalar)sqrt(max_impulse_sq / total_sq);
            BrVector3Scale(&impulse, &impulse, s);
        }
        for (i = 0; i < 3; i++) {
            pObject->omega.v[i] += impulse.v[i] / pObject->I.v[i];
            BrVector3Scale(&rel[i], &rel[i], -impulse.v[i]);
            BrVector3Accumulate(&pObject->field_0x230->omega, &rel[i]);
        }
    }
    if (pObject->physics_joint2 != NULL && pObject->physics_joint2->friction != 0.0f) {
        max_impulse_sq = pObject->physics_joint2->friction * 0.04f;
        total_sq = 0.0f;
        max_impulse_sq = max_impulse_sq * max_impulse_sq;
        for (i = 0; i < 3; i++) {
            impulse.v[i] = pObject->omega.v[i] * pObject->I.v[i];
            total_sq += impulse.v[i] * impulse.v[i];
        }
        if (total_sq > max_impulse_sq) {
            s = (br_scalar)sqrt(max_impulse_sq / total_sq);
            BrVector3Scale(&impulse, &impulse, s);
        }
        for (i = 0; i < 3; i++) {
            pObject->omega.v[i] -= impulse.v[i] / pObject->I.v[i];
        }
    }
    ListDoJointFriction(pObject->child);
}

inline void C2_HOOK_FASTCALL ListDoJointFriction(tPhysics_object* pObject_list) {

    for (; pObject_list != NULL; pObject_list = pObject_list->next) {
        if (!pObject_list->disable_move_rotate) {
            DoJointFriction(pObject_list);
        }
    }
}

inline void PostAddFriction(tWorld_callbacks* pCallbacks) {
    int i;

    for (i = 0; i < gCount_friction_forces; i++) {
        NewAddFriction(&gFriction_forces[i], pCallbacks);
    }
}

inline void C2_HOOK_FASTCALL RotateObjectSecondOrder(tPhysics_object* pObject, br_scalar pDelta_time) {
    br_vector3 axis;
    br_matrix34 rotation;
    br_vector3 momentum;
    br_vector3 rotated;
    br_scalar length;

    length = BrVector3Length(&pObject->omega);
    axis.v[0] = pObject->omega.v[0] / length;
    axis.v[1] = pObject->omega.v[1] / length;
    axis.v[2] = pObject->omega.v[2] / length;
    momentum.v[0] = pObject->omega.v[0] * pObject->I.v[0];
    momentum.v[1] = pObject->omega.v[1] * pObject->I.v[1];
    momentum.v[2] = pObject->I.v[2] * pObject->omega.v[2];
    BrMatrix34Rotate(&rotation, BrRadianToAngle(length * pDelta_time) / 2, &axis);
    BrMatrix34TApplyV(&rotated, &momentum, &rotation);
    axis.v[0] = rotated.v[0] / pObject->I.v[0];
    axis.v[1] = rotated.v[1] / pObject->I.v[1];
    axis.v[2] = rotated.v[2] / pObject->I.v[2];
    length = BrVector3Length(&axis);
    axis.v[0] /= length;
    axis.v[1] /= length;
    axis.v[2] /= length;
    BrMatrix34Rotate(&rotation, BrRadianToAngle(length * pDelta_time), &axis);
    BrMatrix34PreTranslate(&rotation, -pObject->cmpos.v[0], -pObject->cmpos.v[1], -pObject->cmpos.v[2]);
    BrMatrix34PostTranslate(&rotation, pObject->cmpos.v[0], pObject->cmpos.v[1], pObject->cmpos.v[2]);
    BrMatrix34Pre(&pObject->actor->t.t.mat, &rotation);
    BrMatrix34TApplyV(&rotated, &momentum, &rotation);
    pObject->omega.v[0] = rotated.v[0] / pObject->I.v[0];
    pObject->omega.v[1] = rotated.v[1] / pObject->I.v[1];
    pObject->omega.v[2] = rotated.v[2] / pObject->I.v[2];
}

// FUNCTION: CARMA2_HW 0x004c1f10
void C2_HOOK_FASTCALL RotateObjectFirstOrder(tPhysics_object* pObject, br_scalar pTime) {
    br_matrix34 rotation;
    br_vector3 axis;
    br_vector3 momentum;
    br_vector3 rotated;
    br_scalar length;
    br_scalar angle;

    length = BrVector3Length(&pObject->omega);
    angle = length * pTime;
    if (angle < 0.0001) {
        return;
    }
    axis.v[0] = pObject->omega.v[0] / length;
    axis.v[1] = pObject->omega.v[1] / length;
    axis.v[2] = pObject->omega.v[2] / length;
    momentum.v[0] = pObject->I.v[0] * pObject->omega.v[0];
    momentum.v[1] = pObject->I.v[1] * pObject->omega.v[1];
    momentum.v[2] = pObject->I.v[2] * pObject->omega.v[2];
    BrMatrix34Rotate(&rotation, BrRadianToAngle(angle), &axis);
    BrMatrix34TApplyV(&rotated, &momentum, &rotation);
    BrMatrix34PreTranslate(&rotation, -pObject->cmpos.v[0], -pObject->cmpos.v[1], -pObject->cmpos.v[2]);
    BrMatrix34PostTranslate(&rotation, pObject->cmpos.v[0], pObject->cmpos.v[1], pObject->cmpos.v[2]);
    BrMatrix34Pre(&pObject->actor->t.t.mat, &rotation);
    pObject->omega.v[0] = rotated.v[0] / pObject->I.v[0];
    pObject->omega.v[1] = rotated.v[1] / pObject->I.v[1];
    pObject->omega.v[2] = rotated.v[2] / pObject->I.v[2];
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004c1be0
// FUNCTION: CARMA2_SW 0x004be310
// FUNCTION: CARMA2_CHEAT 0x004c7700
void C2_HOOK_FASTCALL RotateObject(tPhysics_object* pObject, br_scalar pDelta_time) {
    tFixed_quat orientation;
    br_vector3 translation;
    br_scalar length_squared;
    int steps;
    int i;

    BrVector3Copy(&pObject->rotate_omega, &pObject->omega);
    length_squared = BrVector3LengthSquared(&pObject->omega) * (pDelta_time * pDelta_time);
    if (length_squared < 1e-7) {
        return;
    }
    if (length_squared > 0.008f) {
        steps = (int)sqrt(length_squared * 31.25f) + 1;
        pDelta_time /= steps;
        for (i = 0; i < steps && i < 400; i++) {
            RotateObjectSecondOrder(pObject, pDelta_time);
        }
    } else {
        RotateObjectFirstOrder(pObject, pDelta_time);
    }
    if (gNet_mode != eNet_mode_none) {
        GetOrientationFromMatrix(&orientation, &pObject->actor->t.t.mat);
        BrVector3Copy(&translation, &pObject->actor->t.t.translate.t);
        GetMatrixFromOrientation(&pObject->actor->t.t.mat, &orientation);
        BrVector3Copy(&pObject->actor->t.t.translate.t, &translation);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

void C2_HOOK_FASTCALL TranslateObject(tPhysics_object* pObject, br_scalar pDelta_time) {
    br_vector3 tv;

    BrVector3Scale(&tv, &pObject->v, pDelta_time);
    BrVector3Accumulate(&pObject->actor->t.t.translate.t, &tv);
}

// FUNCTION: CARMA2_HW 0x004c2060
// FUNCTION: CARMA2_SW 0x004be790
// FUNCTION: CARMA2_CHEAT 0x004c7b80
void C2_HOOK_FASTCALL GetFacesNearObject(tPhysics_object *pObject, const tWorld_callbacks *pCallbacks) {
    br_bounds3 bb;
    tBounds bnds;
    br_bounds3 bb2;
    br_matrix34 mat;
    br_matrix34 mat2;
    br_matrix34 inv_mat;
    br_matrix34 mat3;
    br_vector3 tv;
    br_matrix34* actor_mat;
    br_matrix34* object_mat;
    tU32 flags;
    int i;

    if (pObject->flags & 0x40) {
        pObject->box_face_start = pObject->box_face_end;
        return;
    }
    if ((pObject->flags & 0x2) && pObject->parent != NULL) {
        pObject->box_face_start = pObject->parent->box_face_start;
        pObject->box_face_end = pObject->parent->box_face_end;
        pObject->box_face_ref = pObject->parent->box_face_ref;
        return;
    }
    if (pObject->flags & 0x1) {
        if ((pObject->box_face_ref == gFace_num__car || (pObject->box_face_ref == gFace_num__car - 1 && pObject->box_face_start > gFace_count))
                && pObject->field_0x10c.min.v[0] > pObject->field_0x124.min.v[0]
                && pObject->field_0x10c.min.v[1] > pObject->field_0x124.min.v[1]
                && pObject->field_0x10c.min.v[2] > pObject->field_0x124.min.v[2]
                && pObject->field_0x10c.max.v[0] < pObject->field_0x124.max.v[0]
                && pObject->field_0x10c.max.v[1] < pObject->field_0x124.max.v[1]
                && pObject->field_0x10c.max.v[2] < pObject->field_0x124.max.v[2]) {
            return;
        }
        BrVector3Scale(&tv, &pObject->v, 0.12f);
        for (i = 0; i < 3; i++) {
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'float ', possible loss of data
#endif
            bnds.original_bounds.min.v[i] = pObject->field_0x10c.min.v[i] - 0.15;
            bnds.original_bounds.max.v[i] = pObject->field_0x10c.max.v[i] + 0.15;
            if (tv.v[i] < 0.0f) {
                bnds.original_bounds.min.v[i] += tv.v[i];
            } else {
                bnds.original_bounds.max.v[i] += tv.v[i];
            }
            pObject->field_0x124.min.v[i] = bnds.original_bounds.min.v[i] + 0.005;
            pObject->field_0x124.max.v[i] = bnds.original_bounds.max.v[i] - 0.005;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
        }
        bnds.mat = &inv_mat;
        BrMatrix34Identity(&inv_mat);
    } else {
        actor_mat = &pObject->actor->t.t.mat;
        object_mat = &pObject->transform_matrix;
        if (pObject->box_face_ref == gFace_num__car || (pObject->box_face_ref == gFace_num__car - 1 && pObject->box_face_start > gFace_count)) {
            BrMatrix34Mul(&mat2, actor_mat, &pObject->field_0x144);
            GetNewBoundingBox(&bb, &pObject->bb2, &mat2);
            if (bb.max.v[0] < pObject->field_0x124.max.v[0]
                    && bb.max.v[1] < pObject->field_0x124.max.v[1]
                    && bb.max.v[2] < pObject->field_0x124.max.v[2]
                    && bb.min.v[0] > pObject->field_0x124.min.v[0]
                    && bb.min.v[1] > pObject->field_0x124.min.v[1]
                    && bb.min.v[2] > pObject->field_0x124.min.v[2]) {
                return;
            }
        }
        BrMatrix34LPInverse(&inv_mat, actor_mat);
        BrMatrix34Mul(&mat, object_mat, &inv_mat);
        GetNewBoundingBox(&bnds.original_bounds, &pObject->bb2, &mat);
        for (i = 0; i < 3; i++) {
            bnds.original_bounds.min.v[i] = bnds.original_bounds.min.v[i] < pObject->bb2.min.v[i] ? bnds.original_bounds.min.v[i] : pObject->bb2.min.v[i];
            bnds.original_bounds.max.v[i] = bnds.original_bounds.max.v[i] > pObject->bb2.max.v[i] ? bnds.original_bounds.max.v[i] : pObject->bb2.max.v[i];
            bnds.original_bounds.min.v[i] -= 0.0025f;
            bnds.original_bounds.max.v[i] += 0.0025f;
        }
        BrMatrix34Mul(&mat2, &mat, &mat);
        BrMatrix34Mul(&mat3, &mat2, &mat);
        BrMatrix34LPInverse(&mat2, &mat3);
        GetNewBoundingBox(&bb2, &pObject->bb2, &mat2);
        for (i = 0; i < 3; i++) {
            bnds.original_bounds.min.v[i] = bnds.original_bounds.min.v[i] < bb2.min.v[i] ? bnds.original_bounds.min.v[i] : bb2.min.v[i];
            bnds.original_bounds.max.v[i] = bnds.original_bounds.max.v[i] > bb2.max.v[i] ? bnds.original_bounds.max.v[i] : bb2.max.v[i];
            bnds.original_bounds.min.v[i] -= 0.02f;
            bnds.original_bounds.max.v[i] += 0.02f;
        }
        pObject->field_0x124 = bnds.original_bounds;
        BrMatrix34Copy(&pObject->field_0x144, &inv_mat);
        bnds.mat = actor_mat;
    }
    pObject->box_face_start = gFace_count;
    gPling_face = NULL;
    flags = pObject->flags;
    gActorBoxPick_StopGroovidelics = ((tU8)flags & 0x80) ? 0 : 1;
    if (pCallbacks != NULL && pCallbacks->find_faces_in_box != NULL) {
        gFace_count += pCallbacks->find_faces_in_box(&bnds, &gFace_list__car[gFace_count], REC2_ASIZE(gFace_list__car) - gFace_count, pCallbacks);
        if (gFace_count >= (int)REC2_ASIZE(gFace_list__car)) {
            pObject->box_face_start = 0;
            gFace_count = pCallbacks->find_faces_in_box(&bnds, gFace_list__car, REC2_ASIZE(gFace_list__car), pCallbacks);
            gFace_num__car++;
        }
    }
    pObject->box_face_end = gFace_count;
    pObject->box_face_ref = gFace_num__car;
    gActorBoxPick_StopGroovidelics = 1;
    if (pCallbacks != NULL && pCallbacks->new_face_list != NULL) {
        pCallbacks->new_face_list(pObject, gPling_face);
    }
    if (pObject->flags & 0x80) {
        pObject->box_face_end = pObject->box_face_start;
    }
}

// FUNCTION: CARMA2_HW 0x004c25a0
// FUNCTION: CARMA2_SW 0x004becd0
// FUNCTION: CARMA2_CHEAT 0x004c80c0
void C2_HOOK_FASTCALL ResetObjectAndChildren(tPhysics_object* pObject) {
    tPhysics_object* child;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, field_0xbc, 0xbc);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, field_0xf0, 0xf0);

    if (pObject->field_0xf0 == 1) {
        BrMatrix34Copy(&pObject->actor->t.t.mat, &pObject->field_0xbc);
    } else {
        BrMatrix34LPNormalise(&pObject->actor->t.t.mat, &pObject->transform_matrix);
    }
    for (child = pObject->child; child != NULL; child = child->next) {
        ResetObjectAndChildren(child);
    }
}

// FUNCTION: CARMA2_HW 0x004c2600
// FUNCTION: CARMA2_SW 0x004bed30
// FUNCTION: CARMA2_CHEAT 0x004c8120
void C2_HOOK_FASTCALL ResetObjectList(tPhysics_object* pObjects) {

    while (pObjects != NULL) {
        ResetObjectAndChildren(pObjects);
        pObjects = pObjects->next;
    }
}

// RepositionObjectGroup

// FUNCTION: CARMA2_HW 0x004c2670
// FUNCTION: CARMA2_SW 0x004beda0
// FUNCTION: CARMA2_CHEAT 0x004c8190
void C2_HOOK_FASTCALL SimpleRotate(tPhysics_object* pObject, br_scalar pDt) {
    br_scalar length;
    br_vector3 axis;
    br_vector3 tv;

    if (!pObject->disable_move_rotate) {
        length = BrVector3Length(&pObject->rotate_omega);
        axis.v[0] = pObject->rotate_omega.v[0] / length;
        axis.v[1] = pObject->rotate_omega.v[1] / length;
        axis.v[2] = pObject->rotate_omega.v[2] / length;
        pDt = length * pDt;
        if (fabs(pDt) >= 0.0001) {
            BrMatrix34ApplyV(&tv, &pObject->cmpos, &pObject->actor->t.t.mat);
            BrVector3Accumulate(&pObject->actor->t.t.translate.t, &tv);
            BrMatrix34PreRotate(&pObject->actor->t.t.mat, BrRadianToAngle(pDt), &axis);
            BrMatrix34ApplyV(&tv, &pObject->cmpos, &pObject->actor->t.t.mat);
            BrVector3Sub(&pObject->actor->t.t.translate.t, &pObject->actor->t.t.translate.t, &tv);
        }
    }
}

// FUNCTION: CARMA2_HW 0x004c2830
// FUNCTION: CARMA2_SW 0x004bef60
// FUNCTION: CARMA2_CHEAT 0x004c8350
void C2_HOOK_FASTCALL InterpolateSingleObject(tPhysics_object* pObject, br_scalar pDt) {

    TranslateObject(pObject, pDt);
    SimpleRotate(pObject, pDt);
    if (pObject->child != NULL) {
        InterpolateObjects(pObject->child, pDt);
    }
}

inline void C2_HOOK_FASTCALL InterpolateObjects(tPhysics_object* pList, br_scalar pDt) {

    for (; pList != NULL; pList = pList->next) {
        InterpolateSingleObject(pList, pDt);
    }
}

// FUNCTION: CARMA2_HW 0x004c2910
// FUNCTION: CARMA2_SW 0x004bf040
// FUNCTION: CARMA2_CHEAT 0x004c8430
void C2_HOOK_FASTCALL ApplyGravitySingleObject(tPhysics_object* pObject) {

    if (!pObject->disable_move_rotate) {
        BrVector3Accumulate(&pObject->v, &pObject->field_0x54);
    }
    if (pObject->child != NULL) {
        ApplyGravity(pObject->child);
    }
}

// FUNCTION: CARMA2_HW 0x004c2970
// FUNCTION: CARMA2_SW 0x004bf0a0
// FUNCTION: CARMA2_CHEAT 0x004c8490
void C2_HOOK_FASTCALL ApplyGravity(tPhysics_object* pObject) {

    for (; pObject != NULL; pObject = pObject->next) {
        ApplyGravitySingleObject(pObject);
    }
}

// FUNCTION: CARMA2_HW 0x004c29d0
// FUNCTION: CARMA2_SW 0x004bf100
// FUNCTION: CARMA2_CHEAT 0x004c84f0
void C2_HOOK_FASTCALL SetGravityDeltaV(tPhysics_object* pObject, br_vector3* pImpulse) {
    tPhysics_object* pChild;

    pObject->field_0x54 = *pImpulse;
    for (pChild = pObject->child; pChild != NULL; pChild = pChild->next) {
        SetGravityDeltaV(pChild, pImpulse);
    }
}

// FUNCTION: CARMA2_HW 0x004c2a10
// FUNCTION: CARMA2_SW 0x004bf140
// FUNCTION: CARMA2_CHEAT 0x004c8530
void C2_HOOK_FASTCALL TrialPositionChildren(tPhysics_object* pObject) {
    tPhysics_object* child;
    tPhysics_object* root;
    br_vector3 parent_point;
    br_vector3 child_point;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, field_0x1e8, 0x1e8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, field_0x230, 0x230);

    root = pObject;
    child = pObject->child;
    if (pObject->flags & 0x400) {
        root = pObject->field_0x230;
    }
    for (; child != NULL; child = child->next) {
        if (!(pObject->flags & 0x400)) {
            BrMatrix34ApplyP(&parent_point, &child->physics_joint1->field_0x14, &pObject->actor->t.t.mat);
            BrMatrix34ApplyP(&child_point, &child->physics_joint1->field_0x08, &child->actor->t.t.mat);
            BrVector3Sub(&parent_point, &parent_point, &child_point);
            BrVector3Accumulate((br_vector3*)child->actor->t.t.mat.m[3], &parent_point);
        } else {
            BrMatrix34Mul(&pObject->actor->t.t.mat, &pObject->field_0x1e8, &root->actor->t.t.mat);
        }
        TrialPositionChildren(child);
    }
}

// FUNCTION: CARMA2_HW 0x004c2b20
// FUNCTION: CARMA2_SW 0x004bf250
// FUNCTION: CARMA2_CHEAT 0x004c8640
void C2_HOOK_FASTCALL InternalPositionChildren(tPhysics_object* pParent, tPhysics_object* pRoot) {
    tPhysics_object* child;
    br_vector3 parent_point;
    br_vector3 child_point;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, field_0x1e8, 0x1e8);

    child = pParent->child;
    if (!(pParent->flags & 0x400)) {
        pRoot = pParent;
    }
    for (; child != NULL; child = child->next) {
        if (!(pParent->flags & 0x400)) {
            BrMatrix34ApplyP(&parent_point, &child->physics_joint1->field_0x14, &pParent->transform_matrix);
            BrMatrix34ApplyP(&child_point, &child->physics_joint1->field_0x08, &child->transform_matrix);
            BrVector3Sub(&parent_point, &parent_point, &child_point);
            BrVector3Accumulate((br_vector3*)child->transform_matrix.m[3], &parent_point);
        } else {
            BrMatrix34Mul(&pParent->transform_matrix, &pParent->field_0x1e8, &pRoot->transform_matrix);
        }
        InternalPositionChildren(child, pRoot);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004c2b10
// FUNCTION: CARMA2_SW 0x004bf240
// FUNCTION: CARMA2_CHEAT 0x004c8630
void C2_HOOK_FASTCALL PositionChildren(tPhysics_object* pCollision_info) {

    InternalPositionChildren(pCollision_info, pCollision_info);
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004c2c30
// FUNCTION: CARMA2_SW 0x004bf360
void C2_HOOK_FASTCALL ApplyTorque(tPhysics_object* pObject, const br_vector3* pTorque) {
    br_vector3 torque;
    br_vector3 inertia;

    BrVector3Scale(&torque, pTorque, 1.0f / REC2_SQR(WORLD_SCALE));
    BrVector3Copy(&inertia, &pObject->I);
    pObject->omega.v[0] += torque.v[0] / inertia.v[0];
    pObject->omega.v[1] += torque.v[1] / inertia.v[1];
    pObject->omega.v[2] += torque.v[2] / inertia.v[2];
}

// FUNCTION: CARMA2_HW 0x004c2c90
// FUNCTION: CARMA2_SW 0x004bf3c0
// FUNCTION: CARMA2_CHEAT 0x004c87b0
void C2_HOOK_FASTCALL ApplyDiminishingTorque(tPhysics_object* pObject, const br_vector3* pV) {
    br_vector3 original_omega;
    br_vector3 tv;
    br_vector3 inertia;

    original_omega = pObject->omega;
    BrVector3Scale(&tv, pV, (br_scalar)(1.0 / REC2_SQR(WORLD_SCALE_D)));
    BrVector3Copy(&inertia, &pObject->I);
    pObject->omega.v[0] -= tv.v[0] / inertia.v[0];
    pObject->omega.v[1] -= tv.v[1] / inertia.v[1];
    pObject->omega.v[2] -= tv.v[2] / inertia.v[2];
    if (original_omega.v[0] * pObject->omega.v[0] <= 0.0f) {
        pObject->omega.v[0] = 0.0f;
    }
    if (original_omega.v[1] * pObject->omega.v[1] <= 0.0f) {
        pObject->omega.v[1] = 0.0f;
    }
    if (original_omega.v[2] * pObject->omega.v[2] <= 0.0f) {
        pObject->omega.v[2] = 0.0f;
    }
}

inline void OrderObjectListOnX(tPhysics_object** pObject_list) {
    tPhysics_object* first;
    tPhysics_object* last;
    tPhysics_object* current;
    tPhysics_object* position;
    tPhysics_object* next;

    first = *pObject_list;
    first->prev = NULL;
    last = first;
    current = first->next;
    while (current != NULL) {
        position = last;
        while (position != NULL && current->transform_matrix.m[3][0] < position->transform_matrix.m[3][0]) {
            position = position->prev;
        }
        if (position == last) {
            position->next = current;
            current->prev = position;
            last = current;
            current = current->next;
        } else if (position == NULL) {
            first->prev = current;
            next = current->next;
            current->next = first;
            current->prev = NULL;
            first = current;
            current = next;
        } else {
            next = current->next;
            current->next = position->next;
            current->next->prev = current;
            position->next = current;
            current->prev = position;
            current = next;
        }
    }
    last->next = NULL;
    *pObject_list = first;
}

// SwapPair

// CheckObjectsPostionInList

// TestForWrongAnswer

// RQIterativeImprovement

// RQExpand

// RQSingleExpand

// FUNCTION: CARMA2_HW 0x004c5830
// FUNCTION: CARMA2_SW 0x004c1f60
int C2_HOOK_FASTCALL RQDcmpV(br_scalar* pMatrix, int pDim, br_scalar* pQ) {
    int i;
    int j;
    int k;
    int singular;
    br_scalar scale;
    br_scalar sum;
    br_scalar norm;
    br_scalar divisor;
    br_scalar matrix_sum;
    br_scalar orthogonal_sum;
    br_scalar tau;
    br_scalar tau2;
    br_scalar* row;

    /* Using householder transformations, apply RQ decomposition on pMatrix:
     * - pMatrix is in-place converted into a lower-triangular matrix
     * - pQ is a orthonormal matrix */

    singular = 0;

    /* pQ starts as a identity matrix */
    for (i = 0; i < pDim; i++) {
        for (j = 0; j < pDim; j++) {
            pQ[i * pDim + j] = 0.0f;
        }
        pQ[i * pDim + i] = 1.0f;
    }

    for (i = 0; i < pDim; i++) {
        // Rotate i-th upper-diagonal row onto base vector

        row = &pMatrix[i * pDim];
        scale = 0.0f;
        for (j = i; j < pDim; j++) {
            scale = (br_scalar)MAX(scale, fabs(row[j]));
        }
        if (scale == 0.0) {
            singular = 1;
            continue;
        }
        // Only normalize the upper-vector that must be rotated onto the base vector
        // This is done for numerical stability reasons.
        for (j = i; j < pDim; j++) {
            row[j] /= scale;
        }
        // Calculate norm of the upper-diagonal row
        sum = 0.0f;
        for (j = i; j < pDim; j++) {
            sum += row[j] * row[j];
        }
        // Apply Householder reflection on pQ and the row+matrix
        norm = (br_scalar)(row[i] > 0.0 ? fabs(sqrt(sum)) : -fabs(sqrt(sum)));
        divisor = norm * (norm + row[i]);
        row[i] += norm;
        for (j = 0; j <= i; j++) {
            sum = 0.0f;
            for (k = i; k < pDim; k++) {
                sum += row[k] * pQ[k * pDim + j];
            }
            tau = sum / divisor;
            for (k = i; k < pDim; k++) {
                pQ[k * pDim + j] -= tau * row[k];
            }
        }
        for (j = i + 1; j < pDim; j++) {
            matrix_sum = 0.0f;
            for (k = i; k < pDim; k++) {
                matrix_sum += pMatrix[j * pDim + k] * row[k];
            }
            tau2 = matrix_sum / divisor;
            orthogonal_sum = 0.0f;
            for (k = i; k < pDim; k++) {
                orthogonal_sum += pQ[k * pDim + j] * pMatrix[i * pDim + k];
            }
            tau = orthogonal_sum / divisor;
            for (k = i; k < pDim; k++) {
                pMatrix[j * pDim + k] -= tau2 * row[k];
                pQ[k * pDim + j] -= tau * row[k];
            }
        }
        row[i] = -(norm * scale);
        // Zero upper-dialog values so what remains is lower-diagonal
        for (j = i + 1; j < pDim; j++) {
            row[j] = 0.0f;
        }
    }
    return singular;
}

// MakeIdentity

// SparseRQDcmpV

// MakeMatrixFromIndices

// HasBeenDoneBefore

// RemoveRQSingularities

// AddToMatrix

// RQRemovedOneTooManyForces

// GetInverseM

// RQMatrixSolveNoNegatives

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x004c53b0
// STUB: CARMA2_SW 0x004c1ae0
// STUB: CARMA2_CHEAT 0x004caed0
void C2_HOOK_FASTCALL RQMatrixSolveWithNegatives(br_scalar* pR, br_scalar* pQ, br_scalar* pB, br_scalar* pX, int pCount) {
    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004c5b50
// FUNCTION: CARMA2_SW 0x004c2280
int C2_HOOK_FASTCALL MatrixProcess(br_scalar* pR, br_scalar* pQ, int pDim) {
    return RQDcmpV(pR, pDim, pQ);
}

// FUNCTION: CARMA2_HW 0x004c5b60
void C2_HOOK_FASTCALL RqBackSub(const br_scalar* pR, const br_scalar* pQ, const br_scalar* pRhs, br_scalar* pX, int pDim) {
    br_scalar intermediate[100];
    br_scalar sum;
    int i;
    int j;

    /* Solve Ax = b, with A represented by its RQ decomposition, where:
     * - R is a lower-diagonal matrix
     * - Q is an orthonormal matrix
     * with:
     * - all matrices (A, Q, R) are square of size N x N (with N = pDim)
     * - vectors x, t are of size N x 1
     * A, Q, R matrices are of size [pDim x pDim]
     */

    C2_HOOK_ASSERT(pDim > 0 && pDim <= (int)REC2_ASIZE(intermediate));

    /* Use back substitution to solve Ry = b, with R a lower-diagonal matrix */
    intermediate[0] = pRhs[0] / pR[0 * pDim + 0];             /*  T[0] = B[0] / R[0, 0] */
    for (i = 1; i < pDim; i++) {
        sum = 0.0f;
        for (j = 0; j < i; j++) {
            sum += intermediate[j] * pR[i * pDim + j];        /*  sum += T[j] * R[i, j] */
        }
        intermediate[i] = (pRhs[i] - sum) / pR[i * pDim + i]; /*  T[i] = (B[i] - sum) / R[i, i] */
    }
    /* Solve Qx = T, by multiplying both sides with Q transposed */
    for (i = 0; i < pDim; i++) {
        pX[i] = pQ[0 * pDim + i] * intermediate[0];           /*  X[i]  = Q[0, i] * T[0] */
        for (j = 1; j < pDim; j++) {
            pX[i] += intermediate[j] * pQ[j * pDim + i];      /*  X[i] += Q[j, i] * T[j] */
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004c5c70
// FUNCTION: CARMA2_SW 0x004c23a0
// FUNCTION: CARMA2_CHEAT 0x004cb790
void* C2_HOOK_FASTCALL GetPhysicsScratchPointer(int pSize) {

    if ((tU8*)gPhysics_scratch_ptr + pSize > (tU8*)gPhysics_other_buffer + gPhysics_other_buffer_capacity) {
        PhysicsError(ePhysicsError_OutOfMemory, NULL);
    }
    return gPhysics_scratch_ptr;
}

// FUNCTION: CARMA2_HW 0x004c5cb0
// FUNCTION: CARMA2_SW 0x004c23e0
// FUNCTION: CARMA2_CHEAT 0x004cb7d0
void C2_HOOK_FASTCALL IncreasePhysicsScratchPointer(int pSize) {

    if ((tU8*)gPhysics_scratch_ptr + pSize > (tU8*)gPhysics_other_buffer + gPhysics_other_buffer_capacity) {
        PhysicsError(ePhysicsError_OutOfMemory, NULL);
    }
    gPhysics_scratch_ptr = (tU8*)gPhysics_scratch_ptr + pSize;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004c5d00
// FUNCTION: CARMA2_SW 0x004c2430
// FUNCTION: CARMA2_CHEAT 0x004cb820
void C2_HOOK_FASTCALL ClearPhysicsScratchSpace(void) {

    gPhysics_scratch_ptr = gPhysics_other_buffer;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004c5d10
// FUNCTION: CARMA2_SW 0x004c2440
// FUNCTION: CARMA2_CHEAT 0x004cb830
tCollision_shape_sphere* C2_HOOK_FASTCALL AllocateShapeSphere(int pType) {
    tCollision_shape_sphere* result;

    result = BrMemAllocate(sizeof(tCollision_shape_sphere), (br_uint_8)pType);
    result->common.type = kCollisionShapeType_Sphere;
    return result;
}

// FUNCTION: CARMA2_HW 0x004c5d70
// FUNCTION: CARMA2_SW 0x004c24a0
// FUNCTION: CARMA2_CHEAT 0x004cb890
tCollision_shape_polyhedron* C2_HOOK_FASTCALL AllocateShapePolyhedron(int pCount_points, int pType) {
    tCollision_shape_polyhedron* result;
    tU8* raw_memory;
    int count_edges;
    int count_planes;

    count_planes = (pCount_points - 2) * 2;
    count_edges = (pCount_points - 2) * 3;
    result = BrMemAllocate(sizeof(tCollision_shape_polyhedron) + pCount_points * sizeof(br_vector3)
        + count_edges * sizeof(tPolyhedron_edge_indexes) + count_planes * sizeof(br_vector4), (br_uint_8)pType);
    raw_memory = (tU8*)result + sizeof(tCollision_shape_polyhedron);
    result->polyhedron.points = (br_vector3*)raw_memory;
    raw_memory += pCount_points * sizeof(br_vector3);
    result->polyhedron.edges = (tPolyhedron_edge_indexes*)raw_memory;
    raw_memory += count_edges * sizeof(tPolyhedron_edge_indexes);
    result->polyhedron.planes = (br_vector4*)raw_memory;
    result->polyhedron.count_points = 0;
    result->polyhedron.count_edges = 0;
    result->polyhedron.count_planes = 0;
    result->common.type = kCollisionShapeType_Polyhedron;
    return result;
}

// FUNCTION: CARMA2_HW 0x004c5dc0
// FUNCTION: CARMA2_SW 0x004c24f0
// FUNCTION: CARMA2_CHEAT 0x004cb8e0
tCollision_shape_wireframe* C2_HOOK_FASTCALL AllocateShapeWireFrame(int pCount_points, int pCount_lines, int pType) {
    tCollision_shape_wireframe* result;
    tU8* raw_memory;

    result = BrMemAllocate(sizeof(tCollision_shape_wireframe) + pCount_points * sizeof(br_vector3)
        + pCount_lines * sizeof(tPolyhedron_edge_indexes), (br_uint_8)pType);
    raw_memory = (tU8*)result + sizeof(tCollision_shape_wireframe);
    result->wireframe.points = (br_vector3*)raw_memory;
    raw_memory += pCount_points * sizeof(br_vector3);
    result->wireframe.count_lines = pCount_lines;
    result->wireframe.lines = (tPolyhedron_edge_indexes*)raw_memory;
    result->wireframe.count_points = pCount_points;
    result->common.type = kCollisionShapeType_Wireframe;
    return result;
}

// FUNCTION: CARMA2_HW 0x004c5e00
// FUNCTION: CARMA2_SW 0x004c2530
// FUNCTION: CARMA2_CHEAT 0x004cb920
tCollision_shape_box* C2_HOOK_FASTCALL AllocateShapeBox(int pType) {
    tCollision_shape_box* result;

    result = BrMemAllocate(sizeof(tCollision_shape_box), (br_uint_8)pType);
    result->common.type = kCollisionShapeType_Box;
    return result;
}

// GetJointSize

// FUNCTION: CARMA2_HW 0x004c5e20
// FUNCTION: CARMA2_SW 0x004c2550
// FUNCTION: CARMA2_CHEAT 0x004cb940
tPhysics_joint* C2_HOOK_FASTCALL AllocatePhysicsJoint(int pCount_limits, int pType) {
    return BrMemAllocate(offsetof(tPhysics_joint, limits) + pCount_limits * sizeof(tPhysics_joint_limit), (br_uint_8)pType);
}

// FUNCTION: CARMA2_HW 0x004c5e40
tPhysics_joint* C2_HOOK_FASTCALL ClonePhysicsJoint(const tPhysics_joint* pJoint, int pType) {
    size_t size;
    tPhysics_joint* clone;

    size = offsetof(tPhysics_joint, limits) + pJoint->count_limits * sizeof(tPhysics_joint_limit);
    clone = BrMemAllocate(size, (br_uint_8)pType);
    memcpy(clone, pJoint, size);
    return clone;
}

// FUNCTION: CARMA2_HW 0x004c5e70
// FUNCTION: CARMA2_SW 0x004c25a0
// FUNCTION: CARMA2_CHEAT 0x004cb990
void C2_HOOK_FASTCALL FreeShape(void* pData) {
    BrMemFree(pData);
}

// FUNCTION: CARMA2_HW 0x004c5e80
// FUNCTION: CARMA2_SW 0x004c25b0
// FUNCTION: CARMA2_CHEAT 0x004cb9a0
void C2_HOOK_FASTCALL FreeShapeList(tPhysics_shape *pShape) {

    if (pShape->common.next != NULL) {
        FreeShapeList(pShape->common.next);
    }
    BrMemFree(pShape);
}

// FUNCTION: CARMA2_HW 0x004c5ea0
// FUNCTION: CARMA2_SW 0x004c25d0
// FUNCTION: CARMA2_CHEAT 0x004cb9c0
void C2_HOOK_FASTCALL FreePhysicsJoint(tPhysics_joint* pJoint) {

    BrMemFree(pJoint);
}

// FUNCTION: CARMA2_HW 0x004c5eb0
// FUNCTION: CARMA2_SW 0x004c25e0
// FUNCTION: CARMA2_CHEAT 0x004cb9d0
void C2_HOOK_FASTCALL GetBoundsFromPointList(const br_vector3* pVertices, int pCount_vertices, br_bounds3* pBounds) {
    int i;

    BrVector3Copy(&pBounds->min, &pVertices[0]);
    BrVector3Copy(&pBounds->max, &pVertices[0]);
    for (i = 1; i < pCount_vertices; i++) {
        int j;

        for (j = 0; j < 3; j++) {
            if (pVertices[i].v[j] < pBounds->min.v[j]) {
                pBounds->min.v[j] = pVertices[i].v[j];
            } else if (pVertices[i].v[j] > pBounds->max.v[j]) {
                pBounds->max.v[j] = pVertices[i].v[j];
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x004c5f20
// FUNCTION: CARMA2_SW 0x004c2650
// FUNCTION: CARMA2_CHEAT 0x004cba40
void C2_HOOK_FASTCALL FillInShape(tPhysics_shape* pShape) {
    int i;
    tPhysicsError error;

    C2_HOOK_BUG_ON(REC2_ASIZE(pShape->common.bb.min.v) != 3);

    switch (pShape->common.type) {
    case kCollisionShapeType_Box:
        break;
    case kCollisionShapeType_Wireframe:
        if (pShape->wireframe.wireframe.count_points == 0) {
            PhysicsError(ePhysicsError_WireFrameHasNoPoints, NULL);
        } else {
            GetBoundsFromPointList(pShape->wireframe.wireframe.points, pShape->wireframe.wireframe.count_points, &pShape->common.bb);
        }
        break;
    case kCollisionShapeType_Polyhedron:
        if (pShape->polyhedron.polyhedron.count_points < 4) {
            PhysicsError(ePhysicsError_PolyhedronHasNoPoints, NULL);
        } else {
            error = ConvexHull3D(&pShape->polyhedron.polyhedron);
            if (error != ePhysicsError_Ok) {
                if (error == ePhysicsError_WireFrameHasNoPoints) {
                    pShape->common.type = kCollisionShapeType_Wireframe_Polyhedron;
                } else {
                    PDFatalError("This polyhedron is too wierd for me");
                }
            }
            GetBoundsFromPointList(pShape->polyhedron.polyhedron.points, pShape->polyhedron.polyhedron.count_points, &pShape->common.bb);
        }
        break;
    case kCollisionShapeType_Wireframe_Polyhedron:
        if (pShape->polyhedron.polyhedron.count_points < 3) {
            PhysicsError(4, NULL);
        } else {
            ConvexHull2D(&pShape->polyhedron.polyhedron);
            GetBoundsFromPointList(pShape->polyhedron.polyhedron.points, pShape->polyhedron.polyhedron.count_points, &pShape->common.bb);
        }
        break;
    case kCollisionShapeType_Sphere:
        BrVector3Copy(&pShape->common.bb.min, &pShape->sphere.sphere.center);
        BrVector3Copy(&pShape->common.bb.max, &pShape->sphere.sphere.center);
        for (i = 0; i < REC2_ASIZE(pShape->common.bb.min.v); i++) {
            pShape->common.bb.min.v[i] -= pShape->sphere.sphere.radius;
            pShape->common.bb.max.v[i] += pShape->sphere.sphere.radius;
        }
        pShape->sphere.sphere.radius_squared = REC2_SQR(pShape->sphere.sphere.radius);
        break;
    default:
        PhysicsError(ePhysicsError_UnknownShapeType, NULL);
        break;
    }
}

// FUNCTION: CARMA2_HW 0x004c60a0
// FUNCTION: CARMA2_SW 0x004c27d0
// FUNCTION: CARMA2_CHEAT 0x004cbbc0
void C2_HOOK_FASTCALL UpdateCollisionObject(tPhysics_object* pCollision_info) {
    tPhysics_shape* shape;
    tPhysics_shape* current;
    br_scalar radius;

    shape = pCollision_info->shape;
    if (shape == NULL) {
        return;
    }
    pCollision_info->bb1 = shape->common.bb;

    for (current = shape->common.next; current != NULL; current = current->common.next) {
        int i;

        for (i = 0; i < 3; i++) {

            pCollision_info->bb1.min.v[i] = pCollision_info->bb1.min.v[i] < current->common.bb.min.v[i] ? pCollision_info->bb1.min.v[i] : current->common.bb.min.v[i];
            pCollision_info->bb1.max.v[i] = pCollision_info->bb1.max.v[i] > current->common.bb.max.v[i] ? pCollision_info->bb1.max.v[i] : current->common.bb.max.v[i];
        }
    }
    pCollision_info->bb2 = pCollision_info->bb1;

    pCollision_info->radius_squared = 0.0f
            + MAX(REC2_SQR(pCollision_info->bb2.min.v[0]), REC2_SQR(pCollision_info->bb2.max.v[0]))
            + MAX(REC2_SQR(pCollision_info->bb2.min.v[1]), REC2_SQR(pCollision_info->bb2.max.v[1]))
            + MAX(REC2_SQR(pCollision_info->bb2.min.v[2]), REC2_SQR(pCollision_info->bb2.max.v[2]));
    radius = (br_scalar)sqrt(pCollision_info->radius_squared);
    pCollision_info->radius = radius;
}

// FUNCTION: CARMA2_HW 0x004c61c0
// FUNCTION: CARMA2_SW 0x004c28f0
// FUNCTION: CARMA2_CHEAT 0x004cbce0
void C2_NORETURN C2_HOOK_FASTCALL PhysicsError(tPhysicsError pError, const char* pMessage) {

    if (gPhysics_error_cb != NULL) {
        gPhysics_error_cb(pError, pMessage);
    }
    exit(pError);
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004c61e0
// FUNCTION: CARMA2_SW 0x004c2910
// FUNCTION: CARMA2_CHEAT 0x004cbd00
void C2_HOOK_FASTCALL PhysicsWarning(const char* pMessage) {
    (void)pMessage;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004c61f0
// FUNCTION: CARMA2_SW 0x004c2920
// FUNCTION: CARMA2_CHEAT 0x004cbd10
void C2_HOOK_FASTCALL PhysicsSetErrorHandler(tPhysicsError_cbfn* pError_cbfn) {

    gPhysics_error_cb = pError_cbfn;
}

// FUNCTION: CARMA2_HW 0x004c62e0
// FUNCTION: CARMA2_SW 0x004c2a10
// FUNCTION: CARMA2_CHEAT 0x004cbe00
void C2_HOOK_FASTCALL RepositionAndOrientateChildren(tPhysics_object* pObject, br_matrix34* pParent_matrix) {
    br_matrix34 inverse;
    br_matrix34 parent_matrix;
    br_matrix34 transform;
    tPhysics_object* child;

    child = pObject->child;
    if (pParent_matrix != NULL) {
        BrMatrix34Mul(&pObject->actor->t.t.mat, &pObject->transform_matrix, pParent_matrix);
    } else {
        BrMatrix34LPInverse(&inverse, &pObject->transform_matrix);
        BrMatrix34Mul(&transform, &inverse, &pObject->actor->t.t.mat);
        BrMatrix34LPNormalise(&parent_matrix, &transform);
        pParent_matrix = &parent_matrix;
    }
    if (child != NULL) {
        BrMatrix34LPInverse(&inverse, &pObject->transform_matrix);
        BrMatrix34Mul(&parent_matrix, &inverse, &pObject->actor->t.t.mat);
        for (; child != NULL; child = child->next) {
            RepositionAndOrientateChildren(child, pParent_matrix);
        }
    }
    BrMatrix34Copy(&pObject->transform_matrix, &pObject->actor->t.t.mat);
}

// FUNCTION: CARMA2_HW 0x004c63b0
// FUNCTION: CARMA2_SW 0x004c2ae0
// FUNCTION: CARMA2_CHEAT 0x004cbed0
void C2_HOOK_FASTCALL PhysicsAddObject(tPhysics_object* pParent, tPhysics_object* pChild) {

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, next, 0x220);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, child, 0x224);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, parent, 0x228);

    pChild->next = pParent->child;
    pParent->child = pChild;
    pChild->parent = pParent;
}

// FUNCTION: CARMA2_HW 0x004c63d0
// FUNCTION: CARMA2_SW 0x004c2b00
// FUNCTION: CARMA2_CHEAT 0x004cbef0
void C2_HOOK_FASTCALL PhysicsAddObjectList(tPhysics_object* pParent, tPhysics_object* pChild) {
    tPhysics_object* last;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, next, 0x220);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, child, 0x224);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, parent, 0x228);

    pChild->parent = pParent;
    last = pChild;
    while (last->next != NULL) {
        last = last->next;
        last->parent = pParent;
    }
    last->next = pParent->child;
    pParent->child = pChild;
}

// FUNCTION: CARMA2_HW 0x004c6410
// FUNCTION: CARMA2_SW 0x004c2b40
// FUNCTION: CARMA2_CHEAT 0x004cbf30
void C2_HOOK_FASTCALL PhysicsRemoveObject(tPhysics_object* pObject) {
    tPhysics_object* parent;
    tPhysics_object* sibling;

    parent = pObject->parent;
    sibling = parent->child;
    if (sibling == pObject) {
        parent->child = pObject->next;
    } else {
        while (sibling->next != pObject) {
            sibling = sibling->next;
        }
        sibling->next = pObject->next;
    }
    pObject->parent = NULL;
    pObject->next = NULL;
}

// FUNCTION: CARMA2_HW 0x004c6470
// FUNCTION: CARMA2_SW 0x004c2ba0
// FUNCTION: CARMA2_CHEAT 0x004cbf90
int C2_HOOK_FASTCALL PhysicsObjectRecurse(tPhysics_object* pObject, tEnumCollision_cbfn* pCallback, void* pContext) {
    int result;
    tPhysics_object* child;

    result = pCallback(pObject, pContext);
    if (result != 0) {
        return result;
    }
    for (child = pObject->child; child != NULL; child = child->next) {
        result = PhysicsObjectRecurse(child, pCallback, pContext);
        if (result != 0) {
            return result;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004c64b0
int C2_HOOK_FASTCALL PhysicsObjectRecurseChildren(tPhysics_object* pObject, tEnumCollision_cbfn* pCallback, void* pContext) {
    tPhysics_object* child;

    for (child = pObject->child; child != NULL; child = child->next) {
        int result;

        result = PhysicsObjectRecurse(child, pCallback, pContext);
        if (result != 0) {
            return result;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004c6510
// FUNCTION: CARMA2_SW 0x004c2c40
// FUNCTION: CARMA2_CHEAT 0x004cc030
void C2_HOOK_FASTCALL InitPhysicsWorkspace(tU8* pBuffer, int pSize) {

    gPhysics_buffer1_ptr = pBuffer;
    pSize -= 3 * PHYSICS_BUFFER_PART_SIZE;
    gPhysics_buffer2_ptr = pBuffer + PHYSICS_BUFFER_PART_SIZE;
    gPhysics_buffer3_ptr = pBuffer + 2 * PHYSICS_BUFFER_PART_SIZE;
    pBuffer += 3 * PHYSICS_BUFFER_PART_SIZE;
    if (pSize < PHYSICS_BUFFER_OTHER_SIZE) {
        PhysicsError(ePhysicsError_InsufficientSizedBuffer, "Physics workspace too small");
    }
    gPhysics_other_buffer_capacity = pSize;
    gPhysics_other_buffer = pBuffer;
}

// FUNCTION: CARMA2_HW 0x004b57d0
// FUNCTION: CARMA2_SW 0x004b1ef0
// FUNCTION: CARMA2_CHEAT 0x004bb0a0
int C2_HOOK_FASTCALL FindFacesInBox(tBounds* pBounds, tFace_ref* pFace_list, int pMax_face, const tWorld_callbacks* pWorld_callbacks) {
    tU8 cx_min;
    tU8 cz_min;
    tU8 cx_max;
    tU8 cz_max;
    int x;
    int z;
    int emitted;
    tTrack_spec* track_spec;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tTrack_spec, ncolumns_x, 0x0);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tTrack_spec, ncolumns_z, 0x1);

    emitted = 0;
    track_spec = &gProgram_state.track_spec;
    FillInBounds(pBounds);
    XZToColumnXZ(&cx_min, &cz_min, pBounds->real_bounds.min.v[0], pBounds->real_bounds.min.v[2], track_spec);
    XZToColumnXZ(&cx_max, &cz_max, pBounds->real_bounds.max.v[0], pBounds->real_bounds.max.v[2], track_spec);
    if (cx_min > 0) {
        cx_min--;
    }
    if (cz_min > 0) {
        cz_min--;
    }
    if (cx_max + 1 < track_spec->ncolumns_x) {
        cx_max++;
    }
    if (cz_max + 1 < track_spec->ncolumns_z) {
        cz_max++;
    }
    for (x = cx_min; x <= cx_max; x++) {
        for (z = cz_min; z <= cz_max; z++) {
            if (track_spec->columns[z][x].actor_0x0 != NULL) {
                emitted = pMax_face - ActorBoxPick(pBounds, track_spec->columns[z][x].actor_0x0, NULL, gBlack_material, &pFace_list[emitted], pMax_face - emitted, NULL, pWorld_callbacks);
            }
        }
    }
    if (gAdditional_actors != NULL) {
        emitted = pMax_face - ActorBoxPick(pBounds, gAdditional_actors, NULL, gBlack_material, &pFace_list[emitted], pMax_face - emitted, NULL, pWorld_callbacks);
    }
    return emitted;
}

// FUNCTION: CARMA2_HW 0x004b5970
float C2_HOOK_FASTCALL GetFrictionFromFace(const tFace_ref* pFace) {
    int material_index;

    C2_HOOK_BUG_ON(REC2_ASIZE(gCurrent_race.material_modifiers) != 11);

    material_index = pFace->material->identifier[0] - '/';
    if (material_index < 0 || material_index >= (int)REC2_ASIZE(gCurrent_race.material_modifiers)) {
        material_index = 0;
    }
    return gCurrent_race.material_modifiers[material_index].car_wall_friction;
}

// FUNCTION: CARMA2_HW 0x004b5990
// FUNCTION: CARMA2_SW 0x004b20b0
// FUNCTION: CARMA2_CHEAT 0x004bb260
void C2_HOOK_FASTCALL DoPhysicsError(tPhysicsError pError, const char* pMessage) {
    char s[256];

    (void)pMessage;
    switch (pError) {
    case ePhysicsError_UnknownShapeType:
        strcpy(s, "Unknown shape type");
        break;
    case ePhysicsError_WireFrameHasNoPoints:
        strcpy(s, "Wire frame shape has no points");
        break;
    case ePhysicsError_PolyhedronHasNoPoints:
        strcpy(s, "Polyhedron shape has no points");
        break;
    case ePhysicsError_UnknownHingeType:
        strcpy(s, "Unknown hinge type");
        /* The original overwrites this message with the code. */
#ifndef REC2_MATCHING
        break;
#endif
        /* fall through */
    default:
        sprintf(s, "%d ", pError);
        break;
    }
    FatalError(1000 + pError, s);
}

inline void C2_HOOK_FASTCALL ResetMan2(void) {

    if (gTest_object != NULL) {
        BrMatrix34Translate(&gTest_object->transform_matrix, -54.0f, 7.1325f, -155.0f);
        gTest_object->disable_move_rotate = 1;
        BrVector3SetFloat(&gTest_object->v, 0.0f, 0.0f, 0.0f);
        BrVector3SetFloat(&gTest_object->omega, 0.0f, 0.0f, 0.0f);
        BrVector3SetFloat(&gTest_object->rotate_omega, 0.0f, 0.0f, 0.0f);
        BrVector3SetFloat(&gTest_object->velocity_car_space, 0.0f, 0.0f, 0.0f);
        ResetObjectList_test(gTest_object->child);
        PositionChildren(gTest_object);
    }
}

// FUNCTION: CARMA2_HW 0x004b5aa0
// FUNCTION: CARMA2_SW 0x004b21c0
// FUNCTION: CARMA2_CHEAT 0x004bb370
void C2_HOOK_FASTCALL SetUpTestObjects(void) {

}

/* The original names this static ResetObjectList too. */
// FUNCTION: CARMA2_HW 0x004b5c00
// FUNCTION: CARMA2_SW 0x004b2320
// FUNCTION: CARMA2_CHEAT 0x004bb4d0
void C2_HOOK_FASTCALL ResetObjectList_test(tPhysics_object* pObject) {

    for (; pObject != NULL; pObject = pObject->next) {
        BrMatrix34Translate(&pObject->transform_matrix, 0.0f, 0.0f, 0.0f);
        BrVector3SetFloat(&pObject->v, 0.0f, 0.0f, 0.0f);
        BrVector3SetFloat(&pObject->omega, 0.0f, 0.0f, 0.0f);
        BrVector3SetFloat(&pObject->rotate_omega, 0.0f, 0.0f, 0.0f);
        BrVector3SetFloat(&pObject->velocity_car_space, 0.0f, 0.0f, 0.0f);
        pObject->disable_move_rotate = 1;
        if (pObject->child != NULL) {
            ResetObjectList_test(pObject->child);
        }
    }
}

// FUNCTION: CARMA2_HW 0x004b5ab0
// FUNCTION: CARMA2_SW 0x004b21d0
// FUNCTION: CARMA2_CHEAT 0x004bb380
void C2_HOOK_FASTCALL ResetMan(void) {

    ResetMan2();
}

#if defined(REC2_MATCHING) && defined(_MSC_VER)
#pragma inline_depth(0)
#endif

// FUNCTION: CARMA2_HW 0x004b5ca0
// FUNCTION: CARMA2_SW 0x004b23c0
// FUNCTION: CARMA2_CHEAT 0x004bb570
void C2_HOOK_FASTCALL InitPhysics(void) {

    PhysicsSetErrorHandler(DoPhysicsError);
    InitPhysicsWorkspace(gTemporary_physics_render_buffer, sizeof(gTemporary_physics_render_buffer));
}

#if defined(REC2_MATCHING) && defined(_MSC_VER)
#pragma inline_depth()
#endif

// PointOutOfSightNotAR (moved to 51-smash for inlining purposes)

// CalcCollObjIDFromCarSpec (moved to 51-smash for inlining purposes)

// CalcCollObjID (moved to 51-smash for inlining purposes)

// GetCarSpecFromCollObjID (moved to 51-smash for inlining purposes)

// GetCollObjFromID (moved to 51-smash for inlining purposes)
