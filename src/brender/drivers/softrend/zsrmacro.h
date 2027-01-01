/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2027 rec2 developers
 */

#ifndef SOFTREND_ZSRMACRO_H
#define SOFTREND_ZSRMACRO_H

#include "types.h"

enum {
    BR_SORT_AVERAGE             = 0x0001,
    BR_SORT_MIN                 = 0x0002,
    BR_SORT_MAX                 = 0x0003,
    BR_SORT_FIRST_VERTEX        = 0x0004
};

#define VIEW_Z(v) ((v)->comp[C_W])

#define SORT_VALUE_TRIANGLE(type, v0, v1, v2) do {          \
        zprim = VIEW_Z(v0);                                 \
        switch (type) {                                     \
        case BR_SORT_AVERAGE:                               \
            zprim += VIEW_Z(v1) + VIEW_Z(v2);               \
            zprim *= 1.f / 3.f;                             \
            break;                                          \
        case BR_SORT_MIN:                                   \
            if (VIEW_Z(v1) < zprim) { zprim = VIEW_Z(v1); } \
            if (VIEW_Z(v2) < zprim) { zprim = VIEW_Z(v2); } \
            break;                                          \
        case BR_SORT_MAX:                                   \
            if (VIEW_Z(v1) > zprim) { zprim = VIEW_Z(v1); } \
            if (VIEW_Z(v2) > zprim) { zprim = VIEW_Z(v2); } \
            break;                                          \
        case BR_SORT_FIRST_VERTEX:                          \
            break;                                          \
        }                                                   \
    } while(0)

#define INSERT_PRIMITIVE_FIRST_BUCKET(ot, prim, depth) do { \
        (prim)->next=(ot)->table[0];                        \
        (ot)->table[0]=(prim);                              \
    } while(0)

#ifdef BRENDER_FIX_BUGS
/*
 * An out-of-range depth (a BR_MATF_FORCE_BACK material sorts at BR_SCALAR_MAX) can convert
 * to INT_MIN, which the upper clamp cannot see: table[INT_MIN] indexes below the table.
 * On 32-bit x86 the address wraps to bucket 0, so clamp to that.
 */
#define INSERT_PRIMITIVE_HEAD(ot, prim, depth) do {         \
        int bucket;                                         \
        (depth)=(depth)-(ot)->min_z;                        \
        if ((depth) < 0.0f) {                               \
            bucket = 0;                                     \
        } else {                                            \
            bucket = (int)((ot)->scale * (depth));          \
            if (bucket < 0) {                               \
                bucket = 0;                                 \
            } else if (bucket >= (ot)->size) {              \
                bucket = (ot)->size - 1;                    \
            }                                               \
        }                                                   \
        (prim)->next = (ot)->table[bucket];                 \
        (ot)->table[bucket] = (prim);                       \
    } while(0)
#else
#define INSERT_PRIMITIVE_HEAD(ot, prim, depth) do {         \
        int bucket;                                         \
        (depth)=(depth)-(ot)->min_z;                        \
        if ((depth) < 0.f) {                                \
            bucket = 0;                                     \
        } else {                                            \
            bucket = (int)((ot)->scale * (depth));          \
            if (bucket >= (ot)->size) {                     \
                bucket = (ot)->size - 1;                    \
            }                                               \
        }                                                   \
        (prim)->next = (ot)->table[bucket];                 \
        (ot)->table[bucket] = (prim);                       \
    } while(0)
#endif


#define INSERT_PRIMITIVE(ot, prim, depth) do {              \
        if ((ot)->flags & 0x4) {                            \
            INSERT_PRIMITIVE_FIRST_BUCKET(ot,prim,depth);   \
        } else {                                            \
            INSERT_PRIMITIVE_HEAD(ot,prim,depth);           \
        }                                                   \
    } while(0)

#define SORT_VALUE_EDGE(type,z0,z1) do {                    \
        zprim = VIEW_Z(z0);                                 \
        switch (type) {                                     \
        case BR_SORT_AVERAGE:                               \
            zprim += VIEW_Z(z1);                            \
            zprim *= 1.f / 2.f;                             \
            break;                                          \
        case BR_SORT_MIN:                                   \
            if (VIEW_Z(z1) < zprim) { zprim = VIEW_Z(z1); } \
            break;                                          \
        case BR_SORT_MAX:                                   \
            if (VIEW_Z(z1) > zprim) { zprim = VIEW_Z(z1); } \
            break;                                          \
        case BR_SORT_FIRST_VERTEX:                          \
            break;                                          \
        }                                                   \
    } while (0)

#define SORT_VALUE_POINT(type, z0) zprim = VIEW_Z(v0)

#endif /* SOFTREND_ZSRMACRO_H */
