/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef GUARD_61_PEDESTRN_H
#define GUARD_61_PEDESTRN_H

#include "c2_hooks.h"
#include "rec2_types.h"

extern const br_vector3 gPed_x_unit_vector;
extern const br_vector3 gPed_y_unit_vector;
extern const br_vector3 gPed_z_unit_vector;
extern int gPed_count_limbed_actors;
extern br_actor* gLimbs_actor;
extern tSmashable_initial_position_spec gGiblet_initial_position;
extern float gGiblet_scrape_start;
extern tProximity_ray gProximity_rays[20];
extern int gPed_severing_damage;
extern float gPed_process_distance;
extern float gPed_process_distance_inner;
extern float gPed_popup_distance;
extern float gPed_popup_distance_inner;
extern float gPed_cos_max_slope;
extern float gPed_reach_squared;
extern float gPed_min_dist_avoid_collisions_squared;
extern float gPed_buoyancy_factor;
extern float gPed_damage_per_force;
extern tExplosion_animation gNapalmed_ped_animation;
extern int gPed_animal_count;
extern char gPed_animal_names[50][32];
extern tSlick_spec gPed_slick;
extern int gPed_spurting_period;
extern br_material* gPed_smear_material;
extern tExplosion_animation gPed_explosion_small_blood_cloud;
extern tExplosion_animation gPed_medium_blood_cloud;
extern tExplosion_animation gPed_large_blood_cloud;
extern tMovement_spec gGiblet_initial_speed;
extern tShrapnel_time_info gGiblet_min_max_time;
extern int gGiblet_size_count;

extern int gPed_move_fsm[118][7];

extern const char* gPed_remap_axis_choices[6];
extern tPedForms_vtable* gPed_vtable;

extern float gPed_cos_table[256];
extern float gFLOAT_00677230;
extern int gPed_retain_root_mode;

extern tPed_move* gPed_moves[250];
extern br_material* gPedestrian_character_cloned_materials[50];
extern tPed_morph gPed_morphs[20];
extern int gCount_pedestrian_personality_cloned_materials;
extern float gFLOAT_00677728;

extern const char* gPed_form_collision_type_names[9];
extern const char* gPed_form_bone_joint_type_names[10];
extern const char* gPed_form_joint_limit_type_names[2];
extern const char* gPed_personality_grounding_type_names[1];

extern tPed_remap* gPed_remaps[10];

extern tPed_personality* gPed_personalities[50];
extern float gPed_sin_table[256];
extern float gPedestrian_speed_factor;
extern int gSelected_ped;
extern float gPed_buoyancy_factor;
extern int gCount_active_peds;
extern int gPeds_suicidal;
extern int gExploding_pedestrians;
extern tPedestrian* gPedestrians_in_sight;
extern tNapalm_bolt gNapalm_bolts[5];
extern int gPed_severing_chance;
extern int gPed_severing_damage;
extern float gPed_max_survivable_impact;
extern br_pixelmap* gProx_ray_shade_table;
extern br_material* gPed_slick_material;
extern br_material* gNapalm_bolt_materials[7];
extern br_model* gNapalm_bolt_models[7];
extern const char* gNapalm_bolt_texture_names[7];
extern const tU16 gPed_plane_tested_bits[8];
extern const tU16 gPed_plane_side_bits[8];
extern int gCount_changed_points;
extern br_vector3 gChanged_points[10];
extern int gPed_dismember_spurting_member_count;
extern int gPed_nearness;
extern tTWTVFS gTwtPeds;
extern tU32 gDAT_006a0418;
extern tPedestrian* gPTR_00694120;
extern int gPed_points[3];
extern tPed_vertex_side_cache gPed_vertex_side_caches[16];
extern int gPed_score_multiplier;
extern int gPed_recent_points;
extern float gMutant_speed;
extern tMovement_spec gPed_spurt_initial_speed;
extern tSmashable_initial_position_spec gPed_spurt_initial_position;
extern int gDancing_peds;
extern int gDrunk_pedestrians;
extern int gPeds_already_munged;
extern tPedForms_vtable gPed_forms_vtable;
extern int gPed_cache_sizes_2[4];
extern int gPed_cache_sizes_1[4];
extern tPed_face_cache_0x34* gPed_face_cache_heads[4];
extern int gPed_cache_notify_flags;
extern int gCount_race_pedestrian_specs;
extern tPed_group_spec* gPed_groups;
extern int gPed_groups_count;
extern tPed_movement_spec* gPed_movements;
extern int gPed_movements_count;
extern tRace_ped_spec* gRace_pedestrian_specs;
extern br_vector3 gPed_scale;
extern float gAverage_ped_scale;
extern tPed_cache_006944c0 gPed_cache_006944c0[100];
extern tPed_face_cache_0x34* gPed_face_caches[4];
extern tFace_ref* gPed_face_cache;
extern int gPipe_halted_ped_status;
extern int gPed_valium_left;
extern tU32 gPed_last_munging;
extern tU32 gLast_scare_time;
extern tU32 gLast_bleed_giblet_time;
extern tPed_cache_006944c0 gPed_cache_00694328;

