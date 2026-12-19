/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef GUARD_27_POWERUP_H
#define GUARD_27_POWERUP_H

#include "c2_hooks.h"
#include "rec2_types.h"

extern br_model* gModel_powerup_armor;
extern br_model* gModel_powerup_power;
extern br_model* gModel_powerup_offence;
extern int gInventory[20];
extern int gINT_006a0a6c;
extern int gINT_006a0a5c;
extern int gInventory_selected;

extern tRepulse_link gRepulse_links[6];
extern tHeadup_icon gPickedup_powerups[20];
extern br_pixelmap* gFizzle_in[3];
extern tSlot_info gCost_APO;
extern tSlot_info gTrade_in_value_APO;
extern tSlot_info gSubstitution_value_APO;
extern tSlot_info gPotential_substitution_value_APO;
extern int gNet_powerup_time_replacement;
extern int gPickup_respawn_min_time_ms;
extern int gPickup_respawn_max_extra_time_ms;
extern int gBlind_pedestrians;
extern int gCount_killed_peds;
extern int gPed_dismemberfest;
extern int gPanicking_peds;
extern float gPed_gravity_multiplier;
extern int gCount_mutant_tail_parts;
extern tPhysics_joint* gMutant_tail_first_joint;
extern int gMutant_tail_state;
extern tU32 gMutant_tail_cut_off_time;
extern tPhysics_object* gMutant_tail_object;
extern tRespawn_powerup gRespawn_powerups[100];
extern tU8* gRace_powerup_respawn_bools;
extern float gMass_mutant_tail_link;
extern float gMass_mutant_tail_ball;
extern float gMass_mine;
extern int gInstant_handbrake;
extern int gInventory_cycling;
extern int gNumber_of_icons;
extern tU32 gInventory_timeout;
extern tU32* gReal_render_palette;
extern int gCollision_info_uid_counter;
extern tShit_mine gShit_mines[20];

extern char* C2_HOOK_FASTCALL GetPowerupMessage(int pPowerup_index);

extern tU32 C2_HOOK_FASTCALL GetNextGoodyTime(tU32 pTime);

extern void C2_HOOK_FASTCALL DoPowerupTextHeadup(tPowerup* pPowerup, int pGot_it);

extern void C2_HOOK_FASTCALL QueueIconGoing(tPowerup* pPowerup, tHeadup_icon* pHeadup_icons, int* pCount_icons, int pMax_count_icons);

extern void C2_HOOK_FASTCALL QueueIconComing(tPowerup* pPowerup, tHeadup_icon* pHeadup_icons, int* pCount_icons);

extern void C2_HOOK_FASTCALL LosePowerupX(tPowerup* pPowerup, int pTell_net_players);

extern void C2_HOOK_FASTCALL LosePowerup(tPowerup* pPowerup);

// LoseKeyboardPowerupN

extern void C2_HOOK_FASTCALL KeyboardPowerupFinished(tPowerup* pPowerup, int pSelect_new);

extern void C2_HOOK_FASTCALL LoseAllSimilarPowerups(tPowerup* pPowerup);

extern int C2_HOOK_FASTCALL ExcludedPowerup(int pIndex, tRace_list_spec* pRace_spec);

extern int C2_HOOK_FASTCALL GotPowerupX(tCar_spec* pCar, int pIndex, int pArg3, int pMessage, tU32 pTime);

extern int C2_HOOK_FASTCALL GotPowerupXX(tCar_spec* pCar, int pIndex, int pMessage);

extern void C2_HOOK_FASTCALL GotPowerupEarwig(tCar_spec* pCar, int pIndex, int pMessage, int pSelect_inventory);

extern void C2_HOOK_FASTCALL AutoGoody(tU32 pTime);

extern void C2_HOOK_FASTCALL GotPowerup(tCar_spec* pCar, tU32 pIndex);

