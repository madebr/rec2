/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "win32_ssdx.h"

#include "win32.h"
#include "win32_sound.h"

#include "52-errors.h"
#include "globvars.h"
#include "16-graphics1.h"

#include "platform.h"

#include <windows.h>
#include <ddraw.h>
#include <dsound.h>

#include "c2_stdlib.h"
#include "c2_string.h"

#include "rec2_macros.h"

// GLOBAL: CARMA2_HW 0x006aa9e0
// GLOBAL: CARMA2_SW 0x006a4430
// GLOBAL: CARMA2_CHEAT 0x006b2558
int gWindowed;

// GLOBAL: CARMA2_SW 0x006a4458
// GLOBAL: CARMA2_HW 0x006aaa08
// GLOBAL: CARMA2_CHEAT 0x006b2580
HWND gHWnd_SSDX;

// GLOBAL: CARMA2_HW 0x006aa5d8
// GLOBAL: CARMA2_SW 0x006a4028
// GLOBAL: CARMA2_CHEAT 0x006b2150
PALETTEENTRY gSSDX_system_palette[256] = { 0 };

// GLOBAL: CARMA2_HW 0x006aa9d8
// GLOBAL: CARMA2_SW 0x006a4428
// GLOBAL: CARMA2_CHEAT 0x006b2550
int gEnumerate_DirectX_surfaces = 0;

// GLOBAL: CARMA2_HW 0x006aa5c8
// GLOBAL: CARMA2_SW 0x006a4018
// GLOBAL: CARMA2_CHEAT 0x006b2140
RECT gSSDXRect;

// GLOBAL: CARMA2_HW 0x006aa9f8
// GLOBAL: CARMA2_SW 0x006a4448
// GLOBAL: CARMA2_CHEAT 0x006b2570
LPDIRECTDRAWSURFACE gPrimary_surface;

// GLOBAL: CARMA2_HW 0x006aa9fc
// GLOBAL: CARMA2_SW 0x006a444c
// GLOBAL: CARMA2_CHEAT 0x006b2574
LPDIRECTDRAWSURFACE gAttached_surface;

// GLOBAL: CARMA2_HW 0x006aaa00
// GLOBAL: CARMA2_SW 0x006a4450
// GLOBAL: CARMA2_CHEAT 0x006b2578
LPDIRECTDRAWCLIPPER gDirectDrawClipper;

// GLOBAL: CARMA2_HW 0x006aaa14
// GLOBAL: CARMA2_SW 0x006a4464
// GLOBAL: CARMA2_CHEAT 0x006b258c
LPDIRECTDRAW gDirectDraw;

// GLOBAL: CARMA2_HW 0x006aaa18
// GLOBAL: CARMA2_SW 0x006a4468
// GLOBAL: CARMA2_CHEAT 0x006b2590
LPDIRECTDRAW2 gDirectDraw2;

// GLOBAL: CARMA2_HW 0x006aaa04
// GLOBAL: CARMA2_SW 0x006a4454
// GLOBAL: CARMA2_CHEAT 0x006b257c
LPDIRECTDRAWPALETTE gDirectDrawPalette;

// GLOBAL: CARMA2_HW 0x006aa9dc
// GLOBAL: CARMA2_SW 0x006a442c
// GLOBAL: CARMA2_CHEAT 0x006b2554
LPVOID gSSDXLockedSurfaceData;

// GLOBAL: CARMA2_HW 0x006aaa0c
// GLOBAL: CARMA2_SW 0x006a445c
// GLOBAL: CARMA2_CHEAT 0x006b2584
int gAttached_surface_locked;

// GLOBAL: CARMA2_HW 0x006aa9e8
// GLOBAL: CARMA2_SW 0x006a4438
// GLOBAL: CARMA2_CHEAT 0x006b2560
RECT gSSDXWindowPos;

// GLOBAL: CARMA2_HW 0x007a0540
// GLOBAL: CARMA2_SW 0x00796ae0
// GLOBAL: CARMA2_CHEAT 0x007a7be0
MCI_OPEN_PARMS mci_open_params;