extern void C2_HOOK_FASTCALL ClearOutMorphs(void);

extern void C2_HOOK_FASTCALL InitBoner(tPedForms_vtable* pTable);

extern void C2_HOOK_FASTCALL DRVector3SafeCross(br_vector3* pDest, const br_vector3* pA, const br_vector3* pB);

extern void C2_HOOK_FASTCALL DRVector3SafeCrossXZ(br_vector3* pDest, const br_vector3* pA, const br_vector3* pB);

extern void C2_HOOK_FASTCALL ScaleModelXYZ(br_model* pModel, br_scalar pScale_x, br_scalar pScale_y, br_scalar pScale_z);

extern void C2_HOOK_FASTCALL ScaleModel(br_model* pModel, float pScale);

extern void C2_HOOK_FASTCALL DisposeMove(tPed_move* pMove);

extern void C2_HOOK_FASTCALL DisposeAllLoadedMoves(void);

extern tPed_remap* C2_HOOK_FASTCALL ReadRemap(const char* pFile_name);

extern void C2_HOOK_FASTCALL DisposeRemap(tPed_remap* pRemap);

extern void C2_HOOK_FASTCALL DisposeAllLoadedRemaps(void);

extern tPed_remap* C2_HOOK_FASTCALL FindOrOpenRemap(const char* pName);

extern void C2_HOOK_FASTCALL Flip3DStoBRaxes(br_matrix34* pMat);

extern tPed_move* C2_HOOK_FASTCALL FindOrOpenMove(const char* pName, tPed_form* pForm, const char* pLooping_reset_flags, const br_vector3* pMovement_direction, tU32 pFlags);

extern tPed_move* C2_HOOK_FASTCALL ReadMove(const char* pName, tPed_form* pForm, const char* pLooping_reset_flags, const br_vector3* pMovement_direction, tU32 pFlags);

extern void C2_HOOK_FASTCALL RemapVector(br_vector3* pV, const tPed_remap_bone* pRemap);

// RemapPowerupVector

extern void C2_HOOK_FASTCALL RemapModelAxis(br_model* pModel, const tPed_remap_bone* pRemap);

extern tPed_form* C2_HOOK_FASTCALL SetUpCharacterForm(const char* pName);

extern void C2_HOOK_FASTCALL DisposeCharacterForm(tPed_form* pForm);

extern void C2_HOOK_FASTCALL DisposeAllLoadedForms(void);

extern void C2_HOOK_FASTCALL DisposeCharacterInstance(tPed_character_instance* pCharacter);

extern tPed_form* C2_HOOK_FASTCALL FindOrOpenForm(const char* pName);

extern void C2_HOOK_FASTCALL MakeRotationMatrix(br_matrix34* pMat, tU8 pAngle_x, tU8 pAngle_y, tU8 pAngle_z);

extern void C2_HOOK_FASTCALL SetBoner(tPed_character_instance* pPed, br_matrix34* pMat, br_matrix34* pParent_mat, br_matrix34* pArg4, tU8 pAngle_x, tU8 pAngle_y, tU8 pAngle_z, br_vector3* pArg8, br_vector3* pArg9);

