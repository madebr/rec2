/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "light8.h"

#include "lightmac.h"
#include "setup.h"

// FUNCTION: CARMA2_HW 0x0054a230
// FUNCTION: CARMA2_SW 0x005458d0
// FUNCTION: CARMA2_CHEAT 0x0054fe20
void C2_HOOK_CDECL SurfaceIndexZero(br_soft_renderer* self, br_vector3* p, br_vector2* map, br_vector3* n, br_colour colour, br_scalar* comp) {

    comp[C_I] = self->state.cache.comp_offsets[C_I];
}

// FUNCTION: CARMA2_HW 0x0054a250
// FUNCTION: CARMA2_SW 0x005458f0
// FUNCTION: CARMA2_CHEAT 0x0054fe40
void C2_HOOK_CDECL SurfaceIndexUnlit(br_soft_renderer* self, br_vector3* p, br_vector2* map, br_vector3* n, br_colour colour, br_scalar* comp) {

    comp[C_I] = self->state.cache.comp_scales[C_I] * (((float)BR_ALPHA(colour)) / 256.f) + self->state.cache.comp_offsets[C_I];
}

// FUNCTION: CARMA2_HW 0x0054a290
// FUNCTION: CARMA2_SW 0x00545930
// FUNCTION: CARMA2_CHEAT 0x0054fe80
void C2_HOOK_CDECL SurfaceIndexLit(br_soft_renderer* self, br_vector3* p, br_vector2* map, br_vector3* n, br_colour colour, br_scalar* comp) {
    int i;
    active_light* alp = scache.lights;
    br_vector3 vp;
    br_vector3 vn;
    br_vector3 fvn;

    if (scache.light_1md) {
        br_scalar l, dot;

        dot = BrVector3Dot(n, &alp->direction);

        if (dot <= 0.0f) {
            comp[C_I] = self->state.surface.ka;
            CLAMP_SCALE(C_I);
            return;
        }

        l = dot * self->state.surface.kd;

        if (self->state.surface.ks != 0.0f) {
            dot = BrVector3Dot(n, &alp->half);

            if (dot > SPECULARPOW_CUTOFF) {
                l += SPECULAR_POWER(BR_MUL(self->state.surface.ks, alp->intensity));
            }
        }

        comp[C_I] = l + self->state.surface.ka;

        CLAMP_SCALE(C_I);
        return;
    }

    comp[C_I] = self->state.surface.ka;

    rend.eye_l = scache.eye_m_normalised;

    for (i = 0; i < scache.nlights_model; i++, alp++) {
        alp->accumulate_index(self, p, n, alp, comp);
    }

    if (scache.nlights_view != 0) {
        BrMatrix34ApplyP(&vp, p, &self->state.matrix.model_to_view);
        BrMatrix34TApplyV(&vn, n, &scache.view_to_model);
        BrVector3Normalise(&fvn, &vn);

        BrVector3Set(&rend.eye_l, 0.f, 0.f, 1.f);

        for (i = 0; i < scache.nlights_view; i++, alp++) {
            alp->accumulate_index(self, &vp, &fvn, alp, comp);
        }
    }

    CLAMP_SCALE(C_I);
}

// FUNCTION: CARMA2_HW 0x0054a7b0
// FUNCTION: CARMA2_SW 0x00545e50
// FUNCTION: CARMA2_CHEAT 0x005503a0
void C2_HOOK_STDCALL lightingIndexNull(br_soft_renderer* self, br_vector3* p, br_vector3* n, active_light* alp, br_scalar* comp) {

}

// FUNCTION: CARMA2_HW 0x0054a7c0
// FUNCTION: CARMA2_SW 0x00545e60
// FUNCTION: CARMA2_CHEAT 0x005503b0
void C2_HOOK_STDCALL lightingIndexDirect(br_soft_renderer* self, br_vector3* p, br_vector3* n, active_light* alp, br_scalar* comp) {
    br_scalar l, dot;

    dot = BrVector3Dot(n, &alp->direction);
    if (dot <= 0.0f) {
        return;
    }
    l = dot * self->state.surface.kd;
    if (self->state.surface.ks != 0.0f) {
        dot = BrVector3Dot(n, &alp->half);
        if (dot > SPECULARPOW_CUTOFF) {
            l += SPECULAR_POWER(BR_MUL(self->state.surface.ks, alp->intensity));
        }
    }
    comp[C_I] += l;
}

