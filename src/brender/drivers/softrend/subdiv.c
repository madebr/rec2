/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "subdiv.h"

#include "setup.h"

// GLOBAL: CARMA2_HW 0x00670810
// GLOBAL: CARMA2_SW 0x0066afa0
// GLOBAL: CARMA2_CHEAT 0x006780c0
br_uint_32 rightLeftTable[16] = {
    OUTCODE_RIGHT | OUTCODE_N_RIGHT,
    OUTCODE_RIGHT | OUTCODE_N_RIGHT,
    0x0,
    0x0,
    OUTCODE_RIGHT | OUTCODE_N_RIGHT,
    OUTCODE_RIGHT | OUTCODE_N_RIGHT,
    OUTCODE_RIGHT | OUTCODE_N_RIGHT | OUTCODE_LEFT | OUTCODE_N_LEFT,
    0x0,
    0x0,
    OUTCODE_LEFT | OUTCODE_N_LEFT,
    0x0,
    0x0,
    OUTCODE_RIGHT | OUTCODE_N_RIGHT | OUTCODE_LEFT | OUTCODE_N_LEFT,
    OUTCODE_LEFT | OUTCODE_N_LEFT,
    OUTCODE_RIGHT | OUTCODE_N_RIGHT | OUTCODE_LEFT | OUTCODE_N_LEFT,
    0x0,
};

// GLOBAL: CARMA2_HW 0x00670850
// GLOBAL: CARMA2_SW 0x0066afe0
// GLOBAL: CARMA2_CHEAT 0x00678100
br_uint_32 topBottomTable[16] = {
    OUTCODE_TOP | OUTCODE_N_TOP,
    OUTCODE_TOP | OUTCODE_N_TOP,
    0x0,
    0x0,
    OUTCODE_TOP | OUTCODE_N_TOP,
    OUTCODE_TOP | OUTCODE_N_TOP,
    OUTCODE_BOTTOM | OUTCODE_N_BOTTOM | OUTCODE_TOP | OUTCODE_N_TOP,
    0x0,
    0x0,
    OUTCODE_BOTTOM | OUTCODE_N_BOTTOM,
    0x0,
    0x0,
    OUTCODE_BOTTOM | OUTCODE_N_BOTTOM | OUTCODE_TOP | OUTCODE_N_TOP,
    OUTCODE_BOTTOM | OUTCODE_N_BOTTOM,
    OUTCODE_BOTTOM | OUTCODE_N_BOTTOM | OUTCODE_TOP | OUTCODE_N_TOP,
    0x0,
};

// GLOBAL: CARMA2_HW 0x00670890
// GLOBAL: CARMA2_SW 0x0066b020
// GLOBAL: CARMA2_CHEAT 0x00678140
br_uint_32 hitherYonTable[16] = {
    OUTCODE_HITHER | OUTCODE_N_HITHER,
    OUTCODE_HITHER | OUTCODE_N_HITHER,
    0x0,
    0x0,
    OUTCODE_HITHER | OUTCODE_N_HITHER,
    OUTCODE_HITHER | OUTCODE_N_HITHER,
    OUTCODE_YON | OUTCODE_N_YON | OUTCODE_HITHER | OUTCODE_N_HITHER,
    0x0,
    0x0,
    OUTCODE_YON | OUTCODE_N_YON,
    0x0,
    0x0,
    OUTCODE_YON | OUTCODE_N_YON | OUTCODE_HITHER | OUTCODE_N_HITHER,
    OUTCODE_YON | OUTCODE_N_YON,
    OUTCODE_YON | OUTCODE_N_YON | OUTCODE_HITHER | OUTCODE_N_HITHER,
    0x0,
};

#ifdef REC2_MATCHING

// GLOBAL: CARMA2_HW 0x006707c0
// GLOBAL: CARMA2_SW 0x0066af50
// GLOBAL: CARMA2_CHEAT 0x00678070
br_uint_32 sort_table[15] = {
    1 * 4, 2 * 4, 0 * 4,                                    /* sort_table_1 */
    0 * 4, 0 * 4, 0 * 4,                                    /* sort_table_0 */
    2 * 4, 1 * 4, 0 * 4, 1 * 4, 2 * 4, 0 * 4, 0 * 4, 0 * 4, 0 * 4, /* sort_table_2 */
};

