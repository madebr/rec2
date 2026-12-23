/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "faceops.h"

#include "clip.h"
#include "setup.h"
#include "subdiv.h"

#include "c2_string.h"

// FUNCTION: CARMA2_HW 0x00545120
// FUNCTION: CARMA2_SW 0x005407c0
// FUNCTION: CARMA2_CHEAT 0x0054ad10
void C2_HOOK_CDECL OpTriangleClip(brp_block* block, brp_vertex* v0, brp_vertex* v1, brp_vertex* v2, br_uint_16* fp_vertices, br_uint_16* fp_edges) {
    brp_vertex clip_in[3];
    int nclipped;
    brp_vertex* clipped;

    C2_HOOK_BUG_ON(sizeof(brp_vertex) != 0x40);

    memcpy(&clip_in[0], v0, sizeof(brp_vertex));
    memcpy(&clip_in[1], v1, sizeof(brp_vertex));//
    memcpy(&clip_in[2], v2, sizeof(brp_vertex));

    clipped = FaceClip(rend.renderer, clip_in, rend.renderer->state.cache.clip_slots, *fp_edges, 3, &nclipped);
    if (clipped != NULL) {
        ClippedRenderTriangles(rend.renderer, block->chain, clipped, nclipped, fp_vertices, fp_edges);
    }
}

// FUNCTION: CARMA2_HW 0x005451c0
// FUNCTION: CARMA2_SW 0x00540860
// FUNCTION: CARMA2_CHEAT 0x0054adb0
void C2_HOOK_CDECL OpTriangleClipConstantSurf(brp_block* block, brp_vertex* v0, brp_vertex* v1, brp_vertex* v2, v11face* face, temp_face_soft* tfp) {
    brp_vertex clip_in[3];
    int nclipped,i;
    brp_vertex* clipped;
    fmt_vertex* vp;
    br_colour colour = scache.colour;
    br_vector3 rev_normal;

    clip_in[0] = *v0;
    clip_in[1] = *v1;
    clip_in[2] = *v2;

    clipped = FaceClip(rend.renderer, clip_in, rend.renderer->state.cache.clip_slots, tfp->codes, 3, &nclipped);
    if (clipped != NULL) {
        vp = &rend.vertices[face->vertices[0]];

        if (rend.renderer->state.surface.colour_source == BRT_GEOMETRY) {
            colour = rend.face_colours[face - rend.faces];
        }
        if (tfp->flag & TFF_REVERSED) {
            BrVector3Negate(&rev_normal, &face->eqn);

            for (i = 0; i < rend.renderer->state.cache.nconstant_fns; i++) {
                rend.renderer->state.cache.constant_fns[i]((br_renderer*)rend.renderer, &vp->p, &vp->map, &rev_normal, colour, clipped->comp);
            }

        } else {
            for (i = 0; i < rend.renderer->state.cache.nconstant_fns; i++) {
                rend.renderer->state.cache.constant_fns[i]((br_renderer*)rend.renderer, &vp->p, &vp->map, (br_vector3*)&face->eqn, colour, clipped->comp);
            }
        }

        /* FIXME: are last argument types correct? */
        ClippedRenderTriangles(rend.renderer, block->chain, clipped, nclipped, face->vertices, &tfp->codes);
    }
}

// FUNCTION: CARMA2_HW 0x00545370
// FUNCTION: CARMA2_SW 0x00540a10
// FUNCTION: CARMA2_CHEAT 0x0054af60
void C2_HOOK_CDECL OpTriangleConstantSurf(brp_block* block, brp_vertex* v0, brp_vertex* v1, brp_vertex* v2, v11face* face, br_uint_16* fp_vertices) {
    br_colour colour;
    fmt_vertex* vp;
    int i;

    colour = scache.colour;
    vp = &rend.vertices[face->vertices[0]];

    if (rend.renderer->state.surface.colour_source == BRT_GEOMETRY) {
        colour = rend.face_colours[face - rend.faces];
    }

    for (i = 0; i < rend.renderer->state.cache.nconstant_fns; i++) {
        rend.renderer->state.cache.constant_fns[i]((br_renderer*)rend.renderer, &vp->p, &vp->map, (br_vector3*)&face->eqn, colour, v0->comp);
    }

    /* FIXME: what is type of last argument? */
    block->chain->render(block->chain, v0, v1, v2, face, fp_vertices);
}

