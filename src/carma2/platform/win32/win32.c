/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "win32.h"

#include "win32_dinput.h"
#include "win32_sound.h"
#include "win32_windows.h"
#include "win32_ssdx.h"

#include "05-drmem.h"
#include "52-errors.h"
#include "globvars.h"
#include "18-graphics2.h"
#include "18b-graphics2.h"
#include "02-init.h"
#include "42-input.h"
#include "40-main.h"
#include "52-errors.h"
#include "25-grafdata.h"
#include "platform.h"
#include "41-utility.h"
#include "joystick.h"
#include "70-packfile.h"

#include "rec2_macros.h"

#include "c2_direct.h"
#include <stdio.h>
#include "c2_string.h"
#include <time.h>

#include "brender/brender.h"
#include "rec2_types.h"

#include <direct.h>
#include <windows.h>
#include <dinput.h>

#ifndef GET_SC_WPARAM
#endif

#if defined(_MSC_VER) && _MSC_VER < 1300
#define GET_SC_WPARAM(wParam) ((int)wParam &0xfff0)
#define INVALID_FILE_ATTRIBUTES ((DWORD)-1)
typedef LONG LSTATUS;
#define __debugbreak() __asm int 3
#endif

#ifdef REC2_SW
// GLOBAL: CARMA2_SW 0x006a6c54
int gDefault_spec_index;
#else
// GLOBAL: CARMA2_HW 0x00662200
// GLOBAL: CARMA2_CHEAT 0x00669a68
int gDefault_spec_index = 1;
#endif

// GLOBAL: CARMA2_HW 0x00662204
int gDefault_data_index = 1;

// GLOBAL: CARMA2_HW 0x00662208
// GLOBAL: CARMA2_SW 0x0065caf0
// GLOBAL: CARMA2_CHEAT 0x00669a70
tGraf_spec gGraf_specs[2] = {
    {8, 1, 0, 320, 200, 0, 0, "32X20X8", "320x200 init string", 320, 320, 200, 0},
    {8, 1, 0, 640, 480, 0, 0, "64X48X8", "640x480 init string", 640, 640, 480, 0},
};

// GLOBAL: CARMA2_HW 0x00762324
// GLOBAL: CARMA2_SW 0x00758884
// GLOBAL: CARMA2_CHEAT 0x007699c4
int gGraf_spec_index;

// GLOBAL: CARMA2_HW 0x0074ca60
// GLOBAL: CARMA2_SW 0x007430c4
// GLOBAL: CARMA2_CHEAT 0x00754100
int gNbPixelBits;

// GLOBAL: CARMA2_HW 0x0074ca94
// GLOBAL: CARMA2_CHEAT 0x00754134
int gUnknown_int_0074ca94;

// GLOBAL: CARMA2_HW 0x0074cf48
// GLOBAL: CARMA2_CHEAT 0x007545e8
int gUnknown_int_0074cf48;


// GLOBAL: CARMA2_HW 0x006acc88
// GLOBAL: CARMA2_SW 0x006a6428
// GLOBAL: CARMA2_CHEAT 0x006b4318
char gFatalErrorMessage[512];

// GLOBAL: CARMA2_HW 0x006ad498
// GLOBAL: CARMA2_SW 0x006a6c28
// GLOBAL: CARMA2_CHEAT 0x006b4b24
int gIsFatalError;

// GLOBAL: CARMA2_HW 0x006ad494
// GLOBAL: CARMA2_SW 0x006a6c24
// GLOBAL: CARMA2_CHEAT 0x006b4b20
int gExit_code;

// GLOBAL: CARMA2_HW 0x006ad4c8
// GLOBAL: CARMA2_SW 0x006a6c50
// GLOBAL: CARMA2_CHEAT 0x006b4b54
void *gHWnd;

// GLOBAL: CARMA2_HW 0x006621e0
// GLOBAL: CARMA2_SW 0x0065cacc
// GLOBAL: CARMA2_CHEAT 0x00669a4c
int gWindowActiveState = 2; // FIXME: enum: 0, 1 or 2


// GLOBAL: CARMA2_HW 0x006ad4d0
// GLOBAL: CARMA2_CHEAT 0x006b4b5c
int gWindowMovingResizing;

// GLOBAL: CARMA2_HW 0x006acea0
// GLOBAL: CARMA2_SW 0x006a6640
// GLOBAL: CARMA2_CHEAT 0x006b4530
LPDIRECTINPUTDEVICEA gDirectInputDevice;

#ifdef REC2_HW
// GLOBAL: CARMA2_HW 0x006621dc
// GLOBAL: CARMA2_CHEAT 0x00669a44
char *gRenderer = "3DFX_WIN";
#endif

// GLOBAL: CARMA2_HW 0x006ad488
// GLOBAL: CARMA2_SW 0x006a6c18
// GLOBAL: CARMA2_CHEAT 0x006b4b14
int gMouseLButtonDown;

// GLOBAL: CARMA2_HW 0x006ad48c
// GLOBAL: CARMA2_SW 0x006a6c1c
// GLOBAL: CARMA2_CHEAT 0x006b4b18
int gMouseRButtonDown;

// GLOBAL: CARMA2_HW 0x006ad490
// GLOBAL: CARMA2_SW 0x006a6c20
// GLOBAL: CARMA2_CHEAT 0x006b4b1c
int gMouseCaptured;

// GLOBAL: CARMA2_HW 0x006621d4
// GLOBAL: CARMA2_SW 0x0065cac4
// GLOBAL: CARMA2_CHEAT 0x00669a3c
POINT gCursorPos_LastClick = {-1, -1};

// GLOBAL: CARMA2_HW 0x006ad458
// GLOBAL: CARMA2_CHEAT 0x006b4ae8
POINT gPD_mouse_position;

// GLOBAL: CARMA2_HW 0x006ad454
// GLOBAL: CARMA2_SW 0x006a6bfc
// GLOBAL: CARMA2_CHEAT 0x006b4ae4
int gCursorPos_LastClick_Valid;

// GLOBAL: CARMA2_HW 0x006ad468
int gScale_mouse;

#ifdef REC2_V101A
// GLOBAL: CARMA2_CHEAT 0x00669a48
int gOld_mouse = 1;
#endif

// GLOBAL: CARMA2_HW 0x006ad460
// GLOBAL: CARMA2_CHEAT 0x006b4af0
int gScreenWidth;

// GLOBAL: CARMA2_HW 0x006ad464
// GLOBAL: CARMA2_CHEAT 0x006b4af4
int gScreenHeight;


// GLOBAL: CARMA2_HW 0x006ad4b0
// GLOBAL: CARMA2_SW 0x006a6c40
// GLOBAL: CARMA2_CHEAT 0x006b4b3c
int gKeyboardBufferLength;

// GLOBAL: CARMA2_HW 0x006ace88
// GLOBAL: CARMA2_SW 0x006a6628
// GLOBAL: CARMA2_CHEAT 0x006b4518
unsigned char gKeyboardBuffer[20];

// GLOBAL: CARMA2_HW 0x006acc70
// GLOBAL: CARMA2_SW 0x006a6414
// GLOBAL: CARMA2_CHEAT 0x006b4300
int gPerformanceCounterInitialized;

// GLOBAL: CARMA2_HW 0x006acc80
// GLOBAL: CARMA2_SW 0x006a6420
// GLOBAL: CARMA2_CHEAT 0x006b4310
ULARGE_INTEGER gPerformanceCounterStart;

// GLOBAL: CARMA2_HW 0x006acc68
// GLOBAL: CARMA2_SW 0x006a61b0
// GLOBAL: CARMA2_CHEAT 0x006b42f8
ULARGE_INTEGER gPerformanceCounterFrequency_s;

// GLOBAL: CARMA2_HW 0x006ad1f0
// GLOBAL: CARMA2_SW 0x006a6990
// GLOBAL: CARMA2_CHEAT 0x006b4880
ULARGE_INTEGER gPerformanceCounterFrequency_ms;

// GLOBAL: CARMA2_HW 0x006ac858
// GLOBAL: CARMA2_SW 0x006a5da8
// GLOBAL: CARMA2_CHEAT 0x006b3ee8
ULARGE_INTEGER gPerformanceCounterFrequency_us;


// GLOBAL: CARMA2_HW 0x006ad49c
// GLOBAL: CARMA2_SW 0x006a6c2c
// GLOBAL: CARMA2_CHEAT 0x006b4b28
tU32 gTime_app_activated;


// GLOBAL: CARMA2_HW 0x006aceb0
// GLOBAL: CARMA2_CHEAT 0x006b4540
br_diaghandler gPD_error_handler;

// GLOBAL: CARMA2_HW 0x00662150
// GLOBAL: CARMA2_SW 0x0065ca40
// GLOBAL: CARMA2_CHEAT 0x006699b8
const char gExtendedAsciiToNormalAscii[128] = {
    ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ',
    ' ', '\'', '\'', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ',
    ' ', '~', 'c', '$', '*', 'Y', '|', ' ', '"', 'c', 'a', '<', '-', '-', 'R', '-',
    'o', ' ', '2', '3', '\'', 'u', ' ', '.', ',', '1', 'o', '>', ' ', ' ', ' ', '{',
    'A', 'A', 'A', 'A', 'A', 'A', 'A', 'C', 'E', 'E', 'E', 'E', 'I', 'I', 'I', 'I',
    'D', '}', 'O', 'O', 'O', 'O', 'O', 'x', '0', 'U', 'U', 'U', 'U', 'Y', 'b', 'B',
    'a', 'a', 'a', 'a', 'a', 'a', 'a', 'C', 'e', 'e', 'e', 'e', 'i', 'i', 'i', 'i',
    'd', '}', 'o', 'o', 'o', 'o', 'o', '/', '0', 'u', 'u', 'u', 'u', 'y', 'b', 'y',
};

// GLOBAL: CARMA2_HW 0x006ad4d4
// GLOBAL: CARMA2_SW 0x006a6c5c
// GLOBAL: CARMA2_CHEAT 0x006b4b60
int gWin32ActionReplayBufferAllocated;

// GLOBAL: CARMA2_HW 0x006ad470
// GLOBAL: CARMA2_SW 0x006a6c00
// GLOBAL: CARMA2_CHEAT 0x006b4afc
void *gPDActionReplayBuffer;