// GLOBAL: CARMA2_HW 0x006707f8
// GLOBAL: CARMA2_SW 0x0066af88
// GLOBAL: CARMA2_CHEAT 0x006780a8
br_uint_32 temp;

// GLOBAL: CARMA2_HW 0x006707fc
// GLOBAL: CARMA2_SW 0x0066af8c
// GLOBAL: CARMA2_CHEAT 0x006780ac
br_uint_32 temp2;

// GLOBAL: CARMA2_HW 0x00670800
// GLOBAL: CARMA2_SW 0x0066af90
// GLOBAL: CARMA2_CHEAT 0x006780b0
br_float fp_one = 1.0f;

// GLOBAL: CARMA2_HW 0x00670804
// GLOBAL: CARMA2_SW 0x0066af94
// GLOBAL: CARMA2_CHEAT 0x006780b4
br_float fp_half = 0.5f;

// GLOBAL: CARMA2_HW 0x00670808
// GLOBAL: CARMA2_SW 0x0066af98
// GLOBAL: CARMA2_CHEAT 0x006780b8
br_float fp_one_fixed = 65536.0f;

// GLOBAL: CARMA2_HW 0x0067080c
// GLOBAL: CARMA2_SW 0x0066af9c
// GLOBAL: CARMA2_CHEAT 0x006780bc
br_uint_32 dotProduct;

/* subdiv.asm macros */

#define ASM_COMPUTE_COMPONENT_MID_POINT_VALUES(C_P) \
    __asm fld dword ptr [edx + 4 * C_P]             \
    __asm fadd dword ptr [edi + 4 * C_P]            \
    __asm fld dword ptr [edi + 4 * C_P]             \
    __asm fadd dword ptr [esi + 4 * C_P]            \
    __asm fxch st(1)                                \
    __asm fmul fp_half                              \
    __asm fld dword ptr [edx + 4 * C_P]             \
    __asm fxch st(2)                                \
    __asm fmul fp_half                              \
    __asm fxch st(2)                                \
    __asm fadd dword ptr [esi + 4 * C_P]            \
    __asm fxch st(1)                                \
    __asm fstp dword ptr [ecx + 4 * C_P]            \
    __asm fmul fp_half                              \
    __asm fxch st(1)                                \
    __asm fstp dword ptr [eax + 4 * C_P]            \
    __asm fstp dword ptr [ebx + 4 * C_P]

#define ASM_COMP_SCALE(C_SP) dword ptr [ebp + br_soft_renderer.state.cache.comp_scales + 4 * C_SP]
#define ASM_COMP_OFFSET(C_SP) dword ptr [ebp + br_soft_renderer.state.cache.comp_offsets + 4 * C_SP]

#define ASM_PROJECT_COMPONENT(C_P, C_SP)    \
    __asm fld ASM_COMP_SCALE(C_SP)          \
    __asm fmul dword ptr [eax + 4 * C_P]    \
    __asm fld ASM_COMP_SCALE(C_SP)          \
    __asm fmul dword ptr [ebx + 4 * C_P]    \
    __asm fld ASM_COMP_SCALE(C_SP)          \
    __asm fxch st(2)                        \
    __asm fmul st, st(4)                    \
    __asm fxch st(1)                        \
    __asm fmul st, st(3)                    \
    __asm fxch st(1)                        \
    __asm fadd ASM_COMP_OFFSET(C_SP)        \
    __asm fxch st(2)                        \
    __asm fmul dword ptr [ecx + 4 * C_P]    \
    __asm fxch st(1)                        \
    __asm fadd ASM_COMP_OFFSET(C_SP)        \
    __asm fxch st(2)                        \
    __asm fstp dword ptr [eax + 4 * C_SP]   \
    __asm fmul st, st(4)                    \
    __asm fxch st(1)                        \
    __asm fstp dword ptr [ebx + 4 * C_SP]   \
    __asm fadd ASM_COMP_OFFSET(C_SP)        \
    __asm fstp dword ptr [ecx + 4 * C_SP]

