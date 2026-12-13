/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "otable.h"

#include "custsupt.h"
#include "dbsetup.h"

#include "core/std/brstdlib.h"
#include "core/fw/resource.h"

#include "c2_stdlib.h"

/* FIXME: BRender has these in its public order.h; softrend/zsrmacro.h has a copy */
enum {
    BR_SORT_AVERAGE = 0x0001,
    BR_SORT_MIN = 0x0002,
    BR_SORT_MAX = 0x0003,
    BR_SORT_FIRST_VERTEX = 0x0004
};

// FUNCTION: CARMA2_HW 0x00526300
// FUNCTION: CARMA2_SW 0x005219a0
// FUNCTION: CARMA2_CHEAT 0x0052bef0
br_order_table* C2_HOOK_CDECL BrZsOrderTableAllocate(br_uint_16 size, br_uint_32 flags, br_uint_16 type) {
    br_order_table* order_table;

    C2_HOOK_BUG_ON(sizeof(br_order_table) != 36);

    order_table = BrResAllocate(v1db.res, sizeof(br_order_table), BR_MEMORY_ORDER_TABLE);
    order_table->table = BrResAllocate(order_table, size * sizeof(br_primitive*), BR_MEMORY_ORDER_TABLE);
    order_table->size = size;
    order_table->next = NULL;
    order_table->flags = flags;
    order_table->type = type;
    order_table->visits = 0;
    order_table->min_z = 0.0f;
    order_table->max_z = 0.0f;
    order_table->sort_z = 0.0f;
    order_table->scale = 0.0f;
    return order_table;
}

// FUNCTION: CARMA2_HW 0x00526370
// FUNCTION: CARMA2_SW 0x00521a10
// FUNCTION: CARMA2_CHEAT 0x0052bf60
void C2_HOOK_CDECL BrZsOrderTableFree(br_order_table* order_table) {

    BrResFree(order_table);
}

// FUNCTION: CARMA2_HW 0x00526380
// FUNCTION: CARMA2_SW 0x00521a20
// FUNCTION: CARMA2_CHEAT 0x0052bf70
br_order_table* C2_HOOK_CDECL BrZsActorOrderTableSet(br_actor* actor, br_order_table* order_table) {

    actor->render_data = order_table;
    return order_table;
}

// FUNCTION: CARMA2_HW 0x00526390
// FUNCTION: CARMA2_SW 0x00521a30
// FUNCTION: CARMA2_CHEAT 0x0052bf80
br_order_table* C2_HOOK_CDECL BrZsActorOrderTableGet(br_actor* actor) {

    return actor->render_data;
}

// FUNCTION: CARMA2_HW 0x005263a0
// FUNCTION: CARMA2_SW 0x00521a40
// FUNCTION: CARMA2_CHEAT 0x0052bf90
br_order_table* C2_HOOK_CDECL BrZsOrderTableClear(br_order_table* order_table) {

    BrMemSet(order_table->table, 0, order_table->size * sizeof(br_primitive*));
    return order_table;
}

// FUNCTION: CARMA2_HW 0x005263c0
// FUNCTION: CARMA2_SW 0x00521a60
// FUNCTION: CARMA2_CHEAT 0x0052bfb0
void C2_HOOK_CDECL BrZsOrderTablePrimitiveInsert(br_order_table* order_table, br_primitive* primitive, br_uint_16 bucket) {

    primitive->next = order_table->table[bucket];
    order_table->table[bucket] = primitive;
}