// FUNCTION: CARMA2_HW 0x00545430
// FUNCTION: CARMA2_SW 0x00540ad0
// FUNCTION: CARMA2_CHEAT 0x0054b020
void C2_HOOK_CDECL OpTriangleTwoSidedConstantSurf(brp_block* block, brp_vertex* v0, brp_vertex* v1, brp_vertex* v2, v11face* face, temp_face_soft* tfp) {
    fmt_vertex* vp;
    br_colour colour;
    br_vector3 rev_normal;
    int i;

    vp = &rend.vertices[face->vertices[0]];
    colour = scache.colour;

    if (rend.renderer->state.surface.colour_source == BRT_GEOMETRY) {
        colour = rend.face_colours[face - rend.faces];
    }
    if (tfp->flag & TFF_REVERSED) {
        BrVector3Negate(&rev_normal, &face->eqn);

        for (i = 0; i < rend.renderer->state.cache.nconstant_fns; i++) {
            rend.renderer->state.cache.constant_fns[i]((br_renderer*)rend.renderer, &vp->p, &vp->map, &rev_normal, colour, v0->comp);
        }

    } else {
        for (i = 0; i < rend.renderer->state.cache.nconstant_fns; i++) {
            rend.renderer->state.cache.constant_fns[i]((br_renderer*)rend.renderer, &vp->p, &vp->map, (br_vector3*)&face->eqn, colour, v0->comp);
        }
    }
    block->chain->render(block->chain, v0, v1, v2, face, tfp);
}

// FUNCTION: CARMA2_HW 0x00545560
// FUNCTION: CARMA2_SW 0x00540c00
// FUNCTION: CARMA2_CHEAT 0x0054b150
void C2_HOOK_CDECL OpTriangleMappingWrapFix(brp_block* block, brp_vertex* v0, brp_vertex* v1, brp_vertex* v2, undefined4* param_5, undefined4* param_6) {
    br_scalar scale;
    br_scalar half;
    br_scalar d0, d1, d2;
    brp_vertex fixed[3];

    scale = (br_scalar)fabs(rend.renderer->state.cache.comp_scales[C_U]);
    half = BR_CONST_DIV(scale, 2);
    d0 = v1->comp[C_U] - v0->comp[C_U];
    d1 = v2->comp[C_U] - v1->comp[C_U];
    d2 = v0->comp[C_U] - v2->comp[C_U];

    if (d0 > half || d0 < -half || d1 > half || d1 < -half || d2 > half || d2 < -half) {
        if (d0 > half || d2 <-half) {
            fixed[0] = *v0;
            fixed[0].comp[C_U] += scale;
            v0 = &fixed[0];
        }
        if (d0 < -half || d1 > half) {
            fixed[1] = *v1;
            fixed[1].comp[C_U] += scale;
            v1 = &fixed[1];
        }
        if (d1 < -half || d2 > half) {
            fixed[2] = *v2;
            fixed[2].comp[C_U] += scale;
            v2 = &fixed[2];
        }
    }

    /* FIXME: what are the last arguments? */
    block->chain->render(block->chain, v0, v1, v2, param_5, param_6);
}

