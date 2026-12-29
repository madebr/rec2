/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "regsupt.h"

#include "dbsetup.h"
#include "prepmap.h"
#include "prepmatl.h"
#include "prepmesh.h"
#include "preptab.h"

#include "core/fw/register.h"

// FUNCTION: CARMA2_HW 0x0051ed00
// FUNCTION: CARMA2_SW 0x0051a3a0
// FUNCTION: CARMA2_CHEAT 0x005248f0
br_model* C2_HOOK_CDECL BrModelAdd(br_model* model) {

    BrRegistryAdd(&v1db.reg_models, model);
    BrModelUpdate(model, BR_MODU_ALL);
    return model;
}

// FUNCTION: CARMA2_HW 0x0051ed30
// FUNCTION: CARMA2_SW 0x0051a3d0
// FUNCTION: CARMA2_CHEAT 0x00524920
br_model* C2_HOOK_CDECL BrModelRemove(br_model* model) {

    BrModelClear(model);
    return BrRegistryRemove(&v1db.reg_models, model);
}

// FUNCTION: CARMA2_HW 0x0051ed50
// FUNCTION: CARMA2_SW 0x0051a3f0
// FUNCTION: CARMA2_CHEAT 0x00524940
br_model* C2_HOOK_CDECL BrModelFind(const char* pattern) {

    return BrRegistryFind(&v1db.reg_models, pattern);
}

// FUNCTION: CARMA2_HW 0x0051ed60
// FUNCTION: CARMA2_SW 0x0051a400
// FUNCTION: CARMA2_CHEAT 0x00524950
br_model_find_cbfn* C2_HOOK_CDECL BrModelFindHook(br_model_find_cbfn* hook) {
    br_model_find_cbfn* old;

    C2_HOOK_ASSERT((uintptr_t)&v1db.reg_models.find_failed_hook==(uintptr_t)0x0079f454);

    old = (br_model_find_cbfn*)v1db.reg_models.find_failed_hook;
    v1db.reg_models.find_failed_hook = (br_find_failed_cbfn*)hook;
    return old;
}

// FUNCTION: CARMA2_HW 0x0051ed70
// FUNCTION: CARMA2_SW 0x0051a410
// FUNCTION: CARMA2_CHEAT 0x00524960
br_uint_32 C2_HOOK_CDECL BrModelAddMany(br_model** items, int n) {
    int i;
    int r;

    r = 0;
    for (i = 0; i < n; i++) {

        if (BrModelAdd(*items++) != NULL) {
            r += 1;
        }
    }
    return r;
}

// FUNCTION: CARMA2_HW 0x0051edc0
// FUNCTION: CARMA2_SW 0x0051a460
// FUNCTION: CARMA2_CHEAT 0x005249b0
br_uint_32 C2_HOOK_CDECL BrModelRemoveMany(br_model** items, int n) {
    int i;
    int r = 0;

    for (i = 0; i < n; i++) {
        if (BrModelRemove(*items++) != NULL) {
            r++;
        }
    }

    return r;
}

// FUNCTION: CARMA2_HW 0x0051ee00
// FUNCTION: CARMA2_SW 0x0051a4a0
// FUNCTION: CARMA2_CHEAT 0x005249f0
br_uint_32 C2_HOOK_CDECL BrModelFindMany(const char* pattern, br_model** items, int max) {

    return BrRegistryFindMany(&v1db.reg_models, pattern, (void**)items, max);
}

// FUNCTION: CARMA2_HW 0x0051ee20
// FUNCTION: CARMA2_SW 0x0051a4c0
// FUNCTION: CARMA2_CHEAT 0x00524a10
br_uint_32 C2_HOOK_CDECL BrModelCount(const char* pattern) {

    return BrRegistryCount(&v1db.reg_models, pattern);
}

// FUNCTION: CARMA2_HW 0x0051ee30
// FUNCTION: CARMA2_SW 0x0051a4d0
// FUNCTION: CARMA2_CHEAT 0x00524a20
br_uint_32 C2_HOOK_CDECL BrModelEnum(const char* pattern, br_model_enum_cbfn* callback, void* arg) {

    return BrRegistryEnum(&v1db.reg_models, pattern, (br_enum_cbfn*)callback, arg);
}

