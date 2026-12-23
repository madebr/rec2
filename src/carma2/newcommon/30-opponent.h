/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef GUARD_30_OPPONENT_H
#define GUARD_30_OPPONENT_H

#include "rec2_types.h"

extern const char* gCop_name;
extern const char* gDrone_name;

extern int gBIG_APC_index;
extern int gChallenger_index__opponent;
extern float gOpponent_nastyness_frigger;
extern int gMinTimeOpponentRepair;
extern int gMaxTimeOpponentRepair;
extern tU32 gNext_grudge_reduction;
extern int gGrudge_reduction_per_period;
extern br_scalar gMinimum_yness_before_knackerisation;
extern tU32 gAcme_frame_count;
extern int gActive_car_list_rebuild_required;
extern br_material* gMat_dk_yel;
extern br_material* gMat_md_yel;
extern br_material* gMat_lt_yel;
extern br_material* gMat_dk_red;
extern br_material* gMat_md_red;
extern br_material* gMat_lt_red;
extern br_material* gMat_dk_grn;
extern br_material* gMat_md_grn;
extern br_material* gMat_lt_grn;
extern br_material* gMat_dk_blu;
extern br_material* gMat_lt_blu;
extern br_material* gMat_dk_turq;
extern br_material* gMat_lt_turq;
extern br_material* gMat_dk_gry;
extern int gNumber_of_cops_before_faffage;
extern int gNum_of_opponents_completing_race;
extern int gNum_of_opponents_getting_near;
extern int gNum_of_opponents_pursuing;
extern tU8* gBit_per_node;
extern float gIn_view_distance;
extern int gRoute_search_calls;
extern int gRoute_search_last_target_count;
extern int gRoute_search_target_count;
extern float gShortest_route_length;
extern int gStart_jumped;
extern int gAcknowledged_start;
extern tCar_spec* gActive_car_list[139];
extern int gNum_active_cars;
extern int gNum_of_opponents_pursuing;
extern int gNum_of_opponents_getting_near;
extern int gNum_of_opponents_completing_race;
extern int gRoute_search_attempts;
extern int gRoute_search_max_calls;
extern int gRoute_search_total_calls;
extern float gDefinite_no_cop_pursuit_speed;
extern int gFirst_frame;
extern float gCop_pursuit_speed_percentage_multiplier;
extern float gHead_on_cos_value;
#ifdef REC2_CHEAT
extern int gProcessing_opponents;
extern tU32 gNext_elastication;
extern tU32 gNext_write_during_elastication;
extern char gOppo_path_filename[256];
#endif

extern void C2_HOOK_CDECL DoNotDprintf(const char* pMessage, ...);

extern void C2_HOOK_FASTCALL ProcessCurrentObjective(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand);

extern tS16 C2_HOOK_FASTCALL ReallocExtraPathNodes(int pHow_many_then);

extern tS16 C2_HOOK_FASTCALL ReallocExtraPathSections(int pHow_many_then);

extern int C2_HOOK_FASTCALL PointVisibleFromHere(const br_vector3* pFrom, const br_vector3* pTo);

extern void C2_HOOK_FASTCALL WeightedFindNearestNodeAndSection(tCar_spec* pCar, const br_vector3* pActor_coords, int* pNearest_node_section_no, int* pNearest_node, br_scalar* pT, br_scalar pWeight);

extern tS16 C2_HOOK_FASTCALL FindNearestGeneralSection(tCar_spec* pCar, const br_vector3* pActor_coords, br_vector3* pPath_direction, br_vector3* pIntersect, br_scalar* pDistance);

extern tS16 C2_HOOK_FASTCALL FindNearestPathSection(const br_vector3* pActor_coords, br_vector3* pPath_direction, br_vector3* pIntersect, br_scalar* pDistance);