// GLOBAL: CARMA2_HW 0x007a0530
// GLOBAL: CARMA2_SW 0x00796ad0
// GLOBAL: CARMA2_CHEAT 0x007a7bd0
MCI_PLAY_PARMS mci_play_parms;

// GLOBAL: CARMA2_HW 0x007a04e0
// GLOBAL: CARMA2_SW 0x00796a80
// GLOBAL: CARMA2_CHEAT 0x007a7b80
MCI_PLAY_PARMS gPDS3_cda_play_parms;

// GLOBAL: CARMA2_HW 0x006aaa10
// GLOBAL: CARMA2_SW 0x006a4460
// GLOBAL: CARMA2_CHEAT 0x006b2588
int gSSDXPitch;

// GLOBAL: CARMA2_HW 0x006ac860
// GLOBAL: CARMA2_SW 0x006a5db0
// GLOBAL: CARMA2_CHEAT 0x006b3ef0
PALETTEENTRY gPD_palette_entries[256];

#ifdef REC2_SW
// GLOBAL: CARMA2_SW 0x0058423c
MCIERROR (C2_HOOK_STDCALL * mciSendCommandA_ptr)(MCIDEVICEID mciId, UINT uMsg, DWORD_PTR dwParam1, DWORD_PTR dwParam2) = mciSendCommandA_impl;

// FUNCTION: CARMA2_SW 0x00583271
MCIERROR C2_HOOK_STDCALL mciSendCommandA_impl(MCIDEVICEID mciId, UINT uMsg, DWORD_PTR dwParam1, DWORD_PTR dwParam2) {
    return 0;
}
#endif

// FUNCTION: CARMA2_HW 0x00500070
// FUNCTION: CARMA2_SW 0x004fb950
// FUNCTION: CARMA2_CHEAT 0x00505d20
HRESULT CALLBACK LocalEnumAttachedSurfacesCallback(LPDIRECTDRAWSURFACE lpSurface, LPDDSURFACEDESC lpSurfaceDesc, LPVOID lpContext) {
    int* counter = lpContext;
    dr_dprintf("LocalEnumAttachedSurfacesCallback(): Enum-ing attached surface #%d, address 0x%p", *counter, lpSurface);
    gAttached_surface = lpSurface;
    return DDENUMRET_OK;
}

// FUNCTION: CARMA2_HW 0x005000a0
// FUNCTION: CARMA2_SW 0x004fb980
// FUNCTION: CARMA2_CHEAT 0x00505d50
HRESULT C2_HOOK_FASTCALL LocalWindowedDDSetup(int pWidth, int pHeight, int* pPitch) {
    DDSURFACEDESC desc;
    HRESULT res;
    HDC hdc;
    int i;

    SetRect(&gSSDXRect, 0, 0, pWidth, pHeight);

    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DDSD_CAPS;
    desc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
    dr_dprintf("LocalWindowedDDSetup(): Calling CreateSurface() for primary surface...");
    res = IDirectDraw2_CreateSurface(gDirectDraw, &desc, &gPrimary_surface, NULL);
    if (res == DD_OK) {
        memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(desc);
        desc.dwFlags = DDSD_WIDTH | DDSD_HEIGHT | DDSD_CAPS;
        desc.ddsCaps.dwCaps = DDSCAPS_SYSTEMMEMORY | DDSCAPS_OFFSCREENPLAIN;
        desc.dwWidth = pWidth;
        desc.dwHeight = pHeight;
        dr_dprintf("LocalWindowedDDSetup(): Calling CreateSurface() for attached surface...");
        res = IDirectDraw_CreateSurface(gDirectDraw, &desc, &gAttached_surface, NULL);
        if (res == DD_OK) {
            res = IDirectDraw_CreateClipper(gDirectDraw, 0, &gDirectDrawClipper, NULL);
            if (res == DD_OK) {
                res = IDirectDrawClipper_SetHWnd(gDirectDrawClipper, 0, gHWnd_SSDX);
                if (res == DD_OK) {
                    res = IDirectDrawSurface_SetClipper(gPrimary_surface, gDirectDrawClipper);
                }
                if (res == DD_OK) {
                    hdc = GetDC(gHWnd_SSDX);
                    GetSystemPaletteEntries(hdc, 0, REC2_ASIZE(gSSDX_system_palette), gSSDX_system_palette);
                    ReleaseDC(gHWnd_SSDX, hdc);
                    for (i = 0; i < (int)REC2_ASIZE(gSSDX_system_palette); i++) {
                        if (i >= 10 && i <= 245) {
                            gSSDX_system_palette[i].peFlags = PC_NOCOLLAPSE;
                        } else {
                            gSSDX_system_palette[i].peFlags = 0;
                        }
                    }
                    dr_dprintf("LocalWindowedDDSetup(): Calling CreatePalette()...");
                    res = IDirectDraw_CreatePalette(gDirectDraw, DDPCAPS_ALLOW256 | DDPCAPS_8BIT, gSSDX_system_palette, &gDirectDrawPalette, NULL);
                    if (res == DD_OK) {
                        dr_dprintf("LocalWindowedDDSetup(): Calling SetPalette()...");
                        res = IDirectDrawSurface_SetPalette(gPrimary_surface, gDirectDrawPalette);
                    }
                }
            }
        }
    }
    if (res != DD_OK) {
        SSDXLogDirectDrawError(res);
    }
    SSDXLockAttachedSurface();
    SSDXUnlockAttachedSurface();
    *pPitch = gSSDXPitch;
    return res;
}

