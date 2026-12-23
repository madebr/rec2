/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef GUARD_02_INIT_H
#define GUARD_02_INIT_H

#include "c2_hooks.h"
#include "rec2_types.h"

#include "brender/brender.h"

extern int gBr_initialized;
extern float gCamera_angle;
extern int gDemo;
extern int gInitial_rank;
extern int gStarting_money[3];
extern int gNet_starting_money[8];
extern int gCredits_per_rank[3];
extern tSlot_info gInitial_APO[3];
extern tSlot_info gInitial_APO_potential[3];
extern tSlot_info gMax_APO[3];
extern br_pixelmap* gLit_op_stat_bloc;
extern undefined4 gDAT_0074c6d0;
extern float gForce_feedback_upper_limit;
extern float gForce_feedback_lower_limit;


extern void C2_HOOK_FASTCALL Modify2DCopyPixelmaps(void);

extern void C2_HOOK_FASTCALL SetupFFBValues(void);

extern void C2_HOOK_FASTCALL AllocateActors(void);

extern void C2_HOOK_FASTCALL AllocateCamera(void);

extern void C2_HOOK_FASTCALL ReinitialiseForwardCamera(void);

extern void C2_HOOK_FASTCALL AllocateRearviewPixelmap(void);

extern void C2_HOOK_FASTCALL ReinitialiseRearviewCamera(void);

extern void C2_HOOK_FASTCALL ReinitialiseRenderStuff(void);

extern void C2_HOOK_FASTCALL InstallFindFailedHooks(void);

extern void C2_HOOK_FASTCALL AllocateStandardLamp(void);

// extern void C2_HOOK_FASTCALL InitializeBRenderEnvironment(void);

// InitBRFonts

extern void C2_HOOK_FASTCALL Init2DStuffForPolyFonts(void);

#ifdef REC2_HW
extern void C2_HOOK_FASTCALL InitLineStuff(void);

extern void C2_HOOK_FASTCALL Init2DStuff(void);
#endif

extern void C2_HOOK_FASTCALL CheckTimedDemo(void);

// extern void C2_HOOK_FASTCALL InitialiseApplication(int pArgc, const char **pArgv);

extern void C2_HOOK_FASTCALL DoDevelopmentThings(void);

extern void C2_HOOK_FASTCALL InitialiseDeathRace(int pArgc, const char** pArgv);

extern void C2_HOOK_FASTCALL InitGameAccordingToSkillLevel(void);

extern void C2_HOOK_FASTCALL InitGame(int pStart_race);

extern void C2_HOOK_FASTCALL LoadInTrack(void);

extern void C2_HOOK_FASTCALL InitRace(void);

extern int C2_HOOK_FASTCALL GetScreenSize(void);

extern void C2_HOOK_FASTCALL SetScreenSize(int pNew_size);

#endif // GUARD_02_INIT_H