// GLOBAL: CARMA2_HW 0x006ad474
// GLOBAL: CARMA2_SW 0x006a6c04
// GLOBAL: CARMA2_CHEAT 0x006b4b00
int gPDActionReplayBufferSize;

// GLOBAL: CARMA2_HW 0x006ad46c
// GLOBAL: CARMA2_CHEAT 0x006b4af8
HPALETTE gPDPalette;

// GLOBAL: CARMA2_HW 0x0079ea80
// GLOBAL: CARMA2_SW 0x00794fe0
// GLOBAL: CARMA2_CHEAT 0x007a6120
SYSTEM_INFO gSystem_info;

// GLOBAL: CARMA2_HW 0x0068c830
// GLOBAL: CARMA2_SW 0x00686884
// GLOBAL: CARMA2_CHEAT 0x006940d0
DWORD gPD_page_size;

// GLOBAL: CARMA2_HW 0x00681fa0
// GLOBAL: CARMA2_SW 0x0067c6e0
// GLOBAL: CARMA2_CHEAT 0x00689848
FILE *gAction_replay_buffer_file;

#ifdef REC2_SW
// GLOBAL: CARMA2_SW 0x006a6c08
void *gOffscreen_pixels;

// GLOBAL: CARMA2_SW 0x006a6c0c
br_pixelmap* gOffscreen_map;

// GLOBAL: CARMA2_SW 0x006a6c10
int gINT_006a6c10;

// GLOBAL: CARMA2_SW 0x006a6c3c
int gINT_006a6c3c;
#endif

#define Win32AllocateActionReplayBuffer PDReallyAllocateActionReplayBuffer

// FUNCTION: CARMA2_HW 0x0051b810
// FUNCTION: CARMA2_SW 0x005155e0
// FUNCTION: CARMA2_CHEAT 0x005210c0
void C2_HOOK_FASTCALL Win32AllocateActionReplayBuffer(void) {
    MEMORYSTATUS memory_status;
    int bufferSize;
    void *buffer;

    buffer = NULL;
    if (gWin32ActionReplayBufferAllocated) {
        return;
    }
    gWin32ActionReplayBufferAllocated = 1;
    memory_status.dwLength = sizeof(memory_status);
    GlobalMemoryStatus(&memory_status);
    dr_dprintf("Win32AllocateActionReplayBuffer(): Memory Status BEFORE Action Replay Allocation:\n"
               "             dwLength        %u\n"
               "             dwMemoryLoad    %u\n"
               "             dwTotalPhys     %u\n"
               "             dwAvailPhys     %u\n"
               "             dwTotalPageFile %u\n"
               "             dwAvailPageFile %u\n"
               "             dwTotalVirtual  %u\n"
               "             dwAvailVirtual  %u",
               memory_status.dwLength,
               memory_status.dwMemoryLoad,
               memory_status.dwTotalPhys,
               memory_status.dwAvailPhys,
               memory_status.dwTotalPageFile,
               memory_status.dwAvailPageFile,
               memory_status.dwTotalVirtual,
               memory_status.dwAvailVirtual);
    bufferSize = 8000000;
    if (memory_status.dwTotalPhys < 24000000) {
        bufferSize = 500000;
    } else if (memory_status.dwTotalPhys < 32000000) {
        bufferSize = 2000000;
    } else if (memory_status.dwTotalPhys < 48000000) {
        bufferSize = 4000000;
    }
    dr_dprintf("Win32AllocateActionReplayBuffer(): We want %d bytes...", bufferSize);
    if ((DWORD)bufferSize > memory_status.dwAvailPageFile + memory_status.dwAvailPhys) {
        bufferSize = memory_status.dwAvailPageFile + memory_status.dwAvailPhys - 0x100000;
        dr_dprintf("Win32AllocateActionReplayBuffer(): ...but there's only %d bytes available...", bufferSize);
    }
    if (bufferSize < 0x10000) {
        bufferSize = 0x10000;
        dr_dprintf("Win32AllocateActionReplayBuffer(): ...but we have to have a minimum size of %d bytes...",
                   bufferSize);
    }
    while (bufferSize >= 0x10000) {
        buffer = BrMemAllocate(bufferSize, kMem_action_replay_buffer);
        if (buffer != NULL) {
            break;
        }
        bufferSize -= 0x10000;
    }
    gPDActionReplayBuffer = buffer;
    if (buffer != NULL) {
        gPDActionReplayBufferSize = bufferSize;
        Sleep(1000);
    } else {
        gPDActionReplayBufferSize = 0;
    }
    dr_dprintf("Win32AllocateActionReplayBuffer(): Actually allocated %d bytes.", bufferSize);
    GlobalMemoryStatus(&memory_status);
    dr_dprintf("Win32AllocateActionReplayBuffer(): Memory Status AFTER Action Replay Allocation:\n"
               "             dwLength        %u\n"
               "             dwMemoryLoad    %u\n"
               "             dwTotalPhys     %u\n"
               "             dwAvailPhys     %u\n"
               "             dwTotalPageFile %u\n"
               "             dwAvailPageFile %u\n"
               "             dwTotalVirtual  %u\n"
               "             dwAvailVirtual  %u",
               memory_status.dwLength,
               memory_status.dwMemoryLoad,
               memory_status.dwTotalPhys,
               memory_status.dwAvailPhys,
               memory_status.dwTotalPageFile,
               memory_status.dwAvailPageFile,
               memory_status.dwTotalVirtual,
               memory_status.dwAvailVirtual);
}

// FUNCTION: CARMA2_HW 0x0051b9f0
// FUNCTION: CARMA2_SW 0x005157c0
// FUNCTION: CARMA2_CHEAT 0x005212a0
void C2_HOOK_FASTCALL PDInitialiseSystem(void) {
    gBack_screen = NULL;
    gScreen = NULL;
    ShowCursor(FALSE);
    KeyBegin();
    Win32InitInputDevice();
}

// FUNCTION: CARMA2_HW 0x0051c6f0
// FUNCTION: CARMA2_SW 0x00517920
// FUNCTION: CARMA2_CHEAT 0x005221d0
void C2_HOOK_FASTCALL PDSetFileVariables(void) {
    gDir_separator = "\\";
}

// FUNCTION: CARMA2_HW 0x0051c700
// FUNCTION: CARMA2_SW 0x00517930
// FUNCTION: CARMA2_CHEAT 0x005221e0
void C2_HOOK_FASTCALL PDBuildAppPath(char *pThe_path) {
    GetCurrentDirectoryA(253, pThe_path);
    GetShortPathNameA(pThe_path, pThe_path, 253);
    strcat(pThe_path, "\\");
    dr_dprintf("Application path '%s'", pThe_path);
}

// FUNCTION: CARMA2_HW 0x0051af20
// FUNCTION: CARMA2_SW 0x005149a0
// FUNCTION: CARMA2_CHEAT 0x00520690
void C2_NORETURN C2_HOOK_FASTCALL PDFatalError(const char *pThe_str) {
#ifdef REC2_HW
    const char *str1;
    const char *str2;
#endif
#ifdef REC2_CHEAT
    time_t now;
    FILE* f;
#endif

    dr_dprintf("FATAL ERROR: %s", pThe_str);
#ifdef REC2_HW
    str2 = "";
    str1 = pThe_str;
    if (str1 == NULL) {
        str1 = "NULL str1";
    }
    if (str2 == NULL) {
        str2 = "NULL str2";
    }
    gIsFatalError = 1;
    sprintf(gFatalErrorMessage, "%s\n%s", str1, str2);
#endif
#ifdef REC2_SW
    gIsFatalError = 1;
    sprintf(gFatalErrorMessage,"%s\n%s", pThe_str, "");
#endif
#ifdef REC2_CHEAT
    time(&now);
    f = fopen("Last_Error.TXT", "at");
    if (f != NULL) {
        fprintf(f, "When: %sError:\n%s\n---\n", ctime(&now), gFatalErrorMessage);
        fflush(f);
        fclose(f);
    }
#endif
    gExit_code = 700;
#ifdef REC2_HW
    if (gBack_screen != NULL) {
        if (gBack_screen->pixels != NULL) {
            PossibleUnlock(1);
        }
    }
    if (gBr_initialized) {
        DRBrEnd();
    }
#endif
    PDShutdownSystem();
}

// FUNCTION: CARMA2_HW 0x0051afb0
// FUNCTION: CARMA2_SW 0x00514c30
// FUNCTION: CARMA2_CHEAT 0x00520770
void C2_HOOK_FASTCALL PDNonFatalError(const char *pThe_str) {

    dr_dprintf("*** ERROR...");
    dr_dprintf(pThe_str);
}

// FUNCTION: CARMA2_HW 0x0051afd0
// FUNCTION: CARMA2_SW 0x00514c50
// FUNCTION: CARMA2_CHEAT 0x00520790
int C2_HOOK_FASTCALL PDIsWindowInactive(void) {

    return gWindowActiveState == 1;
}

// FUNCTION: CARMA2_HW 0x0051afe0
// FUNCTION: CARMA2_SW 0x00514c60
// FUNCTION: CARMA2_CHEAT 0x005207a0
char C2_HOOK_FASTCALL PDConvertToASCIILessThan128(char pChar) {
    tU8 b = pChar;

    if (b >= 128) {
        dr_dprintf("PDConvertToASCIILessThan128() Returning %d", (tU8)gExtendedAsciiToNormalAscii[b - 128]);
        return gExtendedAsciiToNormalAscii[b - 128];
    } else {
        dr_dprintf("PDConvertToASCIILessThan128() Returning %d", b);
        return b;
    }
}