extern float C2_HOOK_FASTCALL CalcBoundsRadius(const br_bounds3* pBounds);

extern br_model* C2_HOOK_FASTCALL BonerCloneModel(br_model* pModel, int pIndex, int pUpdateable);

extern tPed_personality* C2_HOOK_FASTCALL ReadPersonality(const char* pName);

extern void C2_HOOK_FASTCALL DisposePersonality(tPed_personality* pPersonality);

extern void C2_HOOK_FASTCALL DisposeAllLoadedPersonalities(void);

extern tPed_personality* C2_HOOK_FASTCALL FindOrOpenPersonality(const char* pName);

extern tPed_character_instance* C2_HOOK_FASTCALL BuildCharacterInstance(const char* pGroup_name, br_matrix34* pMat34);

extern br_matrix34* C2_HOOK_FASTCALL GetCharacterMatrixPtr(tPed_character_instance* pCharacter);

extern br_matrix34* C2_HOOK_FASTCALL GetBoneMatrixPtr(tPed_character_instance* pCharacter, int pBone_index);

extern br_actor* C2_HOOK_FASTCALL GetCharacterActorPtr(const tPed_character_instance* pCharacter);

extern void C2_HOOK_FASTCALL SetCharacterBonePositions(tPed_character_instance* pPed, int pArg2, int pArg3);

extern int C2_HOOK_FASTCALL MakeCharacterRenderable2(tPed_character_instance* pCharacter, int pIndex);

extern int C2_HOOK_FASTCALL MakeCharacterRenderable(tPed_character_instance* pCharacter);

extern int C2_HOOK_FASTCALL CharacterNoLongerRenderable(tPed_character_instance* pCharacter);

extern void C2_HOOK_FASTCALL CalcCollisionObjectThings(tPhysics_object* pObject, br_bounds3* pFrame, int pNull, br_vector3* pBoneVec, br_vector3* pBonePtr);

extern int C2_HOOK_FASTCALL SetCollisionObject(tPed_character_instance* pCharacter, tPhysics_object* pObject, br_actor* pActor, br_bounds3* pBounds, br_vector3* pCmpos, int pType, int pArg7, int pAdd_to_phil, int pUid, br_vector3* pBone_vec, br_vector3* pBone_ptr);

extern int C2_HOOK_FASTCALL FindAndSetSeveredPhysicsSet(tPed_character_instance* pCharacter);

extern tPhysics_object* C2_HOOK_FASTCALL SetSeveredLimbObject(tPed_character_instance* pCharacter, int pBone_index, int pArg3, int pArg4);

extern int C2_HOOK_FASTCALL MakeCharacterCollideworthy2(tPed_character_instance* pCharacter, int pArg2, int pArg3, int pArg4);

extern int C2_HOOK_FASTCALL MakeCharacterCollideworthy(tPed_character_instance* pCharacter, int pArg2, int pArg3);

extern tPhysics_object* C2_HOOK_FASTCALL GetRootObject(tPed_character_instance* pPed);

extern int C2_HOOK_FASTCALL CharacterNoLongerCollideworthy(tPed_character_instance* pCharacter);

extern void C2_HOOK_FASTCALL SetObjectV(tPhysics_object* pObject, const br_vector3* pV);

extern void C2_HOOK_FASTCALL SetObjectOmega(tPhysics_object* pObject, const br_vector3* pOmega);

extern void C2_HOOK_FASTCALL MakePartPhysicallyActive(tPhysics_object* pObject, const br_vector3* pV, const br_vector3* pOmega, int pArg4);

extern tPhysics_object* C2_HOOK_FASTCALL TurnPhysicsOn(tPed_character_instance* pCharacter);

extern int C2_HOOK_FASTCALL MakeCharacterPhysicworthy(tPed_character_instance* pCharacter);

extern void C2_HOOK_FASTCALL RecalculateOrientationOfRoot(tPed_character_instance* pCharacter);

extern int C2_HOOK_FASTCALL BonerActiveHalted2(tPed_character_instance* pCharacter, undefined4 pArg2);

extern int C2_HOOK_FASTCALL CharacterNoLongerPhysicworthy(tPed_character_instance* pCharacter);

