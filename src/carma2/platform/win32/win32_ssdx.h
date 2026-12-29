/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef C2_WIN32_SSDX_H
#define C2_WIN32_SSDX_H

#include "win32_types.h"

#include <ddraw.h>

#include "c2_hooks.h"

extern PALETTEENTRY gPD_palette_entries[256];

#ifdef REC2_SW
extern MCIERROR (C2_HOOK_STDCALL * mciSendCommandA_ptr)(MCIDEVICEID mciId, UINT uMsg, DWORD_PTR dwParam1, DWORD_PTR dwParam2);

#define mciSendCommandA mciSendCommandA_ptr

extern MCIERROR C2_HOOK_STDCALL mciSendCommandA_impl(MCIDEVICEID mciId, UINT uMsg, DWORD_PTR dwParam1, DWORD_PTR dwParam2);
#endif

extern HRESULT CALLBACK LocalEnumAttachedSurfacesCallback(LPDIRECTDRAWSURFACE lpSurface, LPDDSURFACEDESC lpSurfaceDesc, LPVOID lpContext);

extern HRESULT C2_HOOK_FASTCALL LocalWindowedDDSetup(int pWidth, int pHeight, int* pPitch);

extern void C2_HOOK_FASTCALL SSDXLogDirectDrawError(HRESULT hRes);

extern int C2_HOOK_FASTCALL SSDXStart(void *p_hWnd, int p_DirectDraw, int p_EnumerateDDX, int p_flags);

extern void C2_HOOK_FASTCALL SSDXStop(void);

extern void C2_HOOK_FASTCALL SSDXRelease(void);

extern int C2_HOOK_FASTCALL SSDXDirectDrawSetup(int pWidth, int pHeight, int pBits, int* pPitch);

extern void* C2_HOOK_FASTCALL SSDXLockAttachedSurface(void);

extern void C2_HOOK_FASTCALL SSDXUnlockAttachedSurface(void);

extern int C2_HOOK_FASTCALL SSDXBlitOrFlip(void);

extern int C2_HOOK_FASTCALL SSDXBlit(void);

extern void C2_HOOK_FASTCALL SSDXSetPaletteEntries(PALETTEENTRY* pPalette, int pStart, int pCount);

extern void C2_HOOK_FASTCALL SSDXSetPrimaryPalette(void);

extern void C2_HOOK_FASTCALL SSDXWindowPosOrSizeChanged(HWND pHwnd);

#endif // C2_WIN32_SSDX_H
