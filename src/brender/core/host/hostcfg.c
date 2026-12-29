/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "hostcfg.h"

#include "core/fw/diag.h"

#ifdef _WIN32
#include <windows.h>
#endif

// FUNCTION: CARMA2_HW 0x0053fba0
// FUNCTION: CARMA2_SW 0x0053b240
// FUNCTION: CARMA2_CHEAT 0x00545790
const char* C2_HOOK_CDECL HostDefaultDevice(void) {

    return "DDRAW";
}


// FUNCTION: CARMA2_HW 0x0053fbb0
// FUNCTION: CARMA2_SW 0x0053b250
// FUNCTION: CARMA2_CHEAT 0x005457a0
br_boolean C2_HOOK_CDECL HostIniSectionExists(char* ini_file, char* section_name) {
#ifdef _WIN32
	DWORD Size;
    char buffer[5];

    Size = GetPrivateProfileSectionA(section_name, buffer, sizeof(buffer), ini_file);

    return Size != 0;
#else
    return 0;
#endif
}


// FUNCTION: CARMA2_HW 0x0053fbe0
// FUNCTION: CARMA2_SW 0x0053b280
// FUNCTION: CARMA2_CHEAT 0x005457d0
br_error C2_HOOK_CDECL HostIniQuery(char* ini_file, char* section_name, char* entry, char* Buffer, int max, br_uint_16* size) {

#ifdef _WIN32
    // GLOBAL: CARMA2_HW 0x006b0a58
    // GLOBAL: CARMA2_SW 0x006aa1e0
    // GLOBAL: CARMA2_CHEAT 0x006b80e8
    static char default_entry[] = "";

    *size = (br_uint_16)GetPrivateProfileStringA(section_name, entry, default_entry, Buffer, max, ini_file);
    return 0;
#else
    return 0x1002;
#endif
}


// FUNCTION: CARMA2_HW 0x0053fc10
// FUNCTION: CARMA2_SW 0x0053b2b0
// FUNCTION: CARMA2_CHEAT 0x00545800
br_error C2_HOOK_CDECL HostRegistryQuery(void* hKey, char* Path, char* entry, char* Buffer, br_uint_16 max, br_uint_16* size) {
#ifdef _WIN32
    HKEY key, key2;
    DWORD cbData = 0;
    DWORD type;

    if (hKey != NULL) {
        key = hKey;
    } else {
        key = HKEY_LOCAL_MACHINE;
    }
    *size = 0;
    if (RegOpenKeyExA(key, Path, 0, KEY_READ, &key2) != ERROR_SUCCESS) {
        return 0x1002;
    }
    cbData = max;
    if (RegQueryValueExA(key2, entry, NULL, &type, (LPBYTE)Buffer, &cbData) != ERROR_SUCCESS) {
        return 0x1002;
    }
    if (type != REG_SZ) {
        BrFailure("Registry entry type is not a string");
        return 0x1002;
    }
    *size = (br_uint_16)cbData;
    return 0;
#else
    return 0x1002;
#endif
}