/* w0 * w1 * w2 and the three pair products, then 1 / (w0 * w1 * w2) */
#define ASM_PROJECTION_DIVIDE           \
    __asm fld dword ptr [eax + 4 * C_W] \
    __asm fmul dword ptr [ebx + 4 * C_W] \
    __asm fld dword ptr [ebx + 4 * C_W] \
    __asm fmul dword ptr [ecx + 4 * C_W] \
    __asm fld st(1)                     \
    __asm fmul dword ptr [ecx + 4 * C_W] \
    __asm fld dword ptr [eax + 4 * C_W] \
    __asm fmul dword ptr [ecx + 4 * C_W] \
    __asm fxch st(1)                    \
    __asm fdivr fp_one

#define ASM_COMPLETE_PROJECTION     \
    __asm fmul st(2), st            \
    __asm fmul st(1), st            \
    __asm fmulp st(3), st           \
    ASM_PROJECT_COMPONENT(C_X, C_SX) \
    ASM_PROJECT_COMPONENT(C_Y, C_SY) \
    ASM_PROJECT_COMPONENT(C_Z, C_SZ) \
    __asm fstp st(0)                \
    __asm fstp st(0)                \
    __asm fstp st(0)

#define ASM_TEST_AND_PROJECT_VERTEX(REG, DONE)  \
    __asm mov edx, [REG]                        \
    __asm test edx, OUTCODES_ALL                \
    __asm jnz DONE                              \
    __asm fld fp_one                            \
    __asm fdiv dword ptr [REG + 4 * C_W]        \
    __asm fld dword ptr [REG + 4 * C_X]         \
    __asm fmul st, st(1)                        \
    __asm fld dword ptr [REG + 4 * C_Y]         \
    __asm fmul st, st(2)                        \
    __asm fxch st(2)                            \
    __asm fmul dword ptr [REG + 4 * C_Z]        \
    __asm fxch st(1)                            \
    __asm fmul ASM_COMP_SCALE(C_SX)             \
    __asm fxch st(2)                            \
    __asm fmul ASM_COMP_SCALE(C_SY)             \
    __asm fxch st(2)                            \
    __asm fadd ASM_COMP_OFFSET(C_SX)            \
    __asm fxch st(1)                            \
    __asm fmul ASM_COMP_SCALE(C_SZ)             \
    __asm fxch st(2)                            \
    __asm fadd ASM_COMP_OFFSET(C_SY)            \
    __asm fxch st(1)                            \
    __asm fstp dword ptr [REG + 4 * C_SX]       \
    __asm fstp dword ptr [REG + 4 * C_SY]       \
    __asm fadd ASM_COMP_OFFSET(C_SZ)            \
    __asm fstp dword ptr [REG + 4 * C_SZ]

#define ASM_OUTCODE_ORDINATE(C_L, TABLE)    \
    __asm mov ebx, [eax + 4 * C_W]          \
    __asm mov esi, 0x80000000               \
    __asm and esi, ebx                      \
    __asm mov ecx, [eax + 4 * C_L]          \
    __asm mov edi, 0x80000000               \
    __asm and ebx, 0x7fffffff               \
    __asm shr esi, 1                        \
    __asm and edi, ecx                      \
    __asm or esi, edi                       \
    __asm mov edi, ebx                      \
    __asm and ecx, 0x7fffffff               \
    __asm sub edi, ecx                      \
    __asm sub ecx, ebx                      \
    __asm shr edi, 3                        \
    __asm and ecx, 0x80000000               \
    __asm shr ecx, 2                        \
    __asm or esi, edi                       \
    __asm or esi, ecx                       \
    __asm lea ebx, TABLE                    \
    __asm shr esi, 28                       \
    __asm mov ebx, [ebx + 4 * esi]          \
    __asm xor edx, ebx

