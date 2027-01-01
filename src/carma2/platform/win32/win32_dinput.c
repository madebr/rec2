/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2027 rec2 developers
 */

#include "win32_dinput.h"

#include "win32.h"
#include "win32_windows.h"

#include "52-errors.h"
#include "globvars.h"
#include "02-init.h"
#include "42-input.h"
#include "joystick.h"
#include "41-utility.h"

#include "rec2_macros.h"

#include "c2_stdlib.h"
#include "c2_string.h"

#include <windows.h>
#include <dinput.h>
#include <iforce2.h>

#define MAX_COUNT_JOYSTICKS 16
#define MAX_COUNT_EFFECTS 30


// GLOBAL: CARMA2_HW 0x006ad1f8
// GLOBAL: CARMA2_SW 0x006a69a0
// GLOBAL: CARMA2_CHEAT 0x006b4888
int gASCII_table[151];

// GLOBAL: CARMA2_HW 0x006ac588
// GLOBAL: CARMA2_SW 0x006a5ad8
// GLOBAL: CARMA2_CHEAT 0x006b3c18
int gASCII_shift_table[151];

// GLOBAL: CARMA2_HW 0x006b34a0
// GLOBAL: CARMA2_SW 0x006a61b8
// GLOBAL: CARMA2_CHEAT 0x006bab40
int gScan_code[151];


// GLOBAL: CARMA2_HW 0x006acc78
// GLOBAL: CARMA2_SW 0x006a641c
// GLOBAL: CARMA2_CHEAT 0x006b4308
LPDIRECTINPUTA gDirectInput;


// GLOBAL: CARMA2_HW 0x00762280
// GLOBAL: CARMA2_SW 0x007587e0
// GLOBAL: CARMA2_CHEAT 0x00769920
int gJoystick_deadzone;


// GLOBAL: CARMA2_HW 0x00686158
// GLOBAL: CARMA2_SW 0x00680898
// GLOBAL: CARMA2_CHEAT 0x0068da00
IDirectInputA* gDirectInputJoystickHandle;

// GLOBAL: CARMA2_HW 0x0079e060
// GLOBAL: CARMA2_SW 0x007945c0
// GLOBAL: CARMA2_CHEAT 0x007a5700
IDirectInputDevice2A* gDirectInputJoystickDevices[MAX_COUNT_JOYSTICKS];

// GLOBAL: CARMA2_HW 0x0068615c
// GLOBAL: CARMA2_SW 0x0068089c
// GLOBAL: CARMA2_CHEAT 0x0068da04
int gJoystickFFB;

// GLOBAL: CARMA2_HW 0x00686160
// GLOBAL: CARMA2_SW 0x006808a0
// GLOBAL: CARMA2_CHEAT 0x0068da08
int gCountEnumeratedJoystickDinputDevices;

// GLOBAL: CARMA2_HW 0x0079e0a0
// GLOBAL: CARMA2_SW 0x00794600
// GLOBAL: CARMA2_CHEAT 0x007a5740
IDirectInputEffect* gDirectInputEffects[MAX_COUNT_EFFECTS];

// GLOBAL: CARMA2_HW 0x00686170
// GLOBAL: CARMA2_SW 0x006808b0
// GLOBAL: CARMA2_CHEAT 0x0068da18
int gDirectInputJoystickEnumerated;

// GLOBAL: CARMA2_HW 0x0079d9c0
// GLOBAL: CARMA2_SW 0x00793f20
// GLOBAL: CARMA2_CHEAT 0x007a5060
tDirectInputJoystickInfo gDirectInputJoystickInfos[MAX_COUNT_JOYSTICKS];

// GLOBAL: CARMA2_HW 0x00684628
// GLOBAL: CARMA2_SW 0x0067ed68
// GLOBAL: CARMA2_CHEAT 0x0068bed0
tJoystick_force_effect gJoystick_effects[30];

// GLOBAL: CARMA2_HW 0x00686168
// GLOBAL: CARMA2_SW 0x006808a8
// GLOBAL: CARMA2_CHEAT 0x0068da10
int gForceFeedbackAvailable;

// GLOBAL: CARMA2_HW 0x00595f74
// GLOBAL: CARMA2_SW 0x00590ed4
// GLOBAL: CARMA2_CHEAT 0x0059c7f4
int gBasic_friction_joystick_effect_index = -1;

// GLOBAL: CARMA2_HW 0x00595f78
// GLOBAL: CARMA2_SW 0x00590ed8
// GLOBAL: CARMA2_CHEAT 0x0059c7f8
int gBasic_force_joystick_effect_index = -1;

// GLOBAL: CARMA2_HW 0x00595f80
// GLOBAL: CARMA2_SW 0x00590ee0
// GLOBAL: CARMA2_CHEAT 0x0059c800
int gCollision_force_joystick_effect_index = -1;

// GLOBAL: CARMA2_HW 0x0079e040
// GLOBAL: CARMA2_SW 0x007945a0
// GLOBAL: CARMA2_CHEAT 0x007a56e0
IFR_Project * gIfr_project;

// GLOBAL: CARMA2_HW 0x00686164
// GLOBAL: CARMA2_SW 0x006808a4
// GLOBAL: CARMA2_CHEAT 0x0068da0c
int gCount_joystick_effects;

// GLOBAL: CARMA2_HW 0x00589f38
// GLOBAL: CARMA2_SW 0x00584f20
// GLOBAL: CARMA2_CHEAT 0x0058ef40
const GUID* gJoystick_effect_guids[13] = {
    &GUID_ConstantForce,
    &GUID_RampForce,
    &GUID_CustomForce,
    &GUID_Square,
    &GUID_Sine,
    &GUID_Triangle,
    &GUID_SawtoothUp,
    &GUID_SawtoothDown,
    &GUID_Spring,
    &GUID_Spring,
    &GUID_Damper,
    &GUID_Inertia,
    &GUID_Friction,
};

// GLOBAL: CARMA2_HW 0x006ad4b8
// GLOBAL: CARMA2_SW 0x006a6c44
// GLOBAL: CARMA2_CHEAT 0x006b4b44
int gJoy1_valid;

// GLOBAL: CARMA2_HW 0x006ac7e8
// GLOBAL: CARMA2_SW 0x006a5d38
// GLOBAL: CARMA2_CHEAT 0x006b3e78
JOYINFOEX gJoy1_info;

// GLOBAL: CARMA2_HW 0x006ad4bc
// GLOBAL: CARMA2_SW 0x006a6c48
// GLOBAL: CARMA2_CHEAT 0x006b4b48
int gJoy2_valid;

// GLOBAL: CARMA2_HW 0x006ac820
// GLOBAL: CARMA2_SW 0x006a5d70
// GLOBAL: CARMA2_CHEAT 0x006b3eb0
JOYINFOEX gJoy2_info;

// GLOBAL: CARMA2_HW 0x00595f98
// GLOBAL: CARMA2_SW 0x00590ef8
int gINT_00595f98 = 1;

// GLOBAL: CARMA2_HW 0x00595f9c
// GLOBAL: CARMA2_SW 0x00590efc
// GLOBAL: CARMA2_CHEAT 0x0059c81c
int gINT_00595f9c = 1;

// GLOBAL: CARMA2_HW 0x00595f8c
// GLOBAL: CARMA2_SW 0x00590eec
int gLast_joystick_index = -1;

// GLOBAL: CARMA2_HW 0x006ad094
// GLOBAL: CARMA2_CHEAT 0x006b4724
tU32 gUINT_006ad094;

// GLOBAL: CARMA2_HW 0x006ad0b8
// GLOBAL: CARMA2_CHEAT 0x006b4748
int gINT_006ad0b8;

// GLOBAL: CARMA2_HW 0x0059630c
// GLOBAL: CARMA2_SW 0x0059126c
// GLOBAL: CARMA2_CHEAT 0x0059cb8c
int gCurrent_exclusive_ffb_effect = -1;

static int C2_HOOK_FASTCALL InitDirectInput(void) {
    int i;

    if (gDirectInputJoystickHandle == NULL) {
        memset(gDirectInputJoystickDevices, 0, sizeof(gDirectInputJoystickDevices));
        for (i = 0; i < MAX_COUNT_JOYSTICKS; i++) {
            gDirectInputJoystickInfos[i].buttonMask = 0;
            gDirectInputJoystickInfos[i].axisMask = 0;
            gDirectInputJoystickInfos[i].devSubType = 0;
            gDirectInputJoystickInfos[i].productName[0] = '\0';
            gDirectInputJoystickInfos[i].sizeData = 0;
            gDirectInputJoystickInfos[i].data = NULL;
        }
        memset(gDirectInputEffects, 0, sizeof(gDirectInputEffects));
        gJoystickFFB = 0;
        gCountEnumeratedJoystickDinputDevices = 0;
        DirectInputCreateA(GetModuleHandleA(NULL), 0x0500, &gDirectInputJoystickHandle, NULL);
        if (gDirectInputJoystickHandle == NULL) {
            return 1;
        }
        gDirectInputJoystickEnumerated = 0;
    }
    return 0;
}