// FUNCTION: CARMA2_HW 0x005002d0
// FUNCTION: CARMA2_SW 0x004fbbb0
// FUNCTION: CARMA2_CHEAT 0x00505f80
void C2_HOOK_FASTCALL SSDXLogDirectDrawError(HRESULT hRes) {
    const char* name;

#define LOG_CASE_DDERR(V) case V: name = #V; break
    switch (hRes) {
    LOG_CASE_DDERR(DDERR_UNSUPPORTED);
    LOG_CASE_DDERR(DDERR_GENERIC);
    LOG_CASE_DDERR(DDERR_OUTOFMEMORY);
    LOG_CASE_DDERR(DDERR_INVALIDPARAMS);
    LOG_CASE_DDERR(DDERR_INCOMPATIBLEPRIMARY);
    LOG_CASE_DDERR(DDERR_INVALIDCAPS);
    LOG_CASE_DDERR(DDERR_INVALIDMODE);
    LOG_CASE_DDERR(DDERR_INVALIDOBJECT);
    LOG_CASE_DDERR(DDERR_INVALIDPIXELFORMAT);
    LOG_CASE_DDERR(DDERR_INVALIDRECT);
    LOG_CASE_DDERR(DDERR_NOEXCLUSIVEMODE);
    LOG_CASE_DDERR(DDERR_SURFACEBUSY);
    LOG_CASE_DDERR(DDERR_SURFACELOST);
    LOG_CASE_DDERR(DDERR_WASSTILLDRAWING);
    default: dr_dprintf("UNKNOWN DD ERROR (%x) N.B. Look for this number in 'ddraw.h': %d", hRes, HRESULT_CODE(hRes)); return;
    LOG_CASE_DDERR(DD_OK);
    LOG_CASE_DDERR(DDERR_IMPLICITLYCREATED);
    LOG_CASE_DDERR(DDERR_WRONGMODE);
    }
    dr_dprintf("%s (%x)", name, hRes);
#undef LOG_CASE_DDERR
}

