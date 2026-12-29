/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "vector.h"
#include "c2_math.h"


// FUNCTION: CARMA2_HW 0x00534390
// FUNCTION: CARMA2_SW 0x0052fa30
// FUNCTION: CARMA2_CHEAT 0x00539f80
void C2_HOOK_CDECL BrVector2Copy(br_vector2* v1, const br_vector2* v2) {

    v1->v[0] = v2->v[0];
    v1->v[1] = v2->v[1];
}

// FUNCTION: CARMA2_HW 0x005343b0
// FUNCTION: CARMA2_SW 0x0052fa50
// FUNCTION: CARMA2_CHEAT 0x00539fa0
void C2_HOOK_CDECL BrVector2Set(br_vector2* v1, br_scalar s1, br_scalar s2) {

    v1->v[0] = s1;
    v1->v[1] = s2;
}

// FUNCTION: CARMA2_HW 0x005343d0
// FUNCTION: CARMA2_SW 0x0052fa70
// FUNCTION: CARMA2_CHEAT 0x00539fc0
void C2_HOOK_CDECL BrVector2SetInt(br_vector2* v1, int i1, int i2) {

    v1->v[0] = BR_SCALAR(i1);
    v1->v[1] = BR_SCALAR(i2);
}

// FUNCTION: CARMA2_HW 0x005343f0
// FUNCTION: CARMA2_SW 0x0052fa90
// FUNCTION: CARMA2_CHEAT 0x00539fe0
void C2_HOOK_CDECL BrVector2SetFloat(br_vector2* v1, float f1, float f2) {

    v1->v[0] = f1;
    v1->v[1] = f2;
}

// FUNCTION: CARMA2_HW 0x00534410
// FUNCTION: CARMA2_SW 0x0052fab0
// FUNCTION: CARMA2_CHEAT 0x0053a000
void C2_HOOK_CDECL BrVector2Negate(br_vector2* v1, const br_vector2* v2) {

    v1->v[0] = -v2->v[0];
    v1->v[1] = -v2->v[1];
}

// FUNCTION: CARMA2_HW 0x00534430
// FUNCTION: CARMA2_SW 0x0052fad0
// FUNCTION: CARMA2_CHEAT 0x0053a020
void C2_HOOK_CDECL BrVector2Add(br_vector2* v1, const br_vector2* v2, const br_vector2* v3) {

    v1->v[0] = v2->v[0] + v3->v[0];
    v1->v[1] = v2->v[1] + v3->v[1];
}

// FUNCTION: CARMA2_HW 0x00534450
// FUNCTION: CARMA2_SW 0x0052faf0
// FUNCTION: CARMA2_CHEAT 0x0053a040
void C2_HOOK_CDECL BrVector2Accumulate(br_vector2* v1, const br_vector2* v2) {

    v1->v[0] += v2->v[0];
    v1->v[1] += v2->v[1];
}

// FUNCTION: CARMA2_HW 0x00534470
// FUNCTION: CARMA2_SW 0x0052fb10
// FUNCTION: CARMA2_CHEAT 0x0053a060
void C2_HOOK_CDECL BrVector2Sub(br_vector2* v1, const br_vector2* v2, const br_vector2* v3) {

    v1->v[0] = v2->v[0] - v3->v[0];
    v1->v[1] = v2->v[1] - v3->v[1];
}

// FUNCTION: CARMA2_HW 0x00534490
// FUNCTION: CARMA2_SW 0x0052fb30
// FUNCTION: CARMA2_CHEAT 0x0053a080
void C2_HOOK_CDECL BrVector2Scale(br_vector2* v1, const br_vector2* v2, br_scalar s) {

    v1->v[0] = v2->v[0] * s;
    v1->v[1] = v2->v[1] * s;
}

// FUNCTION: CARMA2_HW 0x005344b0
// FUNCTION: CARMA2_SW 0x0052fb50
// FUNCTION: CARMA2_CHEAT 0x0053a0a0
void C2_HOOK_CDECL BrVector2InvScale(br_vector2* v1, const br_vector2* v2, br_scalar s) {

    v1->v[0] = v2->v[0] / s;
    v1->v[1] = v2->v[1] / s;
}

// FUNCTION: CARMA2_HW 0x005344d0
// FUNCTION: CARMA2_SW 0x0052fb70
// FUNCTION: CARMA2_CHEAT 0x0053a0c0
br_scalar C2_HOOK_CDECL BrVector2Dot(br_vector2* v1, const br_vector2* v2) {

    return BR_MAC2(v1->v[0], v2->v[0], v1->v[1], v2->v[1]);
}

// FUNCTION: CARMA2_HW 0x005344f0
// FUNCTION: CARMA2_SW 0x0052fb90
// FUNCTION: CARMA2_CHEAT 0x0053a0e0
br_scalar C2_HOOK_CDECL BrVector2Length(const br_vector2* v1) {

    return (br_scalar)sqrt(BR_MAC2(v1->v[0], v1->v[0], v1->v[1], v1->v[1]));
}