// FUNCTION: CARMA2_CHEAT 0x00459130
inline int C2_HOOK_FASTCALL AcquireDInputJoystickDevice(int pIndex) {//
    IDirectInputDevice2A *device;
    HRESULT result;

    if (gDirectInputJoystickHandle != NULL && gDirectInputJoystickDevices[pIndex] != NULL) {
        device = gDirectInputJoystickDevices[pIndex];
        if (device == NULL) {
            return -1;
        }
        device = gDirectInputJoystickDevices[pIndex];
        result = IDirectInputDevice2_Acquire(device);
        if (result == DI_OK) {
            dr_dprintf("Joystick #%d acquired\n", pIndex);
            return 1;
        } else if (result == DI_NOEFFECT) {
            dr_dprintf("Joystick #%d already acquired\n", pIndex);
            return 1;
        } else if (result == DIERR_INVALIDPARAM) {
            dr_dprintf("Joystick %d DIERR_INVALIDPARAM\n", pIndex);
            return 0;
        } else if (result == DIERR_OTHERAPPHASPRIO) {
            dr_dprintf("Joystick %d DIERR_OTHERAPPHASPRIO\n", pIndex);
            return 0;
        } else {
            dr_dprintf("Unknown Error acquiring joystick %d\n", pIndex);
            return 0;
        }
    } else {
        return -1;
    }
}

#ifdef REC2_CHEAT
// FUNCTION: CARMA2_CHEAT 0x004594d0
int C2_HOOK_FASTCALL  PDGetJoy2X_004594d0(void) {
    NOT_IMPLEMENTED();
}

// FUNCTION: CARMA2_CHEAT 0x004597f0
int C2_HOOK_FASTCALL  PDGetJoy2Y_004597f0(void) {
    NOT_IMPLEMENTED();
}
#endif

// FUNCTION: CARMA2_HW 0x004589d0
// FUNCTION: CARMA2_SW 0x00458760
// FUNCTION: CARMA2_CHEAT 0x00458e50
tDirectInputJoystickInfo* C2_HOOK_FASTCALL JoystickDInputGetInfo(int pJoystickIndex, tU32* pButtonMask, tU32* pAxisMask) {
    IDirectInputDevice2A* device;
    tDirectInputJoystickInfo* info;

    if (pButtonMask != NULL) {
        *pButtonMask = 0;
    }
    if (pAxisMask != NULL) {
        *pAxisMask = 0;
    }
    if (InitDirectInput()) {
        return NULL;
    }
    device = gDirectInputJoystickDevices[pJoystickIndex];
    if (device == NULL) {
        return NULL;
    }
    AcquireDInputJoystickDevice(pJoystickIndex);
    info = &gDirectInputJoystickInfos[pJoystickIndex];
    if (info->buttonMask == 0 && info->axisMask == 0) {
        DIDEVCAPS caps;
        HRESULT hRes;
        DIDEVICEOBJECTINSTANCE device_obj_descr;
        tU32 i;

        caps.dwSize = sizeof(caps);
        hRes = IDirectInputDevice2_GetCapabilities(device, &caps);
        if (hRes != DI_OK) {
            return NULL;
        }
        if (caps.dwFlags & DIDC_FORCEFEEDBACK) {
            gJoystickFFB |= 1 << pJoystickIndex;
        }
        info->count_buttons = caps.dwButtons; // unsure
        device_obj_descr.dwSize = sizeof(device_obj_descr);

        for (i = 0; i < caps.dwButtons && i < REC2_ASIZE(((tJoystickInputState*)NULL)->buttons); i++) {
            hRes = IDirectInputDevice2_GetObjectInfo(device, &device_obj_descr,
                                                     offsetof(tJoystickInputState, buttons) + i, DIPH_BYOFFSET);
            if (hRes == DI_OK) {
                info->buttonMask |= 1 << i;
                if (pButtonMask != NULL) {
                    *pButtonMask = info->buttonMask; // unsure
                }
            }
        }

        for (i = 0; i < caps.dwAxes && i < 8; i++) {
            hRes = IDirectInputDevice2_GetObjectInfo(device, &device_obj_descr,
                                                     sizeof(tU32) * i, DIPH_BYOFFSET);
            if (hRes == DI_OK) {
                info->axisMask |= 1 << i;
                if (pAxisMask != NULL) {
                    *pAxisMask = info->axisMask; // unsure
                }
            }
        }
    } else {
        if (pButtonMask != NULL) {
            *pButtonMask = info->buttonMask;
        }
        if (pAxisMask != NULL) {
            *pAxisMask = info->axisMask;
        }
    }
    return info;
}

static inline int C2_HOOK_FASTCALL SetDInputJoystickCoopLevel(IDirectInputDevice2A* pDevice, DWORD pFlags) {
    if (pDevice != NULL) {
        if (IDirectInputDevice2_SetCooperativeLevel(pDevice, gHWnd, pFlags) == DI_OK) {
            return 1;
        }
    }
    dr_dprintf("Could not set dinput coop level\n");
    return 0;
}

static inline void C2_HOOK_FASTCALL SetDInputAxisRange(IDirectInputDeviceA* pDevice, LONG pMin, LONG pMax) {
    DIPROPRANGE range;

    range.diph.dwSize = sizeof(range);
    range.diph.dwHeaderSize = sizeof(range.diph);
    range.diph.dwHow = DIPH_BYOFFSET;
    range.lMin = pMin;
    range.lMax = pMax;
    range.diph.dwObj = offsetof(tJoystickInputState, xaxis);
    if (IDirectInputDevice_SetProperty(pDevice, DIPROP_RANGE, &range.diph) != DI_OK) {
        dr_dprintf("IDirectInputDevice::SetProperty(DIPH_RANGE)  FAILED\n");
        IDirectInputDevice_Release(pDevice);
        return;
    }
    range.diph.dwObj = offsetof(tJoystickInputState, yaxis);
    if (IDirectInputDevice_SetProperty(pDevice, DIPROP_RANGE, &range.diph) != DI_OK) {
        dr_dprintf("IDirectInputDevice::SetProperty(DIPH_RANGE)  FAILED\n");
        IDirectInputDevice_Release(pDevice);
    }
}

static inline void C2_HOOK_FASTCALL SetDInputAxisDeadzone(IDirectInputDeviceA* pDevice, DWORD pDeadzone) {
    DIPROPDWORD dead_zone;

    dead_zone.diph.dwSize = sizeof(dead_zone);
    dead_zone.diph.dwHeaderSize = sizeof(dead_zone.diph);
    dead_zone.diph.dwHow = DIPH_BYOFFSET;
    dead_zone.dwData = pDeadzone;
    dead_zone.diph.dwObj = offsetof(tJoystickInputState, xaxis);
    if (IDirectInputDevice_SetProperty(pDevice, DIPROP_DEADZONE, &dead_zone.diph) != DI_OK) {
        dr_dprintf("IDirectInputDevice:: SetProperty(DIPH_DEADZONE) FAILED\n");
        IDirectInputDevice_Release(pDevice);
        return;
    }
    dead_zone.diph.dwObj = offsetof(tJoystickInputState, yaxis);
    if (IDirectInputDevice_SetProperty(pDevice, DIPROP_DEADZONE, &dead_zone.diph) != DI_OK) {
        dr_dprintf("IDirectInputDevice:: SetProperty(DIPH_DEADZONE) FAILED\n");
        IDirectInputDevice_Release(pDevice);
    }
}

