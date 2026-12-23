/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "24-loadsave.h"

#include "08-loading1.h"
#include "41-utility.h"
#include "46-win95sys.h"
#include "69-sound.h"
#include "70-packfile.h"
#include "globvars.h"
#include "globvrpb.h"
#include "platform.h"

#include "rec2_macros.h"
#include "rec2_types.h"

#include "c2_string.h"

// GLOBAL: CARMA2_HW 0x0068b8e8
// GLOBAL: CARMA2_SW 0x00685e48
// GLOBAL: CARMA2_CHEAT 0x0069318c
int gINT_0068b8e8;

// GLOBAL: CARMA2_HW 0x0068b8ec
// GLOBAL: CARMA2_SW 0x00685e4c
// GLOBAL: CARMA2_CHEAT 0x00693190
int gSave_game_out_of_sync;

// GLOBAL: CARMA2_HW 0x0068c72c
// GLOBAL: CARMA2_SW 0x0068677c
// GLOBAL: CARMA2_CHEAT 0x00693fcc
tSave_game* gSaved_games;

// GLOBAL: CARMA2_HW 0x0068c728
// GLOBAL: CARMA2_SW 0x00686778
// GLOBAL: CARMA2_CHEAT 0x00693fc8
int gCount_saved_games;

inline void C2_HOOK_FASTCALL Encryptificate(tSave_game* pSave_games, int pCount) {

    SplungeSomeData(pSave_games, sizeof(*pSave_games) * pCount);
}

// FUNCTION: CARMA2_HW 0x004919a0
// FUNCTION: CARMA2_SW 0x0048ec10
// FUNCTION: CARMA2_CHEAT 0x00491a50
void C2_HOOK_FASTCALL MakeSavedGame(tSave_game* pSave_game) {
    int i;

    C2_HOOK_BUG_ON(REC2_ASIZE(gProgram_state.cars_available) != 60);
    C2_HOOK_BUG_ON(REC2_ASIZE(gCurrent_APO_levels) != 3);

    pSave_game->skill_level = gProgram_state.skill_level;
    pSave_game->magic = 0x12345678;
    pSave_game->game_completed = gProgram_state.game_completed;
    pSave_game->current_race_index = gProgram_state.current_race_index;
    pSave_game->is_boundary_race = gIs_boundary_race;
    pSave_game->credits = gProgram_state.credits;
    strcpy(pSave_game->car_name, gProgram_state.car_name);
    strcpy(pSave_game->player_name, gProgram_state.player_name);
    PDGetCurrentTime(pSave_game->time);
    PDGetCurrentDate(pSave_game->date);
    for (i = 0; i < gNumber_of_races; i++) {
        pSave_game->races_finished[i] = gRace_list[i].count_opponents;
    }
    pSave_game->number_of_cars = gProgram_state.number_of_cars;
    pSave_game->current_car_index = gProgram_state.current_car_index;
    memcpy(pSave_game->cars, gProgram_state.cars_available, sizeof(pSave_game->cars));
    for (i = 0; i < (int)REC2_ASIZE(gCurrent_APO_levels); i++) {
        pSave_game->apo_levels[i] = gCurrent_APO_levels[i];
        pSave_game->apo_potential[i] = gCurrent_APO_potential_levels[i];
    }
}

// FUNCTION: CARMA2_HW 0x00491ac0
// FUNCTION: CARMA2_SW 0x0048ed30
// FUNCTION: CARMA2_CHEAT 0x00491b70
void C2_HOOK_FASTCALL DoSaveGame(void) {
    char the_path[256];
    tSave_game saved_game;
    FILE* f;
    int i;

    if (gNet_mode == eNet_mode_none) {
        PathCat(the_path, gApplication_path, "SAVEDGAMES.ARS");
        PDFileUnlock(the_path);
        f = DRfopen(the_path, "ab+");
        if (f != NULL) {
            PFfseek(f, 0, SEEK_END);
            for (i = 0; i < (int)REC2_ASIZE(gCurrent_APO_levels); i++) {
                gCurrent_APO_levels[i] = gProgram_state.current_car.power_up_levels[i];
                gCurrent_APO_potential_levels[i] = gProgram_state.current_car.power_up_slots[i];
            }
            MakeSavedGame(&saved_game);
            Encryptificate(&saved_game, 1);
            PFfwrite(&saved_game, 1, sizeof(tSave_game), f);
            PFfclose(f);
            gSave_game_out_of_sync = 0;
        }
    }
}