// FUNCTION: CARMA2_HW 0x0051ee50
// FUNCTION: CARMA2_SW 0x0051a4f0
// FUNCTION: CARMA2_CHEAT 0x00524a40
br_material* C2_HOOK_CDECL BrMaterialAdd(br_material* material) {

    BrRegistryAdd(&v1db.reg_materials, material);
    BrMaterialUpdate(material, BR_MATU_ALL);
    return material;
}

// FUNCTION: CARMA2_HW 0x0051ee80
// FUNCTION: CARMA2_SW 0x0051a520
// FUNCTION: CARMA2_CHEAT 0x00524a70
br_material* C2_HOOK_CDECL BrMaterialRemove(br_material* material) {

    BrMaterialClear(material);
    return (br_material*)BrRegistryRemove(&v1db.reg_materials, material);
}

// FUNCTION: CARMA2_HW 0x0051eea0
// FUNCTION: CARMA2_SW 0x0051a540
// FUNCTION: CARMA2_CHEAT 0x00524a90
br_material* C2_HOOK_CDECL BrMaterialFind(const char* pattern) {

    return BrRegistryFind(&v1db.reg_materials, pattern);
}
//
// FUNCTION: CARMA2_HW 0x0051eeb0
// FUNCTION: CARMA2_SW 0x0051a550
// FUNCTION: CARMA2_CHEAT 0x00524aa0
br_material_find_cbfn* C2_HOOK_CDECL BrMaterialFindHook(br_material_find_cbfn* hook) {
    br_material_find_cbfn* old;

    C2_HOOK_ASSERT((uintptr_t)&v1db.reg_materials.find_failed_hook==(uintptr_t)0x0079f468);

    old = (br_material_find_cbfn*)v1db.reg_materials.find_failed_hook;
    v1db.reg_materials.find_failed_hook = (br_find_failed_cbfn*)hook;
    return old;
}

// FUNCTION: CARMA2_HW 0x0051eec0
// FUNCTION: CARMA2_SW 0x0051a560
// FUNCTION: CARMA2_CHEAT 0x00524ab0
br_uint_32 C2_HOOK_CDECL BrMaterialAddMany(br_material** items, int n) {
    int i;
    int r;

    r = 0;
    for (i = 0; i < n; i++) {
        if (BrMaterialAdd(*items++) != NULL) {
            r++;
        }
    }
    return r;
}

// FUNCTION: CARMA2_HW 0x0051ef10
// FUNCTION: CARMA2_SW 0x0051a5b0
// FUNCTION: CARMA2_CHEAT 0x00524b00
br_uint_32 C2_HOOK_CDECL BrMaterialRemoveMany(br_material** items, int n) {
    int i;
    int r;

    r = 0;
    for (i = 0; i < n; i++) {

        if (BrMaterialRemove(*items++)) {
            r++;
        }
    }
    return r;
}

// FUNCTION: CARMA2_HW 0x0051ef50
// FUNCTION: CARMA2_SW 0x0051a5f0
// FUNCTION: CARMA2_CHEAT 0x00524b40
br_uint_32 C2_HOOK_CDECL BrMaterialFindMany(const char* pattern, br_material** items, int max) {

    return BrRegistryFindMany(&v1db.reg_materials, pattern, (void**)items, max);
}

// FUNCTION: CARMA2_HW 0x0051ef70
// FUNCTION: CARMA2_SW 0x0051a610
// FUNCTION: CARMA2_CHEAT 0x00524b60
br_uint_32 C2_HOOK_CDECL BrMaterialCount(const char* pattern) {

    return BrRegistryCount(&v1db.reg_materials, pattern);
}

// FUNCTION: CARMA2_HW 0x0051ef80
// FUNCTION: CARMA2_SW 0x0051a620
// FUNCTION: CARMA2_CHEAT 0x00524b70
br_uint_32 C2_HOOK_CDECL BrMaterialEnum(const char* pattern, br_material_enum_cbfn* callback, void* arg) {

    return BrRegistryEnum(&v1db.reg_materials, pattern, (br_enum_cbfn*)callback, arg);
}