// FUNCTION: CARMA2_HW 0x00534510
// FUNCTION: CARMA2_SW 0x0052fbb0
// FUNCTION: CARMA2_CHEAT 0x0053a100
br_scalar C2_HOOK_CDECL BrVector2LengthSquared(const br_vector2* v1) {

    return BR_MAC2(v1->v[0], v1->v[0], v1->v[1], v1->v[1]);
}

// FUNCTION: CARMA2_HW 0x00534530
// FUNCTION: CARMA2_SW 0x0052fbd0
// FUNCTION: CARMA2_CHEAT 0x0053a120
void C2_HOOK_CDECL BrVector3Copy(br_vector3* v1, const br_vector3* v2) {

    v1->v[0] = v2->v[0];
    v1->v[1] = v2->v[1];
    v1->v[2] = v2->v[2];
}

// FUNCTION: CARMA2_HW 0x00534550
// FUNCTION: CARMA2_SW 0x0052fbf0
// FUNCTION: CARMA2_CHEAT 0x0053a140
void C2_HOOK_CDECL BrVector3Set(br_vector3* v1, br_scalar s1, br_scalar s2, br_scalar s3) {

    v1->v[0] = s1;
    v1->v[1] = s2;
    v1->v[2] = s3;
}

// FUNCTION: CARMA2_HW 0x00534570
// FUNCTION: CARMA2_SW 0x0052fc10
// FUNCTION: CARMA2_CHEAT 0x0053a160
void C2_HOOK_CDECL BrVector3SetInt(br_vector3* v1, int i1, int i2, int i3) {

    v1->v[0] = BR_SCALAR(i1);
    v1->v[1] = BR_SCALAR(i2);
    v1->v[2] = BR_SCALAR(i3);
}

// FUNCTION: CARMA2_HW 0x00534590
// FUNCTION: CARMA2_SW 0x0052fc30
// FUNCTION: CARMA2_CHEAT 0x0053a180
void C2_HOOK_CDECL BrVector3SetFloat(br_vector3* v1, float f1, float f2, float f3) {

    v1->v[0] = BR_SCALAR(f1);
    v1->v[1] = BR_SCALAR(f2);
    v1->v[2] = BR_SCALAR(f3);
}

// FUNCTION: CARMA2_HW 0x005345b0
// FUNCTION: CARMA2_SW 0x0052fc50
// FUNCTION: CARMA2_CHEAT 0x0053a1a0
void C2_HOOK_CDECL BrVector3Negate(br_vector3* v1, const br_vector3* v2) {

    v1->v[0] = -v2->v[0];
    v1->v[1] = -v2->v[1];
    v1->v[2] = -v2->v[2];
}

// FUNCTION: CARMA2_HW 0x005345d0
// FUNCTION: CARMA2_SW 0x0052fc70
// FUNCTION: CARMA2_CHEAT 0x0053a1c0
void C2_HOOK_CDECL BrVector3Add(br_vector3* v1, const br_vector3* v2, const br_vector3* v3) {

    v1->v[0] = v2->v[0] + v3->v[0];
    v1->v[1] = v2->v[1] + v3->v[1];
    v1->v[2] = v2->v[2] + v3->v[2];
}

// FUNCTION: CARMA2_HW 0x00534600
// FUNCTION: CARMA2_SW 0x0052fca0
// FUNCTION: CARMA2_CHEAT 0x0053a1f0
void C2_HOOK_CDECL BrVector3Accumulate(br_vector3* v1, const br_vector3* v2) {

    v1->v[0] += v2->v[0];
    v1->v[1] += v2->v[1];
    v1->v[2] += v2->v[2];
}

// FUNCTION: CARMA2_HW 0x00534630
// FUNCTION: CARMA2_SW 0x0052fcd0
// FUNCTION: CARMA2_CHEAT 0x0053a220
void C2_HOOK_CDECL BrVector3Sub(br_vector3* v1, const br_vector3* v2, const br_vector3* v3) {

    v1->v[0] = v2->v[0] - v3->v[0];
    v1->v[1] = v2->v[1] - v3->v[1];
    v1->v[2] = v2->v[2] - v3->v[2];
}

// FUNCTION: CARMA2_HW 0x00534660
// FUNCTION: CARMA2_SW 0x0052fd00
// FUNCTION: CARMA2_CHEAT 0x0053a250
void C2_HOOK_CDECL BrVector3Scale(br_vector3* v1, const br_vector3* v2, br_scalar s) {

    v1->v[0] = v2->v[0] * s;
    v1->v[1] = v2->v[1] * s;
    v1->v[2] = v2->v[2] * s;
}

