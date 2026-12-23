/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "clip.h"

#include "rend.h"
#include "setup.h"

inline int ClipFaceToPlane(brp_vertex* vp, brp_vertex* verts_out, int num_in, br_vector4* plane, int cmask) {
    brp_vertex* wp = verts_out;
    int num_out = 0;

    brp_vertex *up;
    br_scalar t, tu, tv;
    int m;
    br_scalar* usp;
    br_scalar* vsp;
    br_scalar* wsp;

    up = vp + num_in - 1;

    tu = -(BR_MUL(up->comp[C_X], plane->v[0])
        + (BR_MAC2(up->comp[C_Y], plane->v[1], up->comp[C_Z], plane->v[2])
        + BR_MUL(up->comp[C_W], plane->v[3])));

    for ( ; num_in-- ; up = vp, tu = tv, vp++) {
        tv = -BR_MAC4(
            vp->comp[C_X], plane->v[0],
            vp->comp[C_Y], plane->v[1],
            vp->comp[C_Z], plane->v[2],
            vp->comp[C_W], plane->v[3]);
        if (tv <= 0.f) {
            if (tu <= 0.f) {
                *wp++ = *vp;
                num_out++;
                continue;
            }
            if (tv < 0.f) {
                t = tv / (tv - tu);

                usp = up->comp;
                vsp = vp->comp;
                wsp = wp->comp;

                for (m = cmask ; m != 0 ; m >>= 1, usp++, vsp++, wsp++) {
                    if (m & 1) {
                        *wsp = *vsp + t * (*usp - *vsp);
                    }
                }

                wp->flags = TV_CLIPPED;
                wp++;
                num_out++;
            }
            *wp++ = *vp;
            num_out++;
        } else {
            if (tu >= 0.f) {
                continue;
            }
            t = tu / (tu-tv);
            usp = up->comp;
            vsp = vp->comp;
            wsp = wp->comp;
            for (m = cmask ; m != 0 ; m >>=1, usp++, vsp++, wsp++) {
                if (m & 1) {
                    *wsp = *usp + t * (*vsp - *usp);
                }
            }

            wp->flags = TV_CLIPPED;
            wp++;
            num_out++;
        }
    }

    return num_out;
}

// FUNCTION: CARMA2_HW 0x0054bb70
// FUNCTION: CARMA2_SW 0x00547210
// FUNCTION: CARMA2_CHEAT 0x00551760
int C2_HOOK_STDCALL ClipFaceToPlus1(brp_vertex* vp, brp_vertex* verts_out, int num_in, int axis, int cmask) {
    brp_vertex* wp = verts_out;
    int num_out = 0;
    brp_vertex* up;
    br_scalar t, tu, tv;
    int m;
    br_scalar* usp;
    br_scalar* vsp;
    br_scalar* wsp;

    up = &vp[num_in - 1];
    tu = up->comp[axis] - up->comp[C_W];

    for ( ; num_in-- != 0 ; up = vp, tu = tv, vp++) {

        tv = vp->comp[axis] - vp->comp[C_W];

        if (tv <= 0.f) {
            if (tu <= 0.f) {
                *wp++ = *vp;
                num_out++;
                continue;
            }

            if (tv < 0.f) {
                t = tv /(tv - tu);
                usp = up->comp;
                vsp = vp->comp;
                wsp = wp->comp;
                for (m = cmask ; m != 0; m >>= 1, usp++, vsp++, wsp++) {
                    if (m & 1) {
                        *wsp = *vsp + t * (*usp - *vsp);
                    }
                }

                wp->comp[axis] = wp->comp[C_W];
                wp->flags = TV_CLIPPED;
                wp++;
                num_out++;
            }
            *wp++ = *vp;
            num_out++;

        } else {
            if (tu >= 0.f) {
                continue;
            }

            t = tu / (tu - tv);

            usp = up->comp;
            vsp = vp->comp;
            wsp = wp->comp;

            for (m = cmask ; m != 0 ; m >>= 1, usp++, vsp++, wsp++) {
                if (m & 1) {
                    *wsp = *usp + t * (*vsp - *usp);
                }
            }

            wp->comp[axis] = wp->comp[C_W];
            wp->flags = TV_CLIPPED;
            wp++;
            num_out++;
        }
    }

    return num_out;
}