// FUNCTION: CARMA2_HW 0x0054a870
// FUNCTION: CARMA2_SW 0x00545f10
// FUNCTION: CARMA2_CHEAT 0x00550460
void C2_HOOK_STDCALL lightingIndexPoint(br_soft_renderer* self, br_vector3* p, br_vector3* n, active_light* alp, br_scalar* comp) {
    br_scalar l, dot;
    br_vector3 dirn, dirn_norm;

    BrVector3Sub(&dirn, &alp->position, p);
    BrVector3Normalise(&dirn_norm, &dirn);
    dot = BrVector3Dot(n, &dirn_norm);
    if (dot <= 0.0f) {
        return;
    }
    l = dot * self->state.surface.kd;
    if (self->state.surface.ks != 0.0f) {
        br_vector3 r;
        br_scalar rd;

        rd = BR_CONST_MUL(BrVector3Dot(&dirn_norm, n), 2);
        BrVector3Scale(&r, n, rd);
        BrVector3Sub(&r, &r, &dirn_norm);
        dot = BrVector3Dot(&rend.eye_l, &r);
        if (dot > SPECULARPOW_CUTOFF) {
            l += SPECULAR_POWER(self->state.surface.ks);
        }
    }
    comp[C_I] += l * alp->intensity;
}

// FUNCTION: CARMA2_HW 0x0054a9f0
// FUNCTION: CARMA2_SW 0x00546090
// FUNCTION: CARMA2_CHEAT 0x005505e0
void C2_HOOK_STDCALL lightingIndexLocal1(br_soft_renderer* self, br_vector3* p, br_vector3* n, active_light* alp, br_scalar* comp) {
    br_vector3 pos_l;
    br_scalar len2;

    BrVector3Sub(&pos_l, &alp->position, p);
    len2 = BrVector3LengthSquared(&pos_l);
    if (len2 <= alp->s->attenuation_q && len2 >= BR_SCALAR_EPSILON) {
        comp[C_I] += BR_MUL(BR_MULDIV(alp->s->attenuation_q - len2, self->state.surface.kd, alp->s->attenuation_q), alp->s->attenuation_c);
    }
}

// FUNCTION: CARMA2_HW 0x0054aa80
// FUNCTION: CARMA2_SW 0x00546120
// FUNCTION: CARMA2_CHEAT 0x00550670
void C2_HOOK_STDCALL lightingIndexLocal2(br_soft_renderer* self, br_vector3* p, br_vector3* n, active_light* alp, br_scalar* comp) {
    br_vector3 pos_l;
    br_scalar len2;

    BrVector3Sub(&pos_l, &alp->position, p);
    len2 = BrVector3LengthSquared(&pos_l);
    if (len2 <= alp->s->attenuation_q && len2 >= BR_SCALAR_EPSILON) {
        br_scalar len, dot;

        len = BR_SQRT(len2);
        dot = BrVector3Dot(&pos_l, n);
        if (dot >= 0.0f) {
            comp[C_I] += BR_MUL(BR_DIV(BR_MUL(alp->s->attenuation_q - len2, BR_MUL(self->state.surface.kd, dot)), BR_MUL(alp->s->attenuation_q, len)), alp->s->attenuation_c);
        }
    }
}

// FUNCTION: CARMA2_HW 0x0054ab70
// FUNCTION: CARMA2_SW 0x00546210
// FUNCTION: CARMA2_CHEAT 0x00550760
void C2_HOOK_STDCALL lightingIndexPointAttn(br_soft_renderer* self, br_vector3* p, br_vector3* n, active_light* alp, br_scalar* comp) {
    br_scalar attn, dot, l, dist;
    br_vector3 dirn, dirn_norm;

    BrVector3Sub(&dirn, &alp->position, p);
    {
        br_scalar s;

        dist = BrVector3Length(&dirn);
        if (dist <= BR_SCALAR_EPSILON * 2) {
            return;
        }
        s = BR_RCP(dist);
        BrVector3Scale(&dirn_norm, &dirn, s);
    }
    {
        br_scalar dist2 = dist >= 180.0f ? 32767.0f : dist * dist;

        attn = BR_RCP(alp->s->attenuation_c
            + BR_MUL(dist, alp->s->attenuation_l)
            + BR_MUL(dist2, alp->s->attenuation_q));
    }
    dot = BrVector3Dot(n, &dirn_norm);
    if (dot <= 0.0f) {
        return;
    }
    l = dot * self->state.surface.kd;
    if (self->state.surface.ks != 0.0f) {
        br_vector3 r;
        br_scalar rd;

        rd = BR_CONST_MUL(BrVector3Dot(&dirn_norm, n), 2);
        BrVector3Scale(&r, n, rd);
        BrVector3Sub(&r, &r, &dirn_norm);
        dot = BrVector3Dot(&rend.eye_l, &r);
        if (dot > SPECULARPOW_CUTOFF) {
            l += SPECULAR_POWER(self->state.surface.ks);
        }
    }
    comp[C_I] += l * attn;
}