// FUNCTION: CARMA2_HW 0x00534690
// FUNCTION: CARMA2_SW 0x0052fd30
// FUNCTION: CARMA2_CHEAT 0x0053a280
void C2_HOOK_CDECL BrVector3InvScale(br_vector3* v1, const br_vector3* v2, br_scalar s) {

    v1->v[0] = v2->v[0] / s;
    v1->v[1] = v2->v[1] / s;
    v1->v[2] = v2->v[2] / s;
}

// FUNCTION: CARMA2_HW 0x005346c0
// FUNCTION: CARMA2_SW 0x0052fd60
// FUNCTION: CARMA2_CHEAT 0x0053a2b0
br_scalar C2_HOOK_CDECL BrVector3Dot(br_vector3* v1, const br_vector3* v2) {

    return BR_MAC3(v1->v[0], v2->v[0], v1->v[1], v2->v[1], v1->v[2], v2->v[2]);
}

// FUNCTION: CARMA2_HW 0x005346f0
// FUNCTION: CARMA2_SW 0x0052fd90
// FUNCTION: CARMA2_CHEAT 0x0053a2e0
void C2_HOOK_CDECL BrVector3Cross(br_vector3* v1, const br_vector3* v2, const br_vector3* v3) {

    v1->v[0] = v2->v[1] * v3->v[2] - v2->v[2] * v3->v[1];
    v1->v[1] = v2->v[2] * v3->v[0] - v2->v[0] * v3->v[2];
    v1->v[2] = v2->v[0] * v3->v[1] - v2->v[1] * v3->v[0];
}

// FUNCTION: CARMA2_HW 0x00534740
// FUNCTION: CARMA2_SW 0x0052fde0
// FUNCTION: CARMA2_CHEAT 0x0053a330
br_scalar C2_HOOK_CDECL BrVector3Length(const br_vector3* v1) {

    return (br_scalar)sqrt(BR_MAC3(v1->v[0], v1->v[0], v1->v[1], v1->v[1], v1->v[2], v1->v[2]));
}

// FUNCTION: CARMA2_HW 0x00534780
// FUNCTION: CARMA2_SW 0x0052fe20
// FUNCTION: CARMA2_CHEAT 0x0053a370
br_scalar C2_HOOK_CDECL BrVector3LengthSquared(const br_vector3* v1) {

    return BR_MAC3(v1->v[0], v1->v[0], v1->v[1], v1->v[1], v1->v[2], v1->v[2]);
}

// FUNCTION: CARMA2_HW 0x005347c0
// FUNCTION: CARMA2_SW 0x0052fe60
// FUNCTION: CARMA2_CHEAT 0x0053a3b0
void C2_HOOK_CDECL BrVector3Normalise(br_vector3* v1, const br_vector3* v2) {
    br_scalar length;
    br_scalar inv_scale;

    length = BR_LENGTH3(v2->v[0], v2->v[1], v2->v[2]);

    if (length > BR_SCALAR_EPSILON * 2) {
        inv_scale = 1.0f / length;
        v1->v[0] = BR_MUL(v2->v[0], inv_scale);
        v1->v[1] = BR_MUL(v2->v[1], inv_scale);
        v1->v[2] = BR_MUL(v2->v[2], inv_scale);

    } else {
        v1->v[0] = BR_SCALAR(1.0);
        v1->v[1] = BR_SCALAR(0.0);
        v1->v[2] = BR_SCALAR(0.0);
    }
}

// FUNCTION: CARMA2_HW 0x00534840
// FUNCTION: CARMA2_SW 0x0052fee0
// FUNCTION: CARMA2_CHEAT 0x0053a430
void C2_HOOK_CDECL BrVector3NormaliseLP(br_vector3* v1, const br_vector3* v2) {
    br_scalar scale;

    scale = 1.0f / (br_scalar)sqrt(BR_MAC3(v2->v[0], v2->v[0], v2->v[1], v2->v[1], v2->v[2], v2->v[2]));
    if (scale != 0.0f) {
        v1->v[0] = BR_MUL(v2->v[0], scale);
        v1->v[1] = BR_MUL(v2->v[1], scale);
        v1->v[2] = BR_MUL(v2->v[2], scale);
    }
}

// FUNCTION: CARMA2_HW 0x005348b0
// FUNCTION: CARMA2_SW 0x0052ff50
// FUNCTION: CARMA2_CHEAT 0x0053a4a0
br_scalar C2_HOOK_CDECL BrVector4Dot(const br_vector4* v1, const br_vector4* v2) {

    return BR_MAC4(v1->v[0], v2->v[0], v1->v[1], v2->v[1], v1->v[2], v2->v[2], v1->v[3], v2->v[3]);
}