extern br_pixelmap* C2_HOOK_FASTCALL DRMapFindMeAPixie(const char* pName);

extern void C2_HOOK_FASTCALL LoadPowerups(void);

extern void C2_HOOK_FASTCALL InitRepulseEffects(void);

extern tPhysics_object* C2_HOOK_FASTCALL MungeBoxObject(br_model* pModel, float pMass);

extern tPhysics_object* C2_HOOK_FASTCALL MungeShereObject(br_model* pModel, float pWeight);

extern void C2_HOOK_FASTCALL InitTail(void);

extern void C2_HOOK_FASTCALL ThisObjectHitAMineSoSpamItUpUsingThisPowerupsSettings(tPhysics_object* pObject, int pPowerup_index);

extern void C2_HOOK_FASTCALL InitMineShit(void);

extern void C2_HOOK_FASTCALL InitPowerups(void);

extern void C2_HOOK_FASTCALL RemoveRepulseEffect(int pIndex);

extern void C2_HOOK_FASTCALL ResetRepulseEffects(void);

extern void C2_HOOK_FASTCALL EmptyInventory(void);

extern void C2_HOOK_FASTCALL ResetPowerups(void);

extern void C2_HOOK_FASTCALL CloseDownPowerUps(void);

extern void C2_HOOK_FASTCALL NewRepulseRay(tU32 pTime, tCar_spec* pCar, tCar_spec* pVictim_car, br_vector3* pPos_origin, br_vector3* pPos_victim, float pRadius1, float pRadius2);

