/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "genrend.h"

#include "rend.h"
#include "setup.h"

#include "core/fw/scratch.h"

// FUNCTION: CARMA2_HW 0x00547810
// FUNCTION: CARMA2_SW 0x00542eb0
// FUNCTION: CARMA2_CHEAT 0x0054d400
void C2_HOOK_CDECL Vertex_TransformProjectOutcodeBounds(br_geometry* self, br_soft_renderer* renderer) {
    int v;
    brp_vertex* tvp = rend.temp_vertices;

    for (v = 0; v < rend.nvertices; v++, tvp++) {
        if (rend.vertex_counts[v] == 0) {
            continue;
        }

        C2_HOOK_BUG_ON((OUTCODE_RIGHT | OUTCODE_N_RIGHT) != 0x20002);
        C2_HOOK_BUG_ON((OUTCODE_LEFT | OUTCODE_N_LEFT) != 0x10001);
        C2_HOOK_BUG_ON((OUTCODE_TOP | OUTCODE_N_TOP) != 0x40004);
        C2_HOOK_BUG_ON((OUTCODE_BOTTOM | OUTCODE_N_BOTTOM) != 0x80008);
        C2_HOOK_BUG_ON((OUTCODE_HITHER | OUTCODE_N_HITHER) != 0x100010);
        C2_HOOK_BUG_ON((OUTCODE_YON | OUTCODE_N_YON) != 0x200020);
        C2_HOOK_BUG_ON((OUTCODE_USER | OUTCODE_N_USER) != 0x400040);

        TRANSFORM_VERTEX((br_vector4*)(tvp->comp + C_X), &rend.vertices[v].p, &scache.model_to_screen);
        OUTCODE_POINT(tvp->flags, (br_vector4 *)(tvp->comp + C_X));

        if (!(tvp->flags & OUTCODES_ALL)) {
            PROJECT_VERTEX(tvp, tvp->comp[C_X], tvp->comp[C_Y], tvp->comp[C_Z], tvp->comp[C_W]);
            UPDATE_BOUNDS(tvp);
        }
    }
}

// FUNCTION: CARMA2_HW 0x00547ae0
// FUNCTION: CARMA2_SW 0x00543180
// FUNCTION: CARMA2_CHEAT 0x0054d6d0
void C2_HOOK_CDECL Vertex_TransformProjectOutcode(br_geometry *self, br_soft_renderer* renderer) {
    int v;
    brp_vertex* tvp = rend.temp_vertices;

    for (v = 0; v < rend.nvertices; v++, tvp++) {
        if (rend.vertex_counts[v] == 0) {
            continue;
        }

        TRANSFORM_VERTEX((br_vector4*)(tvp->comp + C_X), &rend.vertices[v].p, &scache.model_to_screen);
        OUTCODE_POINT(tvp->flags, (br_vector4*)(tvp->comp + C_X));

        if (!(tvp->flags & OUTCODES_ALL)) {
            PROJECT_VERTEX(tvp, tvp->comp[C_X], tvp->comp[C_Y], tvp->comp[C_Z], tvp->comp[C_W]);
        }
    }
}

// FUNCTION: CARMA2_HW 0x00547d40
// FUNCTION: CARMA2_SW 0x005433e0
// FUNCTION: CARMA2_CHEAT 0x0054d930
void C2_HOOK_CDECL Vertex_OS_TransformProjectBounds(br_geometry* self, br_soft_renderer* renderer) {
    int v;
    brp_vertex* tvp = rend.temp_vertices;

    for (v = 0; v < rend.nvertices; v++, tvp++) {
        if (rend.vertex_counts[v] == 0) {
            continue;
        }

        TRANSFORM_VERTEX((br_vector4*)(tvp->comp + C_X), &rend.vertices[v].p, &scache.model_to_screen);
        PROJECT_VERTEX(tvp,tvp->comp[C_X], tvp->comp[C_Y], tvp->comp[C_Z], tvp->comp[C_W]);
        UPDATE_BOUNDS(tvp);
    }
}