// FUNCTION: CARMA2_HW 0x0054bd00
// FUNCTION: CARMA2_SW 0x005473a0
// FUNCTION: CARMA2_CHEAT 0x005518f0
int C2_HOOK_STDCALL ClipFaceToMinus1(brp_vertex* vp, brp_vertex* verts_out, int num_in, int axis, int cmask) {
    brp_vertex* wp = verts_out;
    int num_out = 0;
    brp_vertex* up;
    br_scalar t, tu, tv;
    int m;
    br_scalar *usp;
    br_scalar* vsp;
    br_scalar* wsp;

    up = &vp[num_in - 1];
    tu = -up->comp[axis] - up->comp[C_W];

    for ( ; num_in-- != 0 ; up = vp, tu = tv, vp++) {

        tv = - vp->comp[axis] - vp->comp[C_W];

        if (tv <= 0.f) {
            if (tu <= 0.f) {
                *wp++ = *vp;
                num_out++;
                continue;
            }
            if (tv < 0.f) {
                t = tv /(tv-tu);
                usp = up->comp;
                vsp = vp->comp;
                wsp = wp->comp;

                for (m = cmask ; m != 0; m >>= 1, usp++, vsp++, wsp++) {
                    if (m & 1) {
                        *wsp = *vsp + t * (*usp - *vsp);
                    }
                }

                wp->comp[axis] = -wp->comp[C_W] + 2 * BR_SCALAR_EPSILON;
                wp->flags = TV_CLIPPED;
                wp++;
                num_out++;
            }
            *wp++ = *vp;
            num_out++;
        } else {
            if (tu >= 0.f) {
                continue;
            }
            t = tu /(tu-tv);
            usp = up->comp;
            vsp = vp->comp;
            wsp = wp->comp;
            for (m = cmask ; m != 0; m >>= 1, usp++, vsp++, wsp++) {
                if (m & 1) {
                    *wsp = *usp + t * (*vsp - *usp);
                }
            }

            wp->comp[axis] = -wp->comp[C_W] + 2 * BR_SCALAR_EPSILON;
            wp->flags = TV_CLIPPED;
            wp++;
            num_out++;
        }
    }

    return num_out;
}

#define CLIP_TOGGLE do {                \
        toggle = !toggle;               \
        if (toggle) {                   \
            cp_in = clip_poly_2;   \
            cp_out = clip_poly_1;  \
        } else {                        \
            cp_in = clip_poly_1;   \
            cp_out = clip_poly_2;  \
        }                               \
    } while (0)

// FUNCTION: CARMA2_HW 0x0054b730
// FUNCTION: CARMA2_SW 0x00546dd0
// FUNCTION: CARMA2_CHEAT 0x00551320
brp_vertex* C2_HOOK_STDCALL FaceClip(br_soft_renderer* self, brp_vertex* clip_in, br_uint_32 mask, br_uint_32 codes, int n, int* n_out) {
    // GLOBAL: CARMA2_HW 0x006b0a60
    // GLOBAL: CARMA2_SW 0x006aa1e8
    // GLOBAL: CARMA2_CHEAT 0x006b80f0
    static  brp_vertex clip_poly_1[16];
    // GLOBAL: CARMA2_HW 0x006b0e60
    // GLOBAL: CARMA2_SW 0x006aa5e8
    // GLOBAL: CARMA2_CHEAT 0x006b84f0
    static  brp_vertex clip_poly_2[16];
    brp_vertex* cp_in = clip_in;
    brp_vertex* cp_out = clip_poly_1;
    int c;
    br_boolean toggle = 1;

    if (codes & OUTCODE_HITHER) {
        n = ClipFaceToPlus1(cp_in, cp_out, n, C_Z, mask & ~(1 << C_Z));
        if (n < 3) {
            return NULL;
        }
        CLIP_TOGGLE;
    }

    if (codes & OUTCODE_YON) {
        n = ClipFaceToMinus1(cp_in, cp_out, n, C_Z, mask & ~(1 << C_Z));
        if (n < 3) {
            return NULL;
        }
        CLIP_TOGGLE;
    }

    if (codes & OUTCODE_RIGHT) {
        n = ClipFaceToPlus1(cp_in, cp_out, n, C_X, mask & ~(1 << C_X));
        if (n < 3) {
            return NULL;
        }
        CLIP_TOGGLE;
    }

    if (codes & OUTCODE_LEFT) {
        n = ClipFaceToMinus1(cp_in, cp_out, n, C_X,mask & ~(1 << C_X));
        if (n < 3) {
            return NULL;
        }
        CLIP_TOGGLE;
    }

    if (codes & OUTCODE_TOP) {
        n = ClipFaceToPlus1(cp_in, cp_out, n, C_Y, mask & ~(1 << C_Y));
        if (n < 3) {
            return NULL;
        }
        CLIP_TOGGLE;
    }

    if (codes & OUTCODE_BOTTOM) {
        n = ClipFaceToMinus1(cp_in, cp_out, n, C_Y,mask & ~(1 << C_Y));
        if (n < 3) {
            return NULL;
        }
        CLIP_TOGGLE;
    }

    if (scache.user_clip_active) {
        for (c = 0; c < MAX_STATE_CLIP_PLANES; c++) {

            if (self->state.clip[c].type != BRT_PLANE) {
                continue;
            }

            if (!(codes & (OUTCODE_USER << c))) {
                continue;
            }

            n = ClipFaceToPlane(cp_in, cp_out, n, &self->state.clip[c].plane, mask);
            if (n < 3) {
                return NULL;
            }
            CLIP_TOGGLE;
        }
    }

    *n_out = n;
    return cp_in;
}