// FUNCTION: CARMA2_HW 0x005348e0
// FUNCTION: CARMA2_SW 0x0052ff80
// FUNCTION: CARMA2_CHEAT 0x0053a4d0
void C2_HOOK_CDECL BrVector4Copy(br_vector4* v1, const br_vector4* v2) {

    v1->v[0] = v2->v[0];
    v1->v[1] = v2->v[1];
    v1->v[2] = v2->v[2];
    v1->v[3] = v2->v[3];
}

// FUNCTION: CARMA2_HW 0x00534900
// FUNCTION: CARMA2_SW 0x0052ffa0
// FUNCTION: CARMA2_CHEAT 0x0053a4f0
br_scalar C2_HOOK_STDCALL BrFVector2Dot(const br_fvector2* v1, const br_vector2* v2) {

    return BR_MAC2(v1->v[0], v2->v[0], v1->v[1], v2->v[1]);
}

// FUNCTION: CARMA2_HW 0x00534920
// FUNCTION: CARMA2_SW 0x0052ffc0
// FUNCTION: CARMA2_CHEAT 0x0053a510
void C2_HOOK_STDCALL BrFVector3Copy(br_fvector3* v1, const br_vector3* v2) {

    br_scalar t1;
    br_scalar t2;
    v1->v[0] = v2->v[0];
    t1 = v2->v[1];
    v1->v[1] = t1;
    t2 = v2->v[2];
    v1->v[2] = t2;
}

// FUNCTION: CARMA2_HW 0x00534940
// FUNCTION: CARMA2_SW 0x0052ffe0
// FUNCTION: CARMA2_CHEAT 0x0053a530
void C2_HOOK_STDCALL BrVector3ScaleF(br_vector3* v1, const br_fvector3* v2, br_scalar s) {

    v1->v[0] = v2->v[0] * s;
    v1->v[1] = v2->v[1] * s;
    v1->v[2] = v2->v[2] * s;
}

// FUNCTION: CARMA2_HW 0x00534970
// FUNCTION: CARMA2_SW 0x00530010
// FUNCTION: CARMA2_CHEAT 0x0053a560
br_scalar C2_HOOK_STDCALL BrFVector3Dot(const br_fvector3* v1, const br_vector3* v2) {

    return BR_MAC3(v1->v[0], v2->v[0], v1->v[1], v2->v[1], v1->v[2], v2->v[2]);
}

// FUNCTION: CARMA2_HW 0x005349a0
// FUNCTION: CARMA2_SW 0x00530040
// FUNCTION: CARMA2_CHEAT 0x0053a590
void C2_HOOK_STDCALL BrFVector3Normalise(br_fvector3* v1, const br_vector3* v2) {
    br_scalar scale;

    scale = (br_scalar)sqrt(BR_MAC3(v2->v[0], v2->v[0], v2->v[1], v2->v[1], v2->v[2], v2->v[2]));
    if (scale != 0.f) {
        scale = 1.f / scale;
        v1->v[0] = v2->v[0] * scale;
        v1->v[1] = v2->v[1] * scale;
        v1->v[2] = v2->v[2] * scale;
    } else {
        v1->v[0] = 1.f;
        v1->v[1] = 0.f;
        v1->v[2] = 0.f;
    }
}

// FUNCTION: CARMA2_HW 0x00534a20
// FUNCTION: CARMA2_SW 0x005300c0
// FUNCTION: CARMA2_CHEAT 0x0053a610
void C2_HOOK_STDCALL BrFVector3NormaliseLP(br_fvector3* v1, const br_vector3* v2) {
    br_scalar scale;

#ifdef BRENDER_FIX_BUGS
    scale = (br_scalar)(1.0 / sqrt(BR_MAC3(v2->v[0], v2->v[0], v2->v[1], v2->v[1], v2->v[2], v2->v[2])));
#else
    /* BRender takes the length of the destination vector */
    scale = (br_scalar)(1.0 / sqrt(BR_MAC3(v1->v[0], v1->v[0], v1->v[1], v1->v[1], v1->v[2], v1->v[2])));
#endif
    v1->v[0] = v2->v[0] * scale;
    v1->v[1] = v2->v[1] * scale;
    v1->v[2] = v2->v[2] * scale;
}

// FUNCTION: CARMA2_HW 0x00534a80
// FUNCTION: CARMA2_SW 0x00530120
// FUNCTION: CARMA2_CHEAT 0x0053a670
void C2_HOOK_CDECL BrVector2Normalise(br_vector2* v1, const br_vector2* v2) {
    br_scalar scale;

    scale = (br_scalar)sqrt(BR_MAC2(v2->v[0], v2->v[0], v2->v[1], v2->v[1]));
    if (scale > 2.3841858e-7f) {
        scale = 1.f / scale;
        v1->v[0] = v2->v[0] * scale;
        v1->v[1] = v2->v[1] * scale;

    } else {
        v1->v[0] = 1.f;
        v1->v[1] = 0.f;
    }
}