// FUNCTION: CARMA2_HW 0x00547f20
// FUNCTION: CARMA2_SW 0x005435c0
// FUNCTION: CARMA2_CHEAT 0x0054db10
void C2_HOOK_CDECL Vertex_OS_TransformProject(br_geometry* self, br_soft_renderer* renderer) {
    int v;
    brp_vertex* tvp = rend.temp_vertices;

    for (v = 0; v < rend.nvertices; v++, tvp++) {
        if (rend.vertex_counts[v] == 0) {
            continue;
        }

        TRANSFORM_VERTEX((br_vector4*)(tvp->comp + C_X), &rend.vertices[v].p, &scache.model_to_screen);
        PROJECT_VERTEX(tvp, tvp->comp[C_X], tvp->comp[C_Y], tvp->comp[C_Z], tvp->comp[C_W]);
    }
}

// FUNCTION: CARMA2_HW 0x005480a0
// FUNCTION: CARMA2_SW 0x00543740
// FUNCTION: CARMA2_CHEAT 0x0054dc90
void C2_HOOK_CDECL Vertex_OS_TransformProjectBoundsSurf(br_geometry* self, br_soft_renderer* renderer) {
    int v;
    int i;
    brp_vertex* tvp = rend.temp_vertices;
    fmt_vertex* vp = rend.vertices;

    for (v = 0; v < rend.nvertices; v++, vp++, tvp++) {
        if (rend.vertex_counts[v] == 0) {
            continue;
        }

        TRANSFORM_VERTEX((br_vector4*)(tvp->comp + C_X), &vp->p, &scache.model_to_screen);
        PROJECT_VERTEX(tvp,tvp->comp[C_X], tvp->comp[C_Y], tvp->comp[C_Z], tvp->comp[C_W]);
        UPDATE_BOUNDS(tvp);

        for (i = 0; i < renderer->state.cache.nvertex_fns; i++) {
            renderer->state.cache.vertex_fns[i]((br_renderer*)renderer, &vp->p, &vp->map, &vp->n, scache.colour, tvp->comp);
        }
    }
}

// FUNCTION: CARMA2_HW 0x005482c0
// FUNCTION: CARMA2_SW 0x00543960
// FUNCTION: CARMA2_CHEAT 0x0054deb0
void C2_HOOK_CDECL Vertex_OS_TransformProjectSurf(br_geometry* self, br_soft_renderer* renderer) {
    int v;
    int i;
    brp_vertex* tvp = rend.temp_vertices;
    fmt_vertex* vp = rend.vertices;

    for (v = 0; v < rend.nvertices; v++, vp++, tvp++) {
        if (rend.vertex_counts[v] == 0) {
            continue;
        }

        TRANSFORM_VERTEX((br_vector4*)(tvp->comp + C_X), &vp->p, &scache.model_to_screen);
        PROJECT_VERTEX(tvp, tvp->comp[C_X], tvp->comp[C_Y], tvp->comp[C_Z], tvp->comp[C_W]);

        for (i = 0; i < renderer->state.cache.nvertex_fns; i++) {
            renderer->state.cache.vertex_fns[i]((br_renderer*)renderer, &vp->p, &vp->map, &vp->n, scache.colour, tvp->comp);
        }
    }
}