// FUNCTION: CARMA2_HW 0x00500500
// FUNCTION: CARMA2_SW 0x004fbde0
// FUNCTION: CARMA2_CHEAT 0x005061b0
int C2_HOOK_FASTCALL SSDXStart(void *p_hWnd, int p_windowed, int p_EnumerateDDX, int p_flags) {
    HRESULT hRes;

    hRes = 0;
    dr_dprintf("SSDXStart(): START...");
    gWindowed = p_windowed;
    if (p_EnumerateDDX) {
        gEnumerate_DirectX_surfaces = 1;
        if (p_windowed) {
            gEnumerate_DirectX_surfaces = 0;
        }
    } else {
        gEnumerate_DirectX_surfaces = 0;
    }
    gHWnd_SSDX = p_hWnd;
#ifdef REC2_SW
    if (p_flags & 0x1) {
        dr_dprintf("SSDXStart(): Calling DirectDrawCreate()...");
        hRes = DirectDrawCreate(0, &gDirectDraw, NULL);
        if (hRes == DD_OK) {
            dr_dprintf("SSDXStart(): Querying for IID_IDirectDraw2 interface");
            hRes = IDirectDraw_QueryInterface(gDirectDraw, &IID_IDirectDraw2, (void**) &gDirectDraw2);
            if (hRes == DD_OK) {
                dr_dprintf("SSDXStart(): Calling SetCooperativeLevel()...");
                if (gWindowed) {
                    hRes = IDirectDraw_SetCooperativeLevel(gDirectDraw, gHWnd_SSDX, DDSCL_NORMAL);
                } else {
                    hRes = IDirectDraw_SetCooperativeLevel(gDirectDraw, gHWnd_SSDX, DDSCL_ALLOWMODEX | DDSCL_EXCLUSIVE | DDSCL_ALLOWREBOOT | DDSCL_FULLSCREEN);
                }
            }
        }
    }
    if (hRes == DD_OK && (p_flags & 0x2)) {
#else
    if (p_flags & 0x2) {
#endif
        dr_dprintf("SSDXStart(): Calling DirectSoundCreate()...");
#ifdef DSOUND_ENABLED
        hRes = DirectSoundCreate(0, &gDirectSound, NULL);
#else
        hRes = DSERR_GENERIC;
#endif
    }
    if (hRes != DS_OK) {
        SSDXLogDirectDrawError(hRes);
    }
    dr_dprintf("SSDXStart(): END.");
    return (int)hRes;
}

// FUNCTION: CARMA2_HW 0x00500590
// FUNCTION: CARMA2_SW 0x004fbef0
// FUNCTION: CARMA2_CHEAT 0x00506240
void C2_HOOK_FASTCALL SSDXStop(void) {

    SSDXUnlockAttachedSurface();

    if (gDirectDrawPalette != NULL) {

        dr_dprintf("SSDXStop(): Releasing palette...");
        IDirectDrawPalette_Release(gDirectDrawPalette);
        gDirectDrawPalette = NULL;
    }

    if (gDirectDrawClipper != NULL) {

        dr_dprintf("SSDXStop(): Releasing clipper...");
        IDirectDrawClipper_Release(gDirectDrawClipper);
        gDirectDrawClipper = NULL;
    }

    if (gWindowed) {
        if (gAttached_surface != NULL) {
            dr_dprintf("SSDXStop(): Releasing attached surface...");
            IDirectDrawSurface_Release(gAttached_surface);
            gAttached_surface = NULL;
        }
        if (gPrimary_surface != NULL) {
            dr_dprintf("SSDXStop(): Releasing primary surface...");
            IDirectDrawSurface_Release(gPrimary_surface);
            gPrimary_surface = NULL;
        }
    } else {
        dr_dprintf("SSDXStop(): Restoring display mode");
        if (gDirectDraw2 != NULL) {
            IDirectDraw2_RestoreDisplayMode(gDirectDraw2);
        }
        if (gPrimary_surface != NULL) {
            dr_dprintf("SSDXStop(): Releasing primary surface...");
            IDirectDrawSurface_Release(gPrimary_surface);
            gAttached_surface = NULL;
            gPrimary_surface = NULL;
        }
    }
}

// FUNCTION: CARMA2_HW 0x005006d0
// FUNCTION: CARMA2_SW 0x004fc030
// FUNCTION: CARMA2_CHEAT 0x00506380
void C2_HOOK_FASTCALL SSDXRelease(void) {

    if (gDirectDraw2 != NULL) {
        dr_dprintf("SSDXStop(): Releasing DDraw2 interface...");
        IDirectDraw2_Release(gDirectDraw2);
        gDirectDraw2 = NULL;
    }
    if (gDirectDraw != NULL) {
        dr_dprintf("SSDXStop(): Releasing DDraw object...");
        IDirectDraw_Release(gDirectDraw);
        gDirectDraw = NULL;
    }
    if (gDirectSound != NULL) {
        dr_dprintf("SSDXStop(): Releasing DSound object...");
        IDirectSound_Release(gDirectSound);
        gDirectSound = NULL;
    }
}

// FUNCTION: CARMA2_HW 0x00500760
// FUNCTION: CARMA2_SW 0x004fc0c0
// FUNCTION: CARMA2_CHEAT 0x00506410
int C2_HOOK_FASTCALL SSDXDirectDrawSetup(int pWidth, int pHeight, int pBits, int* pPitch) {
    HRESULT result;
    int enum_counter = 0;
    int i;

    if (gWindowed) {
        return LocalWindowedDDSetup(pWidth, pHeight, pPitch);
    }
    dr_dprintf("SSDXDirectDrawSetup(): Calling SetDisplayMode( %dx%dx%d )...", pWidth, pHeight, pBits);
    result = IDirectDraw2_SetDisplayMode(gDirectDraw2, pWidth, pHeight, pBits, 0, !gEnumerate_DirectX_surfaces && pWidth == 320 ? DDSDM_STANDARDVGAMODE : 0);
    SetRect(&gSSDXWindowPos, 0, 0, pWidth, pHeight);
    if (result == DD_OK) {
        DDSURFACEDESC surfaceDesc;

        C2_HOOK_BUG_ON(sizeof(surfaceDesc) != 0x6c);
        memset(&surfaceDesc, 0, sizeof(surfaceDesc));
        surfaceDesc.dwSize = sizeof(surfaceDesc);
        surfaceDesc.dwFlags = DDSD_CAPS | (gEnumerate_DirectX_surfaces ? DDSD_BACKBUFFERCOUNT : 0);
        surfaceDesc.dwBackBufferCount = gEnumerate_DirectX_surfaces ? 1 : 0;
        surfaceDesc.ddsCaps.dwCaps = DDSCAPS_SYSTEMMEMORY | DDSCAPS_PRIMARYSURFACE | (gEnumerate_DirectX_surfaces ? DDSCAPS_FLIP | DDSCAPS_COMPLEX : 0);
        dr_dprintf("SSDXDirectDrawSetup(): Calling CreateSurface()...");
        result = IDirectDraw_CreateSurface(gDirectDraw, &surfaceDesc, &gPrimary_surface, NULL);
        if (result == DD_OK) {

            if (gEnumerate_DirectX_surfaces) {
                dr_dprintf("SSDXDirectDrawSetup(): Calling EnumAttachedSurfaces()...");
                result = IDirectDrawSurface_EnumAttachedSurfaces(gPrimary_surface, &enum_counter, LocalEnumAttachedSurfacesCallback);
                dr_dprintf("SSDXDirectDrawSetup(): enum_counter is %d", enum_counter);
            } else {

                C2_HOOK_BUG_ON(sizeof(surfaceDesc) != 0x6c);
                SetRect(&gSSDXRect, 0, 0, pWidth, pHeight);
                memset(&surfaceDesc, 0, sizeof(surfaceDesc));
                surfaceDesc.dwSize = sizeof(surfaceDesc);
                surfaceDesc.dwFlags = DDSD_CAPS | DDSD_WIDTH | DDSD_HEIGHT;
                surfaceDesc.ddsCaps.dwCaps = DDSCAPS_SYSTEMMEMORY | DDSCAPS_OFFSCREENPLAIN;
                surfaceDesc.dwWidth = pWidth;
                surfaceDesc.dwHeight = pHeight;

                dr_dprintf("LocalWindowedDDSetup(): Calling CreateSurface() for attached surface...");
                result = IDirectDraw_CreateSurface(gDirectDraw, &surfaceDesc, &gAttached_surface, NULL);
            }
            if (result == DD_OK) {
                PALETTEENTRY palette[256];

                for (i = 0; i < (int)REC2_ASIZE(palette); i++) {
                    palette[i].peFlags = 0;
                    palette[i].peBlue = 0;
                    palette[i].peGreen = 0;
                    palette[i].peRed = 0;
                }
                dr_dprintf("SSDXDirectDrawSetup(): Calling CreatePalette()...");
                result = IDirectDraw_CreatePalette(gDirectDraw, DDPCAPS_ALLOW256 | DDPCAPS_8BIT, palette, &gDirectDrawPalette, NULL);
                if (result == DD_OK) {
                    dr_dprintf("SSDXDirectDrawSetup(): Calling SetPalette()...");
                    result = IDirectDrawSurface_SetPalette(gPrimary_surface, gDirectDrawPalette);
                }
            }
        }
    }
    SSDXLockAttachedSurface();
    SSDXUnlockAttachedSurface();
    *pPitch = gSSDXPitch;
    if (result != DD_OK) {
        dr_dprintf("WARNING: Problems during SSDXDirectDrawSetup()");
        SSDXLogDirectDrawError(result);
    } else {
        dr_dprintf("SSDXDirectDrawSetup(): Directdraw initialised; surface pitch %d", gSSDXPitch);
    }
    return result;
}

// FUNCTION: CARMA2_HW 0x00500a30
// FUNCTION: CARMA2_SW 0x004fc390
// FUNCTION: CARMA2_CHEAT 0x005066e0
void* C2_HOOK_FASTCALL SSDXLockAttachedSurface(void) {
    HRESULT result;
    DDSURFACEDESC surfaceDesc;

    if (!gAttached_surface_locked) {
        if (gAttached_surface != NULL) {
            result = IDirectDrawSurface_IsLost(gPrimary_surface);
            if (result == DDERR_SURFACELOST) {
                dr_dprintf("SSDXLockAttachedSurface(): Primary surface is lost, restoring...");
                result = IDirectDrawSurface_Restore(gPrimary_surface);
            }
            if (result == DD_OK) {
                result = IDirectDrawSurface_IsLost(gAttached_surface);
                if (result == DDERR_SURFACELOST) {
                    dr_dprintf("SSDXLockAttachedSurface(): Attached surface is lost, restoring...");
                    result = IDirectDrawSurface_Restore(gAttached_surface);
                }
                if (result == DD_OK) {
                    memset(&surfaceDesc, 0, sizeof(surfaceDesc));
                    surfaceDesc.dwSize = sizeof(surfaceDesc);
                    result = IDirectDrawSurface_Lock(gAttached_surface, NULL, &surfaceDesc, DDLOCK_WAIT, NULL);
                    if (result == DD_OK) {
                        gAttached_surface_locked = 1;
                        gSSDXLockedSurfaceData = surfaceDesc.lpSurface;
                        gSSDXPitch = surfaceDesc.lPitch;
                        return surfaceDesc.lpSurface;
                    }
                }
            }
            SSDXLogDirectDrawError(result);
        }
    }
    if (gAttached_surface_locked) {
        dr_dprintf("WARNING: SSDXLockAttachedSurface() called but surface already locked");
    }
    if (gAttached_surface == NULL) {
        dr_dprintf("WARNING: SSDXLockAttachedSurface() called but no attached surface available");
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x00500b40
// FUNCTION: CARMA2_SW 0x004fc4a0
// FUNCTION: CARMA2_CHEAT 0x005067f0
void C2_HOOK_FASTCALL SSDXUnlockAttachedSurface(void) {

    if (gAttached_surface_locked) {
        HRESULT result = IDirectDrawSurface_Unlock(gAttached_surface, gSSDXLockedSurfaceData);
        if (result == DD_OK) {
            gAttached_surface_locked = 0;
        } else {
            dr_dprintf("SSDXUnlockAttachedSurface(): Problem while unlocking attached surface...");
            SSDXLogDirectDrawError(result);
        }
    }
}

// FUNCTION: CARMA2_HW 0x00500b90
// FUNCTION: CARMA2_SW 0x004fc4f0
// FUNCTION: CARMA2_CHEAT 0x00506840
int C2_HOOK_FASTCALL SSDXBlitOrFlip(void) {
    if (gWindowed) {
        return IDirectDrawSurface_Blt(gPrimary_surface, &gSSDXWindowPos, gAttached_surface, &gSSDXRect, DDBLT_WAIT, NULL);
    } else {
        return IDirectDrawSurface_Flip(gPrimary_surface, NULL, DDFLIP_WAIT);
    }
}

// FUNCTION: CARMA2_HW 0x00500bd0
// FUNCTION: CARMA2_SW 0x004fc530
// FUNCTION: CARMA2_CHEAT 0x00506880
int C2_HOOK_FASTCALL SSDXBlit(void) {
    if (gWindowed) {
        return IDirectDrawSurface_Blt(gPrimary_surface, &gSSDXWindowPos, gAttached_surface, &gSSDXRect, DDBLT_WAIT, NULL);
    } else {
        return IDirectDrawSurface_Blt(gPrimary_surface, &gSSDXWindowPos, gAttached_surface, &gSSDXRect, DDBLT_WAIT, NULL);
    }
}

// FUNCTION: CARMA2_HW 0x00500c00
// FUNCTION: CARMA2_SW 0x004fc560
// FUNCTION: CARMA2_CHEAT 0x005068b0
void C2_HOOK_FASTCALL SSDXSetPaletteEntries(PALETTEENTRY* pPalette, int pStart, int pCount) {

    if (gWindowed && gDirectDrawPalette != NULL) {
        int i;

        for (i = MAX(10, pStart); i < MIN(0xf6, pStart + pCount - 1); i++) {

            gSSDX_system_palette[i].peRed = pPalette[i].peRed;
            gSSDX_system_palette[i].peGreen = pPalette[i].peGreen;
            gSSDX_system_palette[i].peBlue = pPalette[i].peBlue;
        }
        IDirectDrawPalette_SetEntries(gDirectDrawPalette, 0, pStart, pCount, gSSDX_system_palette);
    } else {
        IDirectDrawPalette_SetEntries(gDirectDrawPalette, 0, pStart, pCount, pPalette);
    }
}

// FUNCTION: CARMA2_HW 0x00500ca0
// FUNCTION: CARMA2_SW 0x004fc600
// FUNCTION: CARMA2_CHEAT 0x00506950
void C2_HOOK_FASTCALL SSDXSetPrimaryPalette(void) {
    HRESULT result;

    if (!gWindowed) {
        return;
    }
    if (gDirectDrawPalette == NULL) {
        return;
    }
    if (gPrimary_surface == NULL) {
        return;
    }
    result = IDirectDrawSurface_SetPalette(gPrimary_surface, gDirectDrawPalette);
    if (result == DDERR_SURFACELOST) {
        IDirectDrawSurface_Restore(gPrimary_surface);
        IDirectDrawSurface_SetPalette(gPrimary_surface, gDirectDrawPalette);
    }
}

// FUNCTION: CARMA2_HW 0x00500cf0
// FUNCTION: CARMA2_SW 0x004fc650
// FUNCTION: CARMA2_CHEAT 0x005069a0
void C2_HOOK_FASTCALL SSDXWindowPosOrSizeChanged(HWND pHwnd) {

    if (gWindowed) {
        GetClientRect(pHwnd, &gSSDXWindowPos);
        ClientToScreen(pHwnd, (POINT*)&gSSDXWindowPos.left);
        ClientToScreen(pHwnd, (POINT*)&gSSDXWindowPos.right);
        dr_dprintf("SSDXWindowPosOrSizeChanged(): New window rect: (%d,%d)(%d,%d)",
            gSSDXWindowPos.left, gSSDXWindowPos.top, gSSDXWindowPos.right, gSSDXWindowPos.bottom);
    }
}

#ifdef REC2_SW
#endif