#define ASM_OUTCODE_VERTEX(V)                           \
    __asm mov edx, OUTCODES_NOT                         \
    __asm mov eax, V                                    \
    ASM_OUTCODE_ORDINATE(C_X, rightLeftTable)           \
    ASM_OUTCODE_ORDINATE(C_Y, topBottomTable)           \
    ASM_OUTCODE_ORDINATE(C_Z, hitherYonTable)           \
    __asm mov [eax], edx

#define ASM_DOT_PRODUCT_4(REG0, REG1, DEST) \
    __asm fld dword ptr [REG0]              \
    __asm fmul dword ptr [REG1]             \
    __asm fld dword ptr [REG0 + 4]          \
    __asm fmul dword ptr [REG1 + 4]         \
    __asm fld dword ptr [REG0 + 8]          \
    __asm fmul dword ptr [REG1 + 8]         \
    __asm fld dword ptr [REG0 + 12]         \
    __asm fmul dword ptr [REG1 + 12]        \
    __asm fxch st(3)                        \
    __asm faddp st(2), st                   \
    __asm faddp st(2), st                   \
    __asm faddp st(1), st                   \
    __asm fstp DEST

/* the original's clip test jumps back to the second vertex for every vertex */
#define ASM_CLIP_VERTEX(REG, NEXT)                      \
    __asm lea esi, [REG + 4 * C_X]                      \
    ASM_DOT_PRODUCT_4(esi, edx, dotProduct)             \
    __asm mov edx, dotProduct                           \
    __asm mov esi, [REG]                                \
    __asm test edx, 0x80000000                          \
    __asm jz NEXT                                       \
    __asm mov edx, OUTCODE_USER | OUTCODE_N_USER        \
    __asm push ecx                                      \
    __asm mov ecx, edi                                  \
    __asm shl edx, cl                                   \
    __asm pop ecx                                       \
    __asm xor esi, edx                                  \
    __asm mov [REG], esi

#define ASM_PROLOGUE        \
    __asm push ebp          \
    __asm mov ebp, esp      \
    __asm push ebx          \
    __asm push edi          \
    __asm push esi

#define ASM_EPILOGUE        \
    __asm pop esi           \
    __asm pop edi           \
    __asm pop ebx           \
    __asm pop ebp           \
    __asm ret
#endif

#define COMPUTE_COMPONENT_MID_POINT_VALUES(COMP) \
    do {                                         \
        br_scalar c1 = src1->comp[COMP];         \
        br_scalar c2 = src2->comp[COMP];         \
        br_scalar c3 = src3->comp[COMP];         \
        dest3->comp[COMP] = .5f * (c1 + c2);     \
        dest1->comp[COMP] = .5f * (c2 + c3);     \
        dest2->comp[COMP] = .5f * (c1 + c3);     \
    } while (0)

#define PROJECT_COMPONENT(C_P, C_SP)                                                                                                            \
    do {                                                                                                                                        \
        dest1->comp[C_SP] = renderer->state.cache.comp_offsets[C_SP] + renderer->state.cache.comp_scales[C_SP] * dest1->comp[C_P] * one_div_w1; \
        dest2->comp[C_SP] = renderer->state.cache.comp_offsets[C_SP] + renderer->state.cache.comp_scales[C_SP] * dest2->comp[C_P] * one_div_w2; \
        dest3->comp[C_SP] = renderer->state.cache.comp_offsets[C_SP] + renderer->state.cache.comp_scales[C_SP] * dest3->comp[C_P] * one_div_w3; \
    } while (0)

#define TEST_AND_PROJECT_VERTEX(R)                                                                                                                  \
    do {                                                                                                                                            \
        if (!((R)->flags & OUTCODES_ALL)) {                                                                                                         \
            br_scalar one_div_w = 1.f / (R)->comp[C_W];                                                                                             \
            dest1->comp[C_SX] = renderer->state.cache.comp_offsets[C_SX] + renderer->state.cache.comp_scales[C_SX] * (R)->comp[C_X] * one_div_w;    \
            dest2->comp[C_SY] = renderer->state.cache.comp_offsets[C_SY] + renderer->state.cache.comp_scales[C_SY] * (R)->comp[C_Y] * one_div_w;    \
            dest3->comp[C_SZ] = renderer->state.cache.comp_offsets[C_SZ] + renderer->state.cache.comp_scales[C_SZ] * (R)->comp[C_Z] * one_div_w;    \
        }                                                                                                                                           \
    } while (0)