// FUNCTION: CARMA2_HW 0x00459c70
// FUNCTION: CARMA2_SW 0x00459a00
// FUNCTION: CARMA2_CHEAT 0x0045a0f0
BOOL CALLBACK Win32DInputJoystickEnum(const DIDEVICEINSTANCEA* pDeviceInstance, void *pContext) {
    IDirectInputDeviceA* device;
    IDirectInputA* pDirectInput = pContext;

    C2_HOOK_ASSERT(sizeof(tJoystickInputState) == 0x50);

#ifdef __GNUC__
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wstringop-truncation"
#endif
    strncpy(gDirectInputJoystickInfos[gCountEnumeratedJoystickDinputDevices].productName, pDeviceInstance->tszProductName, sizeof(gDirectInputJoystickInfos[gCountEnumeratedJoystickDinputDevices].productName));
#ifdef __GNUC__
#pragma GCC diagnostic pop
#endif
    gDirectInputJoystickInfos[gCountEnumeratedJoystickDinputDevices].productName[sizeof(gDirectInputJoystickInfos[gCountEnumeratedJoystickDinputDevices].productName) - 1] = '\0';
    switch (GET_DIDEVICE_SUBTYPE(pDeviceInstance->dwDevType)) {
    case DIDEVTYPEJOYSTICK_GAMEPAD:
        gDirectInputJoystickInfos[gCountEnumeratedJoystickDinputDevices].devSubType = 4;
        break;
    case DIDEVTYPEJOYSTICK_WHEEL:
        gDirectInputJoystickInfos[gCountEnumeratedJoystickDinputDevices].devSubType = 2;
        break;
    default:
        gDirectInputJoystickInfos[gCountEnumeratedJoystickDinputDevices].devSubType = 1;
        break;
    }
    if (IDirectInput_CreateDevice(pDirectInput, &pDeviceInstance->guidInstance, &device, NULL) != DI_OK) {
        dr_dprintf("Could not create dinput object\n");
        return DIENUM_CONTINUE;
    }
    if (IDirectInputDevice_SetDataFormat(device, &c_dfDIJoystick) != DI_OK) {
        dr_dprintf("Could not set dinput device data format\n");
        IDirectInputDevice_Release(device);
        return DIENUM_CONTINUE;
    }
    if (IDirectInputDevice_QueryInterface(device, &IID_IDirectInputDevice2A, (void**)&gDirectInputJoystickDevices[gCountEnumeratedJoystickDinputDevices]) != DI_OK) {
        dr_dprintf("QueryInterface did not return DI_OK\n");
        IDirectInputDevice_Release(device);
        return DIENUM_CONTINUE;
    }
    if (!SetDInputJoystickCoopLevel(gDirectInputJoystickDevices[gCountEnumeratedJoystickDinputDevices], DISCL_BACKGROUND | DISCL_EXCLUSIVE)) {
        return DIENUM_STOP;
    }
    SetDInputAxisRange(device, 0, 0xffff);
    SetDInputAxisDeadzone(device, 1000);
    IDirectInputDevice_Release(device);
    gCountEnumeratedJoystickDinputDevices++;
    return DIENUM_CONTINUE;
}