// FUNCTION: CARMA2_HW 0x00545720
// FUNCTION: CARMA2_SW 0x00540dc0
// FUNCTION: CARMA2_CHEAT 0x0054b310
void C2_HOOK_CDECL OpTriangleRelightTwoSided(brp_block* block, brp_vertex* v0, brp_vertex* v1, brp_vertex* v2, br_uint_16* fp_vertices, temp_face_soft* tfp) {
    int i, v;
    brp_vertex tv[3];
    br_vector3 rev_normal;
    br_colour colour;

    colour = scache.colour;
    if (tfp->flag & TFF_REVERSED) {
        tv[0] = *v0;
        tv[1] = *v1;
        tv[2] = *v2;

        for (v = 0; v < 3; v++) {

            if ((tv[v].flags & (TVDIR_FRONT | TVDIR_BACK)) == (TVDIR_FRONT | TVDIR_BACK)) {
                fmt_vertex* vp = &rend.vertices[fp_vertices[v]];

                if (rend.renderer->state.surface.colour_source == BRT_GEOMETRY) {
                    colour = rend.vertex_colours[vp - rend.vertices];
                }
                BrVector3Negate(&rev_normal, &vp->n);

                for (i = 0; i < rend.renderer->state.cache.nvertex_fns; i++) {
                    rend.renderer->state.cache.vertex_fns[i]((br_renderer*)rend.renderer, &vp->p, &vp->map, &rev_normal, colour, tv[v].comp);
                }
            }
        }
        block->chain->render(block->chain, &tv[0], &tv[1], &tv[2], fp_vertices, tfp);
    } else {
        block->chain->render(block->chain, v0, v1, v2, fp_vertices, tfp);
    }
}

// FUNCTION: CARMA2_HW 0x005458e0
// FUNCTION: CARMA2_SW 0x00540f80
// FUNCTION: CARMA2_CHEAT 0x0054b4d0
void C2_HOOK_CDECL OpTriangleToLines(brp_block* block, brp_vertex* v0, brp_vertex* v1, brp_vertex* v2, v11face* fp) {

    if (!rend.edge_flags[fp->edges[0]]) {
        block->chain->render(block->chain, v0, v1);
        rend.edge_flags[fp->edges[0]] = 1;
    }

    if (!rend.edge_flags[fp->edges[1]]) {
        block->chain->render(block->chain, v1, v2);
        rend.edge_flags[fp->edges[1]] = 1;
    }

    if (!rend.edge_flags[fp->edges[2]]) {
        block->chain->render(block->chain, v2, v0);
        rend.edge_flags[fp->edges[2]] = 1;
    }
}

// FUNCTION: CARMA2_HW 0x00545990
// FUNCTION: CARMA2_SW 0x00541030
// FUNCTION: CARMA2_CHEAT 0x0054b580
void C2_HOOK_CDECL OpTriangleReplicateConstant(brp_block* block, brp_vertex* v0, brp_vertex* v1, brp_vertex* v2, br_uint_16* fp_vertices, br_uint_16* fp_edges) {
    br_uint_32 m;
    int c;

    m = rend.block->constant_mask;

    for (c = 0; m != 0; c++, m >>= 1) {
        if (m & 1) {
            v1->comp[c] = v2->comp[c] = v0->comp[c];
        }
    }

    block->chain->render(block->chain, v0, v1, v2, fp_vertices, fp_edges);
}

// FUNCTION: CARMA2_HW 0x005459f0
// FUNCTION: CARMA2_SW 0x00541090
// FUNCTION: CARMA2_CHEAT 0x0054b5e0
void C2_HOOK_CDECL OpTriangleReplicateConstantI(brp_block* block, brp_vertex* v0, brp_vertex* v1, brp_vertex* v2, br_uint_16* fp_vertices, br_uint_16* fp_edges) {

    v1->comp[C_I] = v2->comp[C_I] = v0->comp[C_I];

    block->chain->render(block->chain, v0, v1, v2, fp_vertices, fp_edges);
}

