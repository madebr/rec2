/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "mapping.h"

#include "setup.h"

#define APPLY_UV(du, dv, su, sv)                                         \
    do {                                                                 \
        du = BR_ADD(                                                     \
            BR_MAC2(self->state.cache.map_transform.m[0][0], su,         \
                self->state.cache.map_transform.m[1][0], sv),            \
            self->state.cache.map_transform.m[2][0]);                    \
        dv = BR_ADD(                                                     \
            BR_MAC2(self->state.cache.map_transform.m[0][1], su,         \
                self->state.cache.map_transform.m[1][1], sv),            \
            self->state.cache.map_transform.m[2][1]);                    \
    } while (0)

// FUNCTION: CARMA2_HW 0x0054b150
// FUNCTION: CARMA2_SW 0x005467f0
// FUNCTION: CARMA2_CHEAT 0x00550d40
void C2_HOOK_CDECL SurfaceMapEnvironmentInfinite(br_soft_renderer* self, br_vector3* p, br_vector2* map, br_vector3* normal, br_colour colour, br_scalar* comp) {
    br_vector3 r, wr;
    br_scalar d, cu, cv;

    d = BR_CONST_MUL(BrVector3Dot(&scache.eye_m_normalised, normal), 2);
    BrVector3Scale(&r, normal, d);
    BrVector3Sub(&r, &r, &scache.eye_m_normalised);

    if (self->state.matrix.view_to_environment_hint != BRT_DONT_CARE) {
        BrMatrix34ApplyV(&wr, &r, &scache.model_to_environment);
        BrVector3Normalise(&wr, &wr);
    } else {
        wr = r;
    }

    cu = BrFixedToFloat(BR_ATAN2(wr.v[0], -wr.v[2]));

    cv = -wr.v[1] / 2 + 0.5f;

    APPLY_UV(comp[C_U], comp[C_V], cu, cv);
}

// FUNCTION: CARMA2_HW 0x0054b320
// FUNCTION: CARMA2_SW 0x005469c0
// FUNCTION: CARMA2_CHEAT 0x00550f10
void C2_HOOK_CDECL SurfaceMapEnvironmentLocal(br_soft_renderer* self, br_vector3* p, br_vector2* map, br_vector3* normal, br_colour colour, br_scalar* comp) {
    br_vector3 eye;
    br_vector3 r, wr;
    br_scalar d, cu, cv;

    BrVector3Sub(&eye, &scache.eye_m, p);
    BrVector3Normalise(&eye, &eye);

    d = BR_CONST_MUL(BrVector3Dot(&eye, normal), 2);
    BrVector3Scale(&r, normal, d);
    BrVector3Sub(&r, &r, &eye);

    if (self->state.matrix.view_to_environment_hint != BRT_DONT_CARE) {
        BrMatrix34ApplyV(&wr, &r, &scache.model_to_environment);
        BrVector3Normalise(&wr, &wr);
    } else {
        wr = r;
    }

    cu = BrFixedToFloat(BR_ATAN2(wr.v[0], -wr.v[2]));

    cv = -wr.v[1] / 2 + 0.5f;

    APPLY_UV(comp[C_U], comp[C_V], cu, cv);
}

// FUNCTION: CARMA2_HW 0x0054b560
// FUNCTION: CARMA2_SW 0x00546c00
// FUNCTION: CARMA2_CHEAT 0x00551150
void C2_HOOK_CDECL SurfaceMapGeometryX(br_soft_renderer* self, br_vector3* p, br_vector2* map, br_vector3* n, br_colour colour, br_scalar* comp) {

    APPLY_UV(comp[C_U], comp[C_V], p->v[1], p->v[2]);
}

// FUNCTION: CARMA2_HW 0x0054b5b0
// FUNCTION: CARMA2_SW 0x00546c50
// FUNCTION: CARMA2_CHEAT 0x005511a0
void C2_HOOK_CDECL SurfaceMapGeometryY(br_soft_renderer* self, br_vector3* p, br_vector2* map, br_vector3* n, br_colour colour, br_scalar* comp) {

    APPLY_UV(comp[C_U], comp[C_V], p->v[2], p->v[0]);
}

// FUNCTION: CARMA2_HW 0x0054b600
// FUNCTION: CARMA2_SW 0x00546ca0
// FUNCTION: CARMA2_CHEAT 0x005511f0
void C2_HOOK_CDECL SurfaceMapGeometryZ(br_soft_renderer* self, br_vector3* p, br_vector2* map, br_vector3* n, br_colour colour, br_scalar* comp) {

    APPLY_UV(comp[C_U], comp[C_V], p->v[0], p->v[1]);
}

// FUNCTION: CARMA2_HW 0x0054b650
// FUNCTION: CARMA2_SW 0x00546cf0
// FUNCTION: CARMA2_CHEAT 0x00551240
void C2_HOOK_CDECL SurfaceMapGeometryMap(br_soft_renderer* self, br_vector3* p, br_vector2* map, br_vector3* n, br_colour colour, br_scalar* comp) {

    APPLY_UV(comp[C_U], comp[C_V], map->v[0], map->v[1]);
}

// FUNCTION: CARMA2_HW 0x0054b6a0
// FUNCTION: CARMA2_SW 0x00546d40
// FUNCTION: CARMA2_CHEAT 0x00551290
void C2_HOOK_CDECL SurfaceMapGeometryMapScale(br_soft_renderer* self, br_vector3* p, br_vector2* map, br_vector3* n, br_colour colour, br_scalar* comp) {
    br_matrix23* m = &self->state.cache.map_transform;

    comp[C_U] = BR_MUL(m->m[0][0], map->v[0]);
    comp[C_V] = BR_MUL(m->m[1][1], map->v[1]);
}

// FUNCTION: CARMA2_HW 0x0054b6d0
// FUNCTION: CARMA2_SW 0x00546d70
// FUNCTION: CARMA2_CHEAT 0x005512c0
void C2_HOOK_CDECL SurfaceMapGeometryMapScaleTranslate(br_soft_renderer* self, br_vector3* p, br_vector2* map, br_vector3* n, br_colour colour, br_scalar* comp) {

    comp[C_U] = BR_ADD(BR_MUL(self->state.cache.map_transform.m[0][0], map->v[0]), self->state.cache.map_transform.m[2][0]);
    comp[C_V] = BR_ADD(BR_MUL(self->state.cache.map_transform.m[1][1], map->v[1]), self->state.cache.map_transform.m[2][1]);
}

// FUNCTION: CARMA2_HW 0x0054b710
// FUNCTION: CARMA2_SW 0x00546db0
// FUNCTION: CARMA2_CHEAT 0x00551300
void C2_HOOK_CDECL SurfaceMapGeometryMapCopy(br_soft_renderer* self, br_vector3* p, br_vector2* map, br_vector3* n, br_colour colour, br_scalar* comp) {

    comp[C_U] = map->v[0];
    comp[C_V] = map->v[1];
}