// FUNCTION: CARMA2_HW 0x0054ad20
// FUNCTION: CARMA2_SW 0x005463c0
// FUNCTION: CARMA2_CHEAT 0x00550910
void C2_HOOK_STDCALL lightingIndexSpot(br_soft_renderer* self, br_vector3* p, br_vector3* n, active_light* alp, br_scalar* comp) {
    br_scalar dot_spot, dot, l, attn;
    br_vector3 dirn, dirn_norm;

    BrVector3Sub(&dirn, &alp->position, p);
    BrVector3Normalise(&dirn_norm, &dirn);
    dot_spot = BrVector3Dot(&dirn_norm, &alp->direction);
    if (dot_spot < alp->s->spot_outer) {
        return;
    }
    dot = BrVector3Dot(n, &dirn_norm);
    if (dot <= 0.0f) {
        return;
    }
    attn = (dot_spot < alp->s->spot_inner) ? BR_MULDIV(alp->intensity, alp->s->spot_outer - dot_spot, alp->s->spot_outer - alp->s->spot_inner) : alp->intensity;
    l = dot * self->state.surface.kd;
    if (self->state.surface.ks != 0.0f) {
        br_vector3 r;
        br_scalar rd;

        rd = BR_CONST_MUL(BrVector3Dot(&dirn_norm, n), 2);
        BrVector3Scale(&r, n, rd);
        BrVector3Sub(&r, &r, &dirn_norm);
        dot = BrVector3Dot(&rend.eye_l, &r);
        if (dot > SPECULARPOW_CUTOFF) {
            l += SPECULAR_POWER(self->state.surface.ks);
        }
    }
    comp[C_I] += l * attn;
}

// FUNCTION: CARMA2_HW 0x0054af00
// FUNCTION: CARMA2_SW 0x005465a0
// FUNCTION: CARMA2_CHEAT 0x00550af0
void C2_HOOK_STDCALL lightingIndexSpotAttn(br_soft_renderer* self, br_vector3* p, br_vector3* n, active_light* alp, br_scalar* comp) {
    br_scalar dot, dot_spot, dist, attn, l;
    br_vector3 dirn, dirn_norm;

    BrVector3Sub(&dirn, &alp->position, p);
    {
        br_scalar s;

        dist = BrVector3Length(&dirn);
        if (dist <= BR_SCALAR_EPSILON * 2) {
            return;
        }
        s = BR_RCP(dist);
        BrVector3Scale(&dirn_norm, &dirn, s);
    }
    dot_spot = BrVector3Dot(&dirn_norm, &alp->direction);
    if (dot_spot < alp->s->spot_outer) {
        return;
    }
    dot = BrVector3Dot(n, &dirn_norm);
    if (dot <= 0.0f) {
        return;
    }
    {
        br_scalar dist2 = dist >= 180.0f ? 32767.0f : dist * dist;

        attn = BR_RCP(alp->s->attenuation_c
            + BR_MUL(dist, alp->s->attenuation_l)
            + BR_MUL(dist2, alp->s->attenuation_q));
    }
    if (dot_spot < alp->s->spot_inner) {
        attn = BR_MULDIV(attn, alp->s->spot_outer - dot_spot, alp->s->spot_outer - alp->s->spot_inner);
    }
    l = dot * self->state.surface.kd;
    if (self->state.surface.ks != 0.0f) {
        br_vector3 r;
        br_scalar rd;

        rd = BR_CONST_MUL(BrVector3Dot(&dirn_norm, n), 2);
        BrVector3Scale(&r, n, rd);
        BrVector3Sub(&r, &r, &dirn_norm);
        dot = BrVector3Dot(&rend.eye_l, &r);
        if (dot > SPECULARPOW_CUTOFF) {
            l += SPECULAR_POWER(self->state.surface.ks);
        }
    }
    comp[C_I] += l * attn;
}

// FUNCTION: CARMA2_HW 0x0054a5f0
// FUNCTION: CARMA2_SW 0x00545c90
// FUNCTION: CARMA2_CHEAT 0x005501e0
void C2_HOOK_STDCALL ActiveLightAccumulateIndexSet(active_light* alp) {
    switch (alp->type) {
    case BRT_DIRECT:
        alp->accumulate_index = lightingIndexDirect;
        break;
    case BRT_POINT:
        if (alp->s->attenuation_l == 0.f && alp->s->attenuation_q == 0.f) {
            alp->accumulate_index = lightingIndexPoint;
        } else {
            alp->accumulate_index = lightingIndexPointAttn;
        }
        break;
    case BRT_SPOT:
        if (alp->s->attenuation_l == 0.f && alp->s->attenuation_q == 0.f) {
            alp->accumulate_index = lightingIndexSpot;
        } else {
            alp->accumulate_index = lightingIndexSpotAttn;
        }
        break;
    case BRT_POINT_LOCAL_1:
        alp->accumulate_index = lightingIndexLocal1;
        break;
    case BRT_POINT_LOCAL_2:
        alp->accumulate_index = lightingIndexLocal2;
        break;
    default:
        alp->accumulate_index = lightingIndexNull;
        break;
    }
}