// FUNCTION: CARMA2_HW 0x00545a30
// FUNCTION: CARMA2_SW 0x005410d0
// FUNCTION: CARMA2_CHEAT 0x0054b620
void C2_HOOK_CDECL OpTriangleReplicateConstantRGB(brp_block* block, brp_vertex* v0, brp_vertex* v1, brp_vertex* v2, br_uint_16* fp_vertices, br_uint_16* fp_edges) {
    v1->comp[C_R] = v2->comp[C_R] = v0->comp[C_R];
    v1->comp[C_G] = v2->comp[C_G] = v0->comp[C_G];
    v1->comp[C_B] = v2->comp[C_B] = v0->comp[C_B];

    block->chain->render(block->chain, v0, v1, v2, fp_vertices, fp_edges);
}

// FUNCTION: CARMA2_HW 0x00545a80
// FUNCTION: CARMA2_SW 0x00541120
// FUNCTION: CARMA2_CHEAT 0x0054b670
void C2_HOOK_CDECL OpTriangleToPoints(brp_block* block, brp_vertex* v0, brp_vertex* v1, brp_vertex* v2, br_uint_16* fp_vertices) {

    if (!rend.vertex_flags[fp_vertices[0]] && !(v0->flags & OUTCODES_ALL)) {
        block->chain->render(block->chain, v0);
        rend.vertex_flags[fp_vertices[0]] = 1;
    }

    if (!rend.vertex_flags[fp_vertices[1]] && !(v1->flags & OUTCODES_ALL)) {
        block->chain->render(block->chain, v1);
        rend.vertex_flags[fp_vertices[1]] = 1;
    }

    if (!rend.vertex_flags[fp_vertices[2]] && !(v2->flags & OUTCODES_ALL)) {
        block->chain->render(block->chain, v2);
        rend.vertex_flags[fp_vertices[2]] = 1;
    }
}

// FUNCTION: CARMA2_HW 0x00545b40
// FUNCTION: CARMA2_SW 0x005411e0
// FUNCTION: CARMA2_CHEAT 0x0054b730
void C2_HOOK_CDECL OpTriangleToPoints_OS(brp_block* block, brp_vertex* v0, brp_vertex* v1, brp_vertex* v2, br_uint_16* fp_vertices) {

    if (!rend.vertex_flags[fp_vertices[0]]) {
        block->chain->render(block->chain, v0);
        rend.vertex_flags[fp_vertices[0]] = 1;
    }

    if (!rend.vertex_flags[fp_vertices[1]]) {
        block->chain->render(block->chain, v1);
        rend.vertex_flags[fp_vertices[1]] = 1;
    }

    if (!rend.vertex_flags[fp_vertices[2]]) {
        block->chain->render(block->chain, v2);
        rend.vertex_flags[fp_vertices[2]] = 1;
    }
}

// FUNCTION: CARMA2_HW 0x00545be0
// FUNCTION: CARMA2_SW 0x00541280
// FUNCTION: CARMA2_CHEAT 0x0054b7d0
void C2_HOOK_CDECL OpLineClip(brp_block* block, brp_vertex* v0, brp_vertex* v1) {
    brp_vertex clipped[2];

    if (ClipLine(rend.renderer, clipped, v0, v1, rend.renderer->state.cache.clip_slots, v0->flags | v1->flags)) {
        ClippedRenderLine(rend.renderer, block->chain, clipped);
    }
}

// FUNCTION: CARMA2_HW 0x00545c40
// FUNCTION: CARMA2_SW 0x005412e0
// FUNCTION: CARMA2_CHEAT 0x0054b830
void C2_HOOK_STDCALL SubdivideSetThreshold(br_int_32 subdivide_tolerance) {

    rend.subdivide_threshold = (br_scalar)(1.0 / (-0.002f * (float)subdivide_tolerance - -1.25f));
}