// FUNCTION: CARMA2_HW 0x00459ed0
// FUNCTION: CARMA2_SW 0x00459c60
tButtonJoystickInfo* C2_HOOK_FASTCALL AllocateCurrentJoystickData(size_t pSize) {

    if (pSize != 0 && gJoystick_index != -1 && gDirectInputJoystickInfos[gJoystick_index].data == NULL) {
        gDirectInputJoystickInfos[gJoystick_index].data = malloc(pSize);
        if (gDirectInputJoystickInfos[gJoystick_index].data != NULL) {
            gDirectInputJoystickInfos[gJoystick_index].sizeData = pSize;
            return gDirectInputJoystickInfos[gJoystick_index].data;
        }
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x00459f30
// FUNCTION: CARMA2_SW 0x00459cc0
void C2_HOOK_FASTCALL DisposeCurrentJoystickData(void) {

    if (gJoystick_index != -1 && gDirectInputJoystickInfos[gJoystick_index].data != NULL) {
        BrMemFree(gDirectInputJoystickInfos[gJoystick_index].data);
        gDirectInputJoystickInfos[gJoystick_index].data = NULL;
        gDirectInputJoystickInfos[gJoystick_index].sizeData = 0;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00459fe0
// FUNCTION: CARMA2_SW 0x00459d70
// FUNCTION: CARMA2_CHEAT 0x0045a460
void C2_HOOK_FASTCALL AttachJoystickButtonInfos(size_t pSize, tWin32_void_voidptr_cbfn pCallback) {
    int original_index;
    int i;

    original_index = gJoystick_index;
    for (i = 0; i < MAX_COUNT_JOYSTICKS; i++) {
        IDirectInputDevice2A *device;

        device = gDirectInputJoystickDevices[i];
        if (device != NULL && gDirectInputJoystickInfos[i].data == NULL) {
            gJoystick_index = i;
            if (pSize != 0) {
                gDirectInputJoystickInfos[i].data = malloc(pSize);
                if (gDirectInputJoystickInfos[i].data != NULL) {
                    gDirectInputJoystickInfos[i].sizeData = pSize;
                }
            }
            if (gDirectInputJoystickInfos[i].data != NULL) {
                pCallback(gDirectInputJoystickInfos[i].data);
            }
        }
    }
    gJoystick_index = original_index;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004599d0
// FUNCTION: CARMA2_SW 0x00459760
// FUNCTION: CARMA2_CHEAT 0x00459e50
const char* C2_HOOK_FASTCALL GetCurrentJoystickName(void) {
    return gDirectInputJoystickInfos[gJoystick_index].productName;
}

// FUNCTION: CARMA2_HW 0x00459fb0
// FUNCTION: CARMA2_CHEAT 0x0045a430
size_t C2_HOOK_FASTCALL GetCurrentJoystickCountButtons(void) {
    return gDirectInputJoystickInfos[gJoystick_index].count_buttons;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00459f80
// FUNCTION: CARMA2_SW 0x00459d10
// FUNCTION: CARMA2_CHEAT 0x0045a400
tButtonJoystickInfo* C2_HOOK_FASTCALL PDGetCurrentJoystickData(void) {
    if (gJoystick_index != -1) {
        if (gDirectInputJoystickInfos[gJoystick_index].data != NULL) {
            return gDirectInputJoystickInfos[gJoystick_index].data;
        }
    }
    return NULL;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x00459fd0
// FUNCTION: CARMA2_SW 0x00459d60
int C2_HOOK_FASTCALL PDIsJoystickAvailable(int pIndex) {
    return gDirectInputJoystickDevices[pIndex] != NULL;
}

// FUNCTION: CARMA2_HW 0x0045c370
// FUNCTION: CARMA2_SW 0x0045bdb0
// FUNCTION: CARMA2_CHEAT 0x0045c7f0
void C2_HOOK_FASTCALL CollectJoystickButtonInfo(tButtonJoystickInfo* pInfo) {
    unsigned int i;

    if (pInfo == NULL) {
        return;
    }
    strcpy(pInfo->productName, GetCurrentJoystickName());
    pInfo->count_buttons = GetCurrentJoystickCountButtons();
    for (i = 0; i < REC2_ASIZE(((tButtonJoystickInfo*)NULL)->buttons); i++) {
        if (i < pInfo->count_buttons) {
            pInfo->buttons[i] = i;
        } else {
            pInfo->buttons[i] = -1;
        }
        pInfo->field_0xd4 = 1;
        pInfo->field_0xd8 = 1.0f;
        pInfo->field_0xdc = 1.0f;
        pInfo->field_0xe0 = 0; /* or 0.f */
        pInfo->field_0xe4 = 50;
        pInfo->field_0xe8 = 0; /* or 0.f */
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0045c410
// FUNCTION: CARMA2_SW 0x0045be50
// FUNCTION: CARMA2_CHEAT 0x0045c890
void C2_HOOK_FASTCALL CollectJoystickButtonInfos(void) {
    C2_HOOK_BUG_ON(sizeof(tButtonJoystickInfo) != 0xec);
    AttachJoystickButtonInfos(sizeof(tButtonJoystickInfo), (void(C2_HOOK_FASTCALL*)(void*))CollectJoystickButtonInfo);
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

#if defined(REC2_MATCHING) && defined(_MSC_VER)
#pragma inline_depth(0)
#endif

// FUNCTION: CARMA2_HW 0x00457b70
// FUNCTION: CARMA2_SW 0x00457900
// FUNCTION: CARMA2_CHEAT 0x00457ff0
void C2_HOOK_FASTCALL PDSetJoystickFFBGain(int pGain) {
    DIPROPDWORD property;
    int i;

    property.diph.dwSize = sizeof(property);
    property.diph.dwHeaderSize = sizeof(property.diph);
    property.diph.dwObj = 0;
    property.diph.dwHow = DIPH_DEVICE;
    if (gForceFeedbackAvailable == 0 || gJoystick_index == -1) {
        return;
    }
    if (pGain > 100) {
        property.dwData = 10000;
    } else if (pGain < 0) {
        property.dwData = 0;
    } else {
        property.dwData = 100 * pGain;
    }
    for (i = 0; i < gCount_joystick_effects; i++) {
        UnloadDinputFFBEffectAtIndex(i);
    }
    IDirectInputDevice_SetProperty(gDirectInputJoystickDevices[gJoystick_index], DIPROP_FFGAIN, &property.diph);
    for (i = 0; i < gCount_joystick_effects; i++) {
        DownloadDinputFFBEffectAtIndex(i);
    }
}

#if defined(REC2_MATCHING) && defined(_MSC_VER)
#pragma inline_depth()
#endif

// FUNCTION: CARMA2_HW 0x00458020
// FUNCTION: CARMA2_SW 0x00457db0
// FUNCTION: CARMA2_CHEAT 0x004584a0
void C2_HOOK_FASTCALL DownloadDinputFFBEffectAtIndex(int index) {
    IDirectInputEffect* effect = gDirectInputEffects[index];

    if (effect != NULL) {
        IDirectInputEffect_Download(effect);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00458430
// FUNCTION: CARMA2_SW 0x004581c0
// FUNCTION: CARMA2_CHEAT 0x004588b0
tJoystick_force_effect* C2_HOOK_FASTCALL GetJoystickEffect(int pIndex) {

    if (pIndex >= 0 && pIndex <= gCount_joystick_effects) {
        return &gJoystick_effects[pIndex];
    }
    return NULL;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00458040
// FUNCTION: CARMA2_SW 0x00457dd0
// FUNCTION: CARMA2_CHEAT 0x004584c0
void C2_HOOK_FASTCALL UnloadDinputFFBEffectAtIndex(int index) {
    IDirectInputEffect* effect = gDirectInputEffects[index];
    if (effect != NULL) {
        IDirectInputEffect_Unload(effect);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x00457c20
// FUNCTION: CARMA2_SW 0x004579b0
// FUNCTION: CARMA2_CHEAT 0x004580a0
int C2_HOOK_FASTCALL CreateDinputEffect(int joystick_index, tJoystick_effect_description* description, const char *name) {
    int effect_id;
    IDirectInputDevice2A *device;
    // GLOBAL: CARMA2_HW 0x00684620
    // GLOBAL: CARMA2_SW 0x0067ed60
    // GLOBAL: CARMA2_CHEAT 0x0068bec8
    static DWORD axis[2];

    C2_HOOK_BUG_ON(sizeof(tJoystick_effect_description) != 0x50);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tJoystick_effect_description, type, 0x0);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tJoystick_effect_description, type_specific_params, 0x4);
    C2_HOOK_BUG_ON(sizeof(description->type_specific_params) != 0x18);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tJoystick_effect_description, time_ms, 0x34);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tJoystick_effect_description, field_0x3c, 0x3c);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tJoystick_effect_description, field_0x48, 0x48);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tJoystick_effect_description, field_0x4c, 0x4c);

    effect_id = gCount_joystick_effects;
    if (effect_id >= (int)REC2_ASIZE(gJoystick_effects)) {
        dr_dprintf("Reached hardcoded limit for # of effects.");
        return -1;
    }
    device = gDirectInputJoystickDevices[joystick_index];
    if (device == NULL || !(gJoystickFFB & (1 << joystick_index))) {
        return -1;
    }
    gJoystick_effects[effect_id].di_effect.dwDuration = description->time_ms == 0xffffff ? -1 : 1000 * description->time_ms;
    gJoystick_effects[effect_id].di_effect.dwGain = description->field_0x3c;
    // FIXME: dwTriggerButton contains offset
    gJoystick_effects[effect_id].di_effect.dwTriggerButton = description->field_0x44 == -1 ? -1 : description->field_0x44 + 0x30;
    gJoystick_effects[effect_id].di_effect.dwTriggerRepeatInterval = description->field_0x48;
    gJoystick_effects[effect_id].field_0x60 = 100 * description->field_0x4c;
    if (description->field_0x40 == 0 || (gDirectInputJoystickInfos[joystick_index].devSubType & 0x2)) {
        gJoystick_effects[effect_id].di_effect.cAxes = 1;
        gJoystick_effects[effect_id].di_effect.rgdwAxes = axis;
        // FIXME: offset
        axis[0] = 0;
    } else if (description->field_0x40 == 1) {
        gJoystick_effects[effect_id].di_effect.cAxes = 1;
        gJoystick_effects[effect_id].di_effect.rgdwAxes = axis;
        // FIXME: offset
        axis[0] = 4;
    } else {
        gJoystick_effects[effect_id].di_effect.cAxes = 2;
        gJoystick_effects[effect_id].di_effect.rgdwAxes = axis;
        // FIXME: offset
        axis[0] = 0;
        axis[1] = 4;
    }
    memcpy(&gJoystick_effects[effect_id].type_specific_params,
        &description->type_specific_params,
        sizeof(tJoystick_effect_type_params));
    C2_HOOK_BUG_ON(sizeof(DIEFFECT) != 0x34);
    gJoystick_effects[effect_id].di_effect.dwSize = sizeof(DIEFFECT);
    gJoystick_effects[effect_id].di_effect.dwFlags = DIEFF_OBJECTOFFSETS | DIEFF_POLAR;
    gJoystick_effects[effect_id].di_effect.dwSamplePeriod = 0;
    gJoystick_effects[effect_id].di_effect.rglDirection = &gJoystick_effects[effect_id].field_0x60;
    gJoystick_effects[effect_id].field_0x64 = 0;
    gJoystick_effects[effect_id].di_effect.lpEnvelope = NULL;
    gJoystick_effects[effect_id].di_effect.lpvTypeSpecificParams = &gJoystick_effects[effect_id].type_specific_params;

    C2_HOOK_BUG_ON(sizeof(DICONSTANTFORCE) != 0x4);
    C2_HOOK_BUG_ON(sizeof(DIRAMPFORCE) != 0x8);
    C2_HOOK_BUG_ON(sizeof(DICONDITION) != 0x18);
    switch (description->type) {
    case eJoystick_effect_ConstantForce:
        gJoystick_effects[effect_id].di_effect.cbTypeSpecificParams = sizeof(DICONSTANTFORCE);
        break;
    case eJoystick_effect_RampForce:
        gJoystick_effects[effect_id].di_effect.cbTypeSpecificParams = sizeof(DIRAMPFORCE);
        break;
    case eJoystick_effect_CustomForce:
        gJoystick_effects[effect_id].di_effect.cbTypeSpecificParams = sizeof(DICUSTOMFORCE);
        break;
    case eJoystick_effect_Square:
        gJoystick_effects[effect_id].di_effect.cbTypeSpecificParams = sizeof(DIPERIODIC);
        break;
    case eJoystick_effect_Sine:
        gJoystick_effects[effect_id].di_effect.cbTypeSpecificParams = sizeof(DIPERIODIC);
        break;
    case eJoystick_effect_Triangle:
        gJoystick_effects[effect_id].di_effect.cbTypeSpecificParams = sizeof(DIPERIODIC);
        break;
    case eJoystick_effect_SawtoothUp:
        gJoystick_effects[effect_id].di_effect.cbTypeSpecificParams = sizeof(DIPERIODIC);
        break;
    case eJoystick_effect_SawtoothDown:
        gJoystick_effects[effect_id].di_effect.cbTypeSpecificParams = sizeof(DIPERIODIC);
        break;
    case eJoystick_effect_Spring_8:
        gJoystick_effects[effect_id].di_effect.cbTypeSpecificParams = sizeof(DICONDITION);
        break;
    case eJoystick_effect_Damper:
        gJoystick_effects[effect_id].di_effect.cbTypeSpecificParams = sizeof(DICONDITION);
        break;
    case eJoystick_effect_Inertia:
        gJoystick_effects[effect_id].di_effect.cbTypeSpecificParams = sizeof(DICONDITION);
        break;
    case eJoystick_effect_Friction:
        gJoystick_effects[effect_id].di_effect.cbTypeSpecificParams = sizeof(DICONDITION);
        break;
    case eJoystick_effect_Spring_9:
        // FIXME: what sizeof() is this? (tye = Spring)
        gJoystick_effects[effect_id].di_effect.cbTypeSpecificParams = 0x30;
        break;
    default:
        dr_dprintf("Illegal effect Type");
        return -1;
    }
    IDirectInputDevice2_CreateEffect(device,
        gJoystick_effect_guids[description->type],
        &gJoystick_effects[effect_id].di_effect,
        &gDirectInputEffects[gCount_joystick_effects],
        NULL);
    strcpy(gJoystick_effects[gCount_joystick_effects].name, name);
    gCount_joystick_effects += 1;
    return gCount_joystick_effects - 1;
}

// FUNCTION: CARMA2_HW 0x0045a390
// FUNCTION: CARMA2_SW 0x0045a120
// FUNCTION: CARMA2_CHEAT 0x0045a810
int C2_HOOK_FASTCALL ReadIforceEffectsNames(const char* path, char** names, int capacity) {
    FILE* f;
    int count;
    int i;
    int eof;
    char c;
    char buffer[128];
    char name_char[2];
    char type_char[2];
    char tail_char[2];

    count = 0;
    f = fopen(path, "rb");
    if (f == NULL) {
        return -1;
    }
    rewind(f);
    fread(buffer, 1, 5, f);
    if (strncmp(buffer, "ifpr", 4) != 0) {
        return 0;
    }
    fseek(f, 7, SEEK_CUR);
    while (!feof(f) && count < capacity) {
        strcpy(buffer, "");
        i = 0;
        name_char[1] = '\0';
        name_char[0] = fgetc(f);
        while (name_char[0] != '\0' && i < (int)REC2_ASIZE(buffer) && !feof(f)) {
            strcat(buffer, name_char);
            i++;
            name_char[0] = fgetc(f);
        }
        names[count] = malloc(strlen(buffer) + 1);
        strcpy(names[count], buffer);

        i = 0;
        type_char[1] = '\0';
        strcpy(buffer, "");
        type_char[0] = fgetc(f);
        while (type_char[0] != '\0' && i < (int)REC2_ASIZE(buffer) && !feof(f)) {
            strcat(buffer, type_char);
            i++;
            type_char[0] = fgetc(f);
        }
        fseek(f, 47, SEEK_CUR);

        tail_char[1] = '\0';
        do {
            i = 0;
            strcpy(buffer, "");
            tail_char[0] = fgetc(f);
            while (tail_char[0] != '\0' && i < (int)REC2_ASIZE(buffer) && !feof(f)) {
                strcat(buffer, tail_char);
                i++;
                tail_char[0] = fgetc(f);
            }
            if (feof(f)) {
                eof = 1;
            } else {
                eof = 0;
            }
        } while (strlen(buffer) != 0 && !eof);
        c = fgetc(f);
        while (ungetc(c, f) == 0 && !eof) {
            fseek(f, 1, SEEK_CUR);
            c = fgetc(f);
        }
        count++;
    }
    return count;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00458060
// FUNCTION: CARMA2_SW 0x00457df0
// FUNCTION: CARMA2_CHEAT 0x004584e0
int C2_HOOK_FASTCALL UnloadDinputFFBEfectwithName(const char *name) {
    int i;

    for (i = 0; i < gCount_joystick_effects; i++) {
        if (strcmp(gJoystick_effects[i].name, name) == 0) {
            UnloadDinputFFBEffectAtIndex(i);
            return 1;
        }
    }
    return 0;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

int C2_HOOK_FASTCALL ResetForceFeedback(void) {
	int result;
    int i;

    result = 0;
    if (gJoystickFFB != 0) {
        for (i = 0; i < MAX_COUNT_JOYSTICKS; i++) {
            IDirectInputDevice2A *device = gDirectInputJoystickDevices[i];
            if (device != NULL && (gJoystickFFB & (1 << i))) {
                IDirectInputDevice2_SendForceFeedbackCommand(device, DISFFC_RESET);
                result = 1;
            }
        }
    }
    return result;
}

// FUNCTION: CARMA2_HW 0x00457760
// FUNCTION: CARMA2_SW 0x004574f0
// FUNCTION: CARMA2_CHEAT 0x00457be0
int C2_HOOK_FASTCALL InitForceFeedback(void) {
    tPath_name path;
    int count_effects;
    char *effect_names[20];
    int i;

    if (gCountEnumeratedJoystickDinputDevices == 0) {
        JoystickDInputBegin();
    }

    if (gJoystickFFB != 0) {
        for (i = 0; i < MAX_COUNT_JOYSTICKS; i++) {
            IDirectInputDevice2A *device = gDirectInputJoystickDevices[i];
            if (device != NULL && (gJoystickFFB & (1 << i))) {
                IDirectInputDevice2_SendForceFeedbackCommand(device, DISFFC_RESET);
                gForceFeedbackAvailable = 1;
            }
        }
    }
    if (gForceFeedbackAvailable) {
        PathCat(path, gApplication_path, "FFB.IFR");
        gIfr_project = IFLoadProjectFile(path, gDirectInputJoystickDevices[gJoystick_index]);
        if (gIfr_project != NULL) {
            count_effects = ReadIforceEffectsNames(path, effect_names, REC2_ASIZE(effect_names));
            for (i = 0; i < count_effects; i++) {
                int count;
                IFR_Effect **effects;
                IFR_Effect *effect;
                char *name;

                effects = IFCreateEffectStructs(gIfr_project, effect_names[i], &count);
                name = effect_names[i];
                effect = effects[0];
                gJoystick_effects[gCount_joystick_effects].di_effect = *effect->di_effect;
                IDirectInputDevice2_CreateEffect(gDirectInputJoystickDevices[gJoystick_index], &effect->guid, &gJoystick_effects[gCount_joystick_effects].di_effect, &gDirectInputEffects[gCount_joystick_effects], NULL);
                strcpy(gJoystick_effects[gCount_joystick_effects].name, name);
                gCount_joystick_effects += 1;
                UnloadDinputFFBEfectwithName(effect_names[i]);
            }
            IFReleaseProject(gIfr_project);
        } else {
            PDFatalError("Cant enable I-Force");
        }
    }
    return gForceFeedbackAvailable;
}

#if defined(REC2_MATCHING) && defined(_MSC_VER)
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00457ff0
// FUNCTION: CARMA2_SW 0x00457d80
// FUNCTION: CARMA2_CHEAT 0x00458470
void C2_HOOK_FASTCALL ResetDInputJoystickFFB(int pIndex) {
    IDirectInputDevice2A *device;

    device = gDirectInputJoystickDevices[pIndex];
    if (device != NULL && (gJoystickFFB & (1 << pIndex))) {
        IDirectInputDevice2_SendForceFeedbackCommand(device, DISFFC_STOPALL);
    }
}

#if defined(REC2_MATCHING) && defined(_MSC_VER)
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x00458520
// FUNCTION: CARMA2_SW 0x004582b0
// FUNCTION: CARMA2_CHEAT 0x004589a0
void C2_HOOK_FASTCALL RegisterJoystickFFBForces(void) {
    tJoystick_effect_description description;

#ifdef REC2_FIX_BUGS
    memset(&description, 0, sizeof(description));
#endif
    description.type = eJoystick_effect_Friction;
    description.type_specific_params.friction.field_0x0 = 0;
    description.type_specific_params.friction.field_0x4 = 10000;
    description.type_specific_params.friction.field_0x8 = 10000;
    description.time_ms = 5000000;
    description.field_0x3c = 5000;
    description.field_0x44 = -1;
    description.field_0x4c = 0x5a;
    gBasic_friction_joystick_effect_index = CreateDinputEffect(gJoystick_index, &description, "Basic Friction");

#ifdef REC2_FIX_BUGS
    memset(&description, 0, sizeof(description));
#endif
    description.type = eJoystick_effect_ConstantForce;
    description.type_specific_params.constant.lMagnitude = 0;
    description.time_ms = 5000000;
    description.field_0x38 = 1000;
    description.field_0x3c = 5000;
    description.field_0x44 = -1;
    description.field_0x4c = 0x5a;
    gBasic_force_joystick_effect_index = CreateDinputEffect(gJoystick_index, &description, "Basic Force");

#ifdef REC2_FIX_BUGS
    memset(&description, 0, sizeof(description));
#endif
    description.type = eJoystick_effect_ConstantForce;
    description.type_specific_params.constant.lMagnitude = 0;
    description.time_ms = 1000000;
    description.field_0x38 = 1000;
    description.field_0x3c = 5000;
    description.field_0x44 = -1;
    description.field_0x4c = 0x5a;
    gCollision_force_joystick_effect_index = CreateDinputEffect(gJoystick_index, &description, "Collision Force");
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00458610
// FUNCTION: CARMA2_SW 0x004583a0
// FUNCTION: CARMA2_CHEAT 0x00458a90
int C2_HOOK_FASTCALL SetDinputEffectGain(int pIndex, int pGain) {
    IDirectInputEffect* effect;

    if (!gForceFeedbackAvailable) {
        return 0;
    }
    if (gJoystick_effects[pIndex].di_effect.dwGain != pGain) {
        gJoystick_effects[pIndex].di_effect.dwGain = pGain;
    }
    effect = gDirectInputEffects[pIndex];
    if (effect != NULL) {
        IDirectInputEffect_SetParameters(effect, &gJoystick_effects[pIndex].di_effect, DIEP_GAIN);
    }
    return 1;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x00458660
// FUNCTION: CARMA2_SW 0x004583f0
// FUNCTION: CARMA2_CHEAT 0x00458ae0
int C2_HOOK_FASTCALL PDSetJoystickFrictionFFB(int pGain) {

    if (!gForceFeedbackAvailable) {
        return 0;
    }
    if (pGain < 1) {
        StopDinputEffect(gBasic_friction_joystick_effect_index);
        return 1;
    }
    if (pGain > 10000) {
        pGain = 10000;
    }
    SetDinputEffectGain(gBasic_friction_joystick_effect_index, pGain);
    StartDinputEffect(gBasic_friction_joystick_effect_index);
    return 1;
}

// FUNCTION: CARMA2_HW 0x004586b0
// FUNCTION: CARMA2_SW 0x00458440
// FUNCTION: CARMA2_CHEAT 0x00458b30
int C2_HOOK_FASTCALL PDSetJoystickForceFFB(int pForce) {
    IDirectInputEffect* effect;

    if (gForceFeedbackAvailable) {
        if (pForce > 10000) {
            pForce = 10000;
        }
        if (gJoystick_effects[gBasic_force_joystick_effect_index].type_specific_params.constant.lMagnitude != pForce) {
            gJoystick_effects[gBasic_force_joystick_effect_index].type_specific_params.constant.lMagnitude = pForce;
            effect = gDirectInputEffects[gBasic_force_joystick_effect_index];
            if (effect != NULL) {
                IDirectInputEffect_SetParameters(effect, &gJoystick_effects[gBasic_force_joystick_effect_index].di_effect, DIEP_TYPESPECIFICPARAMS);
            }
            StartDinputEffect(gBasic_force_joystick_effect_index);
            return 1;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00458720
// FUNCTION: CARMA2_SW 0x004584b0
// FUNCTION: CARMA2_CHEAT 0x00458ba0
int C2_HOOK_FASTCALL SetJoystickCollisionFFB(int pForce, LONG pDirection) {
    IDirectInputEffect* effect;

    if (!gForceFeedbackAvailable) {
        return 0;
    }
    if (pForce > 10000) {
        pForce = 10000;
    }
    gJoystick_effects[gCollision_force_joystick_effect_index].type_specific_params.constant.lMagnitude = pForce;
    gJoystick_effects[gCollision_force_joystick_effect_index].field_0x60 = pDirection;
    effect = gDirectInputEffects[gCollision_force_joystick_effect_index];
    if (effect != NULL) {
        IDirectInputEffect_SetParameters(effect, &gJoystick_effects[gCollision_force_joystick_effect_index].di_effect, DIEP_TYPESPECIFICPARAMS);
        IDirectInputEffect_SetParameters(gDirectInputEffects[gCollision_force_joystick_effect_index], &gJoystick_effects[gCollision_force_joystick_effect_index].di_effect, DIEP_DIRECTION);
    }
    StartDinputEffect(gCollision_force_joystick_effect_index);
    return 1;
}

// FUNCTION: CARMA2_HW 0x00458860
// FUNCTION: CARMA2_SW 0x004585f0
// FUNCTION: CARMA2_CHEAT 0x00458ce0
int C2_HOOK_FASTCALL JoystickDInputBegin(void) {
    int i;

    if (InitDirectInput()) {
        return 0;
    }
    if (!gDirectInputJoystickEnumerated) {
        gDirectInputJoystickEnumerated = 1;
        if (gCountEnumeratedJoystickDinputDevices == 0) {
            IDirectInput_EnumDevices(gDirectInputJoystickHandle, DIDEVTYPE_JOYSTICK, Win32DInputJoystickEnum, gDirectInputJoystickHandle, DIEDFL_ATTACHEDONLY);
        }
        if (gCountEnumeratedJoystickDinputDevices != 0) {
            for (i = 0; i < MAX_COUNT_JOYSTICKS; i++) {
                JoystickDInputGetInfo(i, NULL, NULL);
                AcquireDInputJoystickDevice(i);
            }
            gJoystick_index = 0;
        }
        if (gJoystick_index < 0) {
            return 0;
        }
        if (InitForceFeedback()) {
            ResetDInputJoystickFFB(gJoystick_index);
            RegisterJoystickFFBForces();
        }
    }
    return gCountEnumeratedJoystickDinputDevices;
}

// FUNCTION: CARMA2_HW 0x0051ba10
// FUNCTION: CARMA2_SW 0x005157e0
// FUNCTION: CARMA2_CHEAT 0x005212c0
void C2_HOOK_FASTCALL KeyBegin(void) {
    memset(gASCII_table, 0, sizeof(gASCII_table));
    memset(gASCII_shift_table, 0, sizeof(gASCII_shift_table));

    gASCII_table[11] = '0';
    gASCII_table[12] = '1';
    gASCII_table[13] = '2';
    gASCII_table[14] = '3';
    gASCII_table[15] = '4';
    gASCII_table[16] = '5';
    gASCII_table[17] = '6';
    gASCII_table[18] = '7';
    gASCII_table[19] = '8';
    gASCII_table[20] = '9';
    gASCII_table[21] = 'a';
    gASCII_table[22] = 'b';
    gASCII_table[23] = 'c';
    gASCII_table[24] = 'd';
    gASCII_table[25] = 'e';
    gASCII_table[26] = 'f';
    gASCII_table[27] = 'g';
    gASCII_table[28] = 'h';
    gASCII_table[29] = 'i';
    gASCII_table[30] = 'j';
    gASCII_table[31] = 'k';
    gASCII_table[32] = 'l';
    gASCII_table[33] = 'm';
    gASCII_table[34] = 'n';
    gASCII_table[35] = 'o';
    gASCII_table[36] = 'p';
    gASCII_table[37] = 'q';
    gASCII_table[38] = 'r';
    gASCII_table[39] = 's';
    gASCII_table[40] = 't';
    gASCII_table[41] = 'u';
    gASCII_table[42] = 'v';
    gASCII_table[43] = 'w';
    gASCII_table[44] = 'x';
    gASCII_table[45] = 'y';
    gASCII_table[46] = 'z';
    gASCII_table[48] = '-';
    gASCII_table[49] = '=';
    gASCII_table[50] = 0x7f;
    gASCII_table[51] = '\r';
    gASCII_table[52] = '\r';
    gASCII_table[53] = '\t';
    gASCII_table[58] = '.';
    gASCII_table[59] = ',';
    gASCII_table[63] = 0x1b;
    gASCII_table[106] = ' ';

    memcpy(gASCII_shift_table, gASCII_table, sizeof(gASCII_table));

    gASCII_shift_table[21] = 'A';
    gASCII_shift_table[22] = 'B';
    gASCII_shift_table[23] = 'C';
    gASCII_shift_table[24] = 'D';
    gASCII_shift_table[25] = 'E';
    gASCII_shift_table[26] = 'F';
    gASCII_shift_table[27] = 'G';
    gASCII_shift_table[28] = 'H';
    gASCII_shift_table[29] = 'I';
#if defined(REC2_FIX_BUGS)
    gASCII_shift_table[30] = 'J';
#endif
    gASCII_shift_table[31] = 'K';
    gASCII_shift_table[32] = 'L';
    gASCII_shift_table[33] = 'M';
    gASCII_shift_table[34] = 'N';
    gASCII_shift_table[35] = 'O';
    gASCII_shift_table[36] = 'P';
    gASCII_shift_table[37] = 'Q';
    gASCII_shift_table[38] = 'R';
    gASCII_shift_table[39] = 'S';
    gASCII_shift_table[40] = 'T';
    gASCII_shift_table[41] = 'U';
    gASCII_shift_table[42] = 'V';
    gASCII_shift_table[43] = 'W';
    gASCII_shift_table[44] = 'X';
    gASCII_shift_table[45] = 'Y';
    gASCII_shift_table[46] = 'Z';

    gScan_code[11] = DIK_0;
    gScan_code[12] = DIK_1;
    gScan_code[13] = DIK_2;
    gScan_code[14] = DIK_3;
    gScan_code[15] = DIK_4;
    gScan_code[16] = DIK_5;
    gScan_code[17] = DIK_6;
    gScan_code[18] = DIK_7;
    gScan_code[19] = DIK_8;
    gScan_code[20] = DIK_9;
    gScan_code[21] = DIK_A;
    gScan_code[22] = DIK_B;
    gScan_code[23] = DIK_C;
    gScan_code[24] = DIK_D;
    gScan_code[25] = DIK_E;
    gScan_code[26] = DIK_F;
    gScan_code[27] = DIK_G;
    gScan_code[28] = DIK_H;
    gScan_code[29] = DIK_I;
    gScan_code[30] = DIK_J;
    gScan_code[31] = DIK_K;
    gScan_code[32] = DIK_L;
    gScan_code[33] = DIK_M;
    gScan_code[34] = DIK_N;
    gScan_code[35] = DIK_O;
    gScan_code[36] = DIK_P;
    gScan_code[37] = DIK_Q;
    gScan_code[38] = DIK_R;
    gScan_code[39] = DIK_S;
    gScan_code[40] = DIK_T;
    gScan_code[41] = DIK_U;
    gScan_code[42] = DIK_V;
    gScan_code[43] = DIK_W;
    gScan_code[44] = DIK_X;
    gScan_code[45] = DIK_Y;
    gScan_code[46] = DIK_Z;
    gScan_code[47] = DIK_GRAVE;
    gScan_code[48] = DIK_MINUS;
    gScan_code[49] = DIK_EQUALS;
    gScan_code[50] = DIK_BACK;
    gScan_code[51] = DIK_RETURN;
    gScan_code[52] = DIK_NUMPADENTER;
    gScan_code[4] = DIK_CAPITAL;
    gScan_code[53] = DIK_TAB;
    gScan_code[54] = DIK_SLASH;
    gScan_code[55] = DIK_BACKSLASH;
    gScan_code[56] = DIK_SEMICOLON;
    gScan_code[57] = DIK_APOSTROPHE;
    gScan_code[58] = DIK_PERIOD;
    gScan_code[59] = DIK_COMMA;
    gScan_code[60] = DIK_LBRACKET;
    gScan_code[61] = DIK_RBRACKET;
    gScan_code[63] = DIK_ESCAPE;
    gScan_code[64] = DIK_INSERT;
    gScan_code[65] = DIK_DELETE;
    gScan_code[66] = DIK_HOME;
    gScan_code[67] = DIK_END;
    gScan_code[68] = DIK_PRIOR;
    gScan_code[69] = DIK_NEXT;
    gScan_code[70] = DIK_LEFT;
    gScan_code[71] = DIK_RIGHT;
    gScan_code[72] = DIK_UP;
    gScan_code[73] = DIK_DOWN;
    gScan_code[74] = DIK_NUMLOCK;
    gScan_code[75] = DIK_DIVIDE;
    gScan_code[76] = DIK_MULTIPLY;
    gScan_code[77] = DIK_SUBTRACT;
    gScan_code[78] = DIK_ADD;
    gScan_code[79] = DIK_DECIMAL;
    gScan_code[81] = DIK_NUMPAD0;
    gScan_code[82] = DIK_NUMPAD1;
    gScan_code[83] = DIK_NUMPAD2;
    gScan_code[84] = DIK_NUMPAD3;
    gScan_code[80] = 0;
    gScan_code[62] = 0;
    gScan_code[85] = DIK_NUMPAD4;
    gScan_code[86] = DIK_NUMPAD5;
    gScan_code[87] = DIK_NUMPAD6;
    gScan_code[88] = DIK_NUMPAD7;
    gScan_code[89] = DIK_NUMPAD8;
    gScan_code[90] = DIK_NUMPAD9;
    gScan_code[91] = DIK_F1;
    gScan_code[92] = DIK_F2;
    gScan_code[93] = DIK_F3;
    gScan_code[94] = DIK_F4;
    gScan_code[95] = DIK_F5;
    gScan_code[96] = DIK_F6;
    gScan_code[97] = DIK_F7;
    gScan_code[98] = DIK_F8;
    gScan_code[99] = DIK_F9;
    gScan_code[100] = DIK_F10;
    gScan_code[101] = DIK_F11;
    gScan_code[102] = DIK_F12;
    gScan_code[103] = DIK_SYSRQ;
    gScan_code[104] = DIK_SCROLL;
    gScan_code[106] = DIK_SPACE;
    gScan_code[5] = DIK_RSHIFT;
    gScan_code[6] = DIK_RMENU;
    gScan_code[7] = DIK_RCONTROL;
    gScan_code[8] = DIK_LSHIFT;
    gScan_code[9] = DIK_LMENU;
    gScan_code[10] = DIK_LCONTROL;
    gScan_code[3] = 0xff;
    gScan_code[105] = 0xff;
    gScan_code[0] = 0xff;
    gScan_code[1] = 0xff;
    gScan_code[2] = 0xff;
}

// FUNCTION: CARMA2_HW 0x00459690
// FUNCTION: CARMA2_SW 0x00459420
// FUNCTION: CARMA2_CHEAT 0x00459b10
tU32 C2_HOOK_FASTCALL PDGetJoystickButtonStates(void) {
    IDirectInputDevice2 *device;
    HRESULT res;

    if (gJoystick_index == -1) {
        return 0;
    }
    device = gDirectInputJoystickDevices[gJoystick_index];
    if (device == NULL) {
        return 0;
    }
    res = IDirectInputDevice2_Poll(device);
    if (FAILED(res)) {
        switch (res) {
        case DIERR_INPUTLOST:
        case DIERR_NOTACQUIRED:
            if (AcquireDInputJoystickDevice(gJoystick_index) == 0) {
                dr_dprintf("couldn't reacquire joystick %d ", gJoystick_index);
                return 0;
            }
            break;
        default:
            dr_dprintf("Can't poll, unknown error\n");
            return 0;
        }
    } else {
        DIJOYSTATE device_state;
        tU32 button_mask;
        int i;

        C2_HOOK_BUG_ON(sizeof(device_state) != 0x50);
        res = IDirectInputDevice2_GetDeviceState(device, sizeof(device_state), &device_state);
        if (FAILED(res)) {
            if (res == DIERR_INPUTLOST) {
                AcquireDInputJoystickDevice(gJoystick_index);
            }
            return 0;
        }
        button_mask = 0;
        for (i = 0; i < 32; i++) {
            if (device_state.rgbButtons[i] & 0x80) {
                button_mask |= (1 << i);
            }
        }
        return button_mask;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0045b360
// FUNCTION: CARMA2_SW 0x0045ade0
// FUNCTION: CARMA2_CHEAT 0x0045b7e0
void C2_HOOK_FASTCALL PDSetKeysFromJoystick(int *keys) {
    if (gJoystick_index != -1) {
        tU32 button_mask;

        button_mask = PDGetJoystickButtonStates();
        if (PDGetCurrentJoystickData() != NULL) {
            int i;

            for (i = 0; i < 32; i++) {
                if (button_mask & (1 << i)) {
                    keys[107 + i] = 1;
                } else {
                    keys[107 + i] = 0;
                }
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x0051d1d0
// FUNCTION: CARMA2_SW 0x00518ae0
// FUNCTION: CARMA2_CHEAT 0x00522dc0
void C2_HOOK_FASTCALL PDReadJoysticks(void) {

#ifdef REC2_HW
    if (gJoystick_index != -1) {
        gJoy1_valid = 1;
        return;
    }
#endif
    if (gJoy1_valid) {
        if (joyGetPosEx(0, &gJoy1_info) != JOYERR_NOERROR) {
            gJoy1_valid = 0;
        }
    }
    if (gJoy2_valid) {
        if (joyGetPosEx(1, &gJoy2_info) != JOYERR_NOERROR) {
            gJoy2_valid = 0;
        }
    }
}

// FUNCTION: CARMA2_HW 0x00459050
// FUNCTION: CARMA2_SW 0x00458de0
int C2_HOOK_FASTCALL GetDirectInputJoy1X(void) {
    IDirectInputDevice2A* device;
    HRESULT res;
    DIJOYSTATE joy_state;
    int x;

    if (gJoystick_index == -1) {
        return -1;
    }
    device = gDirectInputJoystickDevices[gJoystick_index];
    if (device == NULL) {
        return -1;
    }
    if (!gINT_00595f98) {
        return -1;
    }
    res = IDirectInputDevice2_Poll(device);
    if (res != DI_OK) {
        if (res == DIERR_INPUTLOST || res == DIERR_NOTACQUIRED) {
            if (AcquireDInputJoystickDevice(gJoystick_index) == 0) {
                dr_dprintf("couldn't reacquire joystick %d ", gJoystick_index);
            }
        } else {
            dr_dprintf("Can't poll, unknown error\n");
        }
        return -1;
    }

    res = IDirectInputDevice_GetDeviceState(device, sizeof(joy_state), &joy_state);
    if (res != DI_OK) {
        if (res == DIERR_INPUTLOST) {
            if (AcquireDInputJoystickDevice(gJoystick_index) == 0) {
                dr_dprintf("couldn't reacquire joystick %d ", gJoystick_index);
            }
        } else {
            dr_dprintf("Can't poll, unknown error\n");
        }
        return -1;
    }
    x = (int)((float)(joy_state.lX - 0x7fff) * gJoystick_x_steering + (float)0x7fff);
    if (x > 0xffff) {
        x = 0xffff;
    }
    if (x < 0) {
        x = 0;
    }
    return x;
}

// FUNCTION: CARMA2_HW 0x00459370
int C2_HOOK_FASTCALL GetDirectInputJoy1Y(void) {
    IDirectInputDevice2A* device;
    HRESULT res;
    DIJOYSTATE joy_state;
    int y;

    if (gJoystick_index == -1) {
        return -1;
    }
    device = gDirectInputJoystickDevices[gJoystick_index];
    if (device == NULL) {
        return -1;
    }
    if (!gINT_00595f9c) {
        return -1;
    }
    res = IDirectInputDevice2_Poll(device);
    if (res != DI_OK) {
        if (res == DIERR_INPUTLOST || res == DIERR_NOTACQUIRED) {
            if (AcquireDInputJoystickDevice(gJoystick_index) == 0) {
                dr_dprintf("couldn't reacquire joystick %d ", gJoystick_index);
            }
        } else {
            dr_dprintf("Can't poll, unknown error\n");
        }
        return -1;
    }

    res = IDirectInputDevice_GetDeviceState(device, sizeof(joy_state), &joy_state);
    if (res != DI_OK) {
        if (res == DIERR_INPUTLOST) {
            if (AcquireDInputJoystickDevice(gJoystick_index) == 0) {
                dr_dprintf("couldn't reacquire joystick %d ", gJoystick_index);
            }
        } else {
            dr_dprintf("Can't poll, unknown error\n");
        }
        return -1;
    }
    y = (int)((float)(joy_state.lY - 0x7fff) * gJoystick_y_throttle + (float)0x7fff);
    if (y > 0xffff) {
        y = 0xffff;
    }
    if (y < 0) {
        y = 0;
    }
    return y;
}

// FUNCTION: CARMA2_HW 0x0051d2c0
// FUNCTION: CARMA2_SW 0x00518bb0
// FUNCTION: CARMA2_CHEAT 0x00522eb0
tU32 C2_HOOK_FASTCALL PDGetJoy1Button1(void) {

    if (gJoy1_valid) {
        return gJoy1_info.dwButtons & (1 << 0);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0051d2e0
// FUNCTION: CARMA2_SW 0x00518bd0
// FUNCTION: CARMA2_CHEAT 0x00522ed0
tU32 C2_HOOK_FASTCALL PDGetJoy1Button2(void) {

    if (gJoy1_valid) {
        return gJoy1_info.dwButtons & (1 << 1);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0051d300
// FUNCTION: CARMA2_SW 0x00518bf0
// FUNCTION: CARMA2_CHEAT 0x00522ef0
tU32 C2_HOOK_FASTCALL PDGetJoy1Button3(void) {

    if (gJoy1_valid) {
        return gJoy1_info.dwButtons & (1 << 2);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0051d320
// FUNCTION: CARMA2_SW 0x00518c10
// FUNCTION: CARMA2_CHEAT 0x00522f10
tU32 C2_HOOK_FASTCALL PDGetJoy1Button4(void) {

    if (gJoy1_valid) {
        return gJoy1_info.dwButtons & (1 << 3);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0051d230
// FUNCTION: CARMA2_SW 0x00518b30
// FUNCTION: CARMA2_CHEAT 0x00522e20
int C2_HOOK_FASTCALL PDGetJoy1X(void) {

    if (gJoystick_index != -1) {
        return GetDirectInputJoy1X();
    }
    return -1;
}

// FUNCTION: CARMA2_HW 0x0051d250
// FUNCTION: CARMA2_SW 0x00518b50
// FUNCTION: CARMA2_CHEAT 0x00522e40
int C2_HOOK_FASTCALL PDGetJoy1Y(void) {

    if (gJoystick_index != -1) {
        return GetDirectInputJoy1Y();
    }
    return -1;
}

// FUNCTION: CARMA2_HW 0x0051d340
// FUNCTION: CARMA2_SW 0x00518c30
// FUNCTION: CARMA2_CHEAT 0x00522f30
tU32 C2_HOOK_FASTCALL PDGetJoy2Button1(void) {

#ifdef REC2_HW
    if (gJoy1_valid && gUINT_006ad094 >= 5  ) {
        return gJoy1_info.dwButtons & (1 << 4);
    }
#endif
    if (gJoy2_valid) {
        return gJoy2_info.dwButtons & (1 << 0);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0051d370
// FUNCTION: CARMA2_SW 0x00518c50
// FUNCTION: CARMA2_CHEAT 0x00522f60
tU32 C2_HOOK_FASTCALL PDGetJoy2Button2(void) {

#ifdef REC2_HW
    if (gJoy1_valid && gUINT_006ad094 >= 6) {
        return gJoy1_info.dwButtons & (1 << 5);
    }
#endif
    if (gJoy2_valid) {
        return gJoy2_info.dwButtons & (1 << 1);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0051d3a0
// FUNCTION: CARMA2_SW 0x00518c70
// FUNCTION: CARMA2_CHEAT 0x00522f90
tU32 C2_HOOK_FASTCALL PDGetJoy2Button3(void) {

#ifdef REC2_HW
    if (gJoy1_valid && gUINT_006ad094 >= 7) {
        return gJoy1_info.dwButtons & (1 << 6);
    }
#endif
    if (gJoy2_valid) {
        return gJoy2_info.dwButtons & (1 << 2);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0051d3d0
// FUNCTION: CARMA2_SW 0x00518c90
// FUNCTION: CARMA2_CHEAT 0x00522fc0
tU32 C2_HOOK_FASTCALL PDGetJoy2Button4(void) {

#ifdef REC2_HW
    if (gJoy1_valid && gUINT_006ad094 >= 8) {
        return gJoy1_info.dwButtons & (1 << 7);
    }
#endif
    if (gJoy2_valid) {
        return gJoy2_info.dwButtons & (1 << 3);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0051d270
// FUNCTION: CARMA2_SW 0x00518b70
// FUNCTION: CARMA2_CHEAT 0x00522e60
int C2_HOOK_FASTCALL PDGetJoy2X(void) {

#ifdef REC2_HW
    if (gJoy1_valid && (gINT_006ad0b8 & 0x2)) {
        return gJoy1_info.dwRpos;
    }
#endif
    if (gJoy2_valid) {
        return gJoy2_info.dwXpos;
    }
    return -1;
}

// FUNCTION: CARMA2_HW 0x0051d2a0
// FUNCTION: CARMA2_SW 0x00518b90
// FUNCTION: CARMA2_CHEAT 0x00522e90
int C2_HOOK_FASTCALL PDGetJoy2Y(void) {

    if (gJoy2_valid) {
        return gJoy2_info.dwYpos;
    }
    return -1;
}

// FUNCTION: CARMA2_HW 0x004575b0
// FUNCTION: CARMA2_CHEAT 0x00457a30
void C2_HOOK_FASTCALL PDInitJoysticks(void) {

    if (gCountEnumeratedJoystickDinputDevices == 0) {
        JoystickDInputBegin();
    }

    ResetForceFeedback();
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00457eb0
// FUNCTION: CARMA2_SW 0x00457c40
// FUNCTION: CARMA2_CHEAT 0x00458330
void C2_HOOK_FASTCALL StartDinputEffect(int pIndex) {
    IDirectInputEffect* effect;

    effect = gDirectInputEffects[pIndex];
    if (effect != NULL) {
        IDirectInputEffect_Start(effect, 1, 0);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00457ed0
// FUNCTION: CARMA2_SW 0x00457c60
// FUNCTION: CARMA2_CHEAT 0x00458350
void C2_HOOK_FASTCALL StopDinputEffect(int pIndex) {
    IDirectInputEffect* effect;

    effect = gDirectInputEffects[pIndex];
    if (effect != NULL) {
        IDirectInputEffect_Stop(effect);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x0045a070
// FUNCTION: CARMA2_SW 0x00459e00
int C2_HOOK_FASTCALL PDEnableJoysticks(void) {
    int count;

    count = gCountEnumeratedJoystickDinputDevices;
    if (count != 0) {
        gJoystick_index = gLast_joystick_index != -1 ? gLast_joystick_index : 0;
    }
    if (gDirectInputJoystickDevices[gJoystick_index] != NULL
            && (gJoystickFFB & (1 << gJoystick_index))) {
        gForceFeedbackAvailable = 1;
    }
    return count;
}

// FUNCTION: CARMA2_HW 0x0045a0c0
// FUNCTION: CARMA2_SW 0x00459e50
int C2_HOOK_FASTCALL PDDisableJoysticks(void) {

    gLast_joystick_index = gJoystick_index;
    gJoystick_index = -1;
    gForceFeedbackAvailable = 0;
    return gCountEnumeratedJoystickDinputDevices;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x004580e0
// FUNCTION: CARMA2_SW 0x00457e70
// FUNCTION: CARMA2_CHEAT 0x00458560
int C2_HOOK_FASTCALL PDFindJoystickEffect(const char* effectName) {
    int i;

    for (i = 0; i < gCount_joystick_effects; i++) {

        if (strcmp(gJoystick_effects[i].name, effectName) == 0) {
            return i;
        }
    }
    return -1;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x0045c720
// FUNCTION: CARMA2_SW 0x0045c160
// FUNCTION: CARMA2_CHEAT 0x0045cba0
void C2_HOOK_FASTCALL PDPlayFFBEffect(const char* effectName) {

    if (gForceFeedbackAvailable) {
        int index = PDFindJoystickEffect(effectName);
        if (index != -1) {
            StartDinputEffect(index);
        }
    }
}

// FUNCTION: CARMA2_HW 0x0045c6b0
// FUNCTION: CARMA2_SW 0x0045c0f0
// FUNCTION: CARMA2_CHEAT 0x0045cb30
void C2_HOOK_FASTCALL PlayExclusiveFFBEffect(const char* pEffect_name, int pArg2) {
    int index;
    tJoystick_force_effect* effect;

    if (gForceFeedbackAvailable) {
        index = PDFindJoystickEffect(pEffect_name);
        if (index != -1) {
            if (gCurrent_exclusive_ffb_effect != -1) {
                if (gCurrent_exclusive_ffb_effect != index) {
                    StopDinputEffect(gCurrent_exclusive_ffb_effect);
                    UnloadDinputFFBEffectAtIndex(gCurrent_exclusive_ffb_effect);
                    gCurrent_exclusive_ffb_effect = -1;
                }
                if (gCurrent_exclusive_ffb_effect != -1) {
                    effect = GetJoystickEffect(gCurrent_exclusive_ffb_effect);
                    if (pArg2 == 0 && effect != NULL && effect->di_effect.dwDuration == (DWORD)-1) {
                        return;
                    }
                }
            }
            gCurrent_exclusive_ffb_effect = index;
            StartDinputEffect(index);
        }
    }
}

// FUNCTION: CARMA2_HW 0x0045c550
// FUNCTION: CARMA2_SW 0x0045bf90
// FUNCTION: CARMA2_CHEAT 0x0045c9d0
int C2_HOOK_FASTCALL PDIsJoystickDPadEnabled(void) {

    tButtonJoystickInfo* joystick_info;

    joystick_info = PDGetCurrentJoystickData();
    if (joystick_info != NULL) {
        return joystick_info->field_0xe0;
    }
    return 0;
}
