/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef GUARD_10_LOADING2_H
#define GUARD_10_LOADING2_H

#include "c2_hooks.h"
#include "rec2_types.h"

extern int gCamera_type;
extern int gKey_map_index;
extern int gCurrent_race_file_index;
extern const char* gRaces_file_names[10];

extern const char* gPedTextTxtPath;
extern int gGroove_funk_offset;
extern tCar_spec* gCurrent_car_spec;
extern const char* gNet_avail_names[4];
extern tHeadup_info gHeadup_image_info[45];
extern br_pixelmap* gHeadup_images[45];
extern br_material* gSimple_materials[32];
extern tU32 gSimple_material_colours[12];
extern tActionReplayCameraMode gAction_replay_camera_mode_00679324;
extern const char* gDamage_names[12];

extern void C2_HOOK_FASTCALL LoadInRegisteeDir(const char *pRoot, const char *pSubDir, int pInitialize_palettes);

extern void C2_HOOK_FASTCALL LoadInRegistees(void);

extern void C2_HOOK_FASTCALL LoadBunchOParameters(tSlot_info* pSlot_info);

extern void C2_HOOK_FASTCALL LoadBunchOFloatParameters(tFloat_bunch_info *pBunch);

extern void C2_HOOK_FASTCALL GetHithers(void);

extern void C2_HOOK_FASTCALL LoadGeneralParameters(void);

extern void C2_HOOK_FASTCALL FinishLoadingGeneral(void);

// LoadKeyMapping (see 72-interface)

extern void C2_HOOK_FASTCALL LoadInterfaceStuff(int pWithin_race);

extern void C2_HOOK_FASTCALL InitInterfaceLoadState(void);

extern void C2_HOOK_FASTCALL AdjustCarCoordinates(tCar_spec* pCar);

extern void C2_HOOK_FASTCALL LoadSpeedo(FILE* pF, int pIndex, tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL LoadTacho(FILE* pF, int pIndex, tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL LoadHeadups(FILE* pF, int pIndex, tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL OldReadNonCarMechanicsData(FILE* pF, tNon_car_spec* pNon_car_spec, int pIndex);

extern void C2_HOOK_FASTCALL GetPerpendicular(br_vector3* pPerpendicular, const br_vector3* pV);

extern void C2_HOOK_FASTCALL ReadNonCarMechanicsData(FILE* pF, tNon_car_spec* pNon_car_spec);

extern void C2_HOOK_FASTCALL ReadPartHeader(tPhysics_object* pObject, FILE* pF);

extern void C2_HOOK_FASTCALL ReadMechanicsShapes(tPhysics_shape** pShapes, FILE* pF);

extern void C2_HOOK_FASTCALL NewReadMechanicsData(FILE* pF, tCar_spec* c, char* pLine);

extern void C2_HOOK_FASTCALL LoadGear(FILE* pF, int pIndex, tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL AddRefOffset(int* pRef_holder);

extern void C2_HOOK_FASTCALL GetDamageProgram(FILE* pF, tCar_spec* pCar_spec, tImpact_location pImpact_location);

extern intptr_t C2_HOOK_CDECL AllocateCarActorData(br_actor* pActor, void* pData);

extern intptr_t C2_HOOK_CDECL AllocateCarModelData(br_actor* pActor, void* pData);

extern void C2_HOOK_FASTCALL AddCarModelToList(tUser_crush_data* pUser_crush_data, br_model* pModel, int pCount, int pIndex);

extern intptr_t C2_HOOK_CDECL LinkCarModel(br_actor* pActor, void* pContext);

extern void C2_HOOK_FASTCALL LinkCarModelsToActor(br_actor* pActor, br_model** pModels, int pModel_count, int pCount_detail_levels);

extern br_material* C2_HOOK_FASTCALL GetSimpleMaterial(char* pName, tRendererShadingType pShading_type);

extern void C2_HOOK_FASTCALL ReadShrapnelMaterials(FILE* pF, tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL SetModelFlags(br_model* pModel, int pOwner);

extern br_model* C2_HOOK_FASTCALL FindCarShellModel(br_model** pModels, int pCount);

extern intptr_t C2_HOOK_CDECL LinkCarActorsToGroovidelicsCB(br_actor* pActor, void* pData);

extern void C2_HOOK_FASTCALL LinkCarActorsToGroovidelics(br_actor* pActor);

extern void C2_HOOK_FASTCALL ReadCarKeywordData(tCar_spec* pCar_spec, FILE* pF);

extern void C2_HOOK_FASTCALL TrashModelMaterialIdentifiers(tCar_spec* pCar_spec, tBrender_storage* pStorage);

extern void C2_HOOK_FASTCALL CentreModel(br_actor* pActor);

extern void C2_HOOK_FASTCALL PivotizeWheel(br_actor* pActor);

extern void C2_HOOK_FASTCALL SetUpGraphicalWheelStuff(tCar_spec* pCar_spec);

extern void C2_HOOK_FASTCALL LoadCar(const char* pCar_name, tDriver pDriver, tCar_spec* pCar_spec, int pOwner, const char* pDriver_name, tBrender_storage* pStorage_space);

extern void C2_HOOK_FASTCALL LoadHeadupImages(void);

extern FILE* C2_HOOK_FASTCALL OpenRaceFile(void);

extern void C2_HOOK_FASTCALL LoadRaces(tRace_list_spec* pRace_list, int* pCount, int pRace_type_index);

extern void C2_HOOK_FASTCALL LoadRaceInfo(int pRace_index, tRace_info* pRace_info);

extern void C2_HOOK_FASTCALL LoadOpponents(void);

extern void C2_HOOK_FASTCALL AboutToLoadFirstCar(void);

extern void C2_HOOK_FASTCALL LoadOpponentsCars(tRace_info* pRace_info);

extern void C2_HOOK_FASTCALL LoadMiscStrings(void);

extern void C2_HOOK_FASTCALL FillInRaceInfo(tRace_info* pThe_race);

extern void C2_HOOK_FASTCALL ReadNetworkSettings(FILE* pF, tNet_game_options* pOptions);

extern int C2_HOOK_FASTCALL PrintNetOptions(FILE* pF, int pIndex);

extern int C2_HOOK_FASTCALL SaveOptions(void);

extern int C2_HOOK_FASTCALL RestoreOptions(void);

extern void C2_HOOK_FASTCALL InitFunkGrooveFlags(void);

extern void C2_HOOK_FASTCALL SetDefaultTextFileName(void);

extern void C2_HOOK_FASTCALL ConfigureBloodPedTextTxtPath(void);

extern void C2_HOOK_FASTCALL ConfigureZombiePedTextTxtPath(void);

extern void C2_HOOK_FASTCALL ConfigureAlienPedTextTxtPath(void);

#endif // GUARD_10_LOADING2_H
