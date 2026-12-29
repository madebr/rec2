/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef GUARD_53_CONTROLS_H
#define GUARD_53_CONTROLS_H

#include "c2_hooks.h"
#include "rec2_types.h"

extern int gAllow_car_flying;
extern int gINT_0067c470;
extern int gEntering_message;
extern int gAuto_repair;
extern int gInvulnerability;
extern tU32 gToo_poor_for_recovery_timeout;
extern tCamera_key_flags gCamera_key_flags;
extern int gCheckpoint_finder_enabled;
extern float gMap_render_x;
extern float gMap_render_y;
extern float gMap_render_width;
extern float gMap_render_height;
extern int gMap_trans;
extern int gHeadup_map_x;
extern int gHeadup_map_y;
extern int gHeadup_map_w;
extern int gHeadup_map_h;
extern int gRecovery_voucher_count;
extern int gToo_late;
extern int gRecover_timer;
extern int gHad_auto_recover;
extern int gRepair_last_time;
extern tU32 gLast_repair_time;
extern int gAuto_repair;
extern int gCancel_recover;
extern tRace_over_reason gRace_over_reason;
extern tU32 gPalette_fade_time;
extern tEdit_func* gEdit_funcs[eEdit_mode_count][18][8];
extern tToggle_element gToggle_array[];
extern const char* gEdit_mode_names[12];

extern void C2_HOOK_FASTCALL CompleteRace(void);

extern void C2_HOOK_FASTCALL AbortRace(void);

extern void C2_HOOK_FASTCALL F4Key(void);

extern void C2_HOOK_FASTCALL SetFlag(tU32 pFlag);

extern void C2_HOOK_FASTCALL FinishRace(tU32 pFlag);

extern void C2_HOOK_FASTCALL EnsureSpecialVolumesHidden(void);

extern void C2_HOOK_FASTCALL ShowSpecialVolumesIfRequ(void);

extern void C2_HOOK_FASTCALL DoEditModeKey(int pIndex);

extern void C2_HOOK_FASTCALL F5Key(void);

extern void C2_HOOK_FASTCALL F6Key(void);

extern void C2_HOOK_FASTCALL F7Key(void);

extern void C2_HOOK_FASTCALL F8Key(void);

extern void C2_HOOK_FASTCALL F10Key(void);

extern void C2_HOOK_FASTCALL F11Key(void);

extern void C2_HOOK_FASTCALL F12Key(void);

extern void C2_HOOK_FASTCALL NumberKey0(void);

extern void C2_HOOK_FASTCALL NumberKey1(void);

extern void C2_HOOK_FASTCALL NumberKey2(void);

extern void C2_HOOK_FASTCALL NumberKey3(void);

extern void C2_HOOK_FASTCALL NumberKey4(void);

extern void C2_HOOK_FASTCALL NumberKey5(void);

extern void C2_HOOK_FASTCALL NumberKey6(void);

extern void C2_HOOK_FASTCALL NumberKey7(void);

extern void C2_HOOK_FASTCALL NumberKey8(void);

extern void C2_HOOK_FASTCALL NumberKey9(void);

extern void C2_HOOK_FASTCALL LookLeft(void);

extern void C2_HOOK_FASTCALL LookForward(void);

extern void C2_HOOK_FASTCALL LookRight(void);

extern void C2_HOOK_FASTCALL DamageTest(void);

extern void C2_HOOK_FASTCALL TDamageEngine(void);

extern void C2_HOOK_FASTCALL TDamageDriver(void);

extern void C2_HOOK_FASTCALL TDamageTrans(void);

extern void C2_HOOK_FASTCALL TDamageSteering(void);

extern void C2_HOOK_FASTCALL TDamageLFWheel(void);

extern void C2_HOOK_FASTCALL TDamageLFBrake(void);

extern void C2_HOOK_FASTCALL TDamageLRBrake(void);

extern void C2_HOOK_FASTCALL TDamageLRWheel(void);

extern void C2_HOOK_FASTCALL TDamageRFWheel(void);

extern void C2_HOOK_FASTCALL TDamageRFBrake(void);

extern void C2_HOOK_FASTCALL TDamageRRBrake(void);

extern void C2_HOOK_FASTCALL TDamageRRWheel(void);

extern void C2_HOOK_FASTCALL FUN_004420d0(void);

extern void C2_HOOK_FASTCALL ToggleMiniMap(void);

extern void C2_HOOK_FASTCALL CheckToggles(int pRacing);

extern int C2_HOOK_FASTCALL CarWorldOffFallenCheckThingy(tCar_spec* pCar, int pCheck_around);