extern void C2_HOOK_FASTCALL DeadStopCar(tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL TurnOpponentPhysicsOn(tOpponent_spec* pOpponent_spec);

extern void C2_HOOK_FASTCALL TurnOpponentPhysicsOff(tOpponent_spec* pOpponent_spec);

extern void C2_HOOK_FASTCALL ApplyOppoRenderage2(tOpponent_spec* pOpponent_spec, int pRender);

extern void C2_HOOK_CDECL NewObjective(tOpponent_spec* pOpponent_spec, tOpponent_objective_type pObjective_type, ...);

extern void C2_HOOK_FASTCALL CalcRaceRoute(tOpponent_spec* pOpponent_spec);

extern void C2_HOOK_FASTCALL TopUpRandomRoute(tOpponent_spec* pOpponent_spec, int pSections_to_add);

extern void C2_HOOK_FASTCALL CalcOpponentConspicuousnessWithAViewToCheatingLikeFuck(tOpponent_spec* pOpponent_spec);

extern int C2_HOOK_FASTCALL SearchForSection(tRoute_section* pRoute, tRoute_section* pBest_route, int* pBest_count, tS16 pTarget, int pDepth, br_scalar pLength, tOpponent_spec* pOpponent_spec);

// UpdatePlayersSection

// AllowForDecel

extern int C2_HOOK_FASTCALL ShiftOpponentsProjectedRoute(tOpponent_spec* pOpponent_spec, int pPlaces);

extern void C2_HOOK_FASTCALL NewCalcGetNearPlayerRoute(tOpponent_spec* pOpponent_spec, tCar_spec* pPursuee, int pForce);

extern void C2_HOOK_FASTCALL CalcReturnToStartPointRoute(tOpponent_spec* pOpponent_spec);

extern void C2_HOOK_FASTCALL ClearOpponentsProjectedRoute(tOpponent_spec* pOpponent_spec);

extern int C2_HOOK_FASTCALL AddToOpponentsProjectedRoute(tOpponent_spec* pOpponent_spec, tS16 pSection_no, int pDirection);

extern void C2_HOOK_FASTCALL StunTheBugger(tOpponent_spec* pOpponent, int pMilliseconds);

extern void C2_HOOK_FASTCALL UnStunTheBugger(tOpponent_spec* pOpponent);

extern void C2_HOOK_FASTCALL ProcessCompleteRace(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand);

extern void C2_HOOK_FASTCALL StartRecordingTrail(tCar_spec* pPursuee);

extern void C2_HOOK_FASTCALL RecordNextTrailNode(tCar_spec* pPursuee);

extern tS16 C2_HOOK_FASTCALL FindNearestTrailSection(tOpponent_spec* pOpponent_spec, tCar_spec* pPursuee, br_vector3* pSection_v, br_vector3* pIntersect, br_scalar* pDistance);

// CalcNextTrailSection

extern void C2_HOOK_FASTCALL ProcessPursueAndTwat(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand);

extern void C2_HOOK_FASTCALL ProcessRunAway(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand);

extern void C2_HOOK_FASTCALL ProcessWaitForSomeHaplessSod(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand);

extern void C2_HOOK_FASTCALL ProcessReturnToStart(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand);

extern void C2_HOOK_FASTCALL ProcessLevitate(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand);

extern void C2_HOOK_FASTCALL ProcessGetNearPlayer(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand);

extern void C2_HOOK_FASTCALL ProcessFrozen(tOpponent_spec* pOpponent_spec, tProcess_objective_command pCommand);

extern int C2_HOOK_FASTCALL HeadOnWithPlayerPossible(tOpponent_spec* pOpponent_spec);

extern int C2_HOOK_FASTCALL AlreadyPursuingCar(tOpponent_spec* pOpponent_spec, tCar_spec* pPursuee);

extern int C2_HOOK_FASTCALL LastTwatteeAPlayer(tOpponent_spec* pOpponent_spec);

extern int C2_HOOK_FASTCALL LastTwatterAPlayer(tOpponent_spec* pOpponent_spec);

extern void C2_HOOK_FASTCALL ObjectiveComplete(tOpponent_spec* pOpponent_spec);

extern void C2_HOOK_FASTCALL TeleportOpponentToNearestSafeLocation(tOpponent_spec* pOpponent_spec);

extern void C2_HOOK_FASTCALL ChooseNewObjective(tOpponent_spec* pOpponent_spec, int pMust_choose_one);

extern void C2_HOOK_FASTCALL ProcessThisOpponent(tOpponent_spec* pOpponent_spec);

// IsNetCarActive

// NoteCarsCurrentlyUsed

extern void C2_HOOK_FASTCALL AddIfNotInList(tPhysics_object* pObject, tPhysics_object** pList, int pCount);

extern void C2_HOOK_FASTCALL RemoveAnythingStillInList(tPhysics_object** pList, int pCount);

extern void C2_HOOK_FASTCALL RebuildActiveCarList(void);

extern void C2_HOOK_FASTCALL ForceRebuildActiveCarList(void);

extern int C2_HOOK_FASTCALL OpponentRepairNecessary(tOpponent_spec* pOpponent_spec);

extern void C2_HOOK_FASTCALL PossiblyRepairOpponent(tOpponent_spec* pOpponent_spec);

extern void C2_HOOK_FASTCALL DisplayOpponentRecoveringHeadup(tOpponent_spec* pOpponent_spec);

extern void C2_HOOK_FASTCALL StartToCheat(tOpponent_spec* pOpponent_spec);

extern void C2_HOOK_FASTCALL OiStopCheating(tOpponent_spec* pOpponent_spec);

// TeleportCopToStart

extern void C2_HOOK_FASTCALL CalcDistanceFromHome(tOpponent_spec* pOpponent_spec);

// MassageOpponentPosition

extern int C2_HOOK_FASTCALL RematerialiseOpponentOnThisSection(tOpponent_spec* pOpponent_spec, tS16 pSection_no, br_scalar pSpeed);

extern int C2_HOOK_FASTCALL RematerialiseOpponentOnNearestSection(tOpponent_spec* pOpponent_spec, br_scalar pSpeed);

extern int C2_HOOK_FASTCALL RematerialiseOpponent(tOpponent_spec* pOpponent_spec, br_scalar pSpeed);

extern void C2_HOOK_FASTCALL CalcPlayerConspicuousness(tOpponent_spec* pOpponent_spec);

// CalcOpponentConspicuousnessWithAViewToCheatingLikeFuck

extern int C2_HOOK_FASTCALL NumberOfOpponentsStillRunning(void);

extern void C2_HOOK_FASTCALL ResetPredominantJobbies(void);

#ifdef REC2_CHEAT

extern void C2_HOOK_FASTCALL DeleteSection(tS16 pSection_to_delete);

extern void C2_HOOK_FASTCALL DeleteNode(tS16 pNode_to_delete, int pAnd_sections);

extern void C2_HOOK_FASTCALL RebuildOppoPathModel(void);

extern void C2_HOOK_FASTCALL DeleteOrphanNodes(void);

extern void C2_HOOK_FASTCALL TrackElasticateyPath(void);

extern int C2_HOOK_FASTCALL ConsistencyCheck(void);

extern void C2_HOOK_FASTCALL WriteOutOppoPaths(void);

#endif

extern void C2_HOOK_FASTCALL LoadCopCars(tRace_info* pRace_info);

extern void C2_HOOK_FASTCALL LoadInOppoPaths(FILE* pF);

extern void C2_HOOK_FASTCALL DisposeOpponentPaths(void);

extern void C2_HOOK_FASTCALL MungeOpponents(tU32 pFrame_period);

extern void C2_HOOK_FASTCALL InitOpponents(tRace_info* pRace_info);

extern void C2_HOOK_FASTCALL DisposeOpponents(void);

extern void C2_HOOK_FASTCALL WakeUpOpponentsToTheFactThatTheStartHasBeenJumped(int pWhat_the_countdown_was);

extern void C2_HOOK_FASTCALL ReportMurderToPoliceDepartment(tCar_spec* pCar_spec);

extern int C2_HOOK_FASTCALL GetCarCount(tVehicle_type pCategory);

extern tCar_spec* C2_HOOK_FASTCALL GetCarSpec(tVehicle_type pCategory, int pIndex);

extern const char* C2_HOOK_FASTCALL GetDriverName(tVehicle_type pCategory, int pIndex);

extern tOpponent_spec* C2_HOOK_FASTCALL GetOpponentSpecFromCarSpec(tCar_spec* pCar_spec);

extern tCar_spec* C2_HOOK_FASTCALL GetCarSpecFromGlobalOppoIndex(int pIndex);

extern int C2_HOOK_FASTCALL GetOpponentsRealSection(tOpponent_spec* pOpponent_spec, int pSection_no);

extern int C2_HOOK_FASTCALL GetOpponentsFirstSection(const tOpponent_spec* pOpponent_spec);

extern int C2_HOOK_FASTCALL GetOpponentsNextSection(const tOpponent_spec* pOpponent_spec, tS16 pCurrent_section);

extern const br_vector3* C2_HOOK_FASTCALL GetOpponentsSectionStartNodePoint(const tOpponent_spec* pOpponent_spec, tS16 pSection);

extern const br_vector3* C2_HOOK_FASTCALL GetOpponentsSectionFinishNodePoint(const tOpponent_spec* pOpponent_spec, tS16 pSection);

extern float C2_HOOK_FASTCALL GetOpponentsSectionWidth(const tOpponent_spec* pOpponent_spec, tS16 pSection);

extern int C2_HOOK_FASTCALL GetOpponentsSectionMinSpeed(tOpponent_spec* pOpponent_spec, tS16 pSection, int pTowards_finish);

extern int C2_HOOK_FASTCALL GetOpponentsSectionMaxSpeed(tOpponent_spec* pOpponent_spec, tS16 pSection, int pTowards_finish);

extern void C2_HOOK_FASTCALL InitOpponentPsyche(int pOpponent_index);

extern void C2_HOOK_FASTCALL ClearTwattageOccurrenceVariables(tOpponent_spec* pOpponent_spec);

extern void C2_HOOK_FASTCALL TwoCarsHitEachOther(tCar_spec* pA_car, tCar_spec* pAnother_car);

extern void C2_HOOK_FASTCALL RecordOpponentTwattageOccurrence(tCar_spec* pTwatter, tCar_spec* pTwattee);

// GetOpponentMood

#endif // GUARD_30_OPPONENT_H