extern void C2_HOOK_FASTCALL RemoveRepulsiveReferences(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL MungeRepulseRays(tU32 pTime);

extern void C2_HOOK_FASTCALL AdjustRepulseRay(int pIndex, br_vector3* pOrigin, br_vector3* pVictim, tU32 pTime);

extern void C2_HOOK_FASTCALL ResetRepulseRay(void);

extern int C2_HOOK_FASTCALL DrawSinglePowerupIcon(int pDraw, int pTime, tPowerup* pPowerup, tHeadup_icon* pIcon, int pX, int pY, int pUpdate_x);

extern void C2_HOOK_FASTCALL DrawPowerupIcons2(tU32 pTime, tHeadup_icon* pHeadup_icons, int* pCount_icons, int pMax_count_icons, int pX, int pY);

extern void C2_HOOK_FASTCALL DrawKeyPowerups(tU32 pTime);

extern void C2_HOOK_FASTCALL ToggleInventory(void);

extern void C2_HOOK_FASTCALL RightInventory(void);

extern void C2_HOOK_FASTCALL LeftInventory(void);

extern void C2_HOOK_FASTCALL DrawPowerups(tU32 pTime);

extern void C2_HOOK_FASTCALL MungeKeyboardPowerup(void);

extern void C2_HOOK_FASTCALL DoPowerupPeriodics(tU32 pFrame_period);

extern void C2_HOOK_FASTCALL CheckRespawnQueue(tU32 pTime);

extern void C2_HOOK_FASTCALL MungePowerupStuff(tU32 pFrame_period);

// GotPowerupN

extern void C2_HOOK_FASTCALL GotPowerup0(void);

extern void C2_HOOK_FASTCALL GotPowerup1(void);

extern void C2_HOOK_FASTCALL GotPowerup2(void);

extern void C2_HOOK_FASTCALL GotPowerup3(void);

extern void C2_HOOK_FASTCALL GotPowerup4(void);

extern void C2_HOOK_FASTCALL GotPowerup5(void);

extern void C2_HOOK_FASTCALL GotPowerup6(void);

extern void C2_HOOK_FASTCALL GotPowerup7(void);

extern void C2_HOOK_FASTCALL GotPowerup8(void);

extern void C2_HOOK_FASTCALL GotPowerup9(void);

extern int C2_HOOK_FASTCALL GotCredits(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL GainAPO2(tCar_spec* pCar, int pIndex, int pAmount);

// GainAPOPot2

extern int C2_HOOK_FASTCALL GainAPO(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL GotTimeOrPower(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL GainAPOPotential(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetPedSpeed(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetPedSize(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetPedHeadSize(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetPedExplode(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetPedBrittle(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetInvulnerability(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetInvulnerability(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetFreeRepairs(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetFreeRepairs(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetStupidPedestrians(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetStupidPedestrians(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL FreezeTimer(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL UnfreezeTimer(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL DoInstantRepair(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetPedSpeed(tPowerup* powerup, tCar_spec* car);

extern void C2_HOOK_FASTCALL ResetPedSize(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetPedHeadSize(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetPedExplode(tPowerup* powerup, tCar_spec* car);

extern void C2_HOOK_FASTCALL ResetPedBrittle(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetEngineFactor(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetUnderwater(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL TrashBodywork(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL TakeDrugs(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL PaletteFuckedUpByDrugs(br_pixelmap* pPalette, int pOffset);

extern void C2_HOOK_FASTCALL TheEffectsOfDrugs(tPowerup* pPowerup, tU32 pPeriod);

extern int C2_HOOK_FASTCALL SetOpponentsSpeed(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetCopsSpeed(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetGravity(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetPinball(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetWallclimb(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetBouncey(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetSuspension(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetTyreGrip(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetImmortalPeds(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetImmortalPeds(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetSuicidalPeds(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetSuicidalPeds(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetDamageMultiplier(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL FillInMine(tNet_message_chunk* pChunk, tShit_mine* pMine, int pArg3);

extern void C2_HOOK_FASTCALL SendMines(tU32 pNext_frame_time);

extern void C2_HOOK_FASTCALL MinePreCollisionStuff(void);

extern void C2_HOOK_FASTCALL ActivateMine(tShit_mine* pMine, tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL PositionMine(tShit_mine* pMine, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL MineSound(tShit_mine* pMine);

// ReceivedMine

extern int C2_HOOK_FASTCALL ShitMine(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL MineExplode(tShit_mine* pMine);

extern void C2_HOOK_FASTCALL TiggerMineToExplode(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL HitAShatOutMine(tPhysics_object* pObject1, tPhysics_object* pObject2, br_scalar pImpulse);

extern void C2_HOOK_FASTCALL ClearMineReferencesToCar(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL MungeShatMines(tU32 pTime);

extern void C2_HOOK_FASTCALL ARDoShitMine(br_actor* pActor, br_matrix34* pMatrix);

extern void C2_HOOK_FASTCALL ARUndoShitMine(br_actor* pActor, br_matrix34* pMatrix);

extern int C2_HOOK_FASTCALL PissOutOil(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL KangerooJump(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL AnnihilatePeds(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL NapalmPeds(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL RepulseOpponents2(tPowerup* pPowerup, tCar_spec* pCar, int pSend_message);

extern int C2_HOOK_FASTCALL RepulseOpponents(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL RepulsePedestrians(tPowerup* pPowerup, tCar_spec* pCar);

// ReceivedRepulse

extern void C2_HOOK_FASTCALL ResetEngineFactor(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetUnderwater(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL PukeDrugsBackUp(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetOpponentsSpeed(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetCopsSpeed(tPowerup* powerup, tCar_spec* car);

extern void C2_HOOK_FASTCALL ResetGravity(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetPinball(tPowerup* powerup, tCar_spec* car);

extern void C2_HOOK_FASTCALL ResetWallclimb(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetBouncey(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetSuspension(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetDamageMultiplier(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetTyreGrip(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL PickAtRandom(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL GotVouchers(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL MungeVouchers(tPowerup* pPowerup, tU32 pPeriod);

extern int C2_HOOK_FASTCALL SetInstantHandbrake(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetInstantHandbrake(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetDancingPeds(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetPanickingPeds(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetLowGravityPeds(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetPissedPeds(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetGhostPeds(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetDancingPeds(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetPanickingPeds(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetLowGravityPeds(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetPissedPeds(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetGhostPeds(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL DoBouncey(tPowerup* pPowerup, tU32 pPeriod);

extern int C2_HOOK_FASTCALL HitMine(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetMassMultiplier(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetMassMultiplier(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL ShowPedestrians(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL HidePedestrians(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetElectroBastard(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetElectroBastard(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetMutantCorpses(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetMutantCorpses(tPowerup* pPowerup, tCar_spec* pCar);

// ReceivedPowerup

extern void C2_HOOK_FASTCALL SendCurrentPowerups(void);

extern void C2_HOOK_FASTCALL LoseAllLocalPowerups(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL LoseDodgyPowerups(tCar_spec* pCar);

extern int C2_HOOK_FASTCALL GetPowerupCount(void);

extern void C2_HOOK_FASTCALL GetPowerupPosition(int pIndex, br_vector3* pPosition);

extern void C2_HOOK_FASTCALL ARPowerupGot(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ARPowerupLose(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL SetPissed(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL ResetPissed(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL PissedEffect(tPowerup* pPowerup, tU32 pPeriod);

extern void C2_HOOK_CDECL RenderSpinningPowerup(br_actor* pActor, br_model* pModel, br_material* pMaterial, void* pOrder_table, br_uint_8 pStyle, int pOn_screen);

extern void C2_HOOK_CDECL RenderChangingPowerup(br_actor* pActor, br_model* pModel, br_material* pMaterial, void* pOrder_table, br_uint_8 pStyle, int pOn_screen);

extern void C2_HOOK_FASTCALL SetSpinningPowerup(br_actor* pActor, int pOpacity);

extern br_model* C2_HOOK_FASTCALL DuplicateModel(br_model* pModel, const char* pName);

extern void C2_HOOK_FASTCALL SetChangingPowerup(br_actor* pActor);

extern int C2_HOOK_FASTCALL PedValium(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL PowerupCancel(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL GrowATail(tPowerup* pPowerup, tCar_spec* pCar);

extern int C2_HOOK_FASTCALL CutOffTail(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL RemoveTail(void);

extern void C2_HOOK_FASTCALL DoInitialTail(void);

extern void C2_HOOK_FASTCALL UndoInitialTail(void);

extern void C2_HOOK_FASTCALL MayQueuePowerupRespawn(int pPowerup_index, br_actor* pActor);

extern void C2_HOOK_FASTCALL ARDoPowerupRespawn(br_actor* pActor, int pPowerup_id);

extern void C2_HOOK_FASTCALL ARUndoPowerupRespawn(br_actor* pActor, int pPowerup_id);

extern void C2_HOOK_FASTCALL PrintPowerupIconIn3D(int pX, int pY, tHeadup_icon* pIcon, tPowerup* pPowerup, int pScale, tU32 pTime);

extern br_actor* C2_HOOK_FASTCALL CreateBillBoard(br_pixelmap* pTexture);

extern void C2_HOOK_FASTCALL SetDefaultPowerupFilename(void);

extern void C2_HOOK_FASTCALL ConfigureBloodPedPowerupTxtPath(void);

extern void C2_HOOK_FASTCALL ConfigureZombiePedPowerupTxtPath(void);

extern void C2_HOOK_FASTCALL ConfigureAlienPedPowerupTxtPath(void);

extern int C2_HOOK_FASTCALL TurnOnCloaking(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL RemoveFromCloakingList(tCar_spec* pCar);

extern int C2_HOOK_FASTCALL IsCarCloaked(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL TurnOffCloaking(tPowerup* pPowerup, tCar_spec* pCar);

extern void C2_HOOK_FASTCALL PeriodicCloaking(void);

extern void C2_HOOK_FASTCALL FUN_004e0e20(void);

#endif // GUARD_27_POWERUP_H