// FUNCTION: CARMA2_HW 0x00548470
// FUNCTION: CARMA2_SW 0x00543b10
// FUNCTION: CARMA2_CHEAT 0x0054e060
void C2_HOOK_CDECL Vertex_OS_TransformProjectBoundsGeom(br_geometry* self, br_soft_renderer* renderer) {
    int v;
    int i;
    brp_vertex* tvp = rend.temp_vertices;
    fmt_vertex* vp = rend.vertices;

    for (v = 0; v < rend.nvertices; v++, vp++, tvp++) {
        if (rend.vertex_counts[v] == 0) {
            continue;
        }

        TRANSFORM_VERTEX((br_vector4*)(tvp->comp + C_X), &vp->p, &scache.model_to_screen);
        PROJECT_VERTEX(tvp, tvp->comp[C_X], tvp->comp[C_Y], tvp->comp[C_Z], tvp->comp[C_W]);
        UPDATE_BOUNDS(tvp);

        for (i = 0; i < renderer->state.cache.nvertex_fns; i++) {
            renderer->state.cache.vertex_fns[i]((br_renderer*)renderer, &vp->p, &vp->map, &vp->n, rend.vertex_colours[v], tvp->comp);
        }
    }
}

// FUNCTION: CARMA2_HW 0x00548690
// FUNCTION: CARMA2_SW 0x00543d30
// FUNCTION: CARMA2_CHEAT 0x0054e280
void C2_HOOK_CDECL Vertex_OS_TransformProjectGeom(br_geometry* self, br_soft_renderer* renderer) {
    int v;
    int i;
    brp_vertex* tvp = rend.temp_vertices;
    fmt_vertex* vp = rend.vertices;

    for (v = 0; v < rend.nvertices; v++, vp++, tvp++) {
        if (rend.vertex_counts[v] == 0) {
            continue;
        }

        TRANSFORM_VERTEX((br_vector4*)(tvp->comp + C_X), &vp->p, &scache.model_to_screen);
        PROJECT_VERTEX(tvp, tvp->comp[C_X], tvp->comp[C_Y], tvp->comp[C_Z], tvp->comp[C_W]);

        for (i = 0; i < renderer->state.cache.nvertex_fns; i++) {
            renderer->state.cache.vertex_fns[i]((br_renderer*)renderer, &vp->p, &vp->map, &vp->n, rend.vertex_colours[v], tvp->comp);
        }
    }
}

// FUNCTION: CARMA2_HW 0x00548850
// FUNCTION: CARMA2_SW 0x00543ef0
// FUNCTION: CARMA2_CHEAT 0x0054e440
void C2_HOOK_CDECL Vertex_SurfaceComponentsSurf(br_geometry* self, br_soft_renderer* renderer) {
    int v;
    int i;
    brp_vertex* tvp = rend.temp_vertices;
    fmt_vertex* vp = rend.vertices;

    for (v = 0; v < rend.nvertices; v++, vp++, tvp++) {
        if (rend.vertex_counts[v] == 0) {
            continue;
        }

        for (i = 0; i < renderer->state.cache.nvertex_fns; i++) {
            renderer->state.cache.vertex_fns[i]((br_renderer*)renderer, &vp->p, &vp->map, &vp->n, scache.colour, tvp->comp);
        }
    }
}