extern int C2_HOOK_CDECL SetCharacterPhysicsLevel(tPed_character_instance* pCharacter, tU32 pLevel, ...);

extern void C2_HOOK_FASTCALL StopCharacterMorphing(tPed_character_instance* pCharacter);

extern int C2_HOOK_FASTCALL MorphCharacterBonePositions(tPed_character_instance* pPed, tU32 pArg2);

extern int C2_HOOK_FASTCALL StopCharacterMove(tPed_character_instance* pCharacter, tU32 pTime);

extern void C2_HOOK_FASTCALL MungeCharacterAnimation(tPed_character_instance* pCharacter, tU32 pTime, int pArg3);

extern void C2_HOOK_FASTCALL SetOnGroundVector(tPed_character_instance* pCharacter, br_vector3* pPos, br_vector3* pNew_pos);

extern void C2_HOOK_FASTCALL ResetAnimation(tPed_character_instance* pCharacter);

extern int C2_HOOK_FASTCALL SetCharacterMove(tPed_character_instance* pPed, int pMove_action, float pSpeed, int pArg4, int pArg5, tU32 pTime);

extern void C2_HOOK_FASTCALL DRMatrix34RotateCos(br_matrix34* pDest, const br_vector3* pAxis, br_scalar pCos_a);

extern void C2_HOOK_FASTCALL DropPointOntoPlane(const br_vector3* pPoint, const br_vector3* pPlane, br_vector3* pDest);

extern void C2_HOOK_FASTCALL SetCharacterDirection(tPed_character_instance* pPed, const br_vector3* pDir, const br_vector3* pUp);

extern void C2_HOOK_FASTCALL SetCharacterPosition(tPed_character_instance* pCharacter, br_vector3* pPos, int pArg3);

extern void C2_HOOK_FASTCALL DisposeClonedMaterials(void);

extern void C2_HOOK_FASTCALL DisposeAllBonerData(void);

extern int C2_HOOK_FASTCALL SetCharacterBoneModel(tPed_character_instance* pCharacter, int pBone_index, int pModel_index, int pModel_set);

extern void C2_HOOK_FASTCALL SetCharacterBoneModelP(tPed_character_instance* pCharacter, int pBone_index, br_model* pModel, int pArg4);

extern void C2_HOOK_FASTCALL SetCharacterAllBonesModel(tPed_character_instance* pCharacter, int pModel_index, int pModel_set);

extern br_model* C2_HOOK_FASTCALL GetCharacterBoneModel(tPed_character_instance* pCharacter, int pBone_index);

extern int C2_HOOK_FASTCALL GetCharacterModelSet(tPed_character_instance* pCharacter);

// BonerPassiveCollision

extern int C2_HOOK_FASTCALL BonerActiveHalted(tPed_character_instance* pCharacter);

// BonerPedMovedByPhysics

extern int C2_HOOK_FASTCALL DismemberCharacter(tPed_character_instance* pCharacter, int pBone_index, br_vector3* pVelocity, br_vector3* pAngular_velocity);

extern float C2_HOOK_FASTCALL GetClearanceFromCharacterInstance(tPed_character_instance* pCharacter, int pMoveNum);

// VectorScaleVector

// ScaleCharacterBone

// ScaleCollisionObject

// ScaleFormBone

extern void C2_HOOK_FASTCALL ScaleBone(int pBone_index, br_vector3* pScale, int pArg3);

extern void C2_HOOK_FASTCALL MungeAllCharacterMaterials(material_cbfn* pCallback);

extern void C2_HOOK_FASTCALL MungeAllCharacterObjects(void (C2_HOOK_FASTCALL *pCallback)(tPhysics_object*));

extern void C2_HOOK_FASTCALL MungeAllCharacterModels(void (C2_HOOK_FASTCALL *pCallback)(br_model*));

extern void C2_HOOK_FASTCALL DisableOverallMovement(void);

extern void C2_HOOK_FASTCALL EnableOverallMovement(void);

extern void C2_HOOK_FASTCALL EnableRetainRootMode(void);

extern void C2_HOOK_FASTCALL DisableRetainRootMode(void);

#endif // GUARD_61_PEDESTRN_H
