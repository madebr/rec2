/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef C2_WIN32_WIN32_H
#define C2_WIN32_WIN32_H

#include "c2_hooks.h"

#include "rec2_types.h"

#include <brender/brender.h>

#include <windows.h>
#include <dinput.h>

extern int gExit_code;

extern void* gHWnd;
extern int gWindowActiveState;  // FIXME: enum (0,1) => background(d3d or glide), 2=> active

extern int gWindowMovingResizing;
extern LPDIRECTINPUTDEVICEA gDirectInputDevice;
extern LPDIRECTINPUTA gDirectInput;
#ifdef REC2_HW
extern char* gRenderer;
#endif
extern int gMouseLButtonDown;
extern int gMouseRButtonDown;
extern int gMouseCaptured;
extern POINT gCursorPos_LastClick;
extern POINT gPD_mouse_position;
extern int gCursorPos_LastClick_Valid;
extern int gScale_mouse;
#ifdef REC2_V101A
extern int gOld_mouse;
#endif
extern int gScreenWidth;
extern int gScreenHeight;
extern FILE *gAction_replay_buffer_file;

extern int gKeyboardBufferLength;
extern unsigned char gKeyboardBuffer[20];

extern int gPerformanceCounterInitialized;
extern ULARGE_INTEGER gPerformanceCounterStart;
extern ULARGE_INTEGER gPerformanceCounterFrequency_s;
extern ULARGE_INTEGER gPerformanceCounterFrequency_ms;
extern ULARGE_INTEGER gPerformanceCounterFrequency_us;

extern tU32 gTime_app_activated;

extern HINSTANCE gHInstance;

extern char gFatalErrorMessage[512];
extern int gIsFatalError;

extern LRESULT CALLBACK Carma2MainWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

extern int C2_HOOK_FASTCALL PDFileUnlock(const char* pThe_path);

extern void C2_HOOK_FASTCALL PDRevertPalette(void);

extern void C2_HOOK_FASTCALL PDMouseButtons(int* pLeftButtonDown, int* pRightButtonDown);

extern void C2_HOOK_FASTCALL PDExtractFilename(char* pDest, const char* pPath);

extern void C2_HOOK_FASTCALL PDExtractDirectory(char* pDest, const char* pPath);

extern void C2_HOOK_FASTCALL PDPageInMemory(void* pMemory);

extern void C2_HOOK_FASTCALL PDPageInProcessMemory(void);

extern void C2_HOOK_FASTCALL PDGetCurrentTime(char* pStr);

extern void C2_HOOK_FASTCALL PDGetCurrentDate(char* pStr);

extern void C2_HOOK_FASTCALL PDFileDelete(const char* pPath, int pIgnore_read_only);

extern void C2_HOOK_FASTCALL PDCloseReplayFile(void);

extern int C2_HOOK_FASTCALL PDmemicmp(const char* str1, const char* str2, size_t count);

extern int C2_HOOK_FASTCALL PDstricmp(const char* str1, const char* str2);

#ifdef REC2_SW
extern void C2_HOOK_FASTCALL SSDXStartDirectDraw(void);

extern void C2_HOOK_FASTCALL SSDXResetSurface(void);

extern void C2_HOOK_FASTCALL PDSwitchToHiresMode(void);

extern void C2_HOOK_FASTCALL PDSwitchToLoresMode(void);

extern void C2_HOOK_FASTCALL FUN_005171c0(void);

extern void C2_HOOK_FASTCALL PDUnlockAttachedSurface(void);
#endif

extern void C2_HOOK_FASTCALL PDScreenBufferSwap(int pRendering_area_only);

#ifdef REC2_SW
extern void C2_HOOK_FASTCALL PDPixelmapToScreenRectangleCopy(br_pixelmap* dst, br_int_16 dx, br_int_16 dy, br_pixelmap* src, br_int_16 sx, br_int_16 sy, br_uint_16 w, br_uint_16 h);

extern void C2_HOOK_FASTCALL PDPixelmapLine(br_pixelmap* pDst, int pX1, int pY1, int pX2, int pY2, br_colour pColour);

extern void C2_HOOK_FASTCALL PDPixelmapLine2(br_pixelmap* pDst, int pX1, int pY1, int pX2, int pY2, br_colour pColour);
#endif

#ifdef REC2_HW
extern void C2_HOOK_FASTCALL CheckIfRunningOnServer(void);
#endif

extern void C2_HOOK_CDECL Win32ServiceMessages(void);

extern int C2_HOOK_FASTCALL Win32InitInputDevice(void);

#endif // C2_WIN32_WIN32_H