// FUNCTION: CARMA2_HW 0x005488f0
// FUNCTION: CARMA2_SW 0x00543f90
// FUNCTION: CARMA2_CHEAT 0x0054e4e0
void C2_HOOK_CDECL Vertex_SurfaceComponentsTwoSidedSurf(br_geometry* self, br_soft_renderer* renderer) {
    int v;
    int i;
    brp_vertex* tvp = rend.temp_vertices;
    fmt_vertex* vp = rend.vertices;
    br_vector3 rev_normal;

    for (v = 0; v < rend.nvertices; v++, vp++, tvp++) {
        if (rend.vertex_counts[v] == 0) {
            continue;
        }

        C2_HOOK_BUG_ON(TVDIR_FRONT != 0x80000000);

        if (tvp->flags & TVDIR_FRONT) {
            for (i = 0; i < renderer->state.cache.nvertex_fns; i++) {
                renderer->state.cache.vertex_fns[i]((br_renderer*)renderer, &vp->p, &vp->map, &vp->n, scache.colour, tvp->comp);
            }
        } else {
            BrVector3Negate(&rev_normal, &vp->n);

            for (i = 0; i < renderer->state.cache.nvertex_fns; i++) {
                renderer->state.cache.vertex_fns[i]((br_renderer*)renderer, &vp->p, &vp->map, &rev_normal, scache.colour, tvp->comp);
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x00548a00
// FUNCTION: CARMA2_SW 0x005440a0
// FUNCTION: CARMA2_CHEAT 0x0054e5f0
void C2_HOOK_CDECL Vertex_SurfaceComponentsGeom(br_geometry* self, br_soft_renderer* renderer) {
    brp_vertex* tvp = rend.temp_vertices;
    fmt_vertex* vp = rend.vertices;
    int v;
    int i;

    for (v = 0; v < rend.nvertices; v++, vp++, tvp++) {
        if (rend.vertex_counts[v] == 0) {
            continue;
        }

        for (i = 0; i < renderer->state.cache.nvertex_fns; i++) {
            renderer->state.cache.vertex_fns[i]((br_renderer*)renderer, &vp->p, &vp->map, &vp->n, rend.vertex_colours[v], tvp->comp);
        }
    }
}

// FUNCTION: CARMA2_HW 0x00548aa0
// FUNCTION: CARMA2_SW 0x00544140
// FUNCTION: CARMA2_CHEAT 0x0054e690
void C2_HOOK_CDECL Vertex_SurfaceComponentsTwoSidedGeom(br_geometry* self, br_soft_renderer* renderer) {
    brp_vertex* tvp = rend.temp_vertices;
    fmt_vertex* vp = rend.vertices;
    int v;
    int i;
    br_vector3 rev_normal;

    for (v = 0; v < rend.nvertices; v++, vp++, tvp++) {
        if (rend.vertex_counts[v] == 0) {
            continue;
        }

        if (tvp->flags & TVDIR_FRONT) {
            for (i = 0; i < renderer->state.cache.nvertex_fns; i++) {
                renderer->state.cache.vertex_fns[i]((br_renderer*)renderer, &vp->p, &vp->map, &vp->n, rend.vertex_colours[v], tvp->comp);
            }
        } else {
            BrVector3Negate(&rev_normal, &vp->n);

            for (i= 0; i < renderer->state.cache.nvertex_fns; i++) {
                renderer->state.cache.vertex_fns[i]((br_renderer*)renderer, &vp->p, &vp->map, &rev_normal, rend.vertex_colours[v], tvp->comp);
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x00548bd0
// FUNCTION: CARMA2_SW 0x00544270
// FUNCTION: CARMA2_CHEAT 0x0054e7c0
void C2_HOOK_CDECL Vertex_ForceFront(br_geometry* self, br_soft_renderer* renderer) {
    brp_vertex* tvp;
    int v;

    tvp = rend.temp_vertices;
    for (v = 0; v < rend.nvertices; v++, tvp++) {
        if (rend.vertex_counts[v] == 0) {
            continue;
        }

        tvp->comp[C_SZ] = 0.f;
        tvp->comp[C_Z] = tvp->comp[C_W] - BR_SCALAR_EPSILON;
    }
}

// FUNCTION: CARMA2_HW 0x005476a0
// FUNCTION: CARMA2_SW 0x00542d40
// FUNCTION: CARMA2_CHEAT 0x0054d290
void C2_HOOK_CDECL ScratchFree(br_geometry* self, br_soft_renderer* renderer) {

    BrScratchFree(rend.scratch);
    rend.scratch = NULL;
}

// FUNCTION: CARMA2_HW 0x005476c0
// FUNCTION: CARMA2_SW 0x00542d60
// FUNCTION: CARMA2_CHEAT 0x0054d2b0
void C2_HOOK_CDECL Vertex_ClearFlags(br_geometry* self, br_soft_renderer* renderer) {
    int v;

    for (v = 0; v < rend.nvertices; v++) {
        rend.temp_vertices[v].flags = OUTCODES_NOT;
    }
}

// FUNCTION: CARMA2_HW 0x005476f0
// FUNCTION: CARMA2_SW 0x00542d90
// FUNCTION: CARMA2_CHEAT 0x0054d2e0
void C2_HOOK_STDCALL VertexGeometryFns(br_soft_renderer* renderer, geometry_fn* prim_outcode) {

    C2_HOOK_BUG_ON(ENBL_BOUNDS != 0x10);
    if (renderer->state.enable.flags & ENBL_BOUNDS) {
        GeometryFunctionAdd(renderer, (geometry_fn*)Vertex_TransformProjectOutcodeBounds);
    } else {
        GeometryFunctionAdd(renderer, (geometry_fn*)Vertex_TransformProjectOutcode);
    }

    if (prim_outcode != NULL) {
        GeometryFunctionAdd(renderer, prim_outcode);
    }

    if (renderer->state.cache.nvertex_fns != 0) {
        if (renderer->state.cull.type == BRT_TWO_SIDED) {
            if (renderer->state.surface.colour_source == BRT_GEOMETRY) {
                GeometryFunctionAdd(renderer, (geometry_fn*)Vertex_SurfaceComponentsTwoSidedGeom);
            } else {
                GeometryFunctionAdd(renderer, (geometry_fn*)Vertex_SurfaceComponentsTwoSidedSurf);
            }
        } else {
            if (renderer->state.surface.colour_source == BRT_GEOMETRY) {
                GeometryFunctionAdd(renderer, (geometry_fn*)Vertex_SurfaceComponentsGeom);
            } else {
                GeometryFunctionAdd(renderer, (geometry_fn*)Vertex_SurfaceComponentsSurf);
            }
        }
    }

    if (renderer->state.cache.nvertex_fns != 0) {
        if (renderer->state.cull.type == BRT_TWO_SIDED) {
            if (renderer->state.enable.flags & ENBL_BOUNDS) {
                GeometryFunctionOnScreenAdd(renderer, (geometry_fn*)Vertex_OS_TransformProjectBounds);
            } else {
                GeometryFunctionOnScreenAdd(renderer, (geometry_fn*)Vertex_OS_TransformProject);
            }

            if (renderer->state.surface.colour_source == BRT_GEOMETRY) {
                GeometryFunctionOnScreenAdd(renderer, (geometry_fn*)Vertex_SurfaceComponentsTwoSidedGeom);
            } else {
                GeometryFunctionOnScreenAdd(renderer, (geometry_fn*)Vertex_SurfaceComponentsTwoSidedSurf);
            }
        } else {
            if (renderer->state.enable.flags & ENBL_BOUNDS) {
                if (renderer->state.surface.colour_source == BRT_GEOMETRY) {
                    GeometryFunctionOnScreenAdd(renderer, (geometry_fn*)Vertex_OS_TransformProjectBoundsGeom);
                } else {
                    GeometryFunctionOnScreenAdd(renderer, (geometry_fn*)Vertex_OS_TransformProjectBoundsSurf);
                }
            } else {
                if (renderer->state.surface.colour_source == BRT_GEOMETRY) {
                    GeometryFunctionOnScreenAdd(renderer, (geometry_fn*)Vertex_OS_TransformProjectGeom);
                } else {
                    GeometryFunctionOnScreenAdd(renderer, (geometry_fn*)Vertex_OS_TransformProjectSurf);
                }
            }
        }
    } else {
        if (renderer->state.enable.flags & ENBL_BOUNDS) {
            GeometryFunctionOnScreenAdd(renderer, (geometry_fn*)Vertex_OS_TransformProjectBounds);
        } else {
            GeometryFunctionOnScreenAdd(renderer, (geometry_fn*)Vertex_OS_TransformProject);
        }
    }

    if (renderer->state.surface.force_front) {
        GeometryFunctionBothAdd(renderer, (geometry_fn*)Vertex_ForceFront);
    }
}