inline void C2_HOOK_STDCALL triangleSubdivideCheck(int depth, brp_block* block, brp_vertex* v0, brp_vertex* v1, brp_vertex* v2, br_uint_16* fp_vertices, br_uint_16* fp_edges) {
    brp_vertex mid0, mid1, mid2;

    if (depth > 0 && subdivideCheck(v0, v1, v2)) {

        averageVertices(rend.renderer, &mid1, &mid2, &mid0, v0, v1, v2);
        triangleSubdivide(depth - 1, block, &mid0, &mid1, &mid2, fp_vertices, fp_edges);
        triangleSubdivide(depth - 1, block, v0,    &mid0, &mid2, fp_vertices, fp_edges);
        triangleSubdivide(depth - 1, block, v1,    &mid1, &mid0, fp_vertices, fp_edges);
        triangleSubdivide(depth - 1, block, v2,    &mid2, &mid1, fp_vertices, fp_edges);
    } else {
        block->chain->render(block->chain, v0, v1, v2, fp_vertices, fp_edges);
    }
}

// FUNCTION: CARMA2_HW 0x00545de0
// FUNCTION: CARMA2_SW 0x00541480
// FUNCTION: CARMA2_CHEAT 0x0054b9d0
void C2_HOOK_STDCALL triangleSubdivide(int depth, brp_block* block, brp_vertex* v0, brp_vertex* v1, brp_vertex* v2, br_uint_16* fp_vertices, br_uint_16* fp_edges) {
    br_uint_32 combined_codes;

    combined_codes = v0->flags | v1->flags | v2->flags;

    if ((combined_codes & OUTCODES_NOT) != OUTCODES_NOT) {
        return;
    }

    if (combined_codes & OUTCODES_ALL) {
        triangleSubdivideCheck(depth, block, v0,v1,v2, fp_vertices, fp_edges);
    } else{
        triangleSubdivideOnScreen(depth, block, v0, v1, v2, fp_vertices, fp_edges);
    }
}

// FUNCTION: CARMA2_HW 0x00545f70
// FUNCTION: CARMA2_SW 0x00541610
// FUNCTION: CARMA2_CHEAT 0x0054bb60
void C2_HOOK_STDCALL triangleSubdivideOnScreen(int depth, brp_block* block, brp_vertex* v0, brp_vertex* v1, brp_vertex* v2, br_uint_16* fp_vertices, br_uint_16* fp_edges) {
    brp_vertex mid0, mid1, mid2;

    if (depth > 0 && subdivideCheck(v0, v1, v2)) {

        averageVerticesOnScreen(rend.renderer, &mid1, &mid2, &mid0, v0, v1, v2);
        triangleSubdivideOnScreen(depth - 1, block, &mid0, &mid1, &mid2, fp_vertices, fp_edges);
        triangleSubdivideOnScreen(depth - 1, block, v0,    &mid0, &mid2, fp_vertices, fp_edges);
        triangleSubdivideOnScreen(depth - 1, block, v1,    &mid1, &mid0, fp_vertices, fp_edges);
        triangleSubdivideOnScreen(depth - 1, block, v2,    &mid2, &mid1, fp_vertices, fp_edges);
    } else {
        block->chain->render(block->chain, v0, v1, v2, fp_vertices, fp_edges);
    }
}

// FUNCTION: CARMA2_HW 0x00545c60
// FUNCTION: CARMA2_SW 0x00541300
// FUNCTION: CARMA2_CHEAT 0x0054b850
void C2_HOOK_CDECL OpTriangleSubdivide(brp_block* block, brp_vertex* v0, brp_vertex* v1, brp_vertex* v2, br_uint_16* fp_vertices, br_uint_16* fp_edges) {

    triangleSubdivide(6, block, v0, v1, v2, fp_vertices, fp_edges);
}

// FUNCTION: CARMA2_HW 0x005460b0
// FUNCTION: CARMA2_SW 0x00541750
// FUNCTION: CARMA2_CHEAT 0x0054bca0
void C2_HOOK_CDECL OpTriangleSubdivideOnScreen(brp_block* block, brp_vertex* v0, brp_vertex* v1, brp_vertex* v2, br_uint_16* fp_vertices, br_uint_16* fp_edges) {

    triangleSubdivideOnScreen(6, block, v0, v1, v2, fp_vertices, fp_edges);
}