// FUNCTION: CARMA2_HW 0x0054bea0
// FUNCTION: CARMA2_SW 0x00547540
// FUNCTION: CARMA2_CHEAT 0x00551a90
void C2_HOOK_STDCALL ClippedRenderTriangles(br_soft_renderer* renderer, brp_block* block, brp_vertex* cp_in, int n, br_uint_16 *fp_vertices, br_uint_16 *fp_edges) {
    int i;
    brp_vertex* tvp;

    for (i = 0; i < n; i++) {
        tvp = &cp_in[i];

        if (tvp->flags & (TV_CLIPPED | OUTCODES_ALL)) {
            PROJECT_VERTEX(tvp, tvp->comp[C_X], tvp->comp[C_Y], tvp->comp[C_Z], tvp->comp[C_W]);
            UPDATE_BOUNDS(tvp);
        }
    }

    for (i = 2; i < n; i++) {
        block->render(block, &cp_in[0], &cp_in[i - 1], &cp_in[i], fp_vertices, fp_edges);
    }
}

// FUNCTION: CARMA2_HW 0x0054bfc0
// FUNCTION: CARMA2_SW 0x00547660
// FUNCTION: CARMA2_CHEAT 0x00551bb0
br_boolean C2_HOOK_STDCALL ClipLineToPlane(brp_vertex* in, brp_vertex* out, br_vector4* plane, int cmask) {
    br_scalar t, tu, tv;
    int m;
    br_scalar* usp;
    br_scalar* vsp;
    br_scalar* wsp;

    tu = -BR_MAC4(
        plane->v[0], in[0].comp[C_X],
        plane->v[1], in[0].comp[C_Y],
        plane->v[2], in[0].comp[C_Z],
        plane->v[3], in[0].comp[C_W]);

    tv = -BR_MAC4(
        plane->v[0], in[1].comp[C_X],
        plane->v[1], in[1].comp[C_Y],
        plane->v[2], in[1].comp[C_Z],
        plane->v[3], in[1].comp[C_W]);

    out[0] = in[0];
    out[1] = in[1];

    if (tu <= 0.f) {
        if (tv <= 0.f) {
            out[1] = in[1];
            return 1;
        }
        t = tu / (tu - tv);
        usp = in[0].comp;
        vsp = in[1].comp;
        wsp = out[1].comp;
        for (m = cmask ; m != 0; m >>= 1, usp++, vsp++, wsp++) {
            if (m & 1) {
                *wsp = *usp + t * (*vsp - *usp);
            }
        }
    } else {
        if (tv > 0.f) {
            return 0;
        }
        t = tv / (tv - tu);
        usp = in[0].comp;
        vsp = in[1].comp;
        wsp = out[0].comp;
        for (m = cmask ; m != 0 ; m >>= 1, usp++, vsp++, wsp++) {
            if (m & 1) {
                *wsp = *vsp + t * (*usp - *vsp);
            }
        }
    }

    return 1;
}

