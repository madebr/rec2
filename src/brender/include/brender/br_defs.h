/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef BR_DEFS_H
#define BR_DEFS_H

// Inspired by BRender SDK includes  (https://rr2000.cwaboard.co.uk/R4/BRENDER/BRENDER.zip)

#include <c2_math.h> // sqrtf

#define PI 3.14159265358979323846
#define TAU 6.283185307179586

#define PI_F 3.14159265358979323846f
#define TAU_F 6.283185307179586f

#define BR_ONE_LS 	65536 /* (1<<16) */

#define BR_MAC2(A, B, C, D) ((A) * (B) + (C) * (D))
#define BR_MAC3(a, b, c, d, e, f) ((a) * (b) + (c) * (d) + (e) * (f))
#define BR_MAC4(a, b, c, d, e, f, g, h) ((a) * (b) + (c) * (d) + (e) * (f) + (g) * (h))
#define BR_SQR2(a, b) BR_MAC2((a), (a), (b), (b))
#define BR_SQR3(a, b, c) BR_MAC3((a), (a), (b), (b), (c), (c))

#define BrAngleToRadian(a) ((br_scalar)((a) * (PI / 32768.0)))      // a * 0.00009587379924285257
#define BrRadianToAngle(r) ((br_angle)(long)((r) * (32768.0 / PI))) // r * 10430.378350470453
#define BrRadianToDegree(r) ((r) * (180.0 / PI))                    // r * 57.29577951308232

#define BrFixedToScalar(f)	((br_scalar)((f)/(float)BR_ONE_LS))
#define BrScalarToFixed(s)	(br_fixed_ls)((s)*(br_scalar)BR_ONE_LS)

#define BR_VECTOR3(a, b, c) \
    { a, b, c }

#define BR_VECTOR4(a, b, c, d) \
    { a, b, c, d }

#define BR_COLOUR_RGB(r, g, b) \
    ((((unsigned int)(r)) << 16) | (((unsigned int)(g)) << 8) | ((unsigned int)(b)))
#define BR_ALPHA(C) ((C) >> 24)
#define BR_RED(C) (((C) >> 16) & 0xff)
#define BR_GRN(C) (((C) >>  8) & 0xff)
#define BR_BLU(C) (((C) >>  0) & 0xff)

#define BR_ANGLE_DEG(deg) ((br_angle)((deg)*182))
#define BR_ANGLE_RAD(rad) ((br_angle)((rad)*10430))

#define BrDegreeToRadian(d) ((br_scalar)((d) * (PI / 180.0)))

#ifdef REC2_MATCHING
#define BrDegreeToAngle(d) ((br_angle)(long)((d) * (65536.0 / 360.0))) // "d * 182.044444444"
#else
#define BrDegreeToAngle(d) ((br_angle)(long)((d) * (65536.0f / 360.0f))) // "d * 182.044444444"
#endif
#define BrAngleToDegrees(a) ((float)(long)((a) * (360.0f / 65536.0f))) // "d * 0.0054931640625"

#define BR_SCALAR(x) ((br_scalar)(x))

#define BR_COLOUR_RGBA(r, g, b, a) \
    ((((br_colour)(a)) << 24) | (((br_colour)(r)) << 16) | (((br_colour)(g)) << 8) | ((br_colour)(b)))

#define BR_COLOUR_RED(c) ((c >> 16) & 0xff)
#define BR_COLOUR_GRN(c) ((c >>  8) & 0xff)
#define BR_COLOUR_BLU(c) ((c >>  0) & 0xff)

#define BR_MUL(a, b) ((a) * (b))
#define BR_SQR(a) ((a) * (a))
#define BR_DIV(a, b) ((a) / (b))
#define BR_ADD(a, b) ((a) + (b))
#define BR_SUB(a, b) ((a) - (b))
#define BR_NEG(a) (-(a))
#define BR_MULDIV(a, b, c) ((a) * (b) / (c))
#define BR_CONST_MUL(a, b) ((a) * (b))
#define BR_CONST_DIV(a, b) ((a) / (b))
#define BrIntToScalar(i) ((br_scalar)(i))
#define BrAngleToDegree(a) ((br_scalar)((a) * (180.0 / 32768.0)))
#define BR_LENGTH2(a, b) ((br_scalar)sqrt((a) * (a) + (b) * (b)))
#define BR_LENGTH3(a, b, c) ((br_scalar)sqrt((a) * (a) + (b) * (b) + (c) * (c)))
#define BR_LENGTH4(a, b, c, d) ((br_scalar)sqrt((a) * (a) + (b) * (b) + (c) * (c) + (d) * (d)))
#define BR_SQRT(a) ((br_scalar)sqrt(a))
#define BR_RCP(x) ((br_scalar)(1.0 / (x)))
#define BR_SCALAR_EPSILON 1.192092896e-7f
#define BR_SCALAR_MAX 3.402823466e+38f
#define BR_SCALAR_MIN (-3.402823466e+38f)

#define BR_SIMPLEHEAD(l) (void*)(((br_simple_list*)(l))->head)
#define BR_SIMPLENEXT(n) (void*)(((br_simple_node*)(n))->next)
#define BR_FOR_SIMPLELIST(list, ptr) for ((ptr) = BR_SIMPLEHEAD(list); (ptr); (ptr) = BR_SIMPLENEXT(ptr))
#define BR_SIMPLEREMOVE(n) ((void*)BrSimpleRemove((br_simple_node*)(n)))

#define V_X 0
#define V_Y 1
#define V_Z 2
#define V_W 3

#define BR_FONTF_PROPORTIONAL 1

#define BR_SIN(a)  sinf(BrAngleToRadian(a))
#define BR_COS(a)  cosf(BrAngleToRadian(a))
#define BR_TAN(a)  tanf(BrAngleToRadian(a))
#define BR_ASIN(a) BrRadianToAngle(asin(a))
#define BR_ACOS(a) BrRadianToAngle(acos(a))
#define BR_ATAN2(a, b) BrRadianToAngle(atan2((a), (b)))
#define BR_ATAN2FAST(a, b) BrRadianToAngle(atan2((a), (b)))

#define BR_ASIZE(a) (sizeof(a) / sizeof((a)[0]))

#endif /* BR_DEFS_H */