// FUNCTION: CARMA2_HW 0x005263f0
// FUNCTION: CARMA2_SW 0x00521a90
// FUNCTION: CARMA2_CHEAT 0x0052bfe0
br_uint_16 C2_HOOK_CDECL BrZsPrimitiveBucketSelect(br_scalar* z, br_uint_16 type, br_scalar min_z, br_scalar max_z, br_uint_16 size, br_uint_16 sort_type) {
    br_uint_16 bucket;
    br_scalar zprim;
    br_scalar range;
    br_scalar scale;

#ifdef BRENDER_FIX_BUGS
    zprim = 0.f;
#endif

    switch (type) {
    case BRT_TRIANGLE:
        zprim = z[0];
        switch (sort_type) {
        case BR_SORT_MIN:
            if (z[1] < zprim) {
                zprim = z[1];
            }
            if (z[2] < zprim) {
                zprim = z[2];
            }
            break;
        case BR_SORT_MAX:
            if (z[1] > zprim) {
                zprim = z[1];
            }
            if (z[2] > zprim) {
                zprim = z[2];
            }
            break;
        case BR_SORT_AVERAGE:
            zprim = zprim + (z[2] + z[1]);
            zprim = zprim * BR_SCALAR(1.0 / 3.0);
            break;
        case BR_SORT_FIRST_VERTEX:
            break;
        }
        break;
    case BRT_LINE:
        zprim = z[0];
        switch (sort_type) {
        case BR_SORT_MIN:
            if (z[1] < zprim) {
                zprim = z[1];
            }
            break;
        case BR_SORT_MAX:
            if (z[1] > zprim) {
                zprim = z[1];
            }
            break;
        case BR_SORT_AVERAGE:
            zprim = zprim + z[1];
            zprim = zprim * BR_SCALAR(1.0 / 2.0);
            break;
        case BR_SORT_FIRST_VERTEX:
            break;
        }
        break;
    case BRT_POINT:
        zprim = z[0];
        break;
    }

    range = max_z - min_z;
    if (range > BR_SCALAR(0.001)) {
        scale = (br_scalar)size / range;
    } else {
        scale = BR_SCALAR(1.0 / 0.001);
    }

    zprim = zprim - min_z;
    if (zprim < BR_SCALAR(0.0)) {
        zprim = BR_SCALAR(0.0);
    }
    bucket = (br_uint_16)(int)(scale * zprim);
    if (bucket >= size) {
        bucket = size - 1;
    }
    return bucket;
}

// FUNCTION: CARMA2_HW 0x00526560
// FUNCTION: CARMA2_SW 0x00521c00
// FUNCTION: CARMA2_CHEAT 0x0052c150
void C2_HOOK_CDECL BrZsOrderTablePrimaryEnable(br_order_table* order_table) {

    if (order_table == NULL) {
        order_table = v1db.default_order_table;
    }
    v1db.primary_order_table = order_table;
}

// FUNCTION: CARMA2_HW 0x00526580
// FUNCTION: CARMA2_SW 0x00521c20
// FUNCTION: CARMA2_CHEAT 0x0052c170
void C2_HOOK_CDECL BrZsOrderTablePrimaryDisable(void) {

    v1db.primary_order_table = NULL;
}

// FUNCTION: CARMA2_HW 0x00526590
// FUNCTION: CARMA2_SW 0x00521c30
// FUNCTION: CARMA2_CHEAT 0x0052c180
void C2_HOOK_STDCALL InsertOrderTableList(br_order_table* order_table) {
    br_order_table* previous_table;
    br_order_table* current_table;

    if (order_table == v1db.primary_order_table) {
        return;
    }

    if (v1db.order_table_list == NULL) {
        v1db.order_table_list = order_table;
        order_table->next = NULL;
        return;
    }
    if (v1db.order_table_list->sort_z < order_table->sort_z) {
        order_table->next = v1db.order_table_list;
        v1db.order_table_list = order_table;
        return;
    }
    current_table = v1db.order_table_list->next;
    previous_table = v1db.order_table_list;
    while (current_table != NULL && !(current_table->sort_z < order_table->sort_z)) {
        previous_table = current_table;
        current_table = current_table->next;
    }
    previous_table->next = order_table;
    order_table->next = current_table;
}

// FUNCTION: CARMA2_HW 0x00526600
// FUNCTION: CARMA2_SW 0x00521ca0
// FUNCTION: CARMA2_CHEAT 0x0052c1f0
void C2_HOOK_STDCALL SetOrderTableBounds(br_bounds* bounds, br_order_table* order_table) {
    br_uint_32 i;
    br_scalar element;
    br_scalar a;
    br_scalar b;
    br_scalar min_z;
    br_scalar max_z;
    br_vector3* min;
    br_vector3* max;

    if((order_table->flags & 0x1) || ((order_table->flags & 0x2) && order_table->visits==1)) {
        min = &bounds->min;
        max = &bounds->max;
        BrModelToScreenQuery(&v1db.model_to_screen);
        min_z = max_z = v1db.model_to_screen.m[3][3];

        for (i = 0; i < 3; i++) {
            element = v1db.model_to_screen.m[i][3];
            if (element > 0.0f) {
                a = max->v[i];
                b = min->v[i];
            } else {
                a = min->v[i];
                b = max->v[i];
            }
            min_z += element * b;
            max_z += element * a;
        }
        order_table->min_z = min_z;
        order_table->max_z = max_z;
    }
    SetOrderTableRange(order_table);
}

