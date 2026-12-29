/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef GUARD_18_GRAPHICS2_H
#define GUARD_18_GRAPHICS2_H

#include "c2_hooks.h"
#include "brender/brender.h"
#include "rec2_types.h"

extern int gPHIL_doing_physics;

extern int gFancy_line_center_palette_indexes[5];
extern int gFancy_line_side_palette_indexes[5];

extern int gCursor_tinted_top;
extern int gCursor_tinted_left;
extern int gCursor_tinted_bottom;
extern int gCursor_tinted_right;
extern int gCursor_tinted_center;
extern int gCursor_line_width;
extern int gFaded_palette;

extern tTransient_bm gTransient_bitmaps[50];
extern int gMouse_started;
extern tU32 gLast_palette_change;
extern int gPalette_index;

extern int gNoTransients;
extern br_pixelmap* gRender_palette;
extern int gDim_amount;
#ifdef REC2_HW
extern int gPalette_changed;
#endif
extern br_pixelmap* gCurrent_palette;
extern char* gCurrent_palette_pixels;
extern br_pixelmap* gCurrent_splash;

extern void C2_HOOK_FASTCALL DRPixelmapShadedHRectFill(br_pixelmap* pMap, int pX, int pY, int pWidth, int pHeight, br_uint_32 pColour);

extern void C2_HOOK_FASTCALL DRPixelmapShadedVRectFill(br_pixelmap* pMap, int pX, int pY, int pWidth, int pHeight, br_colour pColour);

extern br_pixelmap* gBlend75_table;
extern br_pixelmap* gBlend_palettes[4];
extern int gCurrent_cursor_index;
extern tMouse_coord gMouse_last_pos;
extern int gNext_transient;
extern int gCursor_transient_index;

extern void C2_HOOK_FASTCALL DRSetPaletteEntries(br_pixelmap* pThe_palette, int pFirst_colour, int pCount);

extern void C2_HOOK_FASTCALL DRSetPalette3(br_pixelmap* pThe_palette, int pSet_current_palette);

extern void C2_HOOK_FASTCALL DRSetPalette2(br_pixelmap* pThe_palette, int pSet_current_palette);

extern void C2_HOOK_FASTCALL DRSetPalette(br_pixelmap* pThe_palette);

extern void C2_HOOK_FASTCALL InitializePalettes(void);

extern void C2_HOOK_FASTCALL SwitchToPalette(char* pPal_name);

extern void C2_HOOK_FASTCALL InitPaletteAnimate(void);

extern void C2_HOOK_FASTCALL RevertPalette(void);

extern void C2_HOOK_FASTCALL MungePalette(void);

extern void C2_HOOK_FASTCALL ResetPalette(void);

extern void C2_HOOK_FASTCALL Darken(tU8 *pPtr, tU32 pDarken_amount);

extern void C2_HOOK_FASTCALL SetFadedPalette(tU32 pDegree);

extern void C2_HOOK_FASTCALL FadePaletteDown(void);

extern void C2_HOOK_FASTCALL FadePaletteUp(void);

extern void C2_HOOK_FASTCALL EnsurePaletteUp(void);

extern void C2_HOOK_FASTCALL EnsureRenderPalette(void);

extern void C2_HOOK_FASTCALL InitTransientBitmaps(void);

#ifdef REC2_SW
extern int AllocateTransientBitmap(int pWidth, int pHeight, int pUser_data);
#endif

extern void C2_HOOK_FASTCALL DeallocateTransientBitmap(int pIndex);

extern void C2_HOOK_FASTCALL DeallocateAllTransientBitmaps(void);

extern void C2_HOOK_FASTCALL RemoveTransientBitmaps(int pGraphically_remove_them);

extern void C2_HOOK_FASTCALL SaveTransient(int pX_coord, int pY_coord);

extern int C2_HOOK_FASTCALL DoMouseCursor(void);

extern int C2_HOOK_FASTCALL AllocateCursorTransient(void);

extern void C2_HOOK_FASTCALL InitMouseTargetLines(void);

extern void C2_HOOK_FASTCALL StartMouseCursor(void);

extern void C2_HOOK_FASTCALL EndMouseCursor(void);

#endif // GUARD_18_GRAPHICS2_H