extern int C2_HOOK_FASTCALL HasCarFallenOffWorld(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL CheckForBeingOutOfThisWorld(void);

extern void C2_HOOK_FASTCALL CheckHornLocal(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL CheckHorn3D(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL CheckHorns(void);

extern void C2_HOOK_FASTCALL SetQuickRecovery(void);

extern void C2_HOOK_FASTCALL SetRecovery(void);

extern void C2_HOOK_FASTCALL RecoverCar(void);

extern void C2_HOOK_FASTCALL CheckMapRenderMove(void);

// ExplodeCar

extern void C2_HOOK_FASTCALL CheckRecoveryOfCars(tU32 pEndFrameTime);

extern int C2_HOOK_FASTCALL TradeInAPO(int pCost);

extern void C2_HOOK_FASTCALL CheckOtherRacingKeys(void);

extern int C2_HOOK_FASTCALL CheckRecoverCost(void);

extern void C2_HOOK_FASTCALL SortOutRecover(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL SetFlipUpCar(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL AlignChildren(tPhysics_object* pCollision_info);

extern void C2_HOOK_FASTCALL FlipUpCar(tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL GetPowerup(tU32 pNum);

extern void C2_HOOK_FASTCALL CheckSystemKeys(int pRacing);

extern void C2_HOOK_FASTCALL CheckForCheatingGits(void);

extern void C2_HOOK_FASTCALL CheckKevKeys(void);

extern void C2_HOOK_FASTCALL BrakeInstantly(void);

extern void C2_HOOK_FASTCALL PollCarControls(tU32 pTime_difference);

extern void C2_HOOK_FASTCALL PollCameraControls(tU32 pCamera_period);

extern void C2_HOOK_FASTCALL SetFlag2(tU32 pFlag);

extern void C2_HOOK_FASTCALL ToggleFlying(void);

extern void C2_HOOK_FASTCALL CycleInvulnerability(void);

extern void C2_HOOK_FASTCALL ToggleTimerFreeze(void);

extern void C2_HOOK_FASTCALL EarnDosh(void);

extern void C2_HOOK_FASTCALL LoseDosh(void);

extern void C2_HOOK_FASTCALL ToggleHeadupMap(void);

extern void C2_HOOK_FASTCALL HackyMapFixForMac3dfx(void);

extern void C2_HOOK_FASTCALL ToggleMap(void);

extern void C2_HOOK_FASTCALL ToggleArrow(void);

extern int C2_HOOK_FASTCALL GetRecoverVoucherCount(void);

extern void C2_HOOK_FASTCALL AddVouchers(int pCount);

extern void C2_HOOK_FASTCALL ResetRecoveryVouchers(void);

extern void C2_HOOK_FASTCALL CycleYonFactor(void);

extern void C2_HOOK_FASTCALL CycleSoundDetailLevel(void);

extern void C2_HOOK_FASTCALL CycleCarSimplificationLevel(void);

extern void C2_HOOK_FASTCALL ToggleAccessoryRendering(void);

extern void C2_HOOK_FASTCALL UserSendMessage(void);

extern void C2_HOOK_FASTCALL SteelBollock(void);

extern void C2_HOOK_FASTCALL EnterUserMessage(void);

extern void C2_HOOK_FASTCALL DisplayUserMessage(void);

extern void C2_HOOK_FASTCALL InitAbuseomatic(void);

extern void C2_HOOK_FASTCALL DisposeAbuseomatic(void);

#ifdef REC2_CHEAT
extern void C2_HOOK_FASTCALL CheatGotPowerup39(void);

extern void C2_HOOK_FASTCALL CheatGotPowerup35(void);

extern void C2_HOOK_FASTCALL CheatGotPowerup20(void);

extern void C2_HOOK_FASTCALL CheatGotPowerup45(void);

extern void C2_HOOK_FASTCALL ViewOpponent0(void);

extern void C2_HOOK_FASTCALL ViewOpponent1(void);

extern void C2_HOOK_FASTCALL ViewOpponent2(void);

extern void C2_HOOK_FASTCALL ViewOpponent3(void);

extern void C2_HOOK_FASTCALL ViewOpponent4(void);

extern void C2_HOOK_FASTCALL ViewOpponent5(void);

extern intptr_t C2_HOOK_CDECL FlapEverythingCB(br_actor* pActor, void* pContext);

extern void C2_HOOK_FASTCALL FlapEverything(void);

extern intptr_t C2_HOOK_CDECL DetachEverythingCB(br_actor* pActor, void* pContext);

extern void C2_HOOK_FASTCALL DetachEverything(void);
#endif

extern void C2_HOOK_FASTCALL ChangeCameraTypeInGame(void);

// SteelBollock

extern void C2_HOOK_FASTCALL RichardsSphere(tU32 pFlag);

extern void C2_HOOK_FASTCALL ToggleHeadupLevel(void);

#endif // GUARD_53_CONTROLS_H