// FUNCTION: CARMA2_HW 0x0054c120
// FUNCTION: CARMA2_SW 0x005477c0
// FUNCTION: CARMA2_CHEAT 0x00551d10
br_boolean C2_HOOK_STDCALL ClipLine(br_soft_renderer* self, brp_vertex* out, brp_vertex* v0, brp_vertex* v1, br_uint_32 mask, br_uint_32 codes) {
    // GLOBAL: CARMA2_HW 0x00670758
    // GLOBAL: CARMA2_SW 0x0066aee8
    // GLOBAL: CARMA2_CHEAT 0x00678008
    static br_vector4 plane_px = { { -1.f,  0.f,  0.f, 1.f } };
    // GLOBAL: CARMA2_HW 0x00670768
    // GLOBAL: CARMA2_SW 0x0066aef8
    // GLOBAL: CARMA2_CHEAT 0x00678018
    static br_vector4 plane_nx = { {  1.f,  0.f,  0.f, 1.f } };
    // GLOBAL: CARMA2_HW 0x00670778
    // GLOBAL: CARMA2_SW 0x0066af08
    // GLOBAL: CARMA2_CHEAT 0x00678028
    static br_vector4 plane_py = { {  0.f, -1.f,  0.f, 1.f } };
    // GLOBAL: CARMA2_HW 0x00670788
    // GLOBAL: CARMA2_SW 0x0066af18
    // GLOBAL: CARMA2_CHEAT 0x00678038
    static br_vector4 plane_ny = { {  0.f,  1.f,  0.f, 1.f } };
    // GLOBAL: CARMA2_HW 0x00670798
    // GLOBAL: CARMA2_SW 0x0066af28
    // GLOBAL: CARMA2_CHEAT 0x00678048
    static br_vector4 plane_pz = { {  0.f,  0.f, -1.f, 1.f } };
    // GLOBAL: CARMA2_HW 0x006707a8
    // GLOBAL: CARMA2_SW 0x0066af38
    // GLOBAL: CARMA2_CHEAT 0x00678058
    static br_vector4 plane_nz = { {  0.f,  0.f,  1.f, 1.f } };

    brp_vertex cv0[2];
    brp_vertex cv1[2];
    brp_vertex* cp_in = cv0;
    brp_vertex* cp_out = cv1;
    brp_vertex* cp_tmp;
    int c;

    cp_in[0] = *v0;
    cp_in[1] = *v1;

    if (codes & OUTCODE_LEFT) {
        if (!ClipLineToPlane(cp_in, cp_out, &plane_nx, mask)) {
            return 0;
        }
        cp_tmp = cp_in; cp_in = cp_out; cp_out = cp_tmp;
    }

    if(codes & OUTCODE_RIGHT) {
        if (!ClipLineToPlane(cp_in, cp_out, &plane_px, mask)) {
            return 0;
        }
        cp_tmp = cp_in; cp_in = cp_out; cp_out = cp_tmp;
    }

    if (codes & OUTCODE_TOP) {
        if (!ClipLineToPlane(cp_in, cp_out, &plane_py, mask)) {
            return 0;
        }
        cp_tmp = cp_in; cp_in = cp_out; cp_out = cp_tmp;
    }

    if (codes & OUTCODE_BOTTOM) {
        if (!ClipLineToPlane(cp_in, cp_out, &plane_ny, mask)) {
            return 0;
        }
        cp_tmp = cp_in; cp_in = cp_out; cp_out = cp_tmp;
    }

    if(codes & OUTCODE_HITHER) {
        if (!ClipLineToPlane(cp_in, cp_out, &plane_pz, mask)) {
            return 0;
        }
        cp_tmp = cp_in; cp_in = cp_out; cp_out = cp_tmp;
    }

    if (codes & OUTCODE_YON) {
        if (!ClipLineToPlane(cp_in, cp_out, &plane_nz, mask)) {
            return 0;
        }
        cp_tmp = cp_in; cp_in = cp_out; cp_out = cp_tmp;
    }
    if (scache.user_clip_active) {
        for (c = 0; c < MAX_STATE_CLIP_PLANES; c++) {
            if (self->state.clip[c].type != BRT_PLANE) {
                continue;
            }
            if (!(codes & (OUTCODE_USER << c))) {
                continue;
            }
            if (!ClipLineToPlane(cp_in, cp_out, &self->state.clip[c].plane, mask)) {
                return 0;
            }
            cp_tmp = cp_in; cp_in = cp_out; cp_out = cp_tmp;
        }
    }
    out[0] = cp_in[0];
    out[1] = cp_in[1];
    return 1;
}

// FUNCTION: CARMA2_HW 0x0054c320
// FUNCTION: CARMA2_SW 0x005479c0
// FUNCTION: CARMA2_CHEAT 0x00551f10
void C2_HOOK_STDCALL ClippedRenderLine(br_soft_renderer* renderer, brp_block* block, brp_vertex* cp_in) {
    int i;
    brp_vertex* tvp;

    for (i = 0, tvp = cp_in; i < 2; i++, tvp++) {
        PROJECT_VERTEX(tvp, tvp->comp[C_X], tvp->comp[C_Y], tvp->comp[C_Z], tvp->comp[C_W]);
        UPDATE_BOUNDS(tvp);
    }

    block->render(block, &cp_in[0], &cp_in[1]);
}
