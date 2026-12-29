/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef REC2_REC2_MACROS_H
#define REC2_REC2_MACROS_H

#define REC2_UNREACHABLE()  abort()

#define REC2_BUG_ON(condition) ((void)sizeof(char[1 - 2*!!(condition)]))

#define REC2_ASIZE(ARR)  ((sizeof(ARR))/sizeof(*(ARR)))

#define REC2_ALIGN(VALUE, N) (((VALUE) + (N) - 1) & ~((N) - 1))

#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define REC2_SQR(A) ((A) * (A))

#define DEG_TO_RAD(degrees) ((degrees)*3.141592653589793 / 180.0)

#define REC2_RGB555_B(X) ((X) & 0x1f)
#define REC2_RGB888_R(X) (((X) >> 16) & 0xff)
#define REC2_RGB888_G(X) (((X) >>  8) & 0xff)
#define REC2_RGB888_B(X) (((X) >>  0) & 0xff)
#define REC2_CLAMP(X, LOWER, UPPER) (((X) < (LOWER)) ? (LOWER) : (((X) > (UPPER)) ? (UPPER) : (X)))

#define V11MODEL(model) (((v11model*)model->prepared))

#define ACTOR_AS_CAMERA(A) ((br_camera*)(A)->type_data)

#define WORLD_SCALE 6.9f
#define WORLD_SCALE_D 6.9
#define GRAVITY_D 9.8

#define GROOVE_FUNK_MAX_PER_CAR 36
#define REC2_PI 3.141592653589793
#define REC2_PI_F 3.141592653589793f
#define REC2_TAU (2 * REC2_PI)
#define REC2_TAU_F (2 * REC2_PI_F)
#define REC2_PI_OVER_2   1.57079632679489661923
#define REC2_3PI_OVER_2  4.71238898038468985769

#define Vector2Equals(V1, V2) \
((V1)->v[0] == (V2)->v[0] && (V1)->v[1] == (V2)->v[1])
#define Vector2DistanceSquared(V1, V2) \
    ((((V1)->v[0] - (V2)->v[0])) * (((V1)->v[0] - (V2)->v[0])) + (((V1)->v[1] - (V2)->v[1])) * (((V1)->v[1] - (V2)->v[1])))
#define Vector3Equals(V1, V2) \
    ((V1)->v[0] == (V2)->v[0] && (V1)->v[1] == (V2)->v[1] && (V1)->v[2] == (V2)->v[2])
#define Vector3EqualElements(V, A, B, C) \
    ((V)->v[0] == (A) && (V)->v[1] == (B) && (V)->v[2] == (C))
#define Vector3IsZero(V) Vector3EqualElements((V), 0.f, 0.f, 0.f)
#define Vector3Average(V, V1, V2) do {                \
        (V)->v[0] = 0.5f * ((V1)->v[0] + (V2)->v[0]); \
        (V)->v[1] = 0.5f * ((V1)->v[1] + (V2)->v[1]); \
        (V)->v[2] = 0.5f * ((V1)->v[2] + (V2)->v[2]); \
    } while (0)
#define Vector3Div(V, V1, V2) do {             \
        (V)->v[0] = (V1)->v[0] / (V2)->v[0];   \
        (V)->v[1] = (V1)->v[1] / (V2)->v[1];   \
        (V)->v[2] = (V1)->v[2] / (V2)->v[2];   \
    } while (0)
#define Vector3DistanceSquared(V1, V2) \
    ((((V1)->v[0] - (V2)->v[0])) * (((V1)->v[0] - (V2)->v[0])) + (((V1)->v[1] - (V2)->v[1])) * (((V1)->v[1] - (V2)->v[1])) + (((V1)->v[2] - (V2)->v[2])) * (((V1)->v[2] - (V2)->v[2])))
#define Vector3Lerp(D, V1, V2, S) do {                          \
        (D)->v[0] = (V1)->v[0] * (S) + (V2)->v[0] * (1 - (S));  \
        (D)->v[1] = (V1)->v[1] * (S) + (V2)->v[1] * (1 - (S));  \
        (D)->v[2] = (V1)->v[2] * (S) + (V2)->v[2] * (1 - (S));  \
    } while (0)
#define Vector3Distance(V1, V2) sqrtf(Vector3DistanceSquared((V1), (V2)))
#define TEXT_TO_NUMBER_1(S) ((S)[0] - '0')
#define TEXT_TO_NUMBER_2(S) (10 * TEXT_TO_NUMBER_1(S) + TEXT_TO_NUMBER_1((S)+1))
#define TEXT_TO_NUMBER_3(S) (10 * TEXT_TO_NUMBER_2(S) + TEXT_TO_NUMBER_1((S)+2))
#define TEXT_TO_NUMBER_4(S) (10 * TEXT_TO_NUMBER_3(S) + TEXT_TO_NUMBER_1((S)+3))

#define VEHICLE_TYPE_FROM_ID(id) ((tVehicle_type)(id >> 8))
#define VEHICLE_INDEX_FROM_ID(id) (id & 0xff)

#define RGB565_TO_BACKSCREEN_COLOUR(R5, G6, B5) (gBack_screen->type == BR_PMT_RGB_565 ? (((R5) << 11) | ((G6) << 5) | (B5)) : (((R5) << 10) | (((G6) >> 1) << 5) | (B5)))

#define MIN_MESSAGES_CAPACITY 200
#define MID_MESSAGES_CAPACITY 200
#define MAX_MESSAGES_CAPACITY 200

#endif // REC2_REC2_MACROS_H