// FUNCTION: CARMA2_HW 0x0054c400
// FUNCTION: CARMA2_SW 0x00547aa0
// FUNCTION: CARMA2_CHEAT 0x00551ff0
void C2_MATCHING_NAKED C2_HOOK_CDECL averageVerticesOnScreen(br_soft_renderer* renderer, brp_vertex* dest1, brp_vertex* dest2, brp_vertex* dest3, brp_vertex* src1, brp_vertex* src2, brp_vertex* src3) {
#ifndef REC2_MATCHING
    br_scalar one_div_w1;
    br_scalar one_div_w2;
    br_scalar one_div_w3;
    br_scalar w1w2w3;

    COMPUTE_COMPONENT_MID_POINT_VALUES(C_X);
    COMPUTE_COMPONENT_MID_POINT_VALUES(C_Y);
    COMPUTE_COMPONENT_MID_POINT_VALUES(C_Z);
    COMPUTE_COMPONENT_MID_POINT_VALUES(C_W);

    one_div_w1 = dest2->comp[C_W] * dest3->comp[C_W]; /* = w2 * w3 */
    one_div_w2 = dest1->comp[C_W] * dest3->comp[C_W]; /* = w1 * w3 */
    one_div_w3 = dest1->comp[C_W] * dest2->comp[C_W]; /* = w1 * w2 */
    w1w2w3 = 1.f / (dest1->comp[C_W] * one_div_w1); /* 1 / ( w1 * w2 * w3) */

    if (rend.block->convert_mask_f & (CM_R | CM_G | CM_B)) {
        COMPUTE_COMPONENT_MID_POINT_VALUES(C_R);
        COMPUTE_COMPONENT_MID_POINT_VALUES(C_G);
        COMPUTE_COMPONENT_MID_POINT_VALUES(C_B);
    }
    COMPUTE_COMPONENT_MID_POINT_VALUES(C_I);
    COMPUTE_COMPONENT_MID_POINT_VALUES(C_U);
    COMPUTE_COMPONENT_MID_POINT_VALUES(C_V);

    one_div_w1 *= w1w2w3; /* (w2 * w3) * 1 / ( w1 * w2 * w3) = 1 / w1 */
    one_div_w2 *= w1w2w3; /* (w1 * w3) * 1 / ( w1 * w2 * w3) = 1 / w2 */
    one_div_w3 *= w1w2w3; /* (w1 * w2) * 1 / ( w1 * w2 * w3) = 1 / w3 */

    PROJECT_COMPONENT(C_X, C_SX);
    PROJECT_COMPONENT(C_Y, C_SY);
    PROJECT_COMPONENT(C_Z, C_SZ);
#else
    ASM_PROLOGUE
    __asm {
        mov edi, src2
        mov esi, src3
        mov ecx, dest3
        mov edx, src1
        mov eax, dest1
        mov ebx, dest2
    }
    ASM_COMPUTE_COMPONENT_MID_POINT_VALUES(C_X)
    ASM_COMPUTE_COMPONENT_MID_POINT_VALUES(C_Y)
    ASM_COMPUTE_COMPONENT_MID_POINT_VALUES(C_Z)
    ASM_COMPUTE_COMPONENT_MID_POINT_VALUES(C_W)
    ASM_PROJECTION_DIVIDE
    __asm {
        push ebp
        mov ebp, rend.block
        mov ebp, [ebp + brp_block.convert_mask_f]
        and ebp, CM_R | CM_G | CM_B
        pop ebp
        mov ebp, renderer
        jz common_components
    }
    ASM_COMPUTE_COMPONENT_MID_POINT_VALUES(C_R)
    ASM_COMPUTE_COMPONENT_MID_POINT_VALUES(C_G)
    ASM_COMPUTE_COMPONENT_MID_POINT_VALUES(C_B)
common_components:
    ASM_COMPUTE_COMPONENT_MID_POINT_VALUES(C_I)
    ASM_COMPUTE_COMPONENT_MID_POINT_VALUES(C_U)
    ASM_COMPUTE_COMPONENT_MID_POINT_VALUES(C_V)
    ASM_COMPLETE_PROJECTION
    ASM_EPILOGUE
#endif
}