// FUNCTION: CARMA2_HW 0x0051efa0
// FUNCTION: CARMA2_SW 0x0051a640
// FUNCTION: CARMA2_CHEAT 0x00524b90
br_pixelmap* C2_HOOK_CDECL BrMapAdd(br_pixelmap* pixelmap) {

    BrRegistryAdd(&v1db.reg_textures, pixelmap);
    BrMapUpdate(pixelmap, BR_MAPU_ALL);
    return pixelmap;
}

// FUNCTION: CARMA2_HW 0x0051efd0
// FUNCTION: CARMA2_SW 0x0051a670
// FUNCTION: CARMA2_CHEAT 0x00524bc0
br_pixelmap* C2_HOOK_CDECL BrMapRemove(br_pixelmap* pixelmap) {

    BrBufferClear(pixelmap);
    return BrRegistryRemove(&v1db.reg_textures, pixelmap);
}

// FUNCTION: CARMA2_HW 0x0051eff0
// FUNCTION: CARMA2_SW 0x0051a690
// FUNCTION: CARMA2_CHEAT 0x00524be0
br_pixelmap* C2_HOOK_CDECL BrMapFind(const char* pattern) {

    return BrRegistryFind(&v1db.reg_textures, pattern);
}

// FUNCTION: CARMA2_HW 0x0051f000
// FUNCTION: CARMA2_SW 0x0051a6a0
// FUNCTION: CARMA2_CHEAT 0x00524bf0
br_map_find_cbfn* C2_HOOK_CDECL BrMapFindHook(br_map_find_cbfn* hook) {
    br_map_find_cbfn* old;

    C2_HOOK_ASSERT((uintptr_t)&v1db.reg_textures.find_failed_hook==(uintptr_t)0x0079f47c);

    old = (br_map_find_cbfn*)v1db.reg_textures.find_failed_hook;
    v1db.reg_textures.find_failed_hook = (br_find_failed_cbfn*)hook;
    return old;
}

// FUNCTION: CARMA2_HW 0x0051f010
// FUNCTION: CARMA2_SW 0x0051a6b0
// FUNCTION: CARMA2_CHEAT 0x00524c00
br_uint_32 C2_HOOK_CDECL BrMapAddMany(br_pixelmap** items, int n) {
    int i;
    int r;

    r = 0;
    for (i = 0; i < n; i++) {

        if (BrMapAdd(*items++) != NULL) {
            r += 1;
        }
    }
    return r;
}

// FUNCTION: CARMA2_HW 0x0051f060
// FUNCTION: CARMA2_SW 0x0051a700
// FUNCTION: CARMA2_CHEAT 0x00524c50
br_uint_32 C2_HOOK_CDECL BrMapRemoveMany(br_pixelmap** items, int n) {
    int i;
    int r;

    r = 0;
    for (i = 0; i < n; i++) {

        if (BrMapRemove(*items++)) {
            r++;
        }
    }
    return r;
}

// FUNCTION: CARMA2_HW 0x0051f0a0
// FUNCTION: CARMA2_SW 0x0051a740
// FUNCTION: CARMA2_CHEAT 0x00524c90
br_uint_32 C2_HOOK_CDECL BrMapFindMany(const char* pattern, br_pixelmap** items, int max) {

    return BrRegistryFindMany(&v1db.reg_textures, pattern, (void**)items, max);
}

// FUNCTION: CARMA2_HW 0x0051f0c0
// FUNCTION: CARMA2_SW 0x0051a760
// FUNCTION: CARMA2_CHEAT 0x00524cb0
br_uint_32 C2_HOOK_CDECL BrMapCount(const char* pattern) {

    return BrRegistryCount(&v1db.reg_textures, pattern);
}

// FUNCTION: CARMA2_HW 0x0051f0d0
// FUNCTION: CARMA2_SW 0x0051a770
// FUNCTION: CARMA2_CHEAT 0x00524cc0
br_uint_32 C2_HOOK_CDECL BrMapEnum(const char* pattern, br_map_enum_cbfn* callback, void* arg) {

    return BrRegistryEnum(&v1db.reg_textures, pattern, (br_enum_cbfn*)callback, arg);
}

