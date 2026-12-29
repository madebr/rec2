/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "modsupt.h"

#include "dbsetup.h"

#include "core/fw/resource.h"
#include "core/math/matrix34.h"

#include "brender/br_inline_funcs.h"
#include "c2_math.h"

// FUNCTION: CARMA2_HW 0x00521490
// FUNCTION: CARMA2_SW 0x0051cb30
// FUNCTION: CARMA2_CHEAT 0x00527080
void C2_HOOK_CDECL BrModelApplyMap(br_model* model, int map_type, br_matrix34* xform) {
    int v;
    br_vertex* vp;
    br_vector3 mv;
    br_matrix34 default_xform;
    br_scalar d;

    if (xform == NULL) {
        BrMatrix34Identity(&default_xform);
        xform = &default_xform;
    }

    for (v = 0, vp = model->vertices; v < model->nvertices; v++, vp++) {
        BrMatrix34ApplyP(&mv, &vp->p, xform);

        switch (map_type) {
        case BR_APPLYMAP_NONE:
            vp->map.v[0] = 0.0f;
            vp->map.v[1] = 0.0f;
            break;

        case BR_APPLYMAP_PLANE:
            vp->map.v[0] = BR_MUL(mv.v[0] + 1.0f, 0.5f);
            vp->map.v[1] = BR_MUL(mv.v[1] + 1.0f, 0.5f);
            break;

        case BR_APPLYMAP_SPHERE:
            vp->map.v[0] = BR_DIV(BrAngleToDegree(BR_ATAN2(-mv.v[2], mv.v[0])), 360.0f);
            d = BR_LENGTH2(mv.v[0], mv.v[2]);
            vp->map.v[1] = 1.0f - BR_DIV(BrAngleToDegree(BR_ATAN2(d, mv.v[1])), 180.0f);
            break;

        case BR_APPLYMAP_CYLINDER:
            vp->map.v[0] = BR_DIV(BrAngleToDegree(BR_ATAN2(-mv.v[2], mv.v[0])), 360.0f);
            vp->map.v[1] = BR_MUL(mv.v[1] + 1.0f, 0.5f);
            break;

        case BR_APPLYMAP_DISC:
            vp->map.v[0] = BR_DIV(BrAngleToDegree(BR_ATAN2(-mv.v[1], mv.v[0])), 360.0f);
            vp->map.v[1] = BR_LENGTH2(mv.v[0], mv.v[1]);
            break;
        }
    }
}

// FUNCTION: CARMA2_HW 0x00521660
// FUNCTION: CARMA2_SW 0x0051cd00
// FUNCTION: CARMA2_CHEAT 0x00527250
br_matrix34* C2_HOOK_CDECL BrModelFitMap(br_model* model, int axis_0, int axis_1, br_matrix34* transform) {
    br_vector3 axis_3;
    br_vector3 tr;
    br_vector3 sc;
    int i;

    // GLOBAL: CARMA2_HW 0x00663348
    // GLOBAL: CARMA2_SW 0x0065dae0
    // GLOBAL: CARMA2_CHEAT 0x0066ac00
    static const br_vector3 axis_vectors[6] = {
        { {  1.0f,  0.0f,  0.0f } },
        { {  0.0f,  1.0f,  0.0f } },
        { {  0.0f,  0.0f,  1.0f } },
        { { -1.0f,  0.0f,  0.0f } },
        { {  0.0f, -1.0f,  0.0f } },
        { {  0.0f,  0.0f, -1.0f } },
    };

    BrMatrix34Identity(transform);

    BrVector3Cross(&axis_3, axis_vectors + axis_0, axis_vectors + axis_1);

    for (i = 0; i < 3; i++) {
        transform->m[i][0] = axis_vectors[axis_0].v[i];
        transform->m[i][1] = axis_vectors[axis_1].v[i];
        transform->m[i][2] = axis_3.v[i];
    }

    for (i = 0; i < 3; i++) {
        tr.v[i] = -(BR_CONST_DIV(model->bounds.max.v[i], 2) + BR_CONST_DIV(model->bounds.min.v[i], 2));
    }

    for (i = 0; i < 3; i++) {
        if (model->bounds.max.v[i] != model->bounds.min.v[i]) {
            sc.v[i] = BR_RCP(BR_CONST_DIV(model->bounds.max.v[i], 2) - BR_CONST_DIV(model->bounds.min.v[i], 2));
        } else {
            sc.v[i] = 1.0f;
        }
    }

    BrMatrix34PreScale(transform, sc.v[0], sc.v[1], sc.v[2]);
    BrMatrix34PreTranslate(transform, tr.v[0], tr.v[1], tr.v[2]);

    return transform;
}

// FUNCTION: CARMA2_HW 0x005217e0
// FUNCTION: CARMA2_SW 0x0051ce80
// FUNCTION: CARMA2_CHEAT 0x005273d0
void C2_HOOK_CDECL BrModelFree(br_model* m) {

    BrResFree(m);
}

// FUNCTION: CARMA2_HW 0x005217f0
// FUNCTION: CARMA2_SW 0x0051ce90
// FUNCTION: CARMA2_CHEAT 0x005273e0
br_model* C2_HOOK_CDECL BrModelAllocate(const char* name, int nvertices, int nfaces) {
    br_model* m;

    C2_HOOK_BUG_ON(sizeof(br_model) != 92);
    C2_HOOK_BUG_ON(sizeof(br_vertex) != 40);
    C2_HOOK_BUG_ON(sizeof(br_face) != 40);

    m = BrResAllocate(v1db.res, sizeof(br_model), BR_MEMORY_MODEL);
    m->nvertices = nvertices;
    m->nfaces = nfaces;
    if (name != NULL) {
        m->identifier = BrResStrDup(m, name);
    }
    if (nvertices != 0) {
        m->vertices = BrResAllocate(m, sizeof(br_vertex) * nvertices, BR_MEMORY_VERTICES);
    }
    if (nfaces != 0) {
        m->faces = BrResAllocate(m, sizeof(br_face) * nfaces, BR_MEMORY_FACES);
    }
    return m;
}

// FUNCTION: CARMA2_HW 0x00521870
// FUNCTION: CARMA2_SW 0x0051cf10
// FUNCTION: CARMA2_CHEAT 0x00527460
br_primitive_list* C2_HOOK_CDECL BrPrimitiveListAllocate(br_uint_32 prim_type, br_uint_16 num_prims) {

    return NULL;
}

// FUNCTION: CARMA2_HW 0x00521880
// FUNCTION: CARMA2_SW 0x0051cf20
// FUNCTION: CARMA2_CHEAT 0x00527470
br_uint_32 C2_HOOK_CDECL BrModelAddPrimitiveList(br_model* model, br_primitive_list* primitive_list) {

    return 0;
}
