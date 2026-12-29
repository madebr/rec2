/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#ifndef GUARD_72_INTERFACE_H
#define GUARD_72_INTERFACE_H

#include "c2_hooks.h"
#include "rec2_types.h"

extern int gNet_storage_space_initialized;
extern int gOrig_key_map_index;
extern int gFrontend_dragging_slider;
extern int gBackup_key_mappings[4][77];
extern int gOrig_joystick_index;
extern float gOriginal_joystick_x;
extern float gOriginal_joystick_y;
extern int gOriginal_joystick_fbb;
extern int gOriginal_joystick_dpad;
extern tFrontend_slider gControls_slider_1;
extern tFrontend_slider gControls_slider_2;
extern tFrontend_slider gControls_slider_3;
extern tNet_mode gFrontend_net_mode;
extern int gFrontend_stuff_not_loaded;
extern tNet_game_options gNet_settings[9];
extern tU32 gFrontend_net_current_roll;
extern tU32 gFrontend_net_last_roll;
extern int gPlayer_lookup_netsummary[14];
extern int gFrontend_netsummary_first_iteration;
extern tNet_game_options gFrontend_net_options;
extern int gPicked_wreck;
extern tWreck_gallery_car_info gWreck_gallery_car_infos[30];
extern tNet_game_type gFrontend_game_type;
extern int gRace_index;
extern char gFrontend_host_join_buffer[256];
extern tNet_game_details* gGame_to_join;
extern const char* gFrontend_has_joined_text;
extern int gFrontend_net_car_index;
extern tStruct_00686508 gUNK_006883b0;
extern tStruct_00686508 gUNK_006886e8;
extern br_actor* gFrontend_wrecks_actor;
extern br_actor* gFrontend_wrecks_camera;
extern int gFrontend_wrecks_hscroll;
extern br_pixelmap* gFrontend_wrecks_pixelmap;
extern tU32 gFrontend_wrecks_previous_update;
extern br_actor* gFrontend_wrecks_light;

extern tU32 gFrontend_last_scroll;
extern tU32 gNet_synch_start;

extern int gFrontend_wrecks_current;
extern tWreck_gallery_sell_info gWreck_gallery_sell_infos[32];

extern tFrontend_brender_item gFrontend_brender_items[100];
extern tFrontend_spec* gCurrent_frontend_spec;
extern tFrontend_spec gFrontend_CONTROLS;
extern int gFrontend_change_car_selected_car;
extern int gFrontend_car_image_outdated;
extern int gFrontend_opponent_profile_pic_needs_update;
extern float gFrontend_wreck_bought_car_dz;
extern int gFrontend_wrecks_pending_hscroll;
extern int gFrontend_wrecks_rotate_prev_x;
extern int gFrontend_wrecks_rotate_prev_y;
extern tFrontend_spec gFrontend_CHANGE_CAR;
extern tFrontend_spec gFrontend_GRAPHICS;

extern int gFrontend_controls_count_keys;
extern int gINT_00688748;
extern tJoinable_game gGames_to_join[6];
extern int gLast_graph_sel;
extern tSave_game gStashed_save_game;
extern tRace_group_spec* gRace_groups;
extern br_material* gFrontend_backdrop_materials[3];
extern br_token_value gFrontend_backdrop1_material_prims[3];
extern br_token_value gFrontend_backdrop2_material_prims[3];
extern br_token_value gFrontend_backdrop0_material_prims[3];
extern br_actor* gFrontend_camera;
extern br_actor* gFrontend_backdrop_actors[3];

extern void C2_HOOK_FASTCALL SetGameTarget(tNet_game_type* pGame_type, tNet_game_options* pGame_options);

extern void C2_HOOK_FASTCALL SetOptions(tNet_game_type pGame_type, tNet_game_options* pGame_options);

extern void C2_HOOK_FASTCALL ReadNetGameChoices(tNet_game_type* pGame_type, tNet_game_options* pGame_options, int* pRace_index);

extern int C2_HOOK_FASTCALL PickARandomCar(void);

// RequestCarDetails

extern void C2_HOOK_FASTCALL PollCarDetails(tNet_game_details* pNet_game);

extern void C2_HOOK_FASTCALL SetNetAvailability(tNet_game_options* pOptions);

extern void C2_HOOK_FASTCALL DefaultNetSettings(void);

extern void C2_HOOK_FASTCALL DisposeJoinableGame(int pIndex);

extern void C2_HOOK_FASTCALL InitGamesToJoin(void);

extern void C2_HOOK_FASTCALL DisposeJoinList(int pException);