// FUNCTION: CARMA2_HW 0x0054c766
// FUNCTION: CARMA2_SW 0x00547e06
// FUNCTION: CARMA2_CHEAT 0x00552356
br_boolean C2_MATCHING_NAKED C2_HOOK_CDECL subdivideCheck(brp_vertex* v0, brp_vertex* v1, brp_vertex* v2) {
#ifndef REC2_MATCHING
    br_scalar z0,z1,z2,zt;

    z0 = (br_scalar)fabs(v0->comp[C_Z]);
    z1 = (br_scalar)fabs(v1->comp[C_Z]);
    z2 = (br_scalar)fabs(v2->comp[C_Z]);

    if (z0 > z1) {
        zt = z0;
        z0 = z1;
        z1 = zt;
    }

    if (z0 > z2) {
        zt = z0;
        z0 = z2;
        z2 = zt;
    }

    if (z1 > z2) {
        zt = z1;
        z1 = z2;
        z2 = zt;
    }

    if (z0 > (br_scalar)fabs(rend.subdivide_threshold * z2)) {
        return 0;
    }

    return 1;
#else
    ASM_PROLOGUE
    __asm {
        mov eax, v0
        mov ebx, v1
        mov ecx, v2
        mov eax, [eax + 4 * C_Z]
        mov ebx, [ebx + 4 * C_Z]
        mov ecx, [ecx + 4 * C_Z]
        and eax, 0x7fffffff
        and ebx, 0x7fffffff
        and ecx, 0x7fffffff
        xor edx, edx
        cmp ebx, eax
        rcl edx, 1
        cmp ecx, eax
        rcl edx, 1
        cmp ecx, ebx
        rcl edx, 1
        fld rend.subdivide_threshold
        mov eax, sort_table[edx * 4 + 6 * 4]
        mov ebx, sort_table[edx * 4 + 3 * 4]
        mov eax, ss:[eax + ebp + 8] /* v0[eax] */
        mov ebx, ss:[ebx + ebp + 8] /* v0[ebx] */
        fmul dword ptr [eax + 4 * C_Z]
        fstp temp
        mov eax, temp
        mov ebx, [ebx + 4 * C_Z]
        and eax, 0x7fffffff
        and ebx, 0x7fffffff
        cmp eax, ebx
        jge subdivide
        mov eax, 0
    }
    ASM_EPILOGUE
subdivide:
    __asm mov eax, 1
    ASM_EPILOGUE
#endif
}

static br_uint_32 OUTCODE_ORDINATE(br_uint_32 lValue, br_uint_32 rValue, br_uint_32* tableName1) {
#if 0
    br_uint_32 ldown = lValue & 0x7fffffff;
    br_uint_32 rdown = rValue & 0x7fffffff;
#endif
    br_uint_32 idx =
      (rValue & 0x80000000) / 2
    | (lValue & 0x80000000)
    | (rValue - lValue) / 8
    | ((lValue - rValue) & 0x80000000) / 4;
    return tableName1[idx >> 28];
}