// FUNCTION: CARMA2_HW 0x0051f0f0
// FUNCTION: CARMA2_SW 0x0051a790
// FUNCTION: CARMA2_CHEAT 0x00524ce0
br_pixelmap* C2_HOOK_CDECL BrTableAdd(br_pixelmap* pixelmap) {

    BrRegistryAdd(&v1db.reg_tables, pixelmap);
    BrTableUpdate(pixelmap, BR_TABU_ALL);
    return pixelmap;
}

// FUNCTION: CARMA2_HW 0x0051f120
// FUNCTION: CARMA2_SW 0x0051a7c0
// FUNCTION: CARMA2_CHEAT 0x00524d10
br_pixelmap* C2_HOOK_CDECL BrTableRemove(br_pixelmap* pixelmap) {

    BrBufferClear(pixelmap);
    return BrRegistryRemove(&v1db.reg_tables, pixelmap);
}

// FUNCTION: CARMA2_HW 0x0051f140
// FUNCTION: CARMA2_SW 0x0051a7e0
// FUNCTION: CARMA2_CHEAT 0x00524d30
br_pixelmap* C2_HOOK_CDECL BrTableFind(const char* pattern) {

    return BrRegistryFind(&v1db.reg_tables, pattern);
}

// FUNCTION: CARMA2_HW 0x0051f150
// FUNCTION: CARMA2_SW 0x0051a7f0
// FUNCTION: CARMA2_CHEAT 0x00524d40
br_table_find_cbfn* C2_HOOK_CDECL BrTableFindHook(br_table_find_cbfn* hook) {
    br_table_find_cbfn* old;

    C2_HOOK_ASSERT((uintptr_t)&v1db.reg_tables.find_failed_hook==(uintptr_t)0x0079f490);

    old = (br_table_find_cbfn*)v1db.reg_tables.find_failed_hook;
    v1db.reg_tables.find_failed_hook = (br_find_failed_cbfn*)hook;
    return old;
}

// FUNCTION: CARMA2_HW 0x0051f160
// FUNCTION: CARMA2_SW 0x0051a800
// FUNCTION: CARMA2_CHEAT 0x00524d50
br_uint_32 C2_HOOK_CDECL BrTableAddMany(br_pixelmap** items, int n) {
    int i;
    int r = 0;

    r = 0;
    for (i = 0; i < n; i++) {

        if (BrTableAdd(*items++) != NULL) {
            r += 1;
        }
    }
    return r;
}

// FUNCTION: CARMA2_HW 0x0051f1b0
// FUNCTION: CARMA2_SW 0x0051a850
// FUNCTION: CARMA2_CHEAT 0x00524da0
br_uint_32 C2_HOOK_CDECL BrTableRemoveMany(br_pixelmap** items, int n) {
    int i;
    int r;

    r = 0;
    for (i = 0; i < n; i++) {

        if (BrTableRemove(*items++) != NULL) {
            r++;
        }
    }
    return r;
}

// FUNCTION: CARMA2_HW 0x0051f1f0
// FUNCTION: CARMA2_SW 0x0051a890
// FUNCTION: CARMA2_CHEAT 0x00524de0
br_uint_32 C2_HOOK_CDECL BrTableFindMany(const char* pattern, br_pixelmap** items, int max) {

    return BrRegistryFindMany(&v1db.reg_tables, pattern, (void**)items, max);
}

// FUNCTION: CARMA2_HW 0x0051f210
// FUNCTION: CARMA2_SW 0x0051a8b0
// FUNCTION: CARMA2_CHEAT 0x00524e00
br_uint_32 C2_HOOK_CDECL BrTableCount(const char* pattern) {

    return BrRegistryCount(&v1db.reg_tables, pattern);
}

// FUNCTION: CARMA2_HW 0x0051f220
// FUNCTION: CARMA2_SW 0x0051a8c0
// FUNCTION: CARMA2_CHEAT 0x00524e10
br_uint_32 C2_HOOK_CDECL BrTableEnum(const char* pattern, br_table_enum_cbfn* callback, void* arg) {

    return BrRegistryEnum(&v1db.reg_tables, pattern, (br_enum_cbfn*)callback, arg);
}