extern void C2_HOOK_FASTCALL AddToJoinList(tNet_game_details* pGame);

extern void C2_HOOK_FASTCALL FillInRaceDescription(char* pText, int pRace_index);

extern int C2_HOOK_FASTCALL temp(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL MungeButtonModels(tFrontend_spec* pFrontend, int pIndex);

extern void C2_HOOK_FASTCALL ScrollUp(tFrontend_spec* pFrontend, int pScroller);

extern void C2_HOOK_FASTCALL ScrollDn(tFrontend_spec* pFrontend, int pScroller);

extern int C2_HOOK_FASTCALL GetItemAtMousePos(tFrontend_spec *pFrontend, int pX, int pY);

// static void C2_HOOK_FASTCALL SetLevelBar(tFrontend_spec* pFrontend, int pLevel_index, int pSelected_item);

extern void C2_HOOK_FASTCALL ToggleSelection(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL FuckWithWidths(tFrontend_spec* pFrontend);

extern br_pixelmap* C2_HOOK_FASTCALL GetThisFuckingPixelmapPleaseMrTwatter(const char* pFolder, const char* pName);

extern void C2_HOOK_FASTCALL LoadMenuSettings(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL LoadMenuImages(void);

extern void C2_HOOK_FASTCALL LoadMenuModels(void);

extern void C2_HOOK_FASTCALL DefaultInfunc(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL GameMenuInfunc(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL FindNextActiveItem(tFrontend_spec* pFrontend, int pStart_index);

extern int C2_HOOK_FASTCALL FindPrevActiveItem(tFrontend_spec* pFrontend, int pStart_index);

// RaceIndex

extern int C2_HOOK_FASTCALL FuckingMakeTheFuckingRaceAndGroupsDisplayHaveTheRightCuntingStuffInIt(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL RefreshRacesScroller(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL NetworkUpdateSelectedGameInfo(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL UpdateNetTrackScroller(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL RefreshNetRacesScroller(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL NetRaceUp(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL NetRaceDn(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL SaveSinglePlayerState(void);

extern void C2_HOOK_FASTCALL RestoreSinglePlayerState(void);

extern void C2_HOOK_FASTCALL MaybeRestoreSavedGame(void);

extern void C2_HOOK_FASTCALL NetworkJoinUpdateScroller(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL UpdateScrollPositions(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL ToggleTyping(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL NewGameToggleTyping(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL NetGameToggleTyping(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL ChooseSkill(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL NewGameOutfunc(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL NewGameInfunc(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL StartFudge(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL FRONTEND_NewGameMenuHandler(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL UpdateNetGameTypeScroller(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL NetGameTypeUp(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL NetGameTypeDn(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL MultiplayerSetup(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL NetworkJoinSetup(void);

extern int C2_HOOK_FASTCALL NetworkJoinMenuInfunc(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL StopAllThatJoinyStuffThisInstant(void);

extern int C2_HOOK_FASTCALL NetworkJoinMenuOutfunc(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL NetJoinChooseThisGame(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL ChooseNetCar(tNet_game_details* pNet_game, tNet_game_options* pOptions, int* pCar_index, int pIm_the_host_so_fuck_off);

extern void C2_HOOK_FASTCALL InitNetStorageSpace(void);

extern void C2_HOOK_FASTCALL DisposeNetStorageSpace(void);

extern void C2_HOOK_FASTCALL SetUpOtherNetThings(tNet_game_details* pNet_game);

extern int C2_HOOK_FASTCALL DoMultiplayerStartStuff(tNet_mode pNet_mode);

extern int C2_HOOK_FASTCALL NetworkJoinGoAhead(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL NetSetRaceType(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL NetworkStartJoin(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL NetworkStartHost(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL NetHostChooseThisRace(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL NetCancel(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL FRONTEND_NetworkJoinMenuHandler(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL OnePlayerSetup(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL MenuSetCarImage(int pCar_index, int pBrender_index);

extern void C2_HOOK_FASTCALL MenuSetDriverImage(int pOpponent_index, int pFrontend_index);

extern int C2_HOOK_FASTCALL MainMenuInfunc(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL MainMenuOutfunc(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL MainMenuSelectRace(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL testUp(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL testDn(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL FRONTEND_MainMenuHandler(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL UpdateCarInfo(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL ChangeCarMenuInfunc(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL ChangeCarCancel(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL ChangeCarOK(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL CarClickPrev(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL CarClickNext(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL ChangeCarMenuOutfunc(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL FRONTEND_ChangeCarMenuHandler(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL StartGameInfunc(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL FRONTEND_StartGameMenuHandler(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL CreditsScreenInfunc(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL CreditsScreenOutfunc(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL FRONTEND_GenericMenuHandler(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL FRONTEND_CreateMenuButton(tFrontend_brender_item* pFrontend_brender_item, tS16 pX, tS16 pY, tS16 pWidth, tS16 pHeight, br_colour pColour, br_pixelmap* pMap, const char* pText);

extern int C2_HOOK_FASTCALL FRONTEND_CreateMenu(tFrontend_spec* pFrontend_spec);

extern int C2_HOOK_FASTCALL FRONTEND_DestroyMenu(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL FRONTEND_PingPongFlash(void);

extern void C2_HOOK_FASTCALL FRONTEND_DrawMenu(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL FRONTEND_Setup2D(void);

extern void C2_HOOK_FASTCALL FRONTEND_Setup(tFrontendMenuType pType);

extern int C2_HOOK_FASTCALL FRONTEND_Redraw(void);

extern void C2_HOOK_FASTCALL MaybeDoMouseCursor(void);

extern void C2_HOOK_FASTCALL ResetInterfaceTimeout(void);

extern int C2_HOOK_FASTCALL FRONTEND_Main(tFrontendMenuType pFrontend_type);

extern int C2_HOOK_FASTCALL ProcessInputString(void);

extern int C2_HOOK_FASTCALL StopGettingInputString(void);

extern int C2_HOOK_FASTCALL StartGettingInputString(char* pBuffer, int pBuffer_size);

extern void C2_HOOK_FASTCALL DisposeWrecksGallery(void);

extern int C2_HOOK_FASTCALL ScrollToNextCar(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL ScrollToPrevCar(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL BuyCurrentCar(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL WrecksInFunc(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL KeepInRange(int pIndex, int pRange);

extern int C2_HOOK_FASTCALL WrecksOutFunc(tFrontend_spec* pFrontend);

// WrecksUpdateFunc

// GotItAlready

// GetCarSelectedByMouse

extern int C2_HOOK_CDECL WreckPick(br_actor* pActor, br_model* pModel, br_material* pMaterial, br_vector3* pRay_pos, br_vector3* pRay_dir, br_scalar pT_near, br_scalar pT_far, void* pArg);

extern intptr_t C2_HOOK_CDECL HeirarchyPick(br_actor* a, void* ref);

extern void C2_HOOK_FASTCALL DodgyPause(tU32 pTime);

extern void C2_HOOK_FASTCALL MorphBlob(br_model* pModel_from, br_model* pModel_to, br_model* pModel, int pStep, int pCount_steps);

extern void C2_HOOK_FASTCALL ScrollCredits(void);

extern int C2_HOOK_FASTCALL LoadGameInFunc(tFrontend_spec* pFrontend);

extern br_actor* C2_HOOK_FASTCALL CreateAPOactor(void);

extern void C2_HOOK_FASTCALL KillAPOactor(br_actor* pActor);

extern int C2_HOOK_FASTCALL LoadGameOutFunc(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL LoadGameScrollUp(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL LoadGameScrollDown(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL LoadSlot1(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL LoadSlot2(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL LoadSlot3(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL LoadSlot4(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL LoadSlot5(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL LoadSlot6(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL LoadSlot7(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL LoadSlot8(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL TryToLoadGame(int pN);

extern int C2_HOOK_FASTCALL LoadGameUpdateFunc(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL PrepareAPO(int pActor_index);

extern void C2_HOOK_FASTCALL PrintAPO(int pX, int pY, int pIndex, int pTex_index);

extern void C2_HOOK_FASTCALL BuildAPO(int pCurrent, int pPotential, int pActor_index, int pAPO);

extern void C2_HOOK_FASTCALL PolyClipName(char *pText, int pFont, int pWidth);

extern int C2_HOOK_FASTCALL Ians_GetItemAtMousePos(tFrontend_spec* pFrontend, int pX, int pY);

extern int C2_HOOK_FASTCALL TranslateSliderItem(tFrontend_slider* pScroller, int pIndex);

extern tFrontend_slider* C2_HOOK_FASTCALL GetActiveSlider(void);

extern tFrontend_slider* C2_HOOK_FASTCALL GetAnyActiveSlider(void);

extern void C2_HOOK_FASTCALL PrepareSliders(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL Morph_Initialise(tFrontend_spec* pCurrent, tFrontend_spec* pNext);

extern int C2_HOOK_FASTCALL Generic_Infunc(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL Generic_Outfunc(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL Generic_EventEffect(void);

extern void C2_HOOK_FASTCALL Generic_LinkInEffect(void);

extern void C2_HOOK_FASTCALL Generic_LinkOutEffect(void);

extern tConnected_items* C2_HOOK_FASTCALL GetScrollSet(int pItem);

extern void C2_HOOK_FASTCALL ScrollSet_DisplayEntry(tConnected_items* pScroll_set, int pIndex);

extern int C2_HOOK_FASTCALL ScrollSet_GetItem(tConnected_items* pScroll_set, int pIndex);

extern tStruct_00686508* C2_HOOK_FASTCALL GetUpdown(int pItem);

extern int C2_HOOK_FASTCALL ScrollSet_TranslateItemToIndex(tConnected_items* pConnected, int pItem);

extern int C2_HOOK_FASTCALL Generic_FindNextActiveItem(tFrontend_spec* pFrontend, int pItem);

extern int C2_HOOK_FASTCALL Generic_FindPrevActiveItem(tFrontend_spec* pFrontend, int pItem);

extern void C2_HOOK_FASTCALL Generic_MungeActiveItems(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL Generic_UnMungeActiveItems(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL Generic_MenuHandler(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL StripControls(char* pStr);

extern void C2_HOOK_FASTCALL BackupKeyMappings(void);

extern void C2_HOOK_FASTCALL LoadKeyNames(void);

extern void C2_HOOK_FASTCALL DisposeKeyNames(void);

extern void C2_HOOK_FASTCALL LoadKeyMapping(void);

extern void C2_HOOK_FASTCALL SaveKeyMapping(void);

extern void C2_HOOK_FASTCALL ChengeKeyMapIndex(int pIndex);

extern void C2_HOOK_FASTCALL RefreshScrollSet(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL DetermineKeyArrayIndex(void);

extern void C2_HOOK_FASTCALL Joystick_BackupSettings(void);

extern int C2_HOOK_FASTCALL Controls_JoystickToggle(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL Controls_JoystickDpadToggle(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL Slider_XProc(tFrontend_slider* pSlider);

extern void C2_HOOK_FASTCALL Slider_YProc(tFrontend_slider* pSlider);

extern void C2_HOOK_FASTCALL Slider_ForceProc(tFrontend_slider* pSlider);

extern void C2_HOOK_FASTCALL DisplayJoystickSettings(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL SaveAllJoystickData(void);

extern int C2_HOOK_FASTCALL Controls_SwitchKeymapSet(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL Controls_KeyUp(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL Controls_KeyDown(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL Controls_Infunc(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL Controls_Outfunc(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL Controls_SlotActivated(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL Controls_Ok(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL DisplayNetworkOptions(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL BackupNetworkOptions(void);

extern void C2_HOOK_FASTCALL RestoreNetworkOptions(void);

extern int C2_HOOK_FASTCALL NetOptions_Infunc(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL NetOptions_Outfunc(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL NetOptions_CreditsRoller(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL NetOptions_TargetRoller(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL NetOptions_Ok(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL NetOptions_Cancel(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL CheckPlayersAreResponding2(tU32 pDeadline);

extern void C2_HOOK_FASTCALL CheckPlayersAreResponding(void);

extern void C2_HOOK_FASTCALL MungePlayers(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL NetSynchRaceStart2(tNet_synch_mode pMode);

extern void C2_HOOK_FASTCALL NetSync_Draw(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL NetSync_Start(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL NetSync_Abort(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL NetSync_Infunc(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL NetSync_MenuHandler(tFrontend_spec* pFrontend);

// static void C2_HOOK_FASTCALL NetSummary_Draw(tFrontend_spec* pFrontend);

// SortScores

// SortGameScores

// NetworkSummarySetup

// NetSummary_Infunc

extern int C2_HOOK_FASTCALL NetSummary_MenuHandler(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL DisplayVolumeSettings(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL Slider_EffectsProc(tFrontend_slider* pSlider);

extern int C2_HOOK_FASTCALL Options_Infunc(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL Options_Outfunc(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL Options_MusicOn(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL Options_MusicOff(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL Options_Ok(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL Options_AbortRace(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL Options_AbortGame(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL Options_Quit(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL Graphics_Infunc(tFrontend_spec* pFrontend);

extern int C2_HOOK_FASTCALL Graphics_Outfunc(tFrontend_spec* pFrontend);

extern void C2_HOOK_FASTCALL FrontEndShowMouse(void);

extern void C2_HOOK_FASTCALL FrontEndHideMouse(void);

extern void C2_HOOK_FASTCALL IString_Load(void);

extern void C2_HOOK_FASTCALL IString_Free(void);

extern const char* C2_HOOK_FASTCALL IString_Get(int pIndex);

#endif // GUARD_72_INTERFACE_H