// FUNCTION: CARMA2_HW 0x00491bb0
// FUNCTION: CARMA2_SW 0x0048ee20
// FUNCTION: CARMA2_CHEAT 0x00491c60
int C2_HOOK_FASTCALL StartSavedGamesList(void) {
    tPath_name the_path;
    FILE* f;
    int size;

    C2_HOOK_BUG_ON(sizeof(tSave_game) != 0x328);

    if (gSaved_games != NULL) {
        PDFatalError("Saved games list already started");
    }
    PathCat(the_path, gApplication_path, "SAVEDGAMES.ARS");
    f = DRfopen(the_path, "rb");
    if (f != NULL) {
        PFfseek(f, 0, SEEK_END);
        size = PFftell(f);
        PFrewind(f);
        gCount_saved_games = size / sizeof(tSave_game);
        gSaved_games = BrMemAllocate(size, kMem_misc);
        PFfread(gSaved_games, 1, size, f);
#ifdef REC2_MATCHING
        // FIXME: this hould use Encryptificate unconditionally
        SplungeSomeData(gSaved_games, gCount_saved_games * sizeof(tSave_game));
#else
        Encryptificate(gSaved_games, gCount_saved_games);
#endif
        PFfclose(f);
        return gCount_saved_games;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x00491c90
// FUNCTION: CARMA2_SW 0x0048ef00
// FUNCTION: CARMA2_CHEAT 0x00491d40
void C2_HOOK_FASTCALL EndSavedGamesList(void) {

    if (gSaved_games != NULL) {
        BrMemFree(gSaved_games);
    }
    gSaved_games = NULL;
}

// FUNCTION: CARMA2_HW 0x00491cb0
// FUNCTION: CARMA2_SW 0x0048ef20
// FUNCTION: CARMA2_CHEAT 0x00491d60
tSave_game* C2_HOOK_FASTCALL GetNthSavedGame(int pN) {

    if (gSaved_games != NULL && pN < gCount_saved_games) {
        return &gSaved_games[gCount_saved_games - pN - 1];
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x00491ce0
// FUNCTION: CARMA2_SW 0x0048ef50
// FUNCTION: CARMA2_CHEAT 0x00491d90
int C2_HOOK_FASTCALL DoLoadGame2(tSave_game* pSave_game) {
    int i;

    C2_HOOK_BUG_ON(REC2_ASIZE(gProgram_state.cars_available) != 60);
    C2_HOOK_BUG_ON(REC2_ASIZE(gCurrent_APO_levels) != 3);

    if (pSave_game->magic != 0x12345678) {
        return 0;
    }
    gProgram_state.skill_level = pSave_game->skill_level;
    gProgram_state.game_completed = pSave_game->game_completed;
    gProgram_state.current_race_index = pSave_game->current_race_index;
    gCurrent_race_group = gRace_list[gProgram_state.current_race_index].group;
    gIs_boundary_race = pSave_game->is_boundary_race;
    gProgram_state.credits = pSave_game->credits;
    strcpy(gProgram_state.car_name, pSave_game->car_name);
    strcpy(gProgram_state.player_name, pSave_game->player_name);
    for (i = 0; i < gNumber_of_races; i++) {
        gRace_list[i].count_opponents = pSave_game->races_finished[i];
    }
    gProgram_state.number_of_cars = pSave_game->number_of_cars;
    gProgram_state.current_car_index = pSave_game->current_car_index;
    memcpy(gProgram_state.cars_available, pSave_game->cars, sizeof(gProgram_state.cars_available));
    for (i = 0; i < (int)REC2_ASIZE(gCurrent_APO_levels); i++) {
        gCurrent_APO_levels[i] = gProgram_state.current_car.power_up_levels[i] = pSave_game->apo_levels[i];
        gCurrent_APO_potential_levels[i] = gProgram_state.current_car.power_up_slots[i] = pSave_game->apo_potential[i];
    }
    gProgram_state.field_0x2c = 1;
    return 1;
}

// FUNCTION: CARMA2_HW 0x00491e20
// FUNCTION: CARMA2_SW 0x0048f090
// FUNCTION: CARMA2_CHEAT 0x00491ed0
int C2_HOOK_FASTCALL DoLoadGame(int pIndex) {

    if (gSaved_games != NULL && pIndex >= 0 && pIndex < gCount_saved_games) {
        return DoLoadGame2(GetNthSavedGame(pIndex));
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00491e50
// FUNCTION: CARMA2_SW 0x0048f0c0
// FUNCTION: CARMA2_CHEAT 0x00491f00
void C2_HOOK_FASTCALL DoLoadMostRecentGame(void) {

    if (StartSavedGamesList()) {
        DoLoadGame(0);
        EndSavedGamesList();
    }
}