// FUNCTION: CARMA2_HW 0x0051b040
// FUNCTION: CARMA2_SW 0x00514cd0
// FUNCTION: CARMA2_CHEAT 0x00520800
int C2_HOOK_FASTCALL PDGetKeyboardCharacter(void) {
    unsigned int key;

    Win32ServiceMessages();
    if (gKeyboardBufferLength != 0) {
        key = gKeyboardBuffer[0];
        if (gKeyboardBufferLength > 1) {
            memmove(&gKeyboardBuffer[0], &gKeyboardBuffer[1], gKeyboardBufferLength - 1);
        }
        gKeyboardBufferLength -= 1;
#ifdef REC2_HW
        dr_dprintf("KEY RETURNED %d", key);
#endif
        return key;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0051b0a0
// FUNCTION: CARMA2_SW 0x00514f60
// FUNCTION: CARMA2_CHEAT 0x00520950
void C2_HOOK_FASTCALL PDClearKeyboardBuffer(void) {

    dr_dprintf("KEYBOARD BUFFER CLEARED");
    gKeyboardBufferLength = 0;
}

void C2_HOOK_FASTCALL CloseDirectInput(void) {

    if (gDirectInputDevice != NULL) {
        IDirectInputDevice_Unacquire(gDirectInputDevice);
        IDirectInputDevice_Release(gDirectInputDevice);
        gDirectInputDevice = NULL;
    }
    if (gDirectInput != NULL) {
        IDirectInput_Release(gDirectInput);
        gDirectInput = NULL;
    }
}

// FUNCTION: CARMA2_HW 0x0051c110
// FUNCTION: CARMA2_SW 0x00515ee0
// FUNCTION: CARMA2_CHEAT 0x005219c0
C2_NORETURN void C2_HOOK_FASTCALL PDShutdownSystem(void) {
    // GLOBAL: CARMA2_HW 0x006ad4d8
    // GLOBAL: CARMA2_SW 0x006a6c60
    // GLOBAL: CARMA2_CHEAT 0x006b4b64
    static int been_here;

#ifdef REC2_HW
    gBack_screen = NULL;
#endif
    if (!been_here) {
        been_here = 1;
        dr_dprintf("PDShutdownSystem()...");
        SSDXStop();
        SSDXRelease();
        CloseDirectInput();
        ShowCursor(TRUE);
        if (gHWnd) {
            dr_dprintf("Resizing main window...");
            SetWindowPos(gHWnd, NULL, -100, -100, 64, 64, SWP_NOSENDCHANGING | SWP_NOACTIVATE | SWP_NOZORDER);
        }
        dr_dprintf("Servicing messages...");
        Win32ServiceMessages();
        dr_dprintf("Sending WM_SHOWWINDOW broadcast message...");
        SendMessageA(HWND_BROADCAST, WM_SHOWWINDOW, TRUE, 0);
        if (gIsFatalError) {
            dr_dprintf("Displaying fatal error...");
            MessageBoxA(NULL, gFatalErrorMessage, "Carmageddon Fatal Error", MB_ICONERROR);
        }
        if (gHWnd) {
            dr_dprintf("Destroying window...");
            DestroyWindow(gHWnd);
            gHWnd = NULL;
        }
        dr_dprintf("End of PDShutdownSystem().");
        CloseDiagnostics();
#ifdef REC2_HW
        PDCloseReplayFile();
#endif
        ExitProcess(gExit_code);
    }
#ifdef REC2_HW
    PDCloseReplayFile();
#endif
    ExitProcess(702);
}

// FUNCTION: CARMA2_HW 0x0051c2e0
// FUNCTION: CARMA2_CHEAT 0x00521c70
void C2_HOOK_FASTCALL PDLockRealBackScreen(void) {

    // empty
}

// FUNCTION: CARMA2_HW 0x0051c2f0
// FUNCTION: CARMA2_CHEAT 0x00521c80
void C2_HOOK_FASTCALL PDUnlockRealBackScreen(void) {

    // empty
}

void DeActivateApp(void) {
#ifdef REC2_SW
    dr_dprintf("DeActivating app");
    SSDXUnlockAttachedSurface();
    if (gDirectInputDevice != NULL) {
        IDirectInputDevice_Unacquire(gDirectInputDevice);
    }
    gWindowActiveState = 0;
#else
    dr_dprintf("DeActivateApp() - START");
    if (!gWindowMovingResizing && gWindowActiveState == 2) {
        dr_dprintf("DeActivateApp() - deactivating app");
        gWindowMovingResizing = 1;
        if (gDirectInputDevice != NULL) {
            IDirectInputDevice_Unacquire(gDirectInputDevice);
        }
        if (gHWnd != NULL) {
            SetWindowPos(gHWnd, NULL, 0, 0, 0, 0, SWP_NOSENDCHANGING | SWP_NOACTIVATE | SWP_NOZORDER);
        }
#ifdef REC2_HW
        gWindowActiveState = (strcmp(gRenderer, "D3D") == 0) ? 0 : 1;
#endif
        gWindowMovingResizing = 0;
    }
    dr_dprintf("DeActivateApp() - END; active state now %d", gWindowActiveState);
#endif
}

// FUNCTION: CARMA2_HW 0x0051b0c0
// FUNCTION: CARMA2_SW 0x00514f80
// FUNCTION: CARMA2_CHEAT 0x00520970
LRESULT CALLBACK Carma2MainWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    PAINTSTRUCT paint;
#ifdef REC2_HW
    POINT point;
    char buffer[256];
#endif

    switch (uMsg) {
#if !defined(KEEP_ACTIVE_IN_BACKGROUND)
        case WM_MOVE:
        case WM_SIZE:
            if (IsIconic(hWnd)) {
                dr_dprintf("WM_SIZE/WM_MOVE: Window is iconic");
                DeActivateApp();
            }
#ifdef REC2_SW
            else {
                SSDXWindowPosOrSizeChanged(gHWnd);
            }
#endif
            break;
#endif
        case WM_PAINT:
            BeginPaint(hWnd, &paint);
            EndPaint(hWnd, &paint);
            return 0;
#if !defined(KEEP_ACTIVE_IN_BACKGROUND)
        case WM_ACTIVATEAPP:
            dr_dprintf(
                "WM_ACTIVATEAPP: wparam is %d, lparam is %d, fg window is %p, main win is %p, hWnd is %p, isiconic is %d",
                wParam, lParam, GetForegroundWindow(), gHWnd, hWnd, IsIconic(gHWnd));
#ifdef REC2_SW
            if (gINT_006a6c10 != 0) {
                if (GetForegroundWindow() == gHWnd && !IsIconic(gHWnd)) {
                    void* pixels;

                    dr_dprintf("Activating app");
                    pixels = SSDXLockAttachedSurface();
                    if (pixels != NULL) {
                        gOffscreen_pixels = pixels;
                        if (gBack_screen != NULL) {
                            if (gINT_006a6c3c != 0) {
                                gBack_screen->pixels = gOffscreen_map->pixels;
                            } else {
                                gBack_screen->pixels = pixels;
                            }
                        }
                    }
                    if (gDirectInputDevice != NULL) {
                        IDirectInputDevice_Acquire(gDirectInputDevice);
                    }
                    gTime_app_activated = PDGetTotalTime();
                    gWindowActiveState = 2;
                } else {
                    DeActivateApp();
                }
            }
#else
            if (gHWnd != NULL) {
                if (GetForegroundWindow() == gHWnd && !IsIconic(gHWnd)) {
                    dr_dprintf("Activating app");
                    if (gDirectInputDevice != NULL) {
                        IDirectInputDevice_Acquire(gDirectInputDevice);
                    }
                    if (gHWnd != NULL && gScreenWidth != 0) {
                        SetWindowPos(gHWnd, NULL, 0, 0, gScreenWidth, gScreenHeight,
                                     SWP_NOSENDCHANGING | SWP_NOACTIVATE | SWP_NOZORDER);
                    }
                    gWindowActiveState = 2;
                    gTime_app_activated = PDGetTotalTime();
                } else {
                    if (gBack_screen != NULL && gBack_screen->pixels != NULL) {
                        return 1;
                    }
                    DeActivateApp();
                }
            }
#endif
            break;
#endif
        case WM_DESTROY:
            dr_dprintf("WM_DESTROY received - doing nothing.");
            break;
        case WM_SYSCOMMAND:
            if (GET_SC_WPARAM(wParam) == SC_CLOSE) {
                DestroyWindow(gHWnd);
                gHWnd = NULL;
                PDShutdownSystem();
                return 0;
            }
            break;
        case WM_LBUTTONDOWN:
#ifdef REC2_SW
            gMouseLButtonDown = 1;
            if (!gMouseCaptured) {
                SetCapture(gHWnd);
                gMouseCaptured = 1;
            }
            return 0;
#else
            gMouseLButtonDown = gWindowActiveState == 2 ? 1 : 0;
            if (!gMouseCaptured && gWindowActiveState == 2) {
                SetCapture(gHWnd);
                gMouseCaptured = 1;
            }
            break;
#endif
        case WM_LBUTTONDBLCLK:
        case WM_RBUTTONDBLCLK:
#ifdef REC2_SW
            PDGetMousePosition((int*)&gCursorPos_LastClick.x, (int*)&gCursorPos_LastClick.y);
            gCursorPos_LastClick_Valid = 1;
            break;
#else
            if (gWindowActiveState != 2) {
                gCursorPos_LastClick = gPD_mouse_position;
                gCursorPos_LastClick_Valid = 1;
                break;
            }
            GetCursorPos(&point);
#ifdef REC2_HW
            if (!gScale_mouse || strcmp(gRenderer, "D3D") == 0) {
                ScreenToClient(gHWnd, &point);
                gPD_mouse_position = gCursorPos_LastClick = point;
            } else {
                gPD_mouse_position.x = gCursorPos_LastClick.x = (int) ((double) point.x / (gScreenWidth / 640.));
                gPD_mouse_position.y = gCursorPos_LastClick.y = (int) ((double) point.y / (gScreenHeight / 480.));
            }
#endif
            gCursorPos_LastClick_Valid = 1;
            break;
#endif
        case WM_LBUTTONUP:
            gMouseLButtonDown = 0;
            if (gMouseCaptured) {
                ReleaseCapture();
                gMouseCaptured = 0;
            }
#ifdef REC2_SW
            return 0;
#else
            break;
#endif
        case WM_RBUTTONDOWN:
#ifdef REC2_SW
            gMouseRButtonDown = 1;
            if (!gMouseCaptured) {
                SetCapture(gHWnd);
                gMouseCaptured = 1;
            }
            return 0;
#else
            gMouseRButtonDown = gWindowActiveState == 2 ? 1 : 0;
            if (!gMouseCaptured && gWindowActiveState == 2) {
                SetCapture(gHWnd);
                gMouseCaptured = 1;
            }
            break;
#endif
        case WM_RBUTTONUP:
            gMouseRButtonDown = 0;
            if (gMouseCaptured) {
                ReleaseCapture();
                gMouseCaptured = 0;
            }
#ifdef REC2_SW
            return 0;
#else
            break;
#endif
#ifdef REC2_SW
        case WM_QUERYNEWPALETTE:
            SSDXSetPrimaryPalette();
            break;
#endif
        case WM_CHAR:
#ifdef REC2_SW
            if ((char) wParam >= 0x20 && (char) wParam != 0x7f) {
#else
            if ((unsigned char) wParam >= 0x20 && (unsigned char) wParam != 0x7f) {
#endif
                if (gKeyboardBufferLength >= (int)REC2_ASIZE(gKeyboardBuffer)) {
                    memmove(gKeyboardBuffer, &gKeyboardBuffer[1], REC2_ASIZE(gKeyboardBuffer) - 1);
                    gKeyboardBufferLength = REC2_ASIZE(gKeyboardBuffer) - 1;
                }
                gKeyboardBuffer[gKeyboardBufferLength] = (unsigned char) wParam;
                gKeyboardBufferLength++;
#ifdef REC2_HW
                strncpy(buffer, (char *) gKeyboardBuffer, gKeyboardBufferLength);
                buffer[gKeyboardBufferLength] = '\0';
                dr_dprintf("KEY PRESSED, BUFFER NOW IS: '%s'", buffer);
#endif
            }
            break;
        default:
            break;
    }
    return DefWindowProcA(hWnd, uMsg, wParam, lParam);
}

// FUNCTION: CARMA2_HW 0x0051cab0
// FUNCTION: CARMA2_SW 0x00517d40
// FUNCTION: CARMA2_CHEAT 0x00522590
int C2_HOOK_FASTCALL PDGetASCIIFromKey(int pKey) {
    if (PDKeyDown(0)) {
        return gASCII_shift_table[pKey];
    } else {
        return gASCII_table[pKey];
    }
}

// FUNCTION: CARMA2_HW 0x0051d500
// FUNCTION: CARMA2_SW 0x00518cf0
// FUNCTION: CARMA2_CHEAT 0x005230f0
int C2_HOOK_FASTCALL PDCheckDriveExists2(const char *pThe_path, const char *pFile_name, tU32 pMin_size) {
    char the_path[256];
    tU32 file_size;
    HANDLE hFile;

    file_size = 0;
    if (pFile_name != NULL) {
        PathCat(the_path, pThe_path, pFile_name);
    } else {
        strcpy(the_path, pThe_path);
    }
    if (the_path[0] && the_path[1] == ':' && the_path[2] == '\0') {
        strcat(the_path, gDir_separator);
    }
    if (GetFileAttributesA(pThe_path) != INVALID_FILE_ATTRIBUTES) {
        hFile = CreateFileA(the_path, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
        if (hFile != INVALID_HANDLE_VALUE) {
            file_size = GetFileSize(hFile, NULL);
            CloseHandle(hFile);
        }
        return file_size >= pMin_size;
    }
    return 0;
}

int C2_HOOK_FASTCALL PDReadSourceLocation(tPath_name pPath) {
    HKEY hKey;
    LSTATUS status;
    char buffer[256];
    DWORD lenBuffer;

    status = RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\SCI\\CARMAGEDDON2", 0, KEY_ALL_ACCESS, &hKey);
    if (status == ERROR_SUCCESS) {
        lenBuffer = sizeof(tPath_name) - 1; // FIXME: use array_sizeof
        status = RegQueryValueExA(hKey, "SourceLocation", NULL, NULL, (LPBYTE) pPath, &lenBuffer);
        if (status == ERROR_SUCCESS) {
            RegCloseKey(hKey);
            return 1;
        }
        FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM, NULL, status, 0, buffer, sizeof(buffer) - 1, NULL);
        RegCloseKey(hKey);
    }
    return 0;
}


// FUNCTION: CARMA2_HW 0x0051d600
// FUNCTION: CARMA2_SW 0x00518df0
// FUNCTION: CARMA2_CHEAT 0x005231f0
int C2_HOOK_FASTCALL PDDoWeLeadAnAustereExistance(void) {
    return 0;
}

// FUNCTION: CARMA2_HW 0x0051c850
// FUNCTION: CARMA2_SW 0x00517c40
// FUNCTION: CARMA2_CHEAT 0x00522330
void C2_HOOK_FASTCALL PDSetPaletteEntries(br_pixelmap *pPalette, int pFirst_colour, int pCount) {
    tU32 *pixels = pPalette->pixels;
#ifdef REC2_SW
    int i;
    int last_colour;

    last_colour = pFirst_colour + pCount - 1;
    if (last_colour > 255) {
        last_colour = 255;
    }

    for (i = pFirst_colour; i <= last_colour; i++) {
        gPD_palette_entries[i].peFlags = 0;
        gPD_palette_entries[i].peRed = BR_RED(pixels[i]);
        gPD_palette_entries[i].peGreen = BR_GRN(pixels[i]);
        gPD_palette_entries[i].peBlue = BR_BLU(pixels[i]);
    }
    SSDXSetPaletteEntries(gPD_palette_entries, 0, REC2_ASIZE(gPD_palette_entries));
#endif

#ifdef REC2_HW
    PALETTEENTRY colours[256];
    int i;
    for (i = 0; i < pCount; i++) {
        tU32 c;

        c = pixels[pFirst_colour + i];
        colours[i].peFlags = 0;
        colours[i].peRed = c >> 16;
        colours[i].peGreen = c >> 8;
        colours[i].peBlue = pixels[pFirst_colour + i];
    }
    SetPaletteEntries(gPDPalette, pFirst_colour, pCount, colours);
    BrPixelmapDoubleBuffer(gScreen, gBack_screen);
#endif
}

// FUNCTION: CARMA2_HW 0x0051c840
// FUNCTION: CARMA2_SW 0x00517bf0
// FUNCTION: CARMA2_CHEAT 0x00522320
void C2_HOOK_FASTCALL PDSetPalette(br_pixelmap *pixelmap) {
#ifdef REC2_SW
    PDSetPaletteEntries(pixelmap, 0, 256);
#endif
#ifdef REC2_HW
    BrPixelmapPaletteSet(gScreen, pixelmap);
#endif
}

#if defined(REC2_MATCHING) && defined(REC2_HW) && !defined(REC2_CHEAT)
#pragma auto_inline(off)
#endif
// FUNCTION: CARMA2_HW 0x0051cad0
// FUNCTION: CARMA2_SW 0x00517d60
void C2_HOOK_CDECL Win32ServiceMessages(void) {
    MSG msg;

#ifdef REC2_SW
    SSDXUnlockAttachedSurface();
#endif
#ifdef REC2_HW
    dr_dprintf("Win32ServiceMessages() - START");
#endif
    while (1) {
#if defined(REC2_HW) && !defined(REC2_CHEAT)
        if (gWindowActiveState == 1) {
            SetForegroundWindow(gHWnd);
        }
#endif

        if (gWindowActiveState) {
            if (PeekMessageA(&msg, NULL, 0, 0, TRUE) == 0) {
#ifdef REC2_HW
                dr_dprintf("Win32ServiceMessages() - breaking cos PeekMessage() returned 0");
#endif
                break;
            }
        }
        if (!gWindowActiveState) {
            if (GetMessageA(&msg, NULL, 0, 0) == -1) {
#ifdef REC2_HW
                dr_dprintf("Win32ServiceMessages() - breaking cos GetMessage() returned -1");
#endif
                break;
            }
        }
        if (msg.message == WM_QUIT) {
            dr_dprintf("WM_QUIT received.");
#ifdef REC2_HW
            if (gWindowActiveState == 2) {
#else
            if (gWindowActiveState != 0) {
#endif
                dr_dprintf("Active, so lock the surface");
#ifdef REC2_SW
                FUN_005171c0();
#endif
                dr_dprintf("QuitGame being called...");
                QuitGame();
            }
            PDShutdownSystem();
        }
        TranslateMessage(&msg);
#ifdef REC2_HW
        dr_dprintf("Win32ServiceMessages() - dispatching message...");
#endif
        DispatchMessageA(&msg);
    }
#ifdef REC2_HW
    dr_dprintf("Win32ServiceMessages() - END");
#endif
#ifdef REC2_SW
    FUN_005171c0();
#endif
}
#if defined(REC2_MATCHING) && defined(REC2_HW) && !defined(REC2_CHEAT)
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x0051cbe0
// FUNCTION: CARMA2_SW 0x00517fb0
// FUNCTION: CARMA2_CHEAT 0x005225b0
int C2_HOOK_FASTCALL PDServiceSystem(tU32 pTime_since_last_call) {
    Win32ServiceMessages();
    return 0;
}

// FUNCTION: CARMA2_HW 0x0051d7c0
// FUNCTION: CARMA2_SW 0x00518e30
// FUNCTION: CARMA2_CHEAT 0x005233b0
void C2_HOOK_FASTCALL PDInitTimer(void) {
    LARGE_INTEGER freq;
    LARGE_INTEGER current_count;

    gPerformanceCounterInitialized = 0;
    if (QueryPerformanceFrequency(&freq) != 0) {
        gPerformanceCounterInitialized = 1;
        gPerformanceCounterFrequency_s.QuadPart = freq.HighPart;
        gPerformanceCounterFrequency_s.QuadPart = Int64ShllMod32(gPerformanceCounterFrequency_s.QuadPart, 16);
        gPerformanceCounterFrequency_s.QuadPart = Int64ShllMod32(gPerformanceCounterFrequency_s.QuadPart, 16);
        gPerformanceCounterFrequency_s.QuadPart += freq.LowPart;
        QueryPerformanceCounter(&current_count);
        gPerformanceCounterStart.QuadPart = current_count.HighPart;
        gPerformanceCounterStart.QuadPart = Int64ShllMod32(gPerformanceCounterStart.QuadPart, 16);
        gPerformanceCounterStart.QuadPart = Int64ShllMod32(gPerformanceCounterStart.QuadPart, 16);
        gPerformanceCounterStart.QuadPart += current_count.LowPart;
        gPerformanceCounterFrequency_ms.QuadPart = gPerformanceCounterFrequency_s.QuadPart / 1000;
        gPerformanceCounterFrequency_us.QuadPart = gPerformanceCounterFrequency_s.QuadPart / 1000000;
    }
}

// FUNCTION: CARMA2_HW 0x0051cbf0
// FUNCTION: CARMA2_SW 0x00518200
// FUNCTION: CARMA2_CHEAT 0x005226a0
int C2_HOOK_FASTCALL Win32InitInputDevice(void) {
    HRESULT hRes;
    GUID guid_sysKeyboard;

    guid_sysKeyboard = GUID_SysKeyboard;
    hRes = DirectInputCreateA(gHInstance, DIRECTINPUT_VERSION, &gDirectInput, NULL);
    if (hRes != S_OK) {
        PDFatalError("Unable to create DirectInput object - please check that DirectX is installed");
        return 0;
    }

    hRes = IDirectInput_CreateDevice(gDirectInput, &guid_sysKeyboard, &gDirectInputDevice, NULL);
    if (hRes != S_OK) {
        PDFatalError("Direct Input: Can't create device");
        return 0;
    }

    hRes = IDirectInputDevice_SetDataFormat(gDirectInputDevice, &c_dfDIKeyboard);
    if (hRes != S_OK) {
        PDFatalError("Direct Input: Can't set data format");
        return 0;
    }

    hRes = IDirectInputDevice_SetCooperativeLevel(gDirectInputDevice, gHWnd, DISCL_FOREGROUND | DISCL_NONEXCLUSIVE);
    if (hRes != S_OK) {
        PDFatalError("Direct Input: Can't set keyboard cooperative level");
        return 0;
    }

    hRes = IDirectInputDevice_Acquire(gDirectInputDevice);
    if (!SUCCEEDED(hRes)) {
        dr_dprintf("ERROR: Can't aquire keyboard; HRESULT %x", hRes);
    }
    if (JoystickDInputBegin()) {
        CollectJoystickButtonInfos();
        LoadJoystickPreferences();
    }
    gJoystick_deadzone = 8000;
    return 1;
}

// FUNCTION: CARMA2_HW 0x0051cef0
// FUNCTION: CARMA2_SW 0x00518670
// FUNCTION: CARMA2_CHEAT 0x00522a10
void C2_HOOK_FASTCALL PDSetKeyArray(int* pKeys, int pMark) {
    BYTE diKeys[256];
    HRESULT res;
    int i;

    gKeys_pressed = 0;
    Win32ServiceMessages();
#ifdef REC2_HW
    if (gWindowActiveState == 2 && (gTime_app_activated == 0 || PDGetTotalTime() >= gTime_app_activated + 1000)) {
#else
    if (gWindowActiveState != 0 && (gTime_app_activated == 0 || PDGetTotalTime() >= gTime_app_activated + 1000)) {
#endif
        gTime_app_activated = 0;
        res = IDirectInputDevice_GetDeviceState(gDirectInputDevice, sizeof(diKeys), diKeys);
        if (res != DI_OK) {
            dr_dprintf("ACTIVE but couldn't get keyboard device state on 1st attempt");
            dr_dprintf("Keyboard input lost; reacquiring...");
            if (gDirectInputDevice != NULL) {
                IDirectInputDevice_Acquire(gDirectInputDevice);
            }
            res = IDirectInputDevice_GetDeviceState(gDirectInputDevice, sizeof(diKeys), diKeys);
            if (res != DI_OK) {
                dr_dprintf("Couldn't get keyboard device state on 2nd attempt");
                dr_dprintf("Zeroing pKeys");
                *pKeys = 0;
                return;
            }
            dr_dprintf("Keyboard reacquired OK.");
        }
        for (i = 0; i < 151; i++) {
            int scan_code;

            scan_code = gScan_code[i];
            if (scan_code == 0) {
                continue;
            }
            if (scan_code == 0xff) {
                switch (i) {
                case 0:
                    if ((diKeys[gScan_code[8]] & 0x80) || (diKeys[gScan_code[5]] & 0x80)) {
                        pKeys[0] = pMark;
                    } else if (pKeys[0] == pMark) {
                        pKeys[0] = 0;
                    }
                    break;
                case 1:
                    if ((diKeys[gScan_code[9]] & 0x80) || (diKeys[gScan_code[6]] & 0x80)) {
                        pKeys[1] = pMark;
                    } else if (pKeys[1] == pMark) {
                        pKeys[1] = 0;
                    }
                    break;
                case 2:
                case 3:
                    if ((diKeys[gScan_code[10]] & 0x80) || (diKeys[gScan_code[7]] & 0x80)) {
                        pKeys[2] = pMark;
                        pKeys[3] = pMark;
                    } else if (pKeys[2] == pMark || pKeys[3] == pMark) {
                        pKeys[2] = 0;
                        pKeys[3] = 0;
                    }
                    break;
                }
            } else {
                if (diKeys[scan_code] & 0x80) {
                    pKeys[i] = pMark;
                    gKeys_pressed = (gKeys_pressed << 8) + (i + 1);
                } else if (pKeys[i] == pMark) {
                    pKeys[i] = 0;
                }
            }
        }
    } else {
        *pKeys = 0;
    }
}

// FUNCTION: CARMA2_HW 0x0051d410
// FUNCTION: CARMA2_SW 0x00518cb0
// FUNCTION: CARMA2_CHEAT 0x00523000
tU32 C2_HOOK_FASTCALL PDGetTotalTime(void) {
#ifdef REC2_HW
    LARGE_INTEGER perfCountValue;
    LARGE_INTEGER delta;
    DWORDLONG now;

    if (gPerformanceCounterInitialized) {
        QueryPerformanceCounter(&perfCountValue);
        now = Int64ShllMod32(Int64ShllMod32(perfCountValue.HighPart, 16), 16);
        now += perfCountValue.LowPart;
        delta.QuadPart = (now - gPerformanceCounterStart.QuadPart) / gPerformanceCounterFrequency_ms.QuadPart;
        return delta.LowPart;
    }
    return 0;
#endif
#ifdef REC2_SW
    return timeGetTime();
#endif
}

// FUNCTION: CARMA2_HW 0x0051d990
// FUNCTION: CARMA2_SW 0x00519000
// FUNCTION: CARMA2_CHEAT 0x00523580
int C2_HOOK_FASTCALL PDGetMicroseconds(void) {
    if (gPerformanceCounterInitialized) {
        LARGE_INTEGER perfCountValue;
        DWORDLONG count;

        QueryPerformanceCounter(&perfCountValue);
        count = Int64ShllMod32(Int64ShllMod32(perfCountValue.HighPart, 16), 16) + perfCountValue.LowPart;
        count = (count - gPerformanceCounterStart.QuadPart) / gPerformanceCounterFrequency_us.QuadPart;
        return (int)count;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0051a7b0
// FUNCTION: CARMA2_SW 0x005144e0
// FUNCTION: CARMA2_CHEAT 0x0051fed0
void C2_HOOK_FASTCALL PDEnterDebugger(const char *pStr) {
    dr_dprintf("PDEnterDebugger(): %s", pStr);
    ShowCursor(TRUE);
#ifndef REC2_MATCHING
    /* Without a debugger attached, the breakpoint is an unhandled exception that ends the game. */
    if (IsDebuggerPresent()) {
        __debugbreak();
    }
#endif
    ShowCursor(FALSE);
}

#ifdef REC2_HW
#define MISSING_CALL C2_HOOK_CDECL
#elif defined(REC2_SW)
#define MISSING_CALL C2_HOOK_FASTCALL
#endif

// FUNCTION: CARMA2_HW 0x0051a7d0
// FUNCTION: CARMA2_SW 0x00514500
// FUNCTION: CARMA2_CHEAT 0x0051fef0
int MISSING_CALL PDMissingMaterial(const char* pName) {

    dr_dprintf("SOMETHING MISSING WARNING - Can't find material '%s'", pName);
    return 0;
}

// FUNCTION: CARMA2_HW 0x0051a7f0
// FUNCTION: CARMA2_SW 0x00514520
// FUNCTION: CARMA2_CHEAT 0x0051ff10
int MISSING_CALL PDMissingTable(const char* pName) {

    dr_dprintf("SOMETHING MISSING WARNING - Can't find shade table '%s'", pName);
    return 0;
}

// FUNCTION: CARMA2_HW 0x0051a810
// FUNCTION: CARMA2_SW 0x00514540
// FUNCTION: CARMA2_CHEAT 0x0051ff30
int MISSING_CALL PDMissingModel(const char* pName) {

    dr_dprintf("SOMETHING MISSING WARNING - Can't find model '%s'", pName);
    return 0;
}

// FUNCTION: CARMA2_HW 0x0051a830
// FUNCTION: CARMA2_SW 0x00514560
int MISSING_CALL PDMissingMap(const char* pName) {

    dr_dprintf("SOMETHING MISSING WARNING - Can't find pixelmap '%s'", pName);
    return 0;
}

#undef MISSING_CALL

// FUNCTION: CARMA2_HW 0x0051d4b0
// FUNCTION: CARMA2_SW 0x00518cd0
// FUNCTION: CARMA2_CHEAT 0x005230a0
int C2_HOOK_FASTCALL PDFileUnlock(const char *pThe_path) {
    DWORD dwAttributes;

    dwAttributes = GetFileAttributesA(pThe_path);
    if (dwAttributes != INVALID_FILE_ATTRIBUTES) {
        return SetFileAttributesA(pThe_path, dwAttributes & ~FILE_ATTRIBUTE_READONLY);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00486c30
// FUNCTION: CARMA2_SW 0x00483d70
// FUNCTION: CARMA2_CHEAT 0x00486f50
int C2_HOOK_FASTCALL PDEnumPath(const char *path, tEnumPathCallback pCallback, void *data) {
    char originalCurrentDirectory[MAX_PATH];
    tPath_name filePath;
    WIN32_FIND_DATAA findFileData;
    HANDLE hFindFile;
    int lenFilename;
    int lenLnk;
    const char* lnk;
    int callback_res;

    callback_res = 0;
    GetCurrentDirectoryA(REC2_ASIZE(originalCurrentDirectory), originalCurrentDirectory);
    if (SetCurrentDirectoryA(path)) {
        hFindFile = FindFirstFileA("*.???", &findFileData);
        if (hFindFile != INVALID_HANDLE_VALUE) {
            do {
                if ((findFileData.dwFileAttributes & (FILE_ATTRIBUTE_DIRECTORY | FILE_ATTRIBUTE_SYSTEM | FILE_ATTRIBUTE_HIDDEN)) == 0) {
                    lenFilename = strlen(findFileData.cFileName);
                    lnk = ".lnk";
                    lenLnk = strlen(lnk);
                    if (lenFilename >= lenLnk && PDstricmp(&findFileData.cFileName[lenFilename - lenLnk], ".lnk") == 0) {
                        memmove(filePath, findFileData.cFileName, lenFilename - lenLnk);
                        filePath[lenFilename - lenLnk] = '\0';
                    } else {
                        memmove(filePath, findFileData.cFileName, lenFilename + 1);
                    }
                    callback_res = pCallback(filePath, data);
                }
            } while (callback_res == 0 && FindNextFileA(hFindFile, &findFileData));
            FindClose(hFindFile);
        }
        SetCurrentDirectoryA(originalCurrentDirectory);
    }
    return callback_res;
}


// FUNCTION: CARMA2_HW 0x00486c20
// FUNCTION: CARMA2_SW 0x00483d60
// FUNCTION: CARMA2_CHEAT 0x00486f40
int C2_HOOK_FASTCALL PDmkdir(const char *path) {

    return c2_mkdir(path);
}

// FUNCTION: CARMA2_HW 0x0044c9f0
// FUNCTION: CARMA2_SW 0x0044c7a0
// FUNCTION: CARMA2_CHEAT 0x0044cf40
void C2_HOOK_FASTCALL MAMSUnlock(void **pPtr) {
    void *mem = *pPtr;
    if (mem == NULL) {
        FatalError(kFatalError_OOM_S, "NULL POINTER BEING FREED");
    }
    HeapFree(GetProcessHeap(), 0, mem);
    *pPtr = NULL;
}

// FUNCTION: CARMA2_HW 0x0044ca30
// FUNCTION: CARMA2_SW 0x0044c7e0
// FUNCTION: CARMA2_CHEAT 0x0044cf80
void C2_HOOK_FASTCALL MAMSLock(void **pPtr) {
}

// FUNCTION: CARMA2_HW 0x0051d640
// FUNCTION: CARMA2_SW 0x00517a70
// FUNCTION: CARMA2_CHEAT 0x00523230
void C2_HOOK_FASTCALL PDForEveryFileRecurse(const char *pThe_path, tPDForEveryFileRecurse_cbfn pAction_routine) {
    char found_path[256];
    WIN32_FIND_DATAA find_data;
    HANDLE hFindFile;
    char file_filter[256];
    char current_dir[260];

    GetCurrentDirectoryA(sizeof(current_dir), current_dir);
    if (SetCurrentDirectoryA(pThe_path)) {
        dr_dprintf("*PDForEveryFileRecurse() - NEW DIRECTORY '%s'", pThe_path);
        strcpy(file_filter, "*");
        hFindFile = FindFirstFileA(file_filter, &find_data);
        if (hFindFile != INVALID_HANDLE_VALUE) {
            do {
                if (strcmp(find_data.cFileName, ".") != 0 && strcmp(find_data.cFileName, "..") != 0) {
                    PathCat(found_path, pThe_path, find_data.cFileName);
                    SetCurrentDirectoryA(current_dir);
                    if (find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                        PDForEveryFileRecurse(found_path, pAction_routine);
                    } else {
                        dr_dprintf("PDForEveryFileRecurse() - Calling action proc with file '%s' in dir '%s'",
                                   found_path, current_dir);
                        pAction_routine(found_path);
                    }
                    SetCurrentDirectoryA(pThe_path);
                }
            } while (FindNextFileA(hFindFile, &find_data) != 0);
            FindClose(hFindFile);
        }
        SetCurrentDirectoryA(current_dir);
    }
}

// FUNCTION: CARMA2_HW 0x0051c760
// FUNCTION: CARMA2_SW 0x00517990
// FUNCTION: CARMA2_CHEAT 0x00522240
void C2_HOOK_FASTCALL PDForEveryFile(const char *pThe_path, tPDForEveryFile_cbfn pAction_routine) {
    char found_path[256];
    WIN32_FIND_DATAA find_data;
    HANDLE hFindFile;
    char file_filter[256];
    char current_dir[260];

    GetCurrentDirectoryA(sizeof(current_dir), current_dir);
    if (SetCurrentDirectoryA(pThe_path)) {
        strcpy(file_filter, "*.???");
        hFindFile = FindFirstFileA(file_filter, &find_data);
        if (hFindFile != INVALID_HANDLE_VALUE) {
            for (;;) {
                PathCat(found_path, pThe_path, find_data.cFileName);
                pAction_routine(found_path);
                if (FindNextFileA(hFindFile, &find_data) == 0) {
                    break;
                }
            }
            FindClose(hFindFile);
        }
        SetCurrentDirectoryA(current_dir);
    }
}

// FUNCTION: CARMA2_HW 0x0051da20
// FUNCTION: CARMA2_SW 0x005190c0
// FUNCTION: CARMA2_CHEAT 0x00523610
void C2_HOOK_FASTCALL PDGetCurrentDate(char *pTimeStr) {
    SYSTEMTIME time;
    char buffer[256];

    GetLocalTime(&time);
    GetDateFormatA(LOCALE_SYSTEM_DEFAULT, LOCALE_NOUSEROVERRIDE, &time, NULL, buffer, sizeof(buffer));
    strcpy(pTimeStr, buffer);
}

// FUNCTION: CARMA2_HW 0x0051da90
// FUNCTION: CARMA2_SW 0x00519130
// FUNCTION: CARMA2_CHEAT 0x00523680
void C2_HOOK_FASTCALL PDGetCurrentTime(char *pTimeStr) {
    SYSTEMTIME time;
    char buffer[256];

    C2_HOOK_BUG_ON(LOCALE_SYSTEM_DEFAULT != 0x800);
    C2_HOOK_BUG_ON(LOCALE_NOUSEROVERRIDE != 0x80000000);

    GetLocalTime(&time);
    GetTimeFormatA(LOCALE_SYSTEM_DEFAULT, LOCALE_NOUSEROVERRIDE, &time, NULL, buffer, sizeof(buffer));
    strcpy(pTimeStr, buffer);
}

// FUNCTION: CARMA2_HW 0x0051db00
// FUNCTION: CARMA2_SW 0x005191a0
// FUNCTION: CARMA2_CHEAT 0x005236f0
int C2_HOOK_FASTCALL PDGetMouseClickPosition(int *pX_coord, int *pY_coord) {
    if (gCursorPos_LastClick_Valid) {
        *pX_coord = gCursorPos_LastClick.x;
        *pY_coord = gCursorPos_LastClick.y;
        gCursorPos_LastClick_Valid = 0;
        return 1;
    }
    gCursorPos_LastClick_Valid = 0;
    return 0;
}

// FUNCTION: CARMA2_HW 0x0051c5f0
// FUNCTION: CARMA2_SW 0x00517610
// FUNCTION: CARMA2_CHEAT 0x00522070
static void C2_HOOK_CDECL OnWarnCallback(char *text) {
    dr_dprintf("*******************************************************************************");
    dr_dprintf("BRender WARNING: '%s'", text);
    dr_dprintf("*******************************************************************************");
}

// FUNCTION: CARMA2_HW 0x0051c620
// FUNCTION: CARMA2_SW 0x00517640
// FUNCTION: CARMA2_CHEAT 0x005220a0
static void C2_HOOK_CDECL OnErrorCallback(char *text) {
    const char *str1;
    const char *str2;

    dr_dprintf("*******************************************************************************");
    dr_dprintf("BRender FAILURE: '%s'", text);
    dr_dprintf("*******************************************************************************");
    str1 = "BRender error detected:";
    str2 = text;
#ifdef REC2_HW
    if (str1 == NULL) {
        str1 = "NULL str1";
    }
    if (str2 == NULL) {
        str2 = "NULL str2";
    }
#endif
    gIsFatalError = 1;
    sprintf(gFatalErrorMessage, "%s\n%s", str1, str2);
#ifdef REC2_CHEAT
    {
        time_t now;
        FILE* f;

        time(&now);
        f = fopen("Last_Error.TXT", "at");
        if (f != NULL) {
            fprintf(f, "When: %sError:\n%s\n---\n", ctime(&now), gFatalErrorMessage);
            fflush(f);
            fclose(f);
        }
    }
#endif
    gExit_code = 700;
#ifdef REC2_HW
    if (gBack_screen != NULL && gBack_screen->pixels != NULL) {
        PossibleUnlock(1);
    }
    if (gBr_initialized) {
        DRBrEnd();
    }
#endif
    PDShutdownSystem();
}

// FUNCTION: CARMA2_HW 0x0051c6c0
// FUNCTION: CARMA2_SW 0x005178f0
// FUNCTION: CARMA2_CHEAT 0x005221a0
void C2_HOOK_FASTCALL PDInstallErrorHandlers(void) {
    gPD_error_handler.identifier = "LlantisilioBlahBlahBlahOgOgOch";
    gPD_error_handler.warning = OnWarnCallback;
    gPD_error_handler.failure = OnErrorCallback;
    BrDiagHandlerSet(&gPD_error_handler);
}

// FUNCTION: CARMA2_HW 0x0051c290
// FUNCTION: CARMA2_SW 0x00516170
// FUNCTION: CARMA2_CHEAT 0x00521c20
int C2_HOOK_FASTCALL PDInitScreenVars(int pArgc, const char **pArgv) {
    gGraf_spec_index = gDefault_spec_index;
    gGraf_data_index = gDefault_spec_index;
    return 1;
}

// FUNCTION: CARMA2_HW 0x0051c270
// FUNCTION: CARMA2_SW 0x00516150
// FUNCTION: CARMA2_CHEAT 0x00521c00
void C2_HOOK_FASTCALL PDSaveOriginalPalette(void) {
}

// FUNCTION: CARMA2_HW 0x0051c2b0
// FUNCTION: CARMA2_SW 0x00516190
// FUNCTION: CARMA2_CHEAT 0x00521c40
void C2_HOOK_FASTCALL PDInitScreen(void) {
#ifdef REC2_SW
    SetWindowPos(gHWnd, NULL, 0, 0, gGraf_specs[gGraf_data_index].total_width, gGraf_specs[gGraf_data_index].total_height, SWP_NOSENDCHANGING | SWP_NOACTIVATE | SWP_NOZORDER);
    SSDXWindowPosOrSizeChanged(gHWnd);
    Win32ServiceMessages();
#endif
}

// FUNCTION: CARMA2_HW 0x0051c300
// FUNCTION: CARMA2_SW 0x00516420
// FUNCTION: CARMA2_CHEAT 0x00521c90
void C2_HOOK_FASTCALL PDAllocateScreenAndBack(void) {
#ifdef REC2_SW
    int result;
#endif
    dr_dprintf("PDAllocateScreenAndBack() - START...");

#ifdef REC2_SW
    dr_dprintf("Setting up DirectDraw stuff...");
    SSDXStart(gHWnd, 0, 1, SSDX_InitDirectDraw);
    dr_dprintf("Setting up DirectSound stuff...");
    result = SSDXStart(gHWnd, 0, 1, SSDX_InitDirectSound);
    if (result == 0) {
        SSDXStartDirectDraw();
    }
    gBack_screen = BrPixelmapAllocate(BR_PMT_INDEX_8,
        gGraf_specs[gGraf_spec_index].phys_width,
        gGraf_specs[gGraf_spec_index].phys_height,
        gOffscreen_pixels, 0);
    gScreen = gBack_screen;
    SSDXResetSurface();
#endif

#ifdef REC2_HW
    dr_dprintf("Setting up DirectSound stuff...");
    SSDXStart(gHWnd, 0, 1, SSDX_InitDirectSound);

    gNbPixelBits = 16;
    BrDevBeginVar(&gScreen, gRenderer,
        BRT_WINDOW_FULLSCREEN_B, 1,
        BRT_WINDOW_HANDLE_H, gHWnd,
        BRT_WIDTH_I32, 640,
        BRT_HEIGHT_I32, 480,
        BRT_PIXEL_BITS_I32, 16,
        BRT_PIXEL_TYPE_U8, BR_PMT_RGB_565,
        BR_NULL_TOKEN);
    if (gScreen == NULL) {
        BrFailure("Unable to allocate Main Front Screen");
    }

    if (strcmp(gScreen->identifier, "Voodoo Graphics") == 0) {
        dr_dprintf("%s: lock seldom", gScreen->identifier);
    } else {
        dr_dprintf("%s: lock often", gScreen->identifier);
        gLock_often = 1;
    }
    gShadow_workaround = 1; /* Not 100% sure this is shadow related */
    gEnable_texture_interpolation = 1;
    gEnable_texture_antialiasing = 1;
    gTexture_power_of_2 = 1;
    gUnknown_int_0074ca94 = 8;
    gUnknown_int_0074cf48 = 256;
    gAdapt_sky_model_for_cockpit = 1;
    gNo_fog = 1; /* Enables lut for horizon material */
    gRenderer_fixup_basename = "VOODOO";
    gRenderer_fixup_extension = ".TXT";
    gNo_render_indent = 1;
    gNo_2d_effects = 1; /* maybe? */
    gEnable_perspective_maps = 1;
    gNoTransients = 1;
    gDevious_2d = 1;

    gScreen->origin_x = 0;
    gScreen->origin_y = 0;
    gBack_screen = BrPixelmapMatch(gScreen, BR_PMMATCH_OFFSCREEN);
    if (gBack_screen == NULL) {
        BrFailure("Unable to allocate Back Screen");
    }

    gPixelFlags = kPixelFlags_unknown_0x4 + (gNbPixelBits == 16 ? kPixelFlags_16bbp : 0);

    gDouble_back_screen = BrPixelmapMatch(gBack_screen, BR_PMMATCH_OFFSCREEN);
    gHas_double_back_screen = 1;

    memset(gBack_screen->pixels, 0, gBack_screen->height * gBack_screen->row_bytes);

    BrPixelmapDoubleBuffer(gScreen, gBack_screen);
#endif
    dr_dprintf("PDAllocateScreenAndBack() - END.");
}

#ifdef REC2_SW
// FUNCTION: CARMA2_SW 0x005164c0
void C2_HOOK_FASTCALL SSDXStartDirectDraw(void) {
    int result;
    void* surface_pixels;
    int row_bytes;

    result = SSDXDirectDrawSetup(gGraf_specs[gGraf_spec_index].total_width,
        gGraf_specs[gGraf_spec_index].total_height,
        8,
        &row_bytes);
    if (result != 0) {
        SSDXLogDirectDrawError(result);
        PDFatalError("Unable to setup DirectDraw - please check that DirectX is installed");
    }
    gGraf_specs[gGraf_spec_index].row_bytes = row_bytes;
    gGraf_specs[gGraf_spec_index].phys_width = row_bytes;
    gGraf_specs[gGraf_spec_index].phys_height = gGraf_specs[gGraf_spec_index].total_height;
    dr_dprintf(
        "Graf spec info after screen allocation:\n"
        "                 Total width:   %d\n"
        "                 Total height:  %d\n"
        "                 Phys width:    %d\n"
        "                 Phys height:   %d\n"
        "                 Row bytes:     %d\n",
        gGraf_specs[gGraf_spec_index].total_width,
        gGraf_specs[gGraf_spec_index].total_height,
        gGraf_specs[gGraf_spec_index].phys_width,
        gGraf_specs[gGraf_spec_index].phys_height,
        gGraf_specs[gGraf_spec_index].row_bytes);
    dr_dprintf("First attempt at locking surface...");
    surface_pixels = SSDXLockAttachedSurface();
    if (surface_pixels != NULL) {
        gOffscreen_pixels = surface_pixels;
        if (gBack_screen != NULL) {
            if (gINT_006a6c3c) {
                gBack_screen->pixels = gOffscreen_map->pixels;
            } else {
                gBack_screen->pixels = surface_pixels;
            }
        }
    }
    dr_dprintf("Done first surface lock; gOffscreen_pixels 0x%p", gOffscreen_pixels);
}

// FUNCTION: CARMA2_SW 0x00516850
void C2_HOOK_FASTCALL SSDXResetSurface(void) {
    gNbPixelBits = 8;
    gPixelFlags = 0x4;
    gBack_screen->origin_x = 0;
    gBack_screen->origin_y = 0;
    gBack_screen->base_x = 0;
    gBack_screen->base_y = 0;
    gBack_screen->row_bytes = gGraf_specs[gGraf_spec_index].row_bytes;
    if (gRender_screen != NULL) {
        gRender_screen->row_bytes = gBack_screen->row_bytes;
    }
    gBack_screen->pixels = gOffscreen_pixels;
    gBack_screen->width = gGraf_specs[gGraf_spec_index].phys_width;
    gBack_screen->height = gGraf_specs[gGraf_spec_index].phys_height;
    gOffscreen_map = BrPixelmapMatch(gBack_screen, BR_PMMATCH_OFFSCREEN);
    gINT_006a6c10 = 1;
    memset(gBack_screen->pixels, 0, gBack_screen->height * gBack_screen->row_bytes);
    SSDXWindowPosOrSizeChanged(gHWnd);
    PDScreenBufferSwap(0);
}

// FUNCTION: CARMA2_SW 0x00516c80
void C2_HOOK_FASTCALL PDSwitchToHiresMode(void) {
    SSDXStop();
    SSDXStartDirectDraw();
    SSDXResetSurface();
    SetWindowPos(gHWnd, NULL, 0, 0, gGraf_specs[gGraf_data_index].total_width, gGraf_specs[gGraf_data_index].total_height, SWP_NOSENDCHANGING | SWP_NOACTIVATE | SWP_NOZORDER);
    SSDXWindowPosOrSizeChanged(gHWnd);
    SSDXUnlockAttachedSurface();
    Win32ServiceMessages();
}

// FUNCTION: CARMA2_SW 0x00516f20
void C2_HOOK_FASTCALL PDSwitchToLoresMode(void) {
    SSDXStop();
    SSDXStartDirectDraw();
    SSDXResetSurface();
    SetWindowPos(gHWnd, NULL, 0, 0, gGraf_specs[gGraf_data_index].total_width, gGraf_specs[gGraf_data_index].total_height, SWP_NOSENDCHANGING | SWP_NOACTIVATE | SWP_NOZORDER);
    SSDXWindowPosOrSizeChanged(gHWnd);
    SSDXUnlockAttachedSurface();
    Win32ServiceMessages();
}

// FUNCTION: CARMA2_SW 0x005171c0
void C2_HOOK_FASTCALL FUN_005171c0(void) {
    void* pixels;

    pixels = SSDXLockAttachedSurface();
    if (pixels != NULL) {
        gOffscreen_pixels = pixels;
        if (gBack_screen != NULL) {
            if (gINT_006a6c3c) {
                gBack_screen->pixels = gOffscreen_map->pixels;
            } else {
                gBack_screen->pixels = pixels;
            }
        }
    }
}

// FUNCTION: CARMA2_SW 0x00517200
void C2_HOOK_FASTCALL PDUnlockAttachedSurface(void) {
    SSDXUnlockAttachedSurface();
}
#endif

// FUNCTION: CARMA2_HW 0x0051c520
// FUNCTION: CARMA2_SW 0x00517210
// FUNCTION: CARMA2_CHEAT 0x00521eb0
void C2_HOOK_FASTCALL PDScreenBufferSwap(int pRendering_area_only) {
#ifdef REC2_CHEAT
    if (pRendering_area_only != 0) {
        PDFatalError("PDScreenBufferSwap only accepts 0 now");
    }
#endif
#ifdef REC2_HW
    BrPixelmapDoubleBuffer(gScreen, gBack_screen);
#endif
#ifdef REC2_SW
    if (gINT_006a6c10 && gWindowActiveState != 0) {
        HRESULT hRes;

        if (gINT_006a6c3c) {
            gBack_screen->pixels = gOffscreen_pixels;
            DRPixelmapDoubledCopy(gBack_screen, gOffscreen_map, 320, 200, 0, 40);
            gBack_screen->pixels = gOffscreen_map->pixels;
        }
        SSDXUnlockAttachedSurface();
        dr_dprintf("Flipping...");
        hRes = SSDXBlitOrFlip();
        if (hRes != DD_OK) {
            dr_dprintf("Problem while flipping...");
            SSDXLogDirectDrawError(hRes);
            PDShutdownSystem();
        }
        dr_dprintf("Flipped OK.");
        FUN_005171c0();
    }
#endif
}

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x0051c540
// FUNCTION: CARMA2_SW 0x00517560
// FUNCTION: CARMA2_CHEAT 0x00521fc0
void C2_HOOK_FASTCALL PDPixelmapToScreenRectangleCopy(br_pixelmap* dst, br_int_16 dx, br_int_16 dy, br_pixelmap* src, br_int_16 sx, br_int_16 sy, br_uint_16 w, br_uint_16 h) {
    if (src != dst) {
        BrPixelmapRectangleCopy(dst, dx, dy, src, sx, sy, w, h);
    }
}

// FUNCTION: CARMA2_SW 0x005175b0
void C2_HOOK_FASTCALL PDPixelmapLine(br_pixelmap* pDst, int pX1, int pY1, int pX2, int pY2, br_colour pColour) {
    BrPixelmapLine(pDst, pX1, pY1, pX2, pY2, pColour);
}

// FUNCTION: CARMA2_SW 0x005175e0
void C2_HOOK_FASTCALL PDPixelmapLine2(br_pixelmap* pDst, int pX1, int pY1, int pX2, int pY2, br_colour pColour) {
    BrPixelmapLine(pDst, pX1, pY1, pX2, pY2, pColour);
}
#endif

int PDGetRegisterSourceLocation(char *buffer, int *buffer_size) {
    HKEY hKey;
    LONG status;

    status = RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\SCI\\CARMAGEDDON2", 0, KEY_ALL_ACCESS, &hKey);
    if (status == ERROR_SUCCESS) {
        status = RegQueryValueExA(hKey, "SourceLocation", NULL, NULL, (LPBYTE) buffer, (LPDWORD) buffer_size);
        if (status == ERROR_SUCCESS) {
            RegCloseKey(hKey);
            return 1;
        } else {
            char message[256];
            FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM, NULL, status, 0, message, sizeof(message) - 1, NULL);
            RegCloseKey(hKey);
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0051c900
// FUNCTION: CARMA2_SW 0x00517cc0
// FUNCTION: CARMA2_CHEAT 0x005223e0
void C2_HOOK_FASTCALL PDGetMousePosition(int *pX, int *pY) {
    POINT pos;

#ifdef REC2_HW
    if (gWindowActiveState != 2) {
        *pX = gPD_mouse_position.x;
        *pY = gPD_mouse_position.y;
        return;
    }
#endif
    GetCursorPos(&pos);
    ScreenToClient(gHWnd, &pos);
#ifdef REC2_SW
    if (gINT_006a6c3c != 0) {
        *pX = pos.x / 2;
        *pY = (pos.y -40) / 2;
        return;
    }
#endif
    *pX = pos.x;
    *pY = pos.y;
#ifdef REC2_HW
    gPD_mouse_position.x = *pX;
    gPD_mouse_position.y = *pY;
#endif
#ifdef REC2_SW
    if (gGraf_spec_index == 0) {
        *pX *= 2;
        *pY = (int)((float)*pY + (float)*pY);
    }
#endif
}

// FUNCTION: CARMA2_HW 0x0051c280
// FUNCTION: CARMA2_SW 0x00516160
// FUNCTION: CARMA2_CHEAT 0x00521c10
void C2_HOOK_FASTCALL PDRevertPalette(void) {
}

// FUNCTION: CARMA2_HW 0x0051c8e0
// FUNCTION: CARMA2_SW 0x00517cb0
// FUNCTION: CARMA2_CHEAT 0x005223c0
void C2_HOOK_FASTCALL PDMouseButtons(int *pLeftButtonDown, int *pRightButtonDown) {
    *pLeftButtonDown = gMouseLButtonDown;
#ifdef REC2_HW
    if (pRightButtonDown != NULL) {
        *pRightButtonDown = gMouseRButtonDown;
    }
#endif
#ifdef REC2_SW
    *pRightButtonDown = gMouseRButtonDown;
#endif
}

#if defined(REC2_MATCHING) && defined(_MSC_VER)
#pragma optimize("", off)
#endif

// FUNCTION: CARMA2_HW 0x0056a3a9
// FUNCTION: CARMA2_SW 0x00565a49
// FUNCTION: CARMA2_CHEAT 0x0056ff91
void C2_HOOK_FASTCALL PDExtractFilename(char *pDest, const char *pPath) {
    char drive_name[4];
    char filename[256];
    char extension[256];
    char dir[256];

    _splitpath(pPath, drive_name, dir, filename, extension);
    sprintf(pDest, "%s%s", filename, extension);
}

// FUNCTION: CARMA2_HW 0x0056a349
// FUNCTION: CARMA2_SW 0x005659e9
// FUNCTION: CARMA2_CHEAT 0x0056ff31
void C2_HOOK_FASTCALL PDExtractDirectory(char *pDest, const char *pPath) {
    char drive_name[4];
    char filename[256];
    char extension[256];
    char dir[256];

    _splitpath(pPath, drive_name, dir, filename, extension);
    sprintf(pDest, "%s%s", drive_name, dir);
}

#if defined(REC2_MATCHING) && defined(_MSC_VER)
#pragma optimize("", on)
#endif

// FUNCTION: CARMA2_HW 0x004928a0
void C2_HOOK_FASTCALL PDPageInMemory(void *pMemory) {
    tHeap_block_information *heap_block;

    C2_HOOK_BUG_ON(offsetof(tHeap_block_information, next) != 0x48);
    C2_HOOK_BUG_ON(offsetof(tHeap_block_information, field_0x72) != 0x72);
    C2_HOOK_BUG_ON(sizeof(tHeap_block_information) != 0x74);

    heap_block = pMemory;

    if (!IsBadReadPtr(heap_block, sizeof(tHeap_block_information)) && heap_block->field_0x72 == 0x4948) {
        for (; heap_block != NULL; heap_block = heap_block->next) {
            tHeap_memory *block;

            block = (tHeap_memory *) (heap_block + 1);
            for (;;) {
                DWORD size = block->flags & 0x5ffffffc;
                DWORD current;
                if (size == 0) {
                    break;
                }
                if (!(block->flags & 0x1)) {
                    if (gPD_page_size == 0) {
                        GetSystemInfo(&gSystem_info);
                        gPD_page_size = gSystem_info.dwPageSize;
                    }
                    for (current = 16 * gPD_page_size; current < size - 4; current += gPD_page_size) {
                        block->data[current + 16 - 16 * gPD_page_size] = block->data[current + 16 - 16 * gPD_page_size];
                        block->data[current + 16] = block->data[current + 16];
                    }
                }
                block = (tHeap_memory *) ((BYTE *) block + size);
            }
        }
    }
}

void C2_HOOK_FASTCALL PDPageInProcessMemory(void) {
    PDPageInMemory(GetProcessHeap());
    Sleep(1500);
}

// FUNCTION: CARMA2_HW 0x0051d4d0
// FUNCTION: CARMA2_SW 0x00519090
// FUNCTION: CARMA2_CHEAT 0x005230c0
void C2_HOOK_FASTCALL PDFileDelete(const char *pPath, int pIgnore_read_only) {
    if (pIgnore_read_only) {
        DWORD flags = GetFileAttributesA(pPath);
        if (flags != INVALID_FILE_ATTRIBUTES) {
            SetFileAttributesA(pPath, flags & ~FILE_ATTRIBUTE_READONLY);
        }
    }
    DeleteFileA(pPath);
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0047d850
// FUNCTION: CARMA2_SW 0x0047da10
// FUNCTION: CARMA2_CHEAT 0x0047dbd0
int C2_HOOK_FASTCALL PDstricmp(const char* str1, const char* str2) {

    return strcasecmp(str1, str2);
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x0047d860
// FUNCTION: CARMA2_SW 0x0047da20
// FUNCTION: CARMA2_CHEAT 0x0047dbe0
int C2_HOOK_FASTCALL PDmemicmp(const char* str1, const char* str2, size_t count) {

    return c2_memicmp(str1, str2, count);
}

// FUNCTION: CARMA2_HW 0x0051a850
// FUNCTION: CARMA2_CHEAT 0x0051ff70
void C2_HOOK_FASTCALL CheckIfRunningOnServer(void) {
    const char *network_paths[] = {
        "H:\\",
        "\\\\Beelzebub",
        "V:\\",
        "N:\\",
        "\\Damien",
        NULL,
    };
    int i;
    char working_directory[256 + 1];
#ifdef REC2_FIX_BUGS
    char computer_name[24];
#else
    char computer_name[16];
#endif
    DWORD computer_name_size;
    FILE *f;
    time_t now;

    computer_name_size = 16;
    time(&now);
    GetCurrentDirectory(sizeof(working_directory), working_directory);
    for (i = 0; network_paths[i] != NULL; i++) {
        if (strncasecmp(working_directory, network_paths[i], strlen(network_paths[i])) == 0) {
            if (GetComputerName(computer_name, &computer_name_size) == 0 || computer_name_size == 0) {
#ifndef REC2_FIX_BUGS
#ifdef __GNUC__
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wstringop-overflow"
#endif
#endif
                strcpy(computer_name, "UNKNOWN - lucky cunts");
#ifndef REC2_FIX_BUGS
#ifdef __GNUC__
#pragma GCC diagnostic pop
#endif
#endif
            }
            f = fopen("\\\\Beelzebub\\Hades\\Carma2\\List_O_Cunts.TXT", "at");
            if (f != NULL) {
                fprintf(f, "Who: %s When: %s", computer_name, ctime(&now));
                fflush(f);
                fclose(f);
            }
            f = fopen("\\\\Beelzebub\\Hades\\Users\\Matt\\Cock_Heads.TXT", "at");
            if (f != NULL) {
                fprintf(f, "Who: %s When: %s", computer_name, ctime(&now));
                fflush(f);
                fclose(f);
            }
            PDFatalError("Do NOT run Carmageddon from the server, you CUNT.");
        }
    }
}

#ifdef REC2_HW
// FUNCTION: CARMA2_HW 0x0051aa50
// FUNCTION: CARMA2_CHEAT 0x005201c0
int C2_HOOK_FASTCALL RendererIsD3D(void) {

    return strcmp(gRenderer, "D3D") == 0;
}
#endif
