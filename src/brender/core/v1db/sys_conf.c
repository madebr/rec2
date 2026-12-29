/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "sys_conf.h"

#include "core/fw/assocarr.h"
#include "core/fw/brprintf.h"
#include "core/fw/diag.h"
#include "core/fw/fwsetup.h"
#include "core/host/hostcfg.h"
#include "core/std/brstdlib.h"

// GLOBAL: CARMA2_HW 0x0066c870
// GLOBAL: CARMA2_SW 0x00667000
// GLOBAL: CARMA2_CHEAT 0x00674120
const br_token valid_system_config_tokens[] = {
    BRT_BRENDER_PATH_STR,
    BRT_BRENDER_DRIVERS_STR,
    BRT_DEFAULT_DEVICE_STR,
    BRT_BRENDER_DEVICES_STR,
    BR_NULL_TOKEN,
};

br_boolean C2_HOOK_STDCALL Is_Valid_Sys_Config_Token(br_token t) {
    int i;
    br_boolean found;

    found = 0;
    for (i = 0; valid_system_config_tokens[i] != BR_NULL_TOKEN; ) {
        if (t == valid_system_config_tokens[i++]) {
            found = 1;
            break;
        }
    }
    return found;
}

// FUNCTION: CARMA2_HW 0x005308b0
// FUNCTION: CARMA2_SW 0x0052bf50
// FUNCTION: CARMA2_CHEAT 0x005364a0
br_boolean C2_HOOK_STDCALL LoadIniEntry(char* ini_file, char* section_name, br_token t, char* Entry) {
    br_uint_16 size;
    char temp[255];
    br_value v;

    HostIniQuery(ini_file, section_name, Entry, temp, sizeof(temp), &size);
    if (size != 0) {
        v.cstr = temp;
        BrAssociativeArraySetEntry(fw.sys_config, t, v);
        return 1;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00530920
// FUNCTION: CARMA2_SW 0x0052bfc0
// FUNCTION: CARMA2_CHEAT 0x00536510
br_boolean C2_HOOK_STDCALL LoadRegistryEntry(char* Reg_Path, void* hKey, br_token t, char* Entry) {
    char Temp[255];
    br_uint_16 size;
    br_value v;
    br_error r;

    r = HostRegistryQuery(hKey, Reg_Path, Entry, Temp, sizeof(Temp), &size);
    if (r != 0) {
        return 0;
    }
    v.cstr = Temp;
    BrAssociativeArraySetEntry(fw.sys_config, t, v);
    return 1;
}

// FUNCTION: CARMA2_HW 0x00530990
// FUNCTION: CARMA2_SW 0x0052c030
// FUNCTION: CARMA2_CHEAT 0x00536580
br_error C2_HOOK_STDCALL BrSetDefaultConfig(br_token t, char* Entry) {
    char Reg_Path[255];
    br_value v;

    BrSprintf(Reg_Path, "%s\\%d.%d.%d", "SOFTWARE\\Argonaut\\BRender", 1, 3, 0);
    if (LoadRegistryEntry(Reg_Path, NULL, t, Entry)) {
        return 0;
    }

    if (LoadIniEntry("BRender.ini", "BRender", t, Entry) != 0) {
        return 0;
    }

    v.cstr = BrGetEnv(Entry);
    if (v.cstr != NULL) {
        BrAssociativeArraySetEntry(fw.sys_config, t, v);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00530460
// FUNCTION: CARMA2_SW 0x0052bb00
// FUNCTION: CARMA2_CHEAT 0x00536050
br_error C2_HOOK_CDECL BrSystemConfigBegin(void) {
    char temp[255];
    br_value v;

    fw.sys_config = BrAssociativeArrayAllocate();
    if (fw.sys_config == NULL) {
        BrFailure("System config associative array allocate failed.\n");
        return 0x1002;
    }
    BrSetDefaultConfig(BRT_BRENDER_PATH_STR, "BRENDER_PATH");
    BrSetDefaultConfig(BRT_BRENDER_DRIVERS_STR, "BRENDER_DRIVERS");
    BrSetDefaultConfig(BRT_BRENDER_DRIVERS_STR, "BR_DRIVERS");
    BrSetDefaultConfig(BRT_BRENDER_DEVICES_STR, "BRENDER_DEVICES");
    BrSetDefaultConfig(BRT_BRENDER_DEVICES_STR, "BR_DEVICES");
    BrSetDefaultConfig(BRT_DEFAULT_DEVICE_STR, "BRENDER_DOS_GFX");
    BrSetDefaultConfig(BRT_DEFAULT_DEVICE_STR, "BRENDER_DEFAULT_DEVICE");
    BrSetDefaultConfig(BRT_DEFAULT_DEVICE_STR, "BR_DEFAULT_DEVICE");
    BrSystemConfigQueryString(BRT_DEFAULT_DEVICE_STR, temp, sizeof(temp));
    if (temp[0] == '\0') {
        v.cstr = HostDefaultDevice();
        BrAssociativeArraySetEntry(fw.sys_config, BRT_DEFAULT_DEVICE_STR, v);
    }
    BrSystemConfigQueryString(BRT_BRENDER_PATH_STR, temp, sizeof(temp));
    if (temp[0] == '\0') {
        v.cstr = "dat;../dat;../../dat;../../../dat;../../../../dat";
        BrAssociativeArraySetEntry(fw.sys_config, BRT_BRENDER_PATH_STR, v);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00530a90
// FUNCTION: CARMA2_SW 0x0052c130
// FUNCTION: CARMA2_CHEAT 0x00536680
br_error C2_HOOK_CDECL BrSystemConfigLoad(br_token t, char* Param1, void* Param2) {

    switch (t) {
    case BRT_REGISTRY_STR:
        if (!LoadRegistryEntry(Param1, Param2, BRT_BRENDER_PATH_STR, "BRENDER_PATH")) {
            return 0x1002;
        }
        if (!LoadRegistryEntry(Param1, Param2, BRT_BRENDER_DRIVERS_STR, "BRENDER_DRIVERS")) {
            return 0x1002;
        }
        if (!LoadRegistryEntry(Param1, Param2, BRT_BRENDER_DEVICES_STR, "BRENDER_DEVICES")) {
            return 0x1002;
        }
        if (!LoadRegistryEntry(Param1, Param2, BRT_DEFAULT_DEVICE_STR, "BRENDER_DOS_GFX")) {
            return 0x1002;
        }
        if (!LoadRegistryEntry(Param1, Param2, BRT_DEFAULT_DEVICE_STR, "BR_DEFAULT_DEVICE")) {
            return 0x1002;
        }
        return 0;
    case BRT_INI_STR:
        if (!HostIniSectionExists(Param1, Param2)) {
            return 0x1002;
        }
        LoadIniEntry(Param1, Param2, BRT_BRENDER_PATH_STR, "BRENDER_PATH");
        LoadIniEntry(Param1, Param2, BRT_BRENDER_DRIVERS_STR, "BRENDER_DRIVERS");
        LoadIniEntry(Param1, Param2, BRT_BRENDER_DEVICES_STR, "BRENDER_DEVICES");
        LoadIniEntry(Param1, Param2, BRT_DEFAULT_DEVICE_STR, "BRENDER_DOS_GFX");
        LoadIniEntry(Param1, Param2, BRT_DEFAULT_DEVICE_STR, "BR_DEFAULT_DEVICE");
        return 0;
    default:
        BrFailure("Invalid system config load token. Must be REGISTRY or INI");
        return 0x1002;
    }
}

// FUNCTION: CARMA2_HW 0x00530d80
// FUNCTION: CARMA2_SW 0x0052c420
// FUNCTION: CARMA2_CHEAT 0x00536970
br_error C2_HOOK_CDECL BrSystemConfigSetString(br_token t, const char* string) {
    br_value v;

    if (!Is_Valid_Sys_Config_Token(t)) {
        BrFailure("Not a valid system configuration token.\n");
        return 0x1002;
    }
    v.cstr = string;
    return BrAssociativeArraySetEntry(fw.sys_config, t, v);
}

// FUNCTION: CARMA2_HW 0x00530de0
// FUNCTION: CARMA2_SW 0x0052c480
// FUNCTION: CARMA2_CHEAT 0x005369d0
br_error C2_HOOK_CDECL BrSystemConfigQueryString(br_token t, char* string, int max_size) {
    br_error r;
    br_value v;

    if (!Is_Valid_Sys_Config_Token(t)) {
        BrFailure("Not a valid system configuration token.\n");
        return 0x1002;
    }
    r = BrAssociativeArrayQuery(fw.sys_config, t, &v);
    if (r == 0) {
        if (v.cstr != NULL) {
            BrStrNCpy(string, v.cstr, max_size);
        } else {
            string[0] = '\0';
        }
    } else {
        string[0] = '\0';
    }
    return r;
}