// FUNCTION: CARMA2_HW 0x0054c7ef
// FUNCTION: CARMA2_SW 0x00547e8f
// FUNCTION: CARMA2_CHEAT 0x005523df
void C2_MATCHING_NAKED C2_HOOK_CDECL averageVertices(br_soft_renderer* renderer, brp_vertex* dest1, brp_vertex* dest2, brp_vertex* dest3, brp_vertex* src1, brp_vertex* src2, brp_vertex* src3) {
#ifndef REC2_MATCHING

    COMPUTE_COMPONENT_MID_POINT_VALUES(C_X);
    COMPUTE_COMPONENT_MID_POINT_VALUES(C_Y);
    COMPUTE_COMPONENT_MID_POINT_VALUES(C_Z);
    COMPUTE_COMPONENT_MID_POINT_VALUES(C_W);

    COMPUTE_COMPONENT_MID_POINT_VALUES(C_R);
    COMPUTE_COMPONENT_MID_POINT_VALUES(C_G);
    COMPUTE_COMPONENT_MID_POINT_VALUES(C_B);

    COMPUTE_COMPONENT_MID_POINT_VALUES(C_I);
    COMPUTE_COMPONENT_MID_POINT_VALUES(C_U);
    COMPUTE_COMPONENT_MID_POINT_VALUES(C_V);

    dest1->flags = OUTCODES_NOT
            | OUTCODE_ORDINATE(dest1->comp_i[C_X], dest1->comp_i[C_W], rightLeftTable)
            | OUTCODE_ORDINATE(dest1->comp_i[C_Y], dest1->comp_i[C_W], topBottomTable)
            | OUTCODE_ORDINATE(dest1->comp_i[C_Z], dest1->comp_i[C_W], hitherYonTable);

    dest2->flags = OUTCODES_NOT
            | OUTCODE_ORDINATE(dest2->comp_i[C_X], dest2->comp_i[C_W], rightLeftTable)
            | OUTCODE_ORDINATE(dest2->comp_i[C_Y], dest2->comp_i[C_W], topBottomTable)
            | OUTCODE_ORDINATE(dest2->comp_i[C_Z], dest2->comp_i[C_W], hitherYonTable);

    dest3->flags = OUTCODES_NOT
            | OUTCODE_ORDINATE(dest3->comp_i[C_X], dest3->comp_i[C_W], rightLeftTable)
            | OUTCODE_ORDINATE(dest3->comp_i[C_Y], dest3->comp_i[C_W], topBottomTable)
            | OUTCODE_ORDINATE(dest3->comp_i[C_Z], dest3->comp_i[C_W], hitherYonTable);

    if (scache.user_clip_active) {
        int i;

        /* VERIFYME: this is different from Carmageddon II and BRender sources  */

        for (i = 0; i < BR_ASIZE(renderer->state.clip); i++) {
            soft_state_clip* clip;
            br_scalar dot;

            clip = &renderer->state.clip[i];
            if (clip->type != BRT_PLANE) {
                continue;
            }

            dot = BrVector4Dot((br_vector4*)&dest1->comp[C_X], &clip->plane);
            if (dot < 0) {
                dest1->flags ^= (OUTCODE_USER | OUTCODE_N_USER) << (BR_ASIZE(renderer->state.clip) - i - 1);
            }

            dot = BrVector4Dot((br_vector4*)&dest2->comp[C_X], &clip->plane);
            if (dot < 0) {
                dest2->flags ^= (OUTCODE_USER | OUTCODE_N_USER) << (BR_ASIZE(renderer->state.clip) - i - 1);
            }

            dot = BrVector4Dot((br_vector4*)&dest3->comp[C_X], &clip->plane);
            if (dot < 0) {
                dest3->flags ^= (OUTCODE_USER | OUTCODE_N_USER) << (BR_ASIZE(renderer->state.clip) - i - 1);
            }
        }
    }
    if (!(dest1->flags & OUTCODES_ALL) && !(dest2->flags & OUTCODES_ALL) && !(dest3->flags & OUTCODES_ALL)) {
        br_scalar one_div_w1 = dest2->comp[C_W] * dest3->comp[C_W]; /* = w2 * w3 */
        br_scalar one_div_w2 = dest1->comp[C_W] * dest3->comp[C_W]; /* = w1 * w3 */
        br_scalar one_div_w3 = dest1->comp[C_W] * dest2->comp[C_W]; /* = w1 * w2 */
        br_scalar w1w2w3 = 1.f / (dest1->comp[C_W] * one_div_w1); /* 1 / ( w1 * w2 * w3) */

        one_div_w1 *= w1w2w3; /* (w2 * w3) * 1 / ( w1 * w2 * w3) = 1 / w1 */
        one_div_w2 *= w1w2w3; /* (w1 * w3) * 1 / ( w1 * w2 * w3) = 1 / w2 */
        one_div_w3 *= w1w2w3; /* (w1 * w2) * 1 / ( w1 * w2 * w3) = 1 / w3 */

        PROJECT_COMPONENT(C_X, C_SX);
        PROJECT_COMPONENT(C_Y, C_SY);
        PROJECT_COMPONENT(C_Z, C_SZ);
        return;
    }
    TEST_AND_PROJECT_VERTEX(dest1);
    TEST_AND_PROJECT_VERTEX(dest2);
    TEST_AND_PROJECT_VERTEX(dest3);
#else
    ASM_PROLOGUE
    __asm {
        mov edi, src2
        mov esi, src3
        mov ecx, dest3
        mov edx, src1
        mov eax, dest1
        mov ebx, dest2
    }
    ASM_COMPUTE_COMPONENT_MID_POINT_VALUES(C_X)
    ASM_COMPUTE_COMPONENT_MID_POINT_VALUES(C_Y)
    ASM_COMPUTE_COMPONENT_MID_POINT_VALUES(C_Z)
    ASM_COMPUTE_COMPONENT_MID_POINT_VALUES(C_W)
    ASM_COMPUTE_COMPONENT_MID_POINT_VALUES(C_R)
    ASM_COMPUTE_COMPONENT_MID_POINT_VALUES(C_G)
    ASM_COMPUTE_COMPONENT_MID_POINT_VALUES(C_B)
    ASM_COMPUTE_COMPONENT_MID_POINT_VALUES(C_I)
    ASM_COMPUTE_COMPONENT_MID_POINT_VALUES(C_U)
    ASM_COMPUTE_COMPONENT_MID_POINT_VALUES(C_V)
    ASM_OUTCODE_VERTEX(dest1)
    ASM_OUTCODE_VERTEX(dest2)
    ASM_OUTCODE_VERTEX(dest3)
    __asm {
        push ebp
        mov ecx, dest3
        mov eax, dest1
        mov ebx, dest2
        mov ebp, renderer
        mov edx, scache.user_clip_active
        mov edi, MAX_STATE_CLIP_PLANES - 1
        test edx, edx
        jz clip_done
    }
clip_plane:
    __asm {
        lea ebp, [ebp + br_soft_renderer.state.clip + MAX_STATE_CLIP_PLANES * TYPE soft_state_clip]
        cmp esi, BRT_PLANE
        jne clip_next
        lea edx, [ebp + soft_state_clip.plane]
    }
    ASM_CLIP_VERTEX(eax, clip_1)
clip_1:
    ASM_CLIP_VERTEX(ebx, clip_1)
    ASM_CLIP_VERTEX(ecx, clip_1)
clip_next:
    __asm {
        sub ebp, TYPE soft_state_clip
        dec edi
        jge clip_plane
    }
clip_done:
    __asm {
        mov edx, [eax]
        pop ebp
        mov edi, [ebx]
        mov esi, [ecx]
        mov ebp, renderer
        test edx, OUTCODES_ALL
        jnz selective_projection
        test edi, OUTCODES_ALL
        jnz selective_projection
        test esi, OUTCODES_ALL
        jnz selective_projection
    }
    ASM_PROJECTION_DIVIDE
    ASM_COMPLETE_PROJECTION
    ASM_EPILOGUE
selective_projection:
    ASM_TEST_AND_PROJECT_VERTEX(eax, done_0)
done_0:
    ASM_TEST_AND_PROJECT_VERTEX(ebx, done_1)
done_1:
    ASM_TEST_AND_PROJECT_VERTEX(ecx, done_2)
done_2:
    ASM_EPILOGUE
#endif
}