// FUNCTION: CARMA2_HW 0x005266f0
// FUNCTION: CARMA2_SW 0x00521d90
// FUNCTION: CARMA2_CHEAT 0x0052c2e0
void C2_HOOK_STDCALL SetOrderTableRange(br_order_table* order_table) {
    br_scalar range;

    range = order_table->max_z - order_table->min_z;
    if (range > 0.001f) {
        order_table->scale = ((float) order_table->size) / range;
    } else {
        order_table->scale = 1000.0f;
    }
    if ((order_table->flags & 0x8) != 0) {
        order_table->sort_z = order_table->min_z;
    } else {
        if ((order_table->flags & 0x10) != 0){
            order_table->sort_z = order_table->max_z;
        } else {
            if ((order_table->flags & 0x20) != 0) {
                float scaled_range = 0.5f * range;

                order_table->sort_z = order_table->min_z + scaled_range;
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x00526770
// FUNCTION: CARMA2_SW 0x00521e10
// FUNCTION: CARMA2_CHEAT 0x0052c360
void C2_HOOK_STDCALL RenderOrderTableList(void) {
    br_order_table* order_table;

    order_table = v1db.order_table_list;
    while (order_table != NULL) {
        ((br_geometry_v1_buckets*)v1db.format_buckets)->dispatch->_render((br_geometry_v1_buckets *)v1db.format_buckets, v1db.renderer, order_table->table, order_table->size);
        order_table->visits = 0;
        order_table = order_table->next;
    }
}

// FUNCTION: CARMA2_HW 0x005267b0
// FUNCTION: CARMA2_SW 0x00521e50
// FUNCTION: CARMA2_CHEAT 0x0052c3a0
void C2_HOOK_STDCALL RenderPrimaryOrderTable(void) {
    br_uint_16 m;
    br_uint_16 size;
    br_scalar bucket_size;
    br_scalar min_z;
    br_scalar max_z;
    br_primitive** bucket;
    br_order_table* order_table;

    if (v1db.primary_order_table->visits == 0) {
        RenderOrderTableList();
        return;
    }

    min_z = v1db.primary_order_table->min_z;
    max_z = v1db.primary_order_table->max_z;
    size = v1db.primary_order_table->size;
    bucket = v1db.primary_order_table->table + (size - 1);

    order_table = v1db.order_table_list;
    while (order_table!=NULL) {
        if (order_table->sort_z < max_z) {
            break;
        }
        ((br_geometry_v1_buckets*)v1db.format_buckets)->dispatch->_render((br_geometry_v1_buckets *)v1db.format_buckets, v1db.renderer, order_table->table, order_table->size);
        order_table->visits = 0;
        order_table=order_table->next;
    }
    bucket_size = (float)(max_z - min_z) / (float)size;

    for (m = 0; m < size; m++, bucket--) {
        if (*bucket != NULL) {
            ((br_geometry_v1_buckets*)v1db.format_buckets)->dispatch->_render((br_geometry_v1_buckets *)v1db.format_buckets, v1db.renderer, bucket, 1);
        }
        max_z -= bucket_size;
        while (order_table != NULL) {
            if (order_table->sort_z < max_z) {
                break;
            }
            ((br_geometry_v1_buckets*)v1db.format_buckets)->dispatch->_render((br_geometry_v1_buckets *)v1db.format_buckets, v1db.renderer, order_table->table, order_table->size);
            order_table->visits = 0;
            order_table=order_table->next;
        }
    }
    while (order_table != NULL) {
        ((br_geometry_v1_buckets*)v1db.format_buckets)->dispatch->_render((br_geometry_v1_buckets *)v1db.format_buckets, v1db.renderer, order_table->table, order_table->size);
        order_table->visits = 0;
        order_table = order_table->next;
    }

	v1db.primary_order_table->visits=0;
}
