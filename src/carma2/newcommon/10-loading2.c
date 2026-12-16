/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "10-loading2.h"

#include "00-car.h"
#include "02-init.h"
#include "05-drmem.h"
#include "07-structur.h"
#include "08-loading1.h"
#include "09-funks.h"
#include "13-crush1.h"
#include "15-displays.h"
#include "16-graphics1.h"
#include "18b-graphics2.h"
#include "17-world2.h"
#include "18-graphics2.h"
#include "21-mainloop.h"
#include "22-replay.h"
#include "25-grafdata.h"
#include "27-powerup.h"
#include "28-world3.h"
#include "30-opponent.h"
#include "32-spark.h"
#include "33-depth.h"
#include "37-brucetrk.h"
#include "38-flicplay.h"
#include "41-utility.h"
#include "42-input.h"
#include "49-physics.h"
#include "51-smash.h"
#include "52-errors.h"
#include "53-controls.h"
#include "55-volume.h"
#include "57-drone.h"
#include "58-crush2.h"
#include "59-camera.h"
#include "61-pedestrn-phys.h"
#include "62-graphics3.h"
#include "63-loading3.h"
#include "67-lighting.h"
#include "64-movie.h"
#include "69-sound.h"
#include "70-packfile.h"
#include "72-interface.h"
#include "globvars.h"
#include "globvrpb.h"
#include "platform.h"
#include "rec2_macros.h"

#include "c2_string.h"

#include <ctype.h>

// GLOBAL: CARMA2_HW 0x0068c6ec
// GLOBAL: CARMA2_SW 0x0068673c
// GLOBAL: CARMA2_CHEAT 0x00693f8c
FILE* gTempFile;

// GLOBAL: CARMA2_HW 0x0068c718
// GLOBAL: CARMA2_SW 0x00686768
// GLOBAL: CARMA2_CHEAT 0x00693fb8
const char* gPedTextTxtPath;

// GLOBAL: CARMA2_HW 0x0068b88c
// GLOBAL: CARMA2_SW 0x00685dec
// GLOBAL: CARMA2_CHEAT 0x00693134
int gKey_map_index;

#define DECODE_OFFSET 50
// GLOBAL: CARMA2_HW 0x00655e38
// GLOBAL: CARMA2_SW 0x00650d20
// GLOBAL: CARMA2_CHEAT 0x0065c6c0
char gDecode_string[14] = {
    (char)('i' + DECODE_OFFSET),
    (char)(' ' + DECODE_OFFSET),
    (char)('a' + DECODE_OFFSET),
    (char)('m' + DECODE_OFFSET),
    (char)(' ' + DECODE_OFFSET),
    (char)('f' + DECODE_OFFSET),
    (char)('i' + DECODE_OFFSET),
    (char)('d' + DECODE_OFFSET),
    (char)('d' + DECODE_OFFSET),
    (char)('l' + DECODE_OFFSET),
    (char)('i' + DECODE_OFFSET),
    (char)('n' + DECODE_OFFSET),
    (char)('g' + DECODE_OFFSET),
    '\0'
};

// GLOBAL: CARMA2_HW 0x0068c6f4
// GLOBAL: CARMA2_SW 0x00686744
// GLOBAL: CARMA2_CHEAT 0x00693f94
int gCurrent_race_file_index;

// GLOBAL: CARMA2_HW 0x0068c6f8
// GLOBAL: CARMA2_SW 0x00686748
// GLOBAL: CARMA2_CHEAT 0x00693f98
char gUnderwater_screen_name[32];

// GLOBAL: CARMA2_HW 0x00764ea0
// GLOBAL: CARMA2_SW 0x0075b400
// GLOBAL: CARMA2_CHEAT 0x0076c540
char gDefault_car[32];

// GLOBAL: CARMA2_HW 0x00764ec0
// GLOBAL: CARMA2_SW 0x0075b420
// GLOBAL: CARMA2_CHEAT 0x0076c560
char gBasic_car_name[32];

// GLOBAL: CARMA2_HW 0x007638c0
// GLOBAL: CARMA2_SW 0x00759e20
// GLOBAL: CARMA2_CHEAT 0x0076af60
int gNet_score_targets[8];

// GLOBAL: CARMA2_HW 0x0074b58c
// GLOBAL: CARMA2_SW 0x00741c4c
// GLOBAL: CARMA2_CHEAT 0x00752c2c
int gDemo_race_rank_equivalent;

// GLOBAL: CARMA2_HW 0x0074b584
// GLOBAL: CARMA2_SW 0x00741c44
// GLOBAL: CARMA2_CHEAT 0x00752c24
tCar_spec* gCurrent_car_spec;

// GLOBAL: CARMA2_HW 0x0074b4fc
// GLOBAL: CARMA2_SW 0x00741bbc
// GLOBAL: CARMA2_CHEAT 0x00752b9c
int gCount_demo_opponents;

// GLOBAL: CARMA2_HW 0x0074b4c0
// GLOBAL: CARMA2_SW 0x00741b80
// GLOBAL: CARMA2_CHEAT 0x00752b60
int gDemo_opponents[15];

// GLOBAL: CARMA2_HW 0x00679308
// GLOBAL: CARMA2_SW 0x00673a78
// GLOBAL: CARMA2_CHEAT 0x00680bb8
int gCamera_type;

// GLOBAL: CARMA2_HW 0x00679324
// GLOBAL: CARMA2_SW 0x00673a94
// GLOBAL: CARMA2_CHEAT 0x00680bd4
tActionReplayCameraMode gAction_replay_camera_mode_00679324;

// GLOBAL: CARMA2_HW 0x0074b4a8
// GLOBAL: CARMA2_SW 0x00741b68
// GLOBAL: CARMA2_CHEAT 0x00752b48
int gGroove_funk_offset;

// GLOBAL: CARMA2_HW 0x00657558
// GLOBAL: CARMA2_SW 0x00651f08
// GLOBAL: CARMA2_CHEAT 0x0065dde8
const char* gNet_avail_names[4] = {
    "never",
    "eagle",
    "hawk",
    "all",
};

// GLOBAL: CARMA2_HW 0x0074b500
// GLOBAL: CARMA2_SW 0x00741bc0
// GLOBAL: CARMA2_CHEAT 0x00752ba0
br_material* gSimple_materials[32];

// GLOBAL: CARMA2_HW 0x006572f0
// GLOBAL: CARMA2_SW 0x00651ca0
// GLOBAL: CARMA2_CHEAT 0x0065db80
tU32 gSimple_material_colours[12] = {
    /* Material number is in MSB */
    (0x00 << 24) | 0x5d0303,
    (0x02 << 24) | 0xa56e04,
    (0x03 << 24) | 0xa9a905,
    (0x08 << 24) | 0x006868,
    (0x0d << 24) | 0x3c3626,
    (0x0e << 24) | 0x212121,
    (0x15 << 24) | 0x284c21,
    (0x19 << 24) | 0x00326a,
    (0x1a << 24) | 0x93491d,
    (0x1e << 24) | 0xc0bfc0,
    (0x23 << 24) | 0x141414,
    0,
};

// GLOBAL: CARMA2_HW 0x00657320
// GLOBAL: CARMA2_SW 0x00651cd0
// GLOBAL: CARMA2_CHEAT 0x0065dbb0
tHeadup_info gHeadup_image_info[45] = {
    { "", eNot_ever_ever_ever },
    { "", eNot_ever_ever_ever },
    { "", eNot_ever_ever_ever },
    { "", eNot_ever_ever_ever },
    { "GO.PIX", eNet_or_otherwise },
    { "NUMBER1.PIX", eNet_or_otherwise },
    { "NUMBER2.PIX", eNet_or_otherwise },
    { "NUMBER3.PIX", eNet_or_otherwise },
    { "NUMBER4.PIX", eNet_or_otherwise },
    { "NUMBER5.PIX", eNet_or_otherwise },
    { "SPLATTER.PIX", eNet_or_otherwise },
    { "PILEDRIV.PIX", eNet_or_otherwise },
    { "EXTRASTY.PIX", eNet_or_otherwise },
    { "ARTISTIC.PIX", eNet_or_otherwise },
    { "PLAYWITH.PIX", eNet_or_otherwise },
    { "PUNT.PIX", eNet_or_otherwise },
    { "DROP.PIX", eNet_or_otherwise },
    { "POLITE.PIX", eNet_or_otherwise },
    { "2XCOMBO.PIX", eNet_or_otherwise },
    { "3XCOMBO.PIX", eNet_or_otherwise },
    { "4XCOMBO.PIX", eNet_or_otherwise },
    { "5XCOMBO.PIX", eNet_or_otherwise },
    { "6XCOMBO.PIX", eNet_or_otherwise },
    { "7XCOMBO.PIX", eNet_or_otherwise },
    { "8XCOMBO.PIX", eNet_or_otherwise },
    { "9XCOMBO.PIX", eNet_or_otherwise },
    { "10XCOMBO.PIX", eNet_or_otherwise },
    { "BILLIARD.PIX", eNet_or_otherwise },
    { "POLITE.PIX", eNet_or_otherwise },
    { "HEADON.PIX", eNet_or_otherwise },
    { "DESTROY.PIX", eNet_or_otherwise },
    { "CHECKPNT.PIX", eNet_or_otherwise },
    { "TIMEUP.PIX", eNot_net },
    { "RACEOVER.PIX", eNet_or_otherwise },
    { "UWASTED.PIX", eNet_or_otherwise },
    { "MAD.PIX", eNet_only },
    { "GAMEOVER.PIX", eNet_only },
    { "UBROKE.PIX", eNet_only },
    { "ULOST.PIX", eNet_only },
    { "UWON.PIX", eNet_only },
    { "BBQBON.PIX", eNet_or_otherwise },
    { "TAILBON.PIX", eNet_or_otherwise },
    { "DETTAILBON.PIX", eNet_or_otherwise },
    { "MISSIONFAIL.PIX", eNet_or_otherwise },
    { "MISSIONDONE.PIX", eNet_or_otherwise },
};

#ifdef REC2_MATCHING
// GLOBAL: CARMA2_HW 0x00657488
// GLOBAL: CARMA2_SW 0x00651e38
// GLOBAL: CARMA2_CHEAT 0x0065dd18
const char* gDev_car_pix_names[2][6] = {
    { "CARFRANK.PIX", "CARANNIE.PIX", "CARFR2.PIX", "CARFR3.PIX", "CARFR4.PIX", "CARFR5.PIX" },
    { "CARFRANK.PIX", "CARANNIE.PIX", "CARAN2.PIX", "CARAN3.PIX", "CARAN4.PIX", "CARAN5.PIX" },
};

// GLOBAL: CARMA2_HW 0x006574b8
// GLOBAL: CARMA2_SW 0x00651e68
// GLOBAL: CARMA2_CHEAT 0x0065dd48
const char* gDev_car_names[6] = {
    "BLKEAGLE.TXT", "ANNIE.TXT", "ED101.TXT", "OFFROAD.TXT", "APC.TXT", "YANK.TXT"
};
#endif

// GLOBAL: CARMA2_HW 0x0079eb60
// GLOBAL: CARMA2_SW 0x007950c0
// GLOBAL: CARMA2_CHEAT 0x007a6200
br_pixelmap* gHeadup_images[45];

// GLOBAL: CARMA2_HW 0x006574d0
// GLOBAL: CARMA2_SW 0x00651e80
// GLOBAL: CARMA2_CHEAT 0x0065dd60
const char* gDamage_names[12] = {
    "engine",
    "transmission",
    "driver",
    "steering",
    "lf_brake",
    "rf_brake",
    "lr_brake",
    "rr_brake",
    "lf_wheel",
    "rf_wheel",
    "lr_wheel",
    "rr_wheel",
};

// GLOBAL: CARMA2_HW 0x00657500
// GLOBAL: CARMA2_SW 0x00651eb0
// GLOBAL: CARMA2_CHEAT 0x0065dd90
const char* gWheel_actor_names[6] = {
    "FLWHEEL.ACT",
    "FRWHEEL.ACT",
    "RLWHEEL.ACT",
    "RRWHEEL.ACT",
    "IRLWHEEL.ACT",
    "IRRWHEEL.ACT",
};

// GLOBAL: CARMA2_HW 0x00657518
// GLOBAL: CARMA2_SW 0x00651ec8
// GLOBAL: CARMA2_CHEAT 0x0065dda8
const char* gPivot_actor_names[6] = {
    "FLPIVOT.ACT",
    "FRPIVOT.ACT",
    "RLPIVOT.ACT",
    "RRPIVOT.ACT",
    "IRLPIVOT.ACT",
    "IRRPIVOT.ACT",
};

// GLOBAL: CARMA2_HW 0x00657530
// GLOBAL: CARMA2_SW 0x00651ee0
// GLOBAL: CARMA2_CHEAT 0x0065ddc0
const char* gRaces_file_names[10] = {
    "RACES.TXT",
    "NETRACES.TXT",
    "NETRACES.TXT",
    "NETRACES.TXT",
    "RACES.TXT",
    "RACES.TXT",
    "RACES.TXT",
    "NETRACES.TXT",
    "NETRACES.TXT",
    "NETRACES.TXT",
};

void C2_HOOK_FASTCALL LoadInRegisteeDir(const char *pRoot, const char *pSubDir, int pInitialize_palettes) {
    tPath_name the_path;
    tPath_name the_path2;
    tTWTVFS twt;

    PathCat(the_path, pRoot, pSubDir);
    LoadInFiles(the_path, "PALETTES", DRLoadPalette);
#ifdef REC2_SW
    if (pInitialize_palettes) {
        InitializePalettes();
    }
#endif
    LoadInFiles(the_path, "SHADETAB", DRLoadShadeTable);
#ifdef REC2_HW
    if (pInitialize_palettes) {
        InitializePalettes();
    }
#endif

    PathCat(the_path2, the_path, "PIXELMAP");
    twt = OpenPackFileAndSetTiffLoading(the_path2);
    LoadAllImagesInDirectory(&gMisc_storage_space, the_path2);
    ClosePackFileAndSetTiffLoading(twt);

    LoadInFiles(the_path, "MATERIAL", DRLoadMaterials);
    LoadInFiles(the_path, "MODELS", DRLoadModels);
    LoadInFiles(the_path, "ACTORS", DRLoadActors);
    LoadInFiles(the_path, "LIGHTS", DRLoadLights);
}

// FUNCTION: CARMA2_HW 0x00486e10
// FUNCTION: CARMA2_SW 0x00483f40
// FUNCTION: CARMA2_CHEAT 0x00487130
void C2_HOOK_FASTCALL LoadInRegistees(void) {

    LoadInRegisteeDir(gApplication_path, "REG", 1);
#ifdef REC2_CHEAT
    LoadInRegisteeDir(gApplication_path, "DEVREG", 0);
#endif
}

void C2_HOOK_FASTCALL LoadBunchOParameters(tSlot_info* pSlot_info) {
    char s[256];
    const char *str;
    int i;

    /* (armour|power|offensive), single player, each skill level */
    GetThreeInts(gTempFile, &pSlot_info->initial[0], &pSlot_info->initial[1], &pSlot_info->initial[2]);
    /* (armour|power|offensive), each network game type */
    GetALineAndDontArgue(gTempFile, s);
    str = strtok(s, "\t ,/");
    for (i = 0; i < (int)REC2_ASIZE(pSlot_info->initial_network); i++) {
        sscanf(str, "%d", &pSlot_info->initial_network[i]);
        str = strtok(NULL, "\t ,/");
    }
}

void C2_HOOK_FASTCALL LoadBunchOFloatParameters(tFloat_bunch_info *pBunch) {
    char s[256];
    const char *str;
    int i;

    GetThreeFloats(gTempFile, &pBunch->initial[0], &pBunch->initial[1], &pBunch->initial[2]);
    GetALineAndDontArgue(gTempFile, s);
    str = strtok(s, "\t ,/");
    for (i = 0; i < (int)REC2_ASIZE(pBunch->initial_network); i++) {
        sscanf(str, "%f", &pBunch->initial_network[i]);
        str = strtok(NULL, "\t ,/");
    }
}

void C2_HOOK_FASTCALL GetHithers(void) {
    char s[256];
    int position;
    float hither;
    char whitespace[] = "\t ,";

    /* Hithers, general then cockpit mode */
    GetALineAndDontArgue(gTempFile, s);
    position = strspn(s, whitespace);
    if (sscanf(&s[position], "%f%n", &hither, &position) == 0) {
        FatalError(kFatalError_Mysterious_SS, s, "GENERAL.TXT");
    }
    gCamera_hither = hither;
    position += strspn(&s[position], whitespace);
    if (sscanf(&s[position], "%f", &hither) == 0) {
        hither = gCamera_hither;
    }
    gCamera_hither *= 2;
    gCamera_cockpit_hither = 2 * hither;
}

// FUNCTION: CARMA2_HW 0x00486ef0
// FUNCTION: CARMA2_SW 0x00484020
// FUNCTION: CARMA2_CHEAT 0x004872d0
void C2_HOOK_FASTCALL LoadGeneralParameters(void) {
    tPath_name the_path;
    int i;
    char* str;
    char s[256];
    br_scalar armour_mult, power_mult, offensive_mult;
    int time;

    PathCat(the_path, gApplication_path, "ACTORS");
    PathCat(the_path, the_path, "PROG.ACT");

    gTempFile = PFfopen(the_path, "rb");
    if (gTempFile != NULL) {
        PFfgets(s, REC2_ASIZE(s) - 1, gTempFile);
        PFfclose(gTempFile);

        for (i = 0; (unsigned)i < strlen(gDecode_string); i++) {
            gDecode_string[i] -= DECODE_OFFSET;
        }

        // trim trailing CRLF etc
        while (s[0] != '\0' && s[strlen(s) - 1] < 0x20) {
            s[strlen(s) - 1] = 0;
        }

        if (strcmp(s, gDecode_string) == 0) {
            gDecode_thing = 0;
        }

        for (i = 0; (unsigned)i < strlen(gDecode_string); i++) {
            gDecode_string[i] += DECODE_OFFSET;
        }
    }
    PathCat(the_path, gApplication_path, "GENERAL.TXT");
    gTempFile = DRfopen(the_path, "rt");
    if (gTempFile == NULL) {
        FatalError(kFatalError_FailToOpenGeneralSettings);
    }

    /* Disable TIFF conversion */
    gDisableTiffConversion = GetAnInt(gTempFile);

    GetHithers();

    /* Yon */
    gCamera_yon = GetAFloat(gTempFile);
    /* Camera angle */
    gCamera_angle = GetAFloat(gTempFile);
    /* Headup background brightness amount */
    gDim_amount = GetAnInt(gTempFile);
    /* Initial rank */
    gInitial_rank = GetAnInt(gTempFile);
    /* Credits per rank for each skill level */
    GetThreeInts(gTempFile, &gCredits_per_rank[0], &gCredits_per_rank[1], &gCredits_per_rank[2]);

    ReadCrushSettings(gTempFile);

    /* Time per ped kill for each skill level */
    GetThreeInts(gTempFile, &gTime_per_ped_kill[0], &gTime_per_ped_kill[1], &gTime_per_ped_kill[2]);
    /* Seconds per unit car damage for each skill level (with peds */
    GetThreeFloats(gTempFile, &gSeconds_per_unit_car_damage[0], &gSeconds_per_unit_car_damage[1], &gSeconds_per_unit_car_damage[2]);
    /* Credits per unit car damage for each skill level (with peds) */
    GetThreeFloats(gTempFile, &gCredits_per_unit_car_damage[0], &gCredits_per_unit_car_damage[1], &gCredits_per_unit_car_damage[2]);
    /* Time awarded for wasting car for each skill level (with peds) */
    GetThreeInts(gTempFile, &gTime_wasting_car[0], &gTime_wasting_car[1], &gTime_wasting_car[2]);
    /* Credits awarded for wasting car for each skill level (with peds) */
    GetThreeInts(gTempFile, &gCredits_wasting_car[0], &gCredits_wasting_car[1], &gCredits_wasting_car[2]);
    /* Time awarded for rolling car for each skill level (with peds) */
    GetThreeInts(gTempFile, &gTime_rolling_car[0], &gTime_rolling_car[1], &gTime_rolling_car[2]);
    /* Credits awarded for rolling car for each skill level (with peds) */
    GetThreeInts(gTempFile, &gCredits_rolling_car[0], &gCredits_rolling_car[1], &gCredits_rolling_car[2]);
    /* Credits awarded for checkpoints for each skill level (with peds) */
    GetThreeInts(gTempFile, &gCredits_checkpoint[0], &gCredits_checkpoint[1], &gCredits_checkpoint[2]);
    /* Jump start fine for each level */
    GetThreeInts(gTempFile, &gJump_start_fine[0], &gJump_start_fine[1], &gJump_start_fine[2]);
    /* Credits per second of time bonus */
    GetThreeInts(gTempFile, &gCredits_per_second_time_bonus[0], &gCredits_per_second_time_bonus[1], &gCredits_per_second_time_bonus[2]);
    /* Cunning stunt bonus for each skill level */
    GetThreeInts(gTempFile, &gCunning_stunt_bonus[0], &gCunning_stunt_bonus[1], &gCunning_stunt_bonus[2]);

    /* Cars to use as defaults: */
    GetAString(gTempFile, gDefault_car);
    GetAString(gTempFile, gBasic_car_name);

    gKnobbled_frame_period = 0;
    gOpponent_nastyness_frigger = 1.0f;
    /* Min time in secs after last contact with play before opponent considers repairing */
    gMinTimeOpponentRepair = (int)GetAScalar(gTempFile);
    /* Max time in secs after last contact with play before opponent considers repairing */
    gMaxTimeOpponentRepair = (int)GetAScalar(gTempFile);

    /* Default underwater special volume parameters */
    ParseSpecialVolume(gTempFile, &gDefault_default_water_spec_vol, gUnderwater_screen_name, 0);

    /* Initial armour, single player, each skill level */
    /* Initial armour, each network game type */
    LoadBunchOParameters(&gInitial_APO[0]);

    /* Initial power, single player, each skill level */
    /* Initial power, each network game type */
    LoadBunchOParameters(&gInitial_APO[1]);

    /* Initial offensive, single player, each skill level */
    /* Initial offensive, each network game type */
    LoadBunchOParameters(&gInitial_APO[2]);

    /* Initial potential armour, single player, each skill level */
    /* Initial potential armour, each network game type */
    LoadBunchOParameters(&gInitial_APO_potential[0]);

    /* Initial potential power, single player, each skill level */
    /* Initial potential power, each network game type */
    LoadBunchOParameters(&gInitial_APO_potential[1]);

    /* Initial potential offensive, single player, each skill level */
    /* Initial potential offensive, each network game type */
    LoadBunchOParameters(&gInitial_APO_potential[2]);

    /* Max armour, single player, each skill level */
    /* Max armour, each network game type */
    LoadBunchOParameters(&gMax_APO[0]);

    /* Max power, single player, each skill level */
    /* Max power, each network game type */
    LoadBunchOParameters(&gMax_APO[1]);

    /* Max offensive, single player, each skill level */
    /* Max offensive, each network game type */
    LoadBunchOParameters(&gMax_APO[2]);

    /* APO cost, single player */
    /* APO cost, each network game type */
    LoadBunchOParameters(&gCost_APO);

    /* Trade-in APO value, single player */
    /* Trade-in APO value, each network game type */
    LoadBunchOParameters(&gTrade_in_value_APO);

    /* APO substitution value, single player */
    /* APO substitution, each network game type */
    LoadBunchOParameters(&gSubstitution_value_APO);

    /* APO potential substitution value, single player */
    /* APO potential substitution, each network game type */
    LoadBunchOParameters(&gPotential_substitution_value_APO);

    /* Armour starting value */
    gArmour_starting_value[0] = GetAScalar(gTempFile);
    /* Power starting value */
    gPower_starting_value[0] = GetAScalar(gTempFile);
    /* Offensive starting value */
    gOffensive_starting_value[0] = GetAScalar(gTempFile);
    /* Armour per-level multiplier */
    armour_mult = GetAScalar(gTempFile);
    /* Power per-level multiplier */
    power_mult = GetAScalar(gTempFile);
    /* Offensive per-level multiplier */
    offensive_mult = GetAScalar(gTempFile);
    for (i = 1; i < (int)REC2_ASIZE(gArmour_starting_value); i++) {
        gArmour_starting_value[i] = gArmour_starting_value[i - 1] * armour_mult;
        gPower_starting_value[i] = gPower_starting_value[i - 1] * power_mult;
        gOffensive_starting_value[i] = gOffensive_starting_value[i - 1] * offensive_mult;
    }

    /* Powerup number to use when time powerup got during network game */
    gNet_powerup_time_replacement = GetAnInt(gTempFile);

    /* Starting money for each skill level */
    GetThreeInts(gTempFile, &gStarting_money[0], &gStarting_money[1], &gStarting_money[2]);
    /* Starting money in network mode */
    GetALineAndDontArgue(gTempFile, s);
    str = strtok(s, "\t ,/");
#if defined(REC2_FIX_BUGS)
    for (i = 0; i < (int)REC2_ASIZE(gNet_starting_money); i++) {
#else
    for (i = 0; i < 5; i++) {
#endif
        sscanf(str, "%d", &gNet_starting_money[i]);
        str = strtok(NULL, "\t ,/");
    }

    /* Repair cost for each skill level (cred per % damage) */
    /* Repair cost for each net game (cred per % damage) */
    LoadBunchOFloatParameters(&gRepair_cost);

    /* Recovery cost for each skill level */
    /* Recovery cost for each net game type */
    LoadBunchOFloatParameters(&gRecovery_cost);

    /* Car softness factor for each net skill level */
    /* Car softness factor for each net game type */
    LoadBunchOFloatParameters(&gCar_softness);

    /* Car-to-car damage multiplier for each net skill level */
    /* Car-to-car damage multiplier for each net game type */
    LoadBunchOFloatParameters(&gCar_car_damage_multiplier);

    /* Score targets for each net game type */
    GetALineAndDontArgue(gTempFile, s);
    str = strtok(s, "\t ,/");
    for (i = 0; i < (int)REC2_ASIZE(gNet_score_targets); i++) {
        sscanf(str, "%d", &gNet_score_targets[i]);
        str = strtok(NULL, "\t ,/");
    }

    /* Pickup respawn min time (seconds) */
    gPickup_respawn_min_time_ms = 1000 * GetAnInt(gTempFile);
    /* Pickup respawn max extra time (seconds) */
    gPickup_respawn_max_extra_time_ms = 1000 * GetAnInt(gTempFile);

    /* Demo race rank equivalent */
    gDemo_race_rank_equivalent = GetAnInt(gTempFile);

    /* Number of demo opponents */
    gCount_demo_opponents = GetAnInt(gTempFile);
    /* Demo opponents */
    for (i = 0; i < gCount_demo_opponents; i++) {
        gDemo_opponents[i] = GetAnInt(gTempFile);
    }

    /* default Gravity Multiplier */
    gDefault_gravity = GetAScalar(gTempFile);

    /* Flic sound delays */
    /* Delay (in seconds) before sound during pre-smack flic */
    gFlic_sound_delay_pre_smack = GetAFloat(gTempFile);
    /* Delay (in seconds) before sound during post-smack flic */
    gFlic_sound_delay_post_smack = GetAFloat(gTempFile);
    /* Delay (in seconds) before sound during 'not in demo' flic */
    gFlic_sound_delay_not_in_demo = GetAFloat(gTempFile);
    /* Delay (in seconds) before sound during post-demo slideshow flic */
    gFlic_sound_delay_post_demo = GetAFloat(gTempFile);

    /* Time (in seconds) that credits take before they reach the recovery
     * amount when self-increasing (if starting at zero)
     *
     * First line is for single-player games, second is for each type of
     * network game. Zero means don't tick up.
     */
    time = GetAnInt(gTempFile);
    for (i = 0; i < (int)REC2_ASIZE(gAuto_increase_credits_dt); i++) {
        gAuto_increase_credits_dt[i] = (int)((float)(1000 * time) / (0.02f * (float)gRecovery_cost.initial[i]));
    }
    GetALineAndDontArgue(gTempFile, s);
    str = strtok(s, "\t ,/");
    for (i = 0; i < (int)REC2_ASIZE(gNet_score_targets); i++) {
        sscanf(str, "%d", &time);
        gNet_auto_increase_credits_dt[i] = (int)((float)(1000 * time) / (0.02f * (float)gRecovery_cost.initial_network[i]));
        str = strtok(NULL, "\t ,/");
    }

    /* Mutant tail thing settings */
    /* Number of links including ball */
    gCount_mutant_tail_parts = GetAnInt(gTempFile);
    /* Mass of each link */
    gMass_mutant_tail_link = GetAFloat(gTempFile);
    /* Mass of ball */
    gMass_mutant_tail_ball = GetAFloat(gTempFile);

    /*  Mine / Mortar weight */
    gMass_mine = GetAFloat(gTempFile);
}

// FUNCTION: CARMA2_HW 0x00487dc0
// FUNCTION: CARMA2_SW 0x00484ef0
// FUNCTION: CARMA2_CHEAT 0x004881a0
void C2_HOOK_FASTCALL FinishLoadingGeneral(void) {
    gDefault_default_water_spec_vol.screen_pixelmap = BrMapFind(gUnderwater_screen_name);
    LoadWastedExplosion(gTempFile, &gWasted_explosion_chance, &gExplosion_sound_id, &gExplosion_pix_animation_groups);
    ReadPowerupSmash(gTempFile);
    PFfclose(gTempFile);
}

// LoadKeyMapping (see 72-interface)

// FUNCTION: CARMA2_HW 0x00487ea0
// FUNCTION: CARMA2_SW 0x00484fd0
// FUNCTION: CARMA2_CHEAT 0x00488280
void C2_HOOK_FASTCALL LoadInterfaceStuff(int pWithin_race) {
#ifdef REC2_SW
    tPath_name path;

    if (gProgram_state.sausage_eater_mode) {
        strcpy(path, "GHANDX.PIX");
    } else {
        strcpy(path, "HANDX.PIX");
    }
    PossibleService();
    if (gCursors[0] == NULL && LoadInterfacePixelmaps(path, gCursors, 4) == 0) {
        FatalError(kFatalError_CannotLoadCursorImage);
    }
    if (gProgram_state.sausage_eater_mode) {
        strcpy(path, "GHANDPX.PIX");
    } else {
        strcpy(path, "HANDPX.PIX");
    }
    PossibleService();
    if (gCursors[4] == NULL && LoadInterfacePixelmaps(path, &gCursors[4], 4) == 0) {
        FatalError(kFatalError_CannotLoadCursorImage);
    }
#endif
}

// FUNCTION: CARMA2_HW 0x00487eb0
// FUNCTION: CARMA2_SW 0x004850e0
// FUNCTION: CARMA2_CHEAT 0x00488290
void C2_HOOK_FASTCALL InitInterfaceLoadState(void) {
#ifdef REC2_SW
    int i;

    // original code uses 4, not BR_ASIZE(gCursors). Bug?
    for (i = 0; i < 4; i++) {
        gCursors[i] = NULL;
    }
#endif
}

inline void C2_HOOK_FASTCALL AdjustCarCoordinates(tCar_spec* pCar) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(pCar->render_left); i++) {
        pCar->render_left[i] -= gCurrent_graf_data->cock_margin_x;
        pCar->render_top[i] -= gCurrent_graf_data->cock_margin_y;
        pCar->render_right[i] -= gCurrent_graf_data->cock_margin_x;
        pCar->render_bottom[i] -= gCurrent_graf_data->cock_margin_y;
    }
    pCar->mirror_left -= gCurrent_graf_data->cock_margin_x;
    pCar->mirror_top -= gCurrent_graf_data->cock_margin_y;
    pCar->mirror_right -= gCurrent_graf_data->cock_margin_x;
    pCar->mirror_bottom -= gCurrent_graf_data->cock_margin_y;
    pCar->speedo_centre_x[1] -= gCurrent_graf_data->cock_margin_x;
    pCar->speedo_centre_y[1] -= gCurrent_graf_data->cock_margin_y;
    pCar->tacho_centre_x[1] -= gCurrent_graf_data->cock_margin_x;
    pCar->tacho_centre_y[1] -= gCurrent_graf_data->cock_margin_y;
    pCar->speedo_x[1] -= gCurrent_graf_data->cock_margin_x;
    pCar->speedo_y[1] -= gCurrent_graf_data->cock_margin_y;
    pCar->tacho_x[1] -= gCurrent_graf_data->cock_margin_x;
    pCar->tacho_y[1] -= gCurrent_graf_data->cock_margin_y;
    for (i = 0; i < (int)REC2_ASIZE(pCar->lhands_x); i++) {
        pCar->lhands_x[i] -= gCurrent_graf_data->cock_margin_x;
        pCar->lhands_y[i] -= gCurrent_graf_data->cock_margin_y;
        pCar->rhands_x[i] -= gCurrent_graf_data->cock_margin_x;
        pCar->rhands_y[i] -= gCurrent_graf_data->cock_margin_y;
    }
    for (i = 0; i < (int)REC2_ASIZE(pCar->damage_units); i++) {
        pCar->damage_units[i].x_coord -= gCurrent_graf_data->cock_margin_x;
        pCar->damage_units[i].y_coord -= gCurrent_graf_data->cock_margin_y;
    }
}

// FUNCTION: CARMA2_HW 0x0048b560
// FUNCTION: CARMA2_SW 0x004887a0
// FUNCTION: CARMA2_CHEAT 0x0048b940
void C2_HOOK_FASTCALL LoadSpeedo(FILE* pF, int pIndex, tCar_spec* pCar_spec) {
    char s[256];
    char* str;
    char the_char1;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%c", &the_char1);
    if (the_char1 == 'd') {
        pCar_spec->speedo_radius_2[pIndex] = -1;
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->speedo_x[pIndex]);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->speedo_y[pIndex]);
        str = strtok(NULL, "\t ,/");
        pCar_spec->speedo_image[pIndex] = LoadPixelmap(str);
        if (pCar_spec->speedo_image[pIndex] == NULL) {
            FatalError(kFatalError_CannotLoadSpeedoImage);
        }
        pCar_spec->speedo_y_pitch[pIndex] = pCar_spec->speedo_image[pIndex]->height / 10;
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->speedo_x_pitch[pIndex]);
    } else {
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->speedo_x[pIndex]);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->speedo_y[pIndex]);
        str = strtok(NULL, "\t ,/");
        pCar_spec->speedo_image[pIndex] = LoadPixelmap(str);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->speedo_centre_x[pIndex]);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->speedo_centre_y[pIndex]);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->speedo_radius_1[pIndex]);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->speedo_radius_2[pIndex]);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->speedo_start_angle[pIndex]);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->speedo_end_angle[pIndex]);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->speedo_needle_colour[pIndex]);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->max_speed);
    }
}

// FUNCTION: CARMA2_HW 0x0048b810
// FUNCTION: CARMA2_SW 0x00488a50
// FUNCTION: CARMA2_CHEAT 0x0048bbf0
void C2_HOOK_FASTCALL LoadTacho(FILE* pF, int pIndex, tCar_spec* pCar_spec) {
    char s[256];
    char* str;
    char the_char1;

    /* tacho type, x, y, filename, x-pitch */
    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%c", &the_char1);
    if (the_char1 == 'd') {
        pCar_spec->tacho_radius_2[pIndex] = -1;
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->tacho_x[pIndex]);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->tacho_y[pIndex]);
        str = strtok(NULL, "\t ,/");
        pCar_spec->tacho_image[pIndex] = LoadPixelmap(str);
    } else {
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->tacho_x[pIndex]);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->tacho_y[pIndex]);
        str = strtok(NULL, "\t ,/");
        pCar_spec->tacho_image[pIndex] = LoadPixelmap(str);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->tacho_centre_x[pIndex]);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->tacho_centre_y[pIndex]);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->tacho_radius_1[pIndex]);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->tacho_radius_2[pIndex]);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->tacho_start_angle[pIndex]);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->tacho_end_angle[pIndex]);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->tacho_needle_colour[pIndex]);
    }
}

// FUNCTION: CARMA2_HW 0x0048ba60
// FUNCTION: CARMA2_SW 0x00488ca0
// FUNCTION: CARMA2_CHEAT 0x0048be40
void C2_HOOK_FASTCALL LoadHeadups(FILE* pF, int pIndex, tCar_spec* pCar_spec) {
    char s[256];
    char* str;
    int j;
    int number_of_slots;

    number_of_slots = GetAnInt(pF);
    for (j = 0; j < number_of_slots; j++) {
        GetALineAndDontArgue(pF, s);
        str = strtok(s, "\t ,/");
        sscanf(str, "%d", &pCar_spec->headup_slots[pIndex][j].field_0x28);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->headup_slots[pIndex][j].x);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->headup_slots[pIndex][j].y);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->headup_slots[pIndex][j].colour);
        str = strtok(NULL, "\t ,/");
        strcpy(s, str);
        switch (s[0]) {
        case 'l':
            pCar_spec->headup_slots[pIndex][j].justification = eJust_left;
            break;
        case 'r':
            pCar_spec->headup_slots[pIndex][j].justification = eJust_right;
            break;
        case 'c':
            pCar_spec->headup_slots[pIndex][j].justification = eJust_centre;
            break;
        }
        if (s[1] == 'c') {
            pCar_spec->headup_slots[pIndex][j].cockpit_anchored = 1;
        }
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->headup_slots[pIndex][j].dim_left);
        if (pCar_spec->headup_slots[pIndex][j].dim_left >= 0) {
            pCar_spec->headup_slots[pIndex][j].dimmed_background = 1;
            str = strtok(NULL, "\t ,/");
            sscanf(str, "%d", &pCar_spec->headup_slots[pIndex][j].dim_top);
            str = strtok(NULL, "\t ,/");
            sscanf(str, "%d", &pCar_spec->headup_slots[pIndex][j].dim_right);
            str = strtok(NULL, "\t ,/");
            sscanf(str, "%d", &pCar_spec->headup_slots[pIndex][j].dim_bottom);
        } else {
            pCar_spec->headup_slots[pIndex][j].dimmed_background = 0;
        }
    }
}

inline void C2_HOOK_FASTCALL OldReadNonCarMechanicsData(FILE* pF, tNon_car_spec* pNon_car_spec, int pIndex) {
    int i;
    int extra_point_num;
    br_scalar x;
    br_scalar y;
    br_scalar z;
    br_scalar free_mass;
    br_scalar attached_mass;
    br_scalar len;
    br_scalar wid;
    br_scalar het;
    br_scalar snap_angle;
    br_scalar ts;
    br_vector3 attached_cmpos;
    br_bounds3 bounds;
    char s[256];

    pNon_car_spec->index = pIndex;
    GetThreeFloats(pF, &x, &y, &z);
    BrVector3Set(&pNon_car_spec->collision_info->cmpos, x, y, z);
    GetThreeFloats(pF, &x, &y, &z);
    BrVector3Set(&attached_cmpos, x, y, z);
    GetThreeFloats(pF, &x, &y, &z);
    BrVector3Set(&bounds.min, x, y, z);
    GetThreeFloats(pF, &x, &y, &z);
    BrVector3Set(&bounds.max, x, y, z);
    extra_point_num = GetAnInt(pF);
    if (extra_point_num > 6) {
        sprintf(s, "%d", pNon_car_spec->index);
        FatalError(kFatalError_TooManyExtraPointsForCarIndex_S, s);
    }
    for (i = 0; i < extra_point_num; i++) {
        GetThreeFloats(pF, &x, &y, &z);
    }
    GetPairOfFloats(pF, &free_mass, &attached_mass);
    pNon_car_spec->free_mass = free_mass;
    pNon_car_spec->attached_mass = attached_mass;
    GetThreeFloats(pF, &len, &wid, &het);
    snap_angle = GetAScalar(pF);
    pNon_car_spec->snap_off_cosine = (br_scalar)cos(BrAngleToRadian(BrDegreeToAngle(snap_angle)));
    pNon_car_spec->break_off_radians_squared = (br_scalar)REC2_SQR(snap_angle * (3.14 / 180.0));
    ts = GetAScalar(pF);
    pNon_car_spec->min_torque_squared = REC2_SQR(ts / WORLD_SCALE);
    BrVector3Set(&pNon_car_spec->I_over_M,
        (het * het + wid * wid) / 12.0f,
        (het * het + len * len) / 12.0f,
        (wid * wid + len * len) / 12.0f);
    pNon_car_spec->collision_info->shape = BrMemAllocate(sizeof(tCollision_shape_polyhedron), kMem_collision_shape);
    pNon_car_spec->collision_info->shape->common.bb = bounds;
    if (snap_angle != 0.0f) {
        pNon_car_spec->field_0xf0 = pNon_car_spec->collision_info->physics_joint2 = AllocatePhysicsJoint(1, kMem_physics_joint);
        pNon_car_spec->collision_info->physics_joint2->type = eJoint_ball_n_socket;
        BrVector3Copy(&pNon_car_spec->collision_info->physics_joint2->field_0x08, &attached_cmpos);
        pNon_car_spec->collision_info->physics_joint2->count_limits = 1;
        pNon_car_spec->collision_info->physics_joint2->limits[0].type = eJoint_limit_10;
        pNon_car_spec->collision_info->physics_joint2->limits[0].value = pNon_car_spec->min_torque_squared;
    }
    UpdateCollisionObject(pNon_car_spec->collision_info);
    pNon_car_spec->collision_info->actor = pNon_car_spec->car_master_actor;
    pNon_car_spec->collision_info->bb2 = pNon_car_spec->collision_info->bb1;
}

inline void C2_HOOK_FASTCALL GetPerpendicular(br_vector3* pPerpendicular, const br_vector3* pV) {

    if (fabs(pV->v[0]) <= fabs(pV->v[1]) && fabs(pV->v[0]) <= fabs(pV->v[2])) {
        BrVector3Set(pPerpendicular, 0.0f, pV->v[2], -pV->v[1]);
    } else if (fabs(pV->v[1]) <= fabs(pV->v[2])) {
        BrVector3Set(pPerpendicular, -pV->v[2], 0.0f, -pV->v[0]);
    } else {
        BrVector3Set(pPerpendicular, pV->v[1], -pV->v[0], 0.0f);
    }
    BrVector3Normalise(pPerpendicular, pPerpendicular);
}

// FUNCTION: CARMA2_HW 0x00487ec0
// FUNCTION: CARMA2_SW 0x00485100
// FUNCTION: CARMA2_CHEAT 0x004882a0
void C2_HOOK_FASTCALL ReadNonCarMechanicsData(FILE* pF, tNon_car_spec* pNon_car_spec) {
    int index_version;
    int count_limits;
    br_scalar x;
    br_scalar y;
    br_scalar z;
    br_scalar free_mass;
    br_scalar attached_mass;
    br_scalar len;
    br_scalar wid;
    br_scalar het;
    br_scalar snap_angle;
    br_scalar ts;
    br_scalar friction;
    br_scalar limit;
    br_vector3 attached_cmpos;
    br_vector3 pos;
    br_vector3 dir;
    char s[256];

    pNon_car_spec->driver = eDriver_non_car_unused_slot;
    index_version = GetAnInt(pF);
    if (index_version < 100) {
        OldReadNonCarMechanicsData(pF, pNon_car_spec, index_version);
        return;
    }
    pNon_car_spec->index = (int)GetAScalar(pF);
    GetThreeFloats(pF, &x, &y, &z);
    BrVector3Set(&pNon_car_spec->collision_info->cmpos, x, y, z);
    GetThreeFloats(pF, &x, &y, &z);
    BrVector3Set(&attached_cmpos, x, y, z);
    ReadMechanicsShapes(&pNon_car_spec->collision_info->shape, pF);
    GetPairOfFloats(pF, &free_mass, &attached_mass);
    pNon_car_spec->free_mass = free_mass;
    pNon_car_spec->attached_mass = attached_mass;
    GetThreeFloats(pF, &len, &wid, &het);
    snap_angle = GetAScalar(pF);
    pNon_car_spec->snap_off_cosine = (br_scalar)cos(BrAngleToRadian(BrDegreeToAngle(snap_angle)));
    pNon_car_spec->break_off_radians_squared = (br_scalar)REC2_SQR(snap_angle * (3.14 / 180.0));
    ts = GetAScalar(pF);
    pNon_car_spec->min_torque_squared = REC2_SQR(ts / WORLD_SCALE);
    BrVector3Set(&pNon_car_spec->I_over_M,
        (het * het + wid * wid) / 12.0f,
        (het * het + len * len) / 12.0f,
        (wid * wid + len * len) / 12.0f);
    if (snap_angle != 0.0f) {
        pNon_car_spec->field_0xf0 = pNon_car_spec->collision_info->physics_joint2 = AllocatePhysicsJoint(1, kMem_physics_joint);
        pNon_car_spec->collision_info->physics_joint2->type = eJoint_ball_n_socket;
        BrVector3Copy(&pNon_car_spec->collision_info->physics_joint2->field_0x08, &attached_cmpos);
        pNon_car_spec->collision_info->physics_joint2->count_limits = 1;
        pNon_car_spec->collision_info->physics_joint2->limits[0].type = eJoint_limit_10;
        pNon_car_spec->collision_info->physics_joint2->limits[0].value = pNon_car_spec->min_torque_squared;
    }
    UpdateCollisionObject(pNon_car_spec->collision_info);
    pNon_car_spec->collision_info->actor = pNon_car_spec->car_master_actor;
    pNon_car_spec->collision_info->bb2 = pNon_car_spec->collision_info->bb1;
    /* FIXME: the original passes the tNon_car_spec as the tCar_spec it shares this layout with (as LoadCar) */
    ReadShrapnelMaterials(pF, (tCar_spec*)pNon_car_spec);
    pNon_car_spec->collision_info->object_friction = 0.4f;
    while (index_version > 100) {
        GetAString(pF, s);
        if (DRStricmp(s, "END") == 0) {
            break;
        }
        if (DRStricmp(s, "WORLD_FRICTION") == 0) {
            pNon_car_spec->collision_info->world_friction = GetAScalar(pF) - 1.0f;
        } else if (DRStricmp(s, "OBJECT_FRICTION") == 0) {
            pNon_car_spec->collision_info->object_friction = GetAScalar(pF) - 1.0f;
        } else if (DRStricmp(s, "TUMBLE") == 0) {
            pNon_car_spec->tumble_factor = GetAScalar(pF);
            pNon_car_spec->tumble_threshold = GetAScalar(pF) / WORLD_SCALE;
        } else if (DRStricmp(s, "WORLD_BALL_JOINT") == 0) {
            GetThreeFloats(pF, &x, &y, &z);
            friction = GetAScalar(pF);
            count_limits = GetAnInt(pF);
            pNon_car_spec->field_0xf0 = pNon_car_spec->collision_info->physics_joint2 = AllocatePhysicsJoint(count_limits, kMem_physics_joint);
            pNon_car_spec->field_0xf0->friction = friction;
            BrVector3Set(&pNon_car_spec->field_0xf0->field_0x08, x, y, z);
            pNon_car_spec->field_0xf0->type = eJoint_ball_n_socket;
        } else if (DRStricmp(s, "WORLD_HINGE_JOINT") == 0) {
            GetThreeFloats(pF, &x, &y, &z);
            BrVector3Set(&pos, x, y, z);
            GetThreeFloats(pF, &x, &y, &z);
            BrVector3Set(&dir, x, y, z);
            friction = GetAScalar(pF);
            count_limits = GetAnInt(pF);
            pNon_car_spec->field_0xf0 = pNon_car_spec->collision_info->physics_joint2 = AllocatePhysicsJoint(count_limits, kMem_physics_joint);
            pNon_car_spec->field_0xf0->friction = friction;
            BrVector3Copy(&pNon_car_spec->field_0xf0->field_0x08, &pos);
            pNon_car_spec->field_0xf0->type = eJoint_ball_n_socket;
        } else if (DRStricmp(s, "WORLD_TRANSLATION_JOINT") == 0) {
            GetThreeFloats(pF, &x, &y, &z);
            BrVector3Set(&pos, x, y, z);
            GetThreeFloats(pF, &x, &y, &z);
            BrVector3Set(&dir, x, y, z);
            limit = GetAScalar(pF);
            pNon_car_spec->field_0xf0 = pNon_car_spec->collision_info->physics_joint2 = AllocatePhysicsJoint(1, kMem_physics_joint);
            BrVector3Copy(&pNon_car_spec->field_0xf0->field_0x08, &pos);
            BrVector3Copy(&pNon_car_spec->field_0xf0->hinge_axis, &dir);
            GetPerpendicular(&pNon_car_spec->field_0xf0->hinge_axis2, &dir);
            BrVector3Cross(&pNon_car_spec->field_0xf0->hinge_axis3, &dir, &pNon_car_spec->field_0xf0->hinge_axis2);
            pNon_car_spec->field_0xf0->type = eJoint_translation;
            pNon_car_spec->flags |= 0x10000;
            pNon_car_spec->field_0xf0->count_limits = 1;
            pNon_car_spec->field_0xf0->limits[0].type = eJoint_limit_11;
            pNon_car_spec->field_0xf0->limits[0].value = limit;
            pNon_car_spec->translation_parameters = BrMemAllocate(sizeof(tJoint_translation_params), kMem_non_car_spec);
            pNon_car_spec->translation_parameters->forward_acceleration = GetAScalar(pF);
            pNon_car_spec->translation_parameters->reverse_acceleration = GetAScalar(pF);
            pNon_car_spec->translation_parameters->forward_resistance = GetAScalar(pF);
            pNon_car_spec->translation_parameters->reverse_resistance = GetAScalar(pF);
            pNon_car_spec->translation_parameters->pause_at_top = GetAnInt(pF);
            pNon_car_spec->translation_parameters->forward_resistance = (br_scalar)exp(-pNon_car_spec->translation_parameters->forward_resistance * 0.43);
            pNon_car_spec->translation_parameters->reverse_resistance = (br_scalar)exp(-pNon_car_spec->translation_parameters->reverse_resistance * 0.43);
        } else if (DRStricmp(s, "RISE_WHEN_HIT") == 0) {
            pNon_car_spec->flags |= 0x20000;
        } else if (DRStricmp(s, "RISE_WHEN_DRIVEN_ON") == 0) {
            pNon_car_spec->flags |= 0x40000;
        } else if (DRStricmp(s, "NUMBER_OF_PUSHES") == 0) {
            pNon_car_spec->number_of_pushes = GetAnInt(pF);
        } else if (DRStricmp(s, "DRIVABLE_ON") == 0) {
            pNon_car_spec->collision_info->drivable_on = 1;
        } else if (DRStricmp(s, "INFINITE_I") == 0) {
            pNon_car_spec->collision_info->flags |= 0x800;
        } else if (DRStricmp(s, "IGNORE_WORLD_COLLISIONS") == 0) {
            pNon_car_spec->collision_info->flags |= 0x80;
        } else if (DRStricmp(s, "BLOCK_CAMERA") == 0) {
            pNon_car_spec->flags |= 0x80000;
        } else if (DRStricmp(s, "SPARKY") == 0) {
            pNon_car_spec->flags |= 0x200000;
        } else {
            FatalError(kFatalError_UnknownNonCarCommand);
        }
    }
}

inline void C2_HOOK_FASTCALL ReadPartHeader(tPhysics_object* pObject, FILE* pF) {
    tCar_spec* car;
    char s[256];
    br_vector3 cmpos;
    float ixp;
    float iyp;
    float izp;

    car = pObject->owner;
    /* Type */
    GetAString(pF, s);
    /* Identifier */
    GetAString(pF, s);
    /* Actor */
    GetAString(pF, s);
    pObject->actor = car->car_master_actor;
    /* Joint data type */
    GetAString(pF, s);
    /* Centre of mass */
    GetThreeFloats(pF, &cmpos.v[0], &cmpos.v[1], &cmpos.v[2]);
    BrVector3Copy(&pObject->cmpos, &cmpos);
    /* Mass */
    pObject->M = GetAScalar(pF);
    /* Angular momentum proportions */
    GetThreeFloats(pF, &ixp, &iyp, &izp);
    pObject->I.v[0] = (izp * izp + iyp * iyp) * pObject->M / 12.0f;
    pObject->I.v[1] = (ixp * ixp + izp * izp) * pObject->M / 12.0f;
    pObject->I.v[2] = (iyp * iyp + ixp * ixp) * pObject->M / 12.0f;
    /* Downforce-to-weight balance speed */
    car->downforce_to_weight = GetAScalar(pF);
}

// FUNCTION: CARMA2_HW 0x00488b00
// FUNCTION: CARMA2_SW 0x00485d40
// FUNCTION: CARMA2_CHEAT 0x00488ee0
void C2_HOOK_FASTCALL ReadMechanicsShapes(tPhysics_shape** pShapes, FILE* pF) {
    int i;
    int j;
    int count;
    int count_points;
    int count_lines;
    int index1;
    int index2;
    tPhysics_shape* shape;
    br_vector3* p;
    tPolyhedron_edge_indexes* line;
    float min_x;
    float min_y;
    float min_z;
    float max_x;
    float max_y;
    float max_z;
    float point_x;
    float point_y;
    float point_z;
    float centre_x;
    float centre_y;
    float centre_z;
    float wire_x;
    float wire_y;
    float wire_z;
    char s[256];
    br_vector3 points[64];

    /* Number of 'Bounding shapes' entries. */
    count = GetAnInt(pF);
    for (i = 0; i < count; i++) {
        GetAString(pF, s);
        if (DRStricmp(s, "box") == 0) {
            shape = (tPhysics_shape*)AllocateShapeBox(kMem_collision_shape);
            GetThreeFloats(pF, &min_x, &min_y, &min_z);
            BrVector3Set(&shape->box.common.bb.min, min_x, min_y, min_z);
            GetThreeFloats(pF, &max_x, &max_y, &max_z);
            BrVector3Set(&shape->box.common.bb.max, max_x, max_y, max_z);
        } else if (DRStricmp(s, "polyhedron") == 0) {
            /* number of points */
            count_points = GetAnInt(pF);
            if (count_points > 32) {
                sprintf(s, "Ow! Physics shape is mad (having %d points is silly)", count_points);
                PDFatalError(s);
            }
            shape = (tPhysics_shape*)AllocateShapePolyhedron(count_points, kMem_collision_shape);
            shape->polyhedron.polyhedron.count_points = count_points;
            p = shape->polyhedron.polyhedron.points;
            for (j = 0; j < count_points; j++) {
                GetThreeFloats(pF, &point_x, &point_y, &point_z);
                BrVector3Set(&p[j], point_x, point_y, point_z);
            }
        } else if (DRStricmp(s, "sphere") == 0) {
            shape = (tPhysics_shape*)AllocateShapeSphere(kMem_collision_shape);
            shape->sphere.sphere.radius = GetAScalar(pF);
            GetThreeFloats(pF, &centre_x, &centre_y, &centre_z);
            BrVector3Set(&shape->sphere.sphere.center, centre_x, centre_y, centre_z);
        } else if (DRStricmp(s, "wire") == 0) {
            count_points = GetAnInt(pF);
            if (count_points > (int)REC2_ASIZE(points)) {
                FatalError(kFatalError_TooManyExtraPointsForCarIndex_S, " Too many points in wire frame shape ");
            }
            for (j = 0; j < count_points; j++) {
                GetThreeFloats(pF, &wire_x, &wire_y, &wire_z);
                BrVector3Set(&points[j], wire_x, wire_y, wire_z);
            }
            count_lines = GetAnInt(pF);
            shape = (tPhysics_shape*)AllocateShapeWireFrame(count_points, count_lines, kMem_collision_shape);
            p = shape->wireframe.wireframe.points;
            for (j = 0; j < count_points; j++) {
                BrVector3Copy(&p[j], &points[j]);
            }
            line = shape->wireframe.wireframe.lines;
            for (j = 0; j < count_lines; j++) {
                GetPairOfInts(pF, &index1, &index2);
                line[j].index1 = index1;
                line[j].index2 = index2;
            }
        } else {
            FatalError(kFatalError_ShapeDataIsWrong);
        }
        FillInShape(shape);
        *pShapes = shape;
        pShapes = &shape->common.next;
    }
}

inline void C2_HOOK_FASTCALL NewReadMechanicsData(FILE* pF, tCar_spec* c, char* pLine) {
    int i;
    int j;
    int count_wheels;
    char* str;
    char s[256];
    br_scalar red_gear_speed;
    br_scalar acceleration_highest_gear;
    br_vector3 wpos;
    br_actor* parent;
    int steer_flags;
    int wpos_i;
    br_scalar susp_give;
    br_scalar damping;
    br_scalar friction_slipping_reduction;
    br_scalar friction_angle_1;
    br_scalar friction_angle_2;
    br_scalar traction_multiplier;
    br_scalar rolling_resistance;
    br_scalar friction_steer;
    br_scalar friction_non_steer_1;
    br_scalar friction_non_steer_2;
    br_scalar mass_factor;

#ifdef REC2_FIX_BUGS
    friction_steer = 0.0f;
    friction_non_steer_1 = 0.0f;
    friction_non_steer_2 = 0.0f;
#endif

    for (str = pLine + strlen(pLine) - 1; *str == ' '; str--) {
    }
    /* Minimum turning circle */
    c->maxcurve = (br_scalar)(1.0 / GetAScalar(pF));
    /* Brake multiplier */
    c->initial_brake = GetAScalar(pF);
    /* Braking strength multiplier */
    c->brake_increase = GetAScalar(pF);
    /* Number of gears */
    c->max_gear = GetAnInt(pF);
    /* Speed at red line in highest gear */
    red_gear_speed = GetAScalar(pF);
    /* Acceleration in highest gear (m/s^2) i.e. engine strength */
    acceleration_highest_gear = GetAScalar(pF);

    c->collision_info = BrMemAllocate(sizeof(tPhysics_object), kMem_collision_object);
    c->collision_info->owner = c;
    c->collision_info->flags_0x238 = 1;
    c->collision_info->field_0x1a0 = 0xffff;
    c->collision_info->field_0x1a4 = 0;
    ReadPartHeader(c->collision_info, pF);

    /* Number of 'Wheels' entries */
    count_wheels = GetAnInt(pF);
    if (count_wheels != 4) {
        FatalError(kFatalError_InvalidScreenDepthSetting);
    }
    for (i = 0; i < count_wheels; i++) {
        /* Type */
        GetAnInt(pF);
        /* Identifier */
        GetAString(pF, s);
        /* Actor */
        GetAString(pF, s);
        /* Position */
        GetThreeFloats(pF, &wpos.v[0], &wpos.v[1], &wpos.v[2]);
        if (Vector3IsZero(&wpos)) {
            for (j = 0; j < 4; j++) {
                if (c->wheel_actors[j] != NULL && DRStricmp(s, c->wheel_actors[j]->identifier) == 0) {
                    BrVector3Copy(&wpos, &c->wheel_actors[j]->t.t.translate.t);
                    for (parent = c->wheel_actors[j]->parent; parent != NULL && parent != c->car_master_actor; parent = parent->parent) {
                        BrVector3Accumulate(&wpos, &parent->t.t.translate.t);
                    }
                    break;
                }
            }
        }
        /* Steerable flags */
        steer_flags = GetAnInt(pF);
        /* Driven flags */
        GetAnInt(pF);
        /* Suspension give */
        susp_give = GetAScalar(pF);
        /* Damping factor */
        damping = GetAScalar(pF);
        /* Fractional reduction in friction when slipping */
        friction_slipping_reduction = GetAScalar(pF);
        /* Friction angles */
        GetPairOfFloats(pF, &friction_angle_1, &friction_angle_2);
        /* Traction fractional multiplier */
        traction_multiplier = GetAScalar(pF);
        /* Rolling resistance */
        rolling_resistance = GetAScalar(pF);
        if (steer_flags) {
            c->steerable_suspension_give = susp_give;
            c->steerable_rolling_resistance = rolling_resistance;
            friction_steer = friction_angle_1;
            wpos_i = 2;
        } else {
            c->susp_give = susp_give;
            c->traction_multiplier = traction_multiplier;
            c->rolling_resistance = rolling_resistance;
            friction_non_steer_1 = friction_angle_1;
            friction_non_steer_2 = friction_angle_2;
            wpos_i = 0;
        }
        if (wpos.v[0] > 0.0f) {
            wpos_i++;
        }
        BrVector3Copy(&c->wpos[wpos_i], &wpos);
        c->damping = damping;
        c->friction_slipping_reduction = friction_slipping_reduction;
    }
    c->collision_info->object_friction = 0.4f;
    ReadMechanicsShapes(&c->collision_info->shape, pF);
    UpdateCollisionObject(c->collision_info);

    c->maxcurve = (br_scalar)(c->maxcurve / WORLD_SCALE_D);
    c->ride_height = (br_scalar)(c->collision_info->bb1.min.v[1] + 0.01);
    c->ride_height = (br_scalar)(c->ride_height * WORLD_SCALE_D);
    c->initial_brake = 12.0f * c->collision_info->M * c->initial_brake;
    c->brake_increase = 12.0f * c->collision_info->M * c->brake_increase;
    BrVector3Scale(&c->centre_of_mass_world_scale, &c->collision_info->cmpos, WORLD_SCALE);
    c->speed_revs_ratio = red_gear_speed * 4.0f / 9.0f / c->max_gear / 6000.0f;
    c->force_torque_ratio = c->collision_info->M * (c->max_gear * acceleration_highest_gear);
    /* FIXME: 3.14 / 180.0 is what the original uses, not DEG_TO_RAD */
    c->mu.v[1] = (br_scalar)(tan(friction_steer * (3.14 / 180.0)) * 0.25);
    c->mu.v[0] = (br_scalar)(tan(friction_non_steer_1 * (3.14 / 180.0)) * 0.25);
    c->mu.v[2] = (br_scalar)(tan(friction_non_steer_2 * (3.14 / 180.0)) * 0.25);
    mass_factor = 5.0f * c->collision_info->M;
    c->mu.v[0] *= (br_scalar)sqrt(mass_factor * ((c->wpos[2].v[2] - c->collision_info->cmpos.v[2]) / (c->wpos[2].v[2] - c->wpos[0].v[2])));
    c->mu.v[1] *= (br_scalar)sqrt(mass_factor * ((c->wpos[0].v[2] - c->collision_info->cmpos.v[2]) / (c->wpos[0].v[2] - c->wpos[2].v[2])));
    c->mu.v[2] *= (br_scalar)sqrt(mass_factor * ((c->wpos[2].v[2] - c->collision_info->cmpos.v[2]) / (c->wpos[2].v[2] - c->wpos[0].v[2])));
    for (i = 0; i < (int)REC2_ASIZE(c->wpos); i++) {
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'br_scalar ', possible loss of data
#endif
        BrVector3Scale(&c->wpos[i], &c->wpos[i], WORLD_SCALE_D);
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
        c->wpos[i].v[1] = c->ride_height;
    }
    /* Number of sub-parts */
    GetAnInt(pF);
    c->collision_info->bb2 = c->collision_info->bb1;
    /* END OF MECHANICS STUFF */
    GetAString(pF, s);
}

inline void C2_HOOK_FASTCALL LoadGear(FILE* pF, int pIndex, tCar_spec* pCar_spec) {
    char* str;
    char s[256];

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%d", &pCar_spec->gear_x[pIndex]);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%d", &pCar_spec->gear_y[pIndex]);
    str = strtok(NULL, "\t ,/");
    if (pIndex == 0) {
        pCar_spec->gears_image = LoadPixelmap(str);
    }
}

inline void C2_HOOK_FASTCALL AddRefOffset(int* pRef_holder) {

    if (*pRef_holder >= 0) {
        *pRef_holder += gGroove_funk_offset;
    }
}

// FUNCTION: CARMA2_HW 0x0048bca0
// FUNCTION: CARMA2_SW 0x00488ee0
// FUNCTION: CARMA2_CHEAT 0x0048c080
void C2_HOOK_FASTCALL GetDamageProgram(FILE* pF, tCar_spec* pCar_spec, tImpact_location pImpact_location) {
    tDamage_clause* the_clause;
    int i;
    int j;
    int k;
    int count;
    char s[256];
    char delim[64];
    char* str;

    C2_HOOK_BUG_ON(sizeof(tDamage_clause) != 0x40);
    C2_HOOK_BUG_ON(REC2_ASIZE(gDamage_names) != 12);
    C2_HOOK_BUG_ON(REC2_ASIZE(gWheel_actor_names) != 6);
    C2_HOOK_BUG_ON(REC2_ASIZE(the_clause->conditions) != 2);

    PossibleService();
    count = GetAnInt(pF);
    pCar_spec->damage_programs[pImpact_location].clause_count = count;
    pCar_spec->damage_programs[pImpact_location].clauses = BrMemAllocate(count * sizeof(tDamage_clause), kMem_damage_clauses);
    strcpy(delim, "\t ,/");
    strcat(delim, "&");

    for (i = 0, the_clause = pCar_spec->damage_programs[pImpact_location].clauses; i < count; i++, the_clause++) {
        the_clause->condition_count = 0;
        GetALineAndDontArgue(pF, s);
        str = strtok(s, delim);
        do {
            if (str[0] == 'x') {
                the_clause->conditions[the_clause->condition_count].axis_comp = eAxis_x;
            } else if (str[0] == 'y') {
                the_clause->conditions[the_clause->condition_count].axis_comp = eAxis_y;
            } else if (str[0] == 'z') {
                the_clause->conditions[the_clause->condition_count].axis_comp = eAxis_z;
            } else {
                break;
            }
            if (str[1] == '>') {
                the_clause->conditions[the_clause->condition_count].condition_operator = eCondition_greater_than;
            } else if (str[1] == '<') {
                the_clause->conditions[the_clause->condition_count].condition_operator = eCondition_less_than;
            } else {
                FatalError(kFatalError_ConfusedByFormatOfConditionalDamageInCarFile);
            }
            sscanf(str + 2, "%f", &the_clause->conditions[the_clause->condition_count].comparitor);
            the_clause->condition_count++;
            str = strtok(NULL, delim);
        } while (the_clause->condition_count < (int)REC2_ASIZE(the_clause->conditions));

        the_clause->effect_count = GetAnInt(pF);
        for (j = 0; j < the_clause->effect_count; j++) {
            the_clause->effects[j].type = (tDamage_type)-1;
            GetALineAndDontArgue(pF, s);
            str = strtok(s, "\t ,/");
            for (k = 0; k < (int)REC2_ASIZE(gDamage_names); k++) {
                if (strcmp(str, gDamage_names[k]) == 0) {
                    the_clause->effects[j].type = (tDamage_type)k;
                    break;
                }
            }
            if ((int)the_clause->effects[j].type < 0) {
                FatalError(kFatalError_UnknownDamageType_S, str);
            }
            str = strtok(NULL, "\t ,/");
            sscanf(str, "%f", &the_clause->effects[j].weakness_factor);
        }
    }
}

// FUNCTION: CARMA2_HW 0x0048bf20
// FUNCTION: CARMA2_SW 0x00489160
// FUNCTION: CARMA2_CHEAT 0x0048c300
intptr_t C2_HOOK_CDECL AllocateCarActorData(br_actor* pActor, void* pData) {

    C2_HOOK_BUG_ON(sizeof(tUser_crush_data) != 0x10);

    if (pActor->type == BR_ACTOR_MODEL) {
        pActor->user = BrMemAllocate(sizeof(tUser_crush_data), kMem_crush_data);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0048bf50
// FUNCTION: CARMA2_SW 0x00489190
// FUNCTION: CARMA2_CHEAT 0x0048c330
intptr_t C2_HOOK_CDECL AllocateCarModelData(br_actor* pActor, void* pData) {
    tUser_crush_data* user_crush;
    tCar_spec* car_spec;
    tUser_detail_level_model* model_data;
    int i;

    C2_HOOK_BUG_ON(sizeof(tUser_detail_level_model) != 0xc);

    car_spec = pData;
    user_crush = pActor->user;
    if (user_crush != NULL) {
        for (i = 0; i < car_spec->count_detail_levels; i++) {
            if (user_crush->models[i] != NULL) {
                model_data = BrMemAllocate(sizeof(tUser_detail_level_model), kMem_crush_data);
                user_crush->models[i]->user = model_data;
            }
        }
    }
    return 0;
}

inline void C2_HOOK_FASTCALL AddCarModelToList(tUser_crush_data* pUser_crush_data, br_model* pModel, int pCount, int pIndex) {
    int i;

    if (pIndex >= 0) {
        if (pIndex >= pCount) {
            return;
        }
    } else {
        for (pIndex = 0; pIndex < pCount; pIndex++) {
            if (pUser_crush_data->models[pIndex] == NULL || pModel->nvertices > pUser_crush_data->models[pIndex]->nvertices) {
                break;
            }
        }
        if (pIndex == pCount) {
            return;
        }
    }
    if (pUser_crush_data->models[pIndex] != NULL && pIndex < pCount - 1) {
#ifdef REC2_FIX_BUGS
        /* Shift the models up instead of copying models[pIndex] into every later slot */
        for (i = pCount - 1; i > pIndex; i--) {
            pUser_crush_data->models[i] = pUser_crush_data->models[i - 1];
        }
#else
        for (i = pIndex; i < pCount - 1; i++) {
            pUser_crush_data->models[i + 1] = pUser_crush_data->models[i];
        }
#endif
    }
    pUser_crush_data->models[pIndex] = pModel;
}

// FUNCTION: CARMA2_HW 0x0048bfa0
// FUNCTION: CARMA2_SW 0x004891e0
// FUNCTION: CARMA2_CHEAT 0x0048c380
intptr_t C2_HOOK_CDECL LinkCarModel(br_actor* pActor, void* pContext) {
    tCrush_model_pool* pool;
    tUser_crush_data* user_crush_data;
    br_model* model;
    char* actor_dot;
    char* model_dot;
    int actor_name_length;
    int model_name_length;
    int i;
    int index;
    int count;

    pool = pContext;
    if (pActor == NULL || pActor->identifier == NULL) {
        return 0;
    }
    user_crush_data = pActor->user;
    if (user_crush_data == NULL) {
        return 0;
    }
    actor_dot = strrchr(pActor->identifier, '.');
    if (actor_dot == NULL) {
        actor_name_length = strlen(pActor->identifier);
    } else {
        actor_name_length = actor_dot - pActor->identifier;
    }
    for (i = 0; i < pool->model_count; i++) {
        model = pool->models[i];
        if (model == NULL || model->identifier == NULL) {
            continue;
        }
        model_dot = strrchr(model->identifier, '.');
        if (model_dot == NULL) {
            model_name_length = strlen(model->identifier);
        } else {
            model_name_length = model_dot - model->identifier;
        }
        if (model_name_length != actor_name_length || strncmp(model->identifier, pActor->identifier, actor_name_length) != 0) {
            continue;
        }
        count = pool->count_detail_levels;
        if (model_dot != NULL && isdigit(model_dot[1])) {
            index = model_dot[1] - '0';
        } else {
            index = -1;
        }
        AddCarModelToList(user_crush_data, model, count, index);
    }
    return 0;
}

inline void C2_HOOK_FASTCALL LinkCarModelsToActor(br_actor* pActor, br_model** pModels, int pModel_count, int pCount_detail_levels) {
    tCrush_model_pool model_pool;

    model_pool.models = pModels;
    model_pool.model_count = pModel_count;
    model_pool.count_detail_levels = pCount_detail_levels;
    DRActorEnumRecurse(pActor, LinkCarModel, &model_pool);
}

// FUNCTION: CARMA2_HW 0x00488dd0
// FUNCTION: CARMA2_SW 0x00486010
// FUNCTION: CARMA2_CHEAT 0x004891b0
br_material* C2_HOOK_FASTCALL GetSimpleMaterial(char* pName, tRendererShadingType pShading_type) {
    int i;
    int material_number;
    int r, g, b;
    br_colour colour;

    C2_HOOK_BUG_ON(REC2_ASIZE(gSimple_material_colours) != 12);

    if (pName[0] == 'M') {
        strtok(pName, "\t ,/");
        material_number = 10 * (pName[1] - '0') + pName[2] - '0';
        for (i = 0; gSimple_material_colours[i] != 0; i++) {
            if ((int)(gSimple_material_colours[i] >> 24) == material_number) {
                break;
            }
        }
        if (gSimple_material_colours[i] == 0) {
            PDFatalError("Obsolete simple material");
        }
        colour = gSimple_material_colours[i] & 0xffffff;
    } else {
        sscanf(pName, "%d,%d,%d", &r, &g, &b);
        colour = (r << 16) | (g << 8) | (b << 0);
    }
    for (i = 0; gSimple_materials[i] != NULL; i++) {
        if (gSimple_materials[i]->colour == colour) {
            return gSimple_materials[i];
        }
    }
    if (i < (int)REC2_ASIZE(gSimple_materials)) {
        gSimple_materials[i] = BrMaterialAllocate("Simple");
        gSimple_materials[i]->colour = colour;
#ifdef REC2_HW
        gSimple_materials[i]->index_base = (br_uint_8)FindBestColourMatch(gSimple_materials[i]->colour);
        gSimple_materials[i]->index_range = 0;
#endif
        GlorifyMaterial(&gSimple_materials[i], 1, pShading_type);
        BrMaterialAdd(gSimple_materials[i]);
    }
    return gSimple_materials[i];
}

// FUNCTION: CARMA2_HW 0x00488f00
// FUNCTION: CARMA2_SW 0x00486120
// FUNCTION: CARMA2_CHEAT 0x004892e0
inline void C2_HOOK_FASTCALL ReadShrapnelMaterials(FILE* pF, tCar_spec* pCar_spec) {
    int i;
    char s[256];

    pCar_spec->count_shrapnel_materials = GetAnInt(pF);
    for (i = 0; i < pCar_spec->count_shrapnel_materials; i++) {
        GetALineAndDontArgue(pF, s);
        if (pCar_spec != NULL && pCar_spec->driver > eDriver_5) {
            pCar_spec->shrapnel_materials[i] = GetSimpleMaterial(s, kRendererShadingType_Specular);
        } else {
            pCar_spec->shrapnel_materials[i] = GetSimpleMaterial(s, kRendererShadingType_Default);
        }
    }
}

inline void C2_HOOK_FASTCALL SetModelFlags(br_model* pModel, int pOwner) {

    if (pModel != NULL && pModel->nfaces != 0) {
        if (pOwner != 98 && !gAusterity_mode) {
            pModel->flags |= BR_MODF_UPDATEABLE | BR_MODF_KEEP_ORIGINAL | BR_MODF_DONT_WELD;
            BrModelUpdate(pModel, BR_MODU_ALL);
        } else if (pModel->flags & BR_MODF_UPDATEABLE) {
            pModel->flags &= ~(BR_MODF_UPDATEABLE | BR_MODF_KEEP_ORIGINAL);
            BrModelUpdate(pModel, BR_MODU_ALL);
        }
    }
}

inline br_model* C2_HOOK_FASTCALL FindCarShellModel(br_model** pModels, int pCount) {
    int i;

    for (i = 0; i < pCount; i++) {
        if (strcmp(pModels[i]->identifier, "SHELL") == 0) {
            return pModels[i];
        }
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x0048c130
// FUNCTION: CARMA2_SW 0x00489370
// FUNCTION: CARMA2_CHEAT 0x0048c510
intptr_t C2_HOOK_CDECL LinkCarActorsToGroovidelicsCB(br_actor* pActor, void* pData) {
    tUser_crush_data* user_crush;

    user_crush = pActor->user;
    if (user_crush != NULL) {
        user_crush->groove = ActorsGroove(pActor);
    }
    return 0;
}

inline void C2_HOOK_FASTCALL LinkCarActorsToGroovidelics(br_actor* pActor) {

    DRActorEnumRecurse(pActor, LinkCarActorsToGroovidelicsCB, NULL);
}

inline void C2_HOOK_FASTCALL ReadCarKeywordData(tCar_spec* pCar_spec, FILE* pF) {
    int i;
    int j;
    char s[256];

    while (!PFfeof(pF)) {
        GetAString(pF, s);
        if (DRStricmp(s, "END") == 0) {
            break;
        }
        if (DRStricmp(s, "CAMERA_POSITIONS") == 0) {
            /* bumper position */
            GetAVector3(pF, &pCar_spec->camera_bumper_position);
            /* cockpit position */
            GetAVector3(pF, &pCar_spec->camera_cockpit_position);
        } else if (DRStricmp(s, "CAMERA_TURN_OFF_MATERIALS") == 0) {
            pCar_spec->count_window_materials = GetAnInt(pF);
            for (i = 0; i < pCar_spec->count_window_materials; i++) {
                GetAString(pF, s);
                pCar_spec->window_materials[i].material = BrMaterialFind(s);
                pCar_spec->window_materials[i].count_maps = GetAnInt(pF);
                for (j = 0; j < pCar_spec->window_materials[i].count_maps; j++) {
                    GetAString(pF, s);
                    pCar_spec->window_materials[i].maps[j] = BrMapFind(s);
                }
            }
        }
    }
}

inline void C2_HOOK_FASTCALL TrashModelMaterialIdentifiers(tCar_spec* pCar_spec, tBrender_storage* pStorage) {
    int i;
    br_material* material;

    for (i = pCar_spec->old_material_count; i < pCar_spec->new_material_count && i < pStorage->materials_count; i++) {
        material = pStorage->materials[i];
        if (material->identifier != NULL && material->identifier[0] != '\0') {
            if (material->flags & BR_MATF_TWO_SIDED) {
                material->identifier[0] = 'D';
            } else {
                material->identifier[0] = 'S';
            }
            BrMaterialUpdate(material, BR_MATU_ALL);
        }
    }
}

inline void C2_HOOK_FASTCALL CentreModel(br_actor* pActor) {
    br_model* model;
    br_vector3 centre;
    int i;

    model = pActor->model;
    if (model == NULL) {
        return;
    }
    BrVector3Add(&centre, &model->bounds.min, &model->bounds.max);
    BrVector3Scale(&centre, &centre, 0.5f);
    if (Vector3IsZero(&centre)) {
        return;
    }
    BrVector3Accumulate(&pActor->t.t.translate.t, &centre);
    BrVector3Negate(&centre, &centre);
    for (i = 0; i < model->nvertices; i++) {
        BrVector3Accumulate(&model->vertices[i].p, &centre);
    }
    BrModelUpdate(model, BR_MODU_VERTEX_POSITIONS);
}

inline void C2_HOOK_FASTCALL PivotizeWheel(br_actor* pActor) {

    if (pActor->children == NULL) {
        return;
    }
    BrVector3Accumulate(&pActor->t.t.translate.t, &pActor->children->t.t.translate.t);
    BrVector3Set(&pActor->children->t.t.translate.t, 0.0f, 0.0f, 0.0f);
}

inline void C2_HOOK_FASTCALL SetUpGraphicalWheelStuff(tCar_spec* pCar_spec) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(pCar_spec->wheel_actors); i++) {
        if (pCar_spec->wheel_actors[i] != NULL) {
            CentreModel(pCar_spec->wheel_actors[i]);
        }
    }
    for (i = 0; i < (int)REC2_ASIZE(pCar_spec->pivot_actors); i++) {
        if (pCar_spec->pivot_actors[i] != NULL) {
            PivotizeWheel(pCar_spec->pivot_actors[i]);
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00488f70
// FUNCTION: CARMA2_SW 0x00486190
// FUNCTION: CARMA2_CHEAT 0x00489350
void C2_HOOK_FASTCALL LoadCar(const char* pCar_name, tDriver pDriver, tCar_spec* pCar_spec, int pOwner, const char* pDriver_name, tBrender_storage* pStorage_space) {
    tBrender_storage* old_storage;
    FILE* f;
    FILE* g;
    FILE* h;
    tPath_name the_path;
    char s[256];
    char car_path[256];
    char load_name[256];
    char load_directory[256];
    char actor_path[256];
    char* str;
    int i;
    int j;
    int k;
    int version;
    int old_model_count;
    int count_vertices;
    int vertex_index;
    int all_fire_zero;
    float temp_float;
    tTWTVFS twt;
    tCar_crush_buffer car_crush_buffer;
    br_model* model;
    br_material* car_material;
    v11group* group;
#ifdef REC2_SW
    int old_graf_spec_index;

    old_graf_spec_index = gGraf_spec_index;
    SwitchToLoresMode();
#endif

    memset(pCar_spec, 0, sizeof(tCar_spec));
    old_storage = gStorage_for_callbacks;
    gCurrent_car_spec = pCar_spec;
    if (pDriver == eDriver_local_human) {
        strcpy(gProgram_state.car_name, pCar_name);
    }
    strcpy(gCurrent_load_directory, "CARS");
    strcpy(gCurrent_load_name, pCar_name);
    gCurrent_load_name[strlen(gCurrent_load_name) - 4] = '\0';
    strcpy(load_directory, gCurrent_load_directory);
    strcpy(load_name, gCurrent_load_name);
    PathCat(car_path, gApplication_path, load_directory);
    PathCat(car_path, car_path, load_name);
    twt = OpenPackFileAndSetTiffLoading(car_path);
    pCar_spec->is_girl = 0;
    pCar_spec->driver = pDriver;
    pCar_spec->index = pOwner;
    if (pDriver == eDriver_local_human) {
        gFunk_groove_flags[0] = 1;
        gGroove_funk_offset = 0;
    } else {
        gGroove_funk_offset = -1;
        for (i = 1; i < (int)REC2_ASIZE(gFunk_groove_flags); i++) {
            if (!gFunk_groove_flags[i]) {
                pCar_spec->fg_index = i;
                gFunk_groove_flags[i] = 1;
                gGroove_funk_offset = GROOVE_FUNK_MAX_PER_CAR * i;
                break;
            }
        }
    }
    if (gGroove_funk_offset < 0) {
        FatalError(kFatalError_RanOutOfFunkGrooveSlotBunches);
    }
    if (strcmp(pCar_name, "STELLA.TXT") == 0) {
        pCar_spec->proxy_ray_distance = 6.0f;
    } else {
        pCar_spec->proxy_ray_distance = 0.0f;
    }

    PathCat(the_path, car_path, pCar_name);
    f = DRfopen(the_path, "rt");
    if (f == NULL) {
        FatalError(kFatalError_CannotLoadCarResolutionIndependentFile);
    }
    strcpy(the_path, car_path);
    PathCat(the_path, the_path, gGraf_specs[gGraf_spec_index].data_dir_name);
    PathCat(the_path, the_path, pCar_name);
    AllowOpenToFail();
    g = DRfopen(the_path, "rt");
    DoNotAllowOpenToFail();
    if (g == NULL) {
        PathCat(the_path, gApplication_path, "CARS");
        PathCat(the_path, the_path, gGraf_specs[gGraf_spec_index].data_dir_name);
        PathCat(the_path, the_path, gBasic_car_name);
        g = DRfopen(the_path, "rt");
        if (g == NULL) {
            FatalError(kFatalError_CannotOpenCarResolutionDependentFile);
        }
    }

    /* VERSION */
    GetALineAndDontArgue(f, s);
    str = strtok(s, "\t ,/");
    if (strcmp(str, "VERSION") == 0) {
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &version);
        GetAString(f, s);
    } else {
        version = 0;
    }
    if (strcmp(s, "BOY") == 0) {
        pCar_spec->is_girl = 0;
        GetAString(f, s);
    } else if (strcmp(s, "GIRL") == 0) {
        pCar_spec->is_girl = 1;
        GetAString(f, s);
    }
    /* Name of car */
    strcpy(pCar_spec->name, s);
    if (DRStricmp(s, pCar_name) != 0) {
        FatalError(kFatalError_FileIsCorrupted_S, pCar_name);
    }
    if (pDriver_name[0] != '\0') {
        memcpy(pCar_spec->driver_name, pDriver_name, sizeof(pCar_spec->driver_name));
        pCar_spec->driver_name[sizeof(pCar_spec->driver_name) - 1] = '\0';
    } else {
        strcpy(pCar_spec->driver_name, "X");
    }
    pCar_spec->can_be_stolen = 0;
    pCar_spec->has_been_stolen = 0;
    pCar_spec->knackered = 0;
    pCar_spec->time_last_hit = 0;
    pCar_spec->time_last_victim = 0;
    pCar_spec->disabled = 0;
    pCar_spec->active = 1;
    for (i = 0; i < (int)REC2_ASIZE(pCar_spec->power_up_levels); i++) {
        pCar_spec->power_up_levels[i] = gCurrent_APO_levels[i];
        pCar_spec->power_up_slots[i] = gCurrent_APO_potential_levels[i];
    }
    /* Softness factor */
    pCar_spec->softness_factor = GetAFloat(f);
    /* START OF DRIVABLE STUFF */
    GetALineAndDontArgue(f, s);
    if (pDriver == eDriver_local_human) {
        if (twt >= 0) {
            PackFileRevertTiffLoading();
        }
        for (i = 0; i < (int)REC2_ASIZE(pCar_spec->cockpit_images); i++) {
            /* Cockpit forward/left/right image file names */
            GetALineAndDontArgue(g, s);
            strtok(s, "\t ,/");
            pCar_spec->cockpit_images[i] = NULL;
            /* Left, top, right, bottom rendering coordinates */
            GetALineAndDontArgue(g, s);
            str = strtok(s, "\t ,/");
            sscanf(str, "%d", &pCar_spec->render_left[i]);
            str = strtok(NULL, "\t ,/");
            sscanf(str, "%d", &pCar_spec->render_top[i]);
            str = strtok(NULL, "\t ,/");
            sscanf(str, "%d", &pCar_spec->render_right[i]);
            str = strtok(NULL, "\t ,/");
            sscanf(str, "%d", &pCar_spec->render_bottom[i]);
            PossibleService();
        }
        /* Speedo (external) */
        LoadSpeedo(g, 0, pCar_spec);
        /* Speedo (internal) */
        GetALineAndDontArgue(g, s);
        PossibleService();
        /* Tacho (external) */
        LoadTacho(g, 0, pCar_spec);
        /* Tacho (internal) */
        GetALineAndDontArgue(g, s);
        PossibleService();
        /* Gear display (external) */
        LoadGear(g, 0, pCar_spec);
        /* Gear display (internal) */
        GetALineAndDontArgue(g, s);
        PossibleService();
        /* Number of hands frames */
        GetALineAndDontArgue(g, s);
        str = strtok(s, "\t ,/");
        sscanf(str, "%d", &pCar_spec->number_of_hands_images);
        for (i = 0; i < pCar_spec->number_of_hands_images; i++) {
            GetALineAndDontArgue(g, s);
            str = strtok(s, "\t ,/");
            sscanf(str, "%d", &pCar_spec->lhands_x[i]);
            str = strtok(NULL, "\t ,/");
            sscanf(str, "%d", &pCar_spec->lhands_y[i]);
            str = strtok(NULL, "\t ,/");
            pCar_spec->lhands_images[i] = LoadPixelmap(str);
            str = strtok(NULL, "\t ,/");
            sscanf(str, "%d", &pCar_spec->rhands_x[i]);
            str = strtok(NULL, "\t ,/");
            sscanf(str, "%d", &pCar_spec->rhands_y[i]);
            strtok(NULL, "\t ,/");
            PossibleService();
        }
        pCar_spec->red_line = 8000;
        /* Offset of the driver's head in 3D space */
        GetALineAndDontArgue(f, s);
        str = strtok(s, "\t ,/");
        sscanf(str, "%f", &pCar_spec->driver_x_offset);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%f", &pCar_spec->driver_y_offset);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%f", &pCar_spec->driver_z_offset);
        /* Angles to turn to make head go left and right */
        GetALineAndDontArgue(f, s);
        str = strtok(s, "\t ,/");
        sscanf(str, "%f", &pCar_spec->head_left_angle);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%f", &pCar_spec->head_right_angle);
        /* Offset of the mirror camera in 3D space, viewing angle of mirror */
        GetALineAndDontArgue(f, s);
        str = strtok(s, "\t ,/");
        sscanf(str, "%f", &pCar_spec->mirror_x_offset);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%f", &pCar_spec->mirror_y_offset);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%f", &pCar_spec->mirror_z_offset);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%f", &pCar_spec->rearview_camera_angle);
        /* Left, top, right, bottom of mirror */
        GetALineAndDontArgue(g, s);
        str = strtok(s, "\t ,/");
        sscanf(str, "%d", &pCar_spec->mirror_left);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->mirror_top);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->mirror_right);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->mirror_bottom);
        /* Left, top, right, bottom of pratcam */
        GetALineAndDontArgue(g, s);
        str = strtok(s, "\t ,/");
        sscanf(str, "%d", &pCar_spec->prat_left);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->prat_top);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->prat_right);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->prat_bottom);
        /* Pratcam border names (left, top, right, bottom) */
        GetALineAndDontArgue(f, s);
        PossibleService();
        str = strtok(s, "\t ,/");
        pCar_spec->prat_cam_left = LoadPixelmap(str);
        str = strtok(NULL, "\t ,/");
        pCar_spec->prat_cam_top = LoadPixelmap(str);
        str = strtok(NULL, "\t ,/");
        pCar_spec->prat_cam_right = LoadPixelmap(str);
        str = strtok(NULL, "\t ,/");
        pCar_spec->prat_cam_bottom = LoadPixelmap(str);
        PossibleService();
        for (i = 0; i < (int)REC2_ASIZE(pCar_spec->damage_units); i++) {
            if (i == eDamage_driver) {
                pCar_spec->damage_units[i].images = NULL;
            } else {
                /* Damage unit x, y, flash periods, image */
                GetALineAndDontArgue(g, s);
                str = strtok(s, "\t ,/");
                sscanf(str, "%d", &pCar_spec->damage_units[i].x_coord);
                str = strtok(NULL, "\t ,/");
                sscanf(str, "%d", &pCar_spec->damage_units[i].y_coord);
                for (k = 0; k < (int)REC2_ASIZE(pCar_spec->damage_units[i].periods); k++) {
                    str = strtok(NULL, "\t ,/");
                    sscanf(str, "%f", &temp_float);
                    pCar_spec->damage_units[i].periods[k] = (int)(1000.0 / temp_float * 0.5);
                }
                str = strtok(NULL, "\t ,/");
                pCar_spec->damage_units[i].images = LoadPixelmap(str);
                if (pCar_spec->damage_units[i].images == NULL) {
                    FatalError(kFatalError_CannotLoadDamageImage);
                }
            }
            pCar_spec->damage_units[i].damage_level = 0;
            PossibleService();
        }
        /* Damage display offsets and background */
        GetALineAndDontArgue(g, s);
        str = strtok(s, "\t ,/");
        sscanf(str, "%d", &pCar_spec->damage_x_offset);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->damage_y_offset);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->damage_background_x);
        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &pCar_spec->damage_background_y);
        str = strtok(NULL, "\t ,/");
        pCar_spec->damage_background = LoadPixelmap(str);
        /* Number of dimmed areas */
        pCar_spec->dim_count[0] = GetAnInt(g);
        for (i = 0; i < (int)REC2_ASIZE(pCar_spec->dim_count); i++) {
            for (j = 0; j < pCar_spec->dim_count[i]; j++) {
                GetFourInts(g,
                    &pCar_spec->dim_left[i][j],
                    &pCar_spec->dim_top[i][j],
                    &pCar_spec->dim_right[i][j],
                    &pCar_spec->dim_bottom[i][j]);
            }
        }
        PathCat(the_path, gApplication_path, gGraf_specs[gGraf_spec_index].data_dir_name);
        PathCat(the_path, the_path, "HEADUP.TXT");
        h = DRfopen(the_path, "rt");
        if (h == NULL) {
            FatalError(kFatalError_CannotOpenHeadupsFile);
        }
        PossibleService();
        LoadHeadups(h, 0, pCar_spec);
        LoadHeadups(h, 1, pCar_spec);
        PossibleService();
        PFfclose(h);
        AdjustCarCoordinates(&gProgram_state.current_car);
        AdjustRenderScreenSize();
        PossibleService();
        ReinitialiseRearviewCamera();
        /* END OF DRIVABLE STUFF */
        GetALineAndDontArgue(f, s);
        if (twt >= 0) {
            PackFileRerevertTiffLoading();
        }
    } else {
        do {
            GetALineAndDontArgue(f, s);
        } while (!PFfeof(f) && strcmp(s, "END OF DRIVABLE STUFF") != 0);
        pCar_spec->red_line = 8000;
    }
    PossibleService();
    /* Engine noise (normal, enclosed space, underwater) */
    GetThreeInts(f, &pCar_spec->engine_noises[0], &pCar_spec->engine_noises[1], &pCar_spec->engine_noises[2]);
    /* Can be stolen */
    GetAString(f, s);
    if (strcmp(s, "stealworthy") == 0) {
        pCar_spec->can_be_stolen = 1;
    } else {
        pCar_spec->can_be_stolen = 0;
    }
    /* Damage info for top, bottom, left, right, front and rear impacts */
    GetDamageProgram(f, pCar_spec, eImpact_top);
    GetDamageProgram(f, pCar_spec, eImpact_bottom);
    GetDamageProgram(f, pCar_spec, eImpact_left);
    GetDamageProgram(f, pCar_spec, eImpact_right);
    GetDamageProgram(f, pCar_spec, eImpact_front);
    GetDamageProgram(f, pCar_spec, eImpact_back);
    /* Grid image (opponent, frank, annie) */
    GetALineAndDontArgue(f, s);
    str = strtok(s, "\t ,/");
    strcpy(pCar_spec->grid_icon_names[0], str);
    str = strtok(NULL, "\t ,/");
    strcpy(pCar_spec->grid_icon_names[1], str);
    str = strtok(NULL, "\t ,/");
    strcpy(pCar_spec->grid_icon_names[2], str);
    pCar_spec->grid_icon_image = NULL;
    LoadAllImagesInDirectory(pStorage_space, car_path);
    LoadAllShadeTablesInDirectory(pStorage_space, car_path);
    LoadCarMaterials(pStorage_space, car_path, pCar_spec);
    old_model_count = pStorage_space->models_count;
    /* Number of extra levels of detail */
    GetALineAndDontArgue(f, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%d", &pCar_spec->count_detail_levels);
    pCar_spec->count_detail_levels++;
    if (pCar_spec->count_detail_levels > (int)REC2_ASIZE(pCar_spec->detail_levels)) {
        PDFatalError("Too many levels of detail");
    }
    pCar_spec->detail_levels[0] = 0.0f;
    for (i = 1; i < pCar_spec->count_detail_levels; i++) {
        /* min_dist_squared */
        pCar_spec->detail_levels[i] = GetAScalar(f);
    }
    LoadAllModelsInDirectory(pStorage_space, car_path);
    if (version > 0) {
        PossibleService();
        /* Crush data file (.WAM) */
        GetALineAndDontArgue(f, s);
        str = strtok(s, "\t ,/");
        PathCat(the_path, car_path, str);
        if (LoadCrushDataFile(&car_crush_buffer, the_path, pStorage_space, &pCar_spec->car_crush_spec)) {
            PathCat(the_path, car_path, pCar_name);
            strcpy(&the_path[strlen(the_path) - 3], "WAM");
            LoadCrushDataFile(&car_crush_buffer, the_path, pStorage_space, &pCar_spec->car_crush_spec);
        }
    }
    pCar_spec->car_master_actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    BrActorAdd(gNon_track_actor, pCar_spec->car_master_actor);
    if (pDriver == eDriver_local_human) {
        gPlayer_car_master_actor = pCar_spec->car_master_actor;
    }
    PathCat(actor_path, car_path, load_name);
    strcat(actor_path, ".ACT");
    pCar_spec->car_model_actor = BrActorLoad(actor_path);
    if (pCar_spec->car_model_actor == NULL) {
        FatalError(kFatalError_CannotLoadCarActor);
    }
    BrActorAdd(pCar_spec->car_master_actor, pCar_spec->car_model_actor);
    DRActorEnumRecurse(pCar_spec->car_model_actor, AllocateCarActorData, NULL);
    LinkCarModelsToActor(pCar_spec->car_model_actor,
        &pStorage_space->models[old_model_count],
        pStorage_space->models_count - old_model_count,
        pCar_spec->count_detail_levels);
    pCar_spec->shell_model = FindCarShellModel(&pStorage_space->models[old_model_count], pStorage_space->models_count - old_model_count);
    pCar_spec->car_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    if (pCar_spec->car_model_actor->user == NULL || ((tUser_crush_data*)pCar_spec->car_model_actor->user)->models[0] == NULL) {
        PDFatalError("Can't find main car model");
    }
    pCar_spec->car_actor->model = ((tUser_crush_data*)pCar_spec->car_model_actor->user)->models[0];
    BrMatrix34Copy(&pCar_spec->car_actor->t.t.mat, &pCar_spec->car_model_actor->t.t.mat);
    if (version > 0) {
        LinkCarCrushDatas(pCar_spec->car_model_actor, &car_crush_buffer);
    }
    DRActorEnumRecurse(pCar_spec->car_model_actor, AllocateCarModelData, pCar_spec);
    PossibleService();
    for (i = old_model_count; i < pStorage_space->models_count; i++) {
        SetModelFlags(pStorage_space->models[i], pOwner);
    }
    /* Name of reflective screen material (or none if non-reflective) */
    GetAString(f, s);
    if (version > 1) {
        /* Percentage transparency of windscreen */
        GetAnInt(f);
    }
    /* Number of steerable wheels */
    GetALineAndDontArgue(f, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%d", &pCar_spec->number_of_steerable_wheels);
    for (i = 0; i < pCar_spec->number_of_steerable_wheels; i++) {
        /* GroovyFunkRef of steerable wheel */
        GetALineAndDontArgue(f, s);
        str = strtok(s, "\t ,/");
        sscanf(str, "%d", &pCar_spec->steering_ref[i]);
        AddRefOffset(&pCar_spec->steering_ref[i]);
    }
    /* Left-front suspension parts GroovyFunkRef */
    GetALineAndDontArgue(f, s);
    str = strtok(s, "\t ,/");
    for (i = 0; i < (int)REC2_ASIZE(pCar_spec->lf_sus_ref); i++) {
        sscanf(str, "%d", &pCar_spec->lf_sus_ref[i]);
        AddRefOffset(&pCar_spec->lf_sus_ref[i]);
        str = strtok(NULL, "\t ,/");
    }
    PossibleService();
    /* Right-front suspension parts GroovyFunkRef */
    GetALineAndDontArgue(f, s);
    str = strtok(s, "\t ,/");
    for (i = 0; i < (int)REC2_ASIZE(pCar_spec->rf_sus_ref); i++) {
        sscanf(str, "%d", &pCar_spec->rf_sus_ref[i]);
        AddRefOffset(&pCar_spec->rf_sus_ref[i]);
        str = strtok(NULL, "\t ,/");
    }
    /* Left-rear suspension parts GroovyFunkRef */
    GetALineAndDontArgue(f, s);
    str = strtok(s, "\t ,/");
    for (i = 0; i < (int)REC2_ASIZE(pCar_spec->lr_sus_ref); i++) {
        sscanf(str, "%d", &pCar_spec->lr_sus_ref[i]);
        AddRefOffset(&pCar_spec->lr_sus_ref[i]);
        str = strtok(NULL, "\t ,/");
    }
    /* Right-rear suspension parts GroovyFunkRef */
    GetALineAndDontArgue(f, s);
    str = strtok(s, "\t ,/");
    for (i = 0; i < (int)REC2_ASIZE(pCar_spec->rr_sus_ref); i++) {
        sscanf(str, "%d", &pCar_spec->rr_sus_ref[i]);
        AddRefOffset(&pCar_spec->rr_sus_ref[i]);
        str = strtok(NULL, "\t ,/");
    }
    /* Driven wheels GroovyFunkRefs (for spinning) */
    GetFourInts(f,
        &pCar_spec->driven_wheels_spin_ref_1,
        &pCar_spec->driven_wheels_spin_ref_2,
        &pCar_spec->driven_wheels_spin_ref_3,
        &pCar_spec->driven_wheels_spin_ref_4);
    AddRefOffset(&pCar_spec->driven_wheels_spin_ref_1);
    AddRefOffset(&pCar_spec->driven_wheels_spin_ref_2);
    AddRefOffset(&pCar_spec->driven_wheels_spin_ref_3);
    AddRefOffset(&pCar_spec->driven_wheels_spin_ref_4);
    PossibleService();
    /* Non-driven wheels GroovyFunkRefs (for spinning) */
    GetFourInts(f,
        &pCar_spec->non_driven_wheels_spin_ref_1,
        &pCar_spec->non_driven_wheels_spin_ref_2,
        &pCar_spec->non_driven_wheels_spin_ref_3,
        &pCar_spec->non_driven_wheels_spin_ref_4);
    AddRefOffset(&pCar_spec->non_driven_wheels_spin_ref_1);
    AddRefOffset(&pCar_spec->non_driven_wheels_spin_ref_2);
    AddRefOffset(&pCar_spec->non_driven_wheels_spin_ref_3);
    AddRefOffset(&pCar_spec->non_driven_wheels_spin_ref_4);
    /* Driven wheels diameter */
    GetALineAndDontArgue(f, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%f", &temp_float);
    pCar_spec->driven_wheels_circum = (float)(temp_float * 2.0f * REC2_PI);
    /* Non-driven wheels diameter */
    GetALineAndDontArgue(f, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%f", &temp_float);
    pCar_spec->non_driven_wheels_circum = (float)(temp_float * 2.0f * REC2_PI);
    if (pDriver != eDriver_local_human) {
        pCar_spec->car_model_variable = 1;
    } else {
        pCar_spec->car_model_variable = 0;
    }
    PossibleService();
    /* START OF FUNK */
    GetALineAndDontArgue(f, s);
    AddFunkotronics(f, pOwner, gGroove_funk_offset, &car_crush_buffer);
    PossibleService();
    for (i = 0; i < (int)REC2_ASIZE(gWheel_actor_names); i++) {
        pCar_spec->wheel_actors[i] = DRActorFindRecurse(pCar_spec->car_master_actor, gWheel_actor_names[i]);
    }
    for (i = 0; i < (int)REC2_ASIZE(gPivot_actor_names); i++) {
        pCar_spec->pivot_actors[i] = DRActorFindRecurse(pCar_spec->car_master_actor, gPivot_actor_names[i]);
    }
    SetUpGraphicalWheelStuff(pCar_spec);
    /* START OF GROOVE */
    GetALineAndDontArgue(f, s);
    AddGroovidelics(f, pOwner, pCar_spec->car_master_actor, gGroove_funk_offset, 1);
    if (version == 0) {
        do {
            str = GetALineAndDontArgue(f, s);
        } while (str != NULL && strcmp("START OF MECHANICS STUFF", s) != 0);
        if (str == NULL) {
            PDFatalError("Can't find old end of crush data comment");
        }
    } else {
        /* START OF MECHANICS STUFF version 1 */
        GetALineAndDontArgue(f, s);
    }
    PossibleService();
    NewReadMechanicsData(f, pCar_spec, s);
    PossibleService();
    /* Materials for shrapnel */
    ReadShrapnelMaterials(f, pCar_spec);

    model = pCar_spec->car_actor->model;
    count_vertices = 0;
    for (i = 0; i < ((v11model*)model->prepared)->ngroups; i++) {
        count_vertices += ((v11model*)model->prepared)->groups[i].nvertices;
    }
    all_fire_zero = 1;
    /* Damage vertices fire points */
    for (i = 0; i < (int)REC2_ASIZE(pCar_spec->fire_vertex); i++) {
        pCar_spec->fire_vertex[i] = GetAnInt(f);
        if (pCar_spec->fire_vertex[i] >= count_vertices) {
            pCar_spec->fire_vertex[i] = 0;
        }
        if (pCar_spec->fire_vertex[i] != 0) {
            all_fire_zero = 0;
        }
        vertex_index = 0;
        for (j = 0; j < ((v11model*)model->prepared)->ngroups; j++) {
            group = &((v11model*)model->prepared)->groups[j];
            for (k = 0; k < group->nvertices; k++) {
                if (group->vertex_user[k] == pCar_spec->fire_vertex[i]) {
                    pCar_spec->fire_vertex[i] = vertex_index;
                    j = ((v11model*)model->prepared)->ngroups;
                    break;
                }
                vertex_index++;
            }
        }
    }
    if (all_fire_zero) {
        for (i = 0; i < (int)REC2_ASIZE(pCar_spec->fire_vertex); i++) {
            pCar_spec->fire_vertex[i] = IRandomBetween(0, count_vertices - 1);
        }
    }
    ReadCarKeywordData(pCar_spec, f);
    PFfclose(f);
    PFfclose(g);
    gCurrent_car_spec = NULL;
    pCar_spec->field_0x18c8 = 0;
    LinkCarActorsToGroovidelics(pCar_spec->car_model_actor);
    CreateDefaultCrushData(pCar_spec->car_model_actor, pCar_spec);
    InitPhysModCrushData(pCar_spec);
    ClosePackFileAndSetTiffLoading(twt);
    car_material = BrMaterialAllocate("PorterIsAWxnkxr");
    if (AddMaterialToStorage(pStorage_space, car_material) == eStorage_not_enough_room) {
        FatalError(kFatalError_InsufficientMaterialSlots);
    }
    BrMaterialAdd(car_material);
    pCar_spec->car_master_actor->material = car_material;
    AutoFogificateMaterials(kRendererShadingType_Specular);
    TrashModelMaterialIdentifiers(pCar_spec, pStorage_space);
    gStorage_for_callbacks = old_storage;
#ifdef REC2_SW
    if (old_graf_spec_index != 0) {
        SwitchToHiresMode();
    }
#endif
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x0048c150
// FUNCTION: CARMA2_SW 0x00489390
// FUNCTION: CARMA2_CHEAT 0x0048c530
void C2_HOOK_FASTCALL LoadHeadupImages(void) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gHeadup_image_info); i++) {
        PossibleService();
        if (gHeadup_image_info[i].avail == eNet_or_otherwise
                || (gHeadup_image_info[i].avail == eNot_net && gNet_mode == eNet_mode_none)
                || (gHeadup_image_info[i].avail == eNet_only && gNet_mode != eNet_mode_none)) {
            gHeadup_images[i] = LoadPixelmap(gHeadup_image_info[i].name);
            BRPM_convert(gHeadup_images[i], gBack_screen->type);
        } else {
            gHeadup_images[i] = NULL;
        }
    }
}

inline FILE* C2_HOOK_FASTCALL OpenRaceFile(void) {
    FILE* f;
    tPath_name the_path;

    PathCat(the_path, gApplication_path, gRaces_file_names[gCurrent_race_file_index]);
    f = DRfopen(the_path, "rt");
    if (f == NULL) {
        FatalError(kFatalError_CannotOpenRacesFile);
    }
    return f;
}

// FUNCTION: CARMA2_HW 0x0048c1c0
// FUNCTION: CARMA2_SW 0x00489400
// FUNCTION: CARMA2_CHEAT 0x0048c5a0
void C2_HOOK_FASTCALL LoadRaces(tRace_list_spec* pRace_list, int* pCount, int pRace_type_index) {
    FILE* f;
    br_scalar opponent_count_first_race;
    br_scalar opponent_count_last_race;
    br_scalar opponent_softness_first_race;
    br_scalar opponent_hardness_first_race;
    br_scalar opponent_softness_last_race;
    br_scalar opponent_hardness_last_race;
    br_scalar opponent_nastiness_first_race;
    br_scalar opponent_nastiness_last_race;
    tTWTVFS twt;
    int powerup_exclusions[50];
    tRace_group_spec* current_group;
    br_scalar factor;
    br_scalar softness;
    br_scalar hardness;
    int hardness_oppo;
    int count_opponents;
    int last_race;
    int i;
    int j;
    char s[256];
    char* str;

    C2_HOOK_BUG_ON(sizeof(tRace_list_spec) != 0x244);
    C2_HOOK_BUG_ON(sizeof(tRace_group_spec) != 12);

    if (!gApplicationDataTwtMounted) {
        twt = OpenPackFileAndSetTiffLoading(gApplication_path);
    }
    gCurrent_race_file_index = pRace_type_index + 1;
    f = OpenRaceFile();
    GetAnInt(f);
    gDev_initial_race = 0;
    /* Default number of opponents in first race */
    opponent_count_first_race = GetAScalar(f);
    /* Default number of opponents in last race */
    opponent_count_last_race = GetAScalar(f);
    /* Softness,hardest rank of opponents in first race */
    GetPairOfFloats(f, &opponent_softness_first_race, &opponent_hardness_first_race);
    /* Softness,hardest rank of opponents in last race */
    GetPairOfFloats(f, &opponent_softness_last_race, &opponent_hardness_last_race);
    /* Opponent nastiness influencer for first race */
    opponent_nastiness_first_race = GetAScalar(f);
    /* Opponent nastiness influencer for last race */
    opponent_nastiness_last_race = GetAScalar(f);
    gCountRaceGroups = 0;
    i = 0;
    do {
        GetALineAndDontArgue(f, pRace_list[i].name);
        if (strcmp(pRace_list[i].name, "END") == 0) {
            last_race = 1;
        } else {
            /* Text file name */
            GetAString(f, pRace_list[i].file_name);
            /* Name of interface element */
            GetAString(f, pRace_list[i].interface_name);
            /* Number of opponents (-1 = use default) */
            pRace_list[i].count_opponents = GetAnInt(f);
            /* Number of explicit opponents */
            pRace_list[i].count_explicit_opponents = GetAnInt(f);
            for (j = 0; j < pRace_list[i].count_explicit_opponents; j++) {
                pRace_list[i].explicit_opponents[j] = GetAnInt(f);
            }
            /* Opponent nastiness level (-1 = use default) */
            pRace_list[i].opponent_nastiness_level = GetAScalar(f);
            /* Powerup exclusions */
            GetALineAndDontArgue(f, s);
            str = strtok(s, "\t ,/");
            for (j = 0; str != NULL; ) {
                sscanf(str, "%d", &powerup_exclusions[j]);
                if (powerup_exclusions[j] < 0) {
                    break;
                }
                j++;
                str = strtok(NULL, "\t ,/");
            }
            pRace_list[i].count_powerup_exclusions = j;
            if (j != 0) {
                pRace_list[i].powerup_exclusions = BrMemAllocate(j * sizeof(int), kMem_misc);
                memcpy(pRace_list[i].powerup_exclusions, powerup_exclusions, j * sizeof(int));
            }
            /* Disable time awards */
            pRace_list[i].no_time_awards = GetAnInt(f);
            /* Boundary race (mission) */
            pRace_list[i].is_boundary = GetAnInt(f);
            if (pRace_list[i].is_boundary) {
                gCountRaceGroups++;
            }
            /* Race type (0 = Carma1, 1 = Cars, 2 = Peds, 3 = Checkpoints, 4 = Smash, 5 = smash'n'ped) */
            pRace_list[i].race_type = GetAnInt(f);
            /* Initial timer count for each skill level */
            GetThreeInts(f, &pRace_list[i].initial_timer[0], &pRace_list[i].initial_timer[1], &pRace_list[i].initial_timer[2]);
            switch (pRace_list[i].race_type) {
            case kRaceType_Carma1:
                /* # laps */
                pRace_list[i].count_laps = GetAnInt(f);
                break;
            case kRaceType_Cars:
                /* Number of opponents that must be killed (-1 means all) */
                pRace_list[i].options.cars.count_opponents = GetAnInt(f);
                for (j = 0; j < pRace_list[i].options.cars.count_opponents; j++) {
                    pRace_list[i].options.cars.opponents[j] = GetAnInt(f);
                }
                break;
            case kRaceType_Peds:
                /* Number of ped groups (-1 means all) */
                pRace_list[i].options.peds.count_ped_groups = GetAnInt(f);
                for (j = 0; j < pRace_list[i].options.peds.count_ped_groups; j++) {
                    pRace_list[i].options.peds.ped_groups[j] = GetAnInt(f);
                }
                break;
            case kRaceType_Checkpoints:
                /* # laps */
                pRace_list[i].count_laps = GetAnInt(f);
                break;
            case kRaceType_Smash:
                /* Smash variable number */
                pRace_list[i].options.smash.var_smash_number = GetAnInt(f);
                /* Smash variable target */
                pRace_list[i].options.smash.var_smash_target = GetAnInt(f);
                break;
            case kRaceType_SmashNPed:
                /* Smash variable number */
                pRace_list[i].options.smash_and_peds.var_smash_number = GetAnInt(f);
                /* Smash variable target */
                pRace_list[i].options.smash_and_peds.var_smash_target = GetAnInt(f);
                /* Ped group index for required extra kills */
                pRace_list[i].options.smash_and_peds.ped_group_index = GetAnInt(f);
                break;
            default:
                break;
            }
            /* Race completed bonus for each skill level (all laps raced or target met) */
            GetThreeInts(f, &pRace_list[i].completion_bonus[0], &pRace_list[i].completion_bonus[1], &pRace_list[i].completion_bonus[2]);
            if (pRace_list[i].race_type == kRaceType_Carma1) {
                /* Race completed bonus (all peds killed) for each skill level */
                GetThreeInts(f, &pRace_list[i].completion_bonus_peds[0], &pRace_list[i].completion_bonus_peds[1], &pRace_list[i].completion_bonus_peds[2]);
                /* Race completed bonus (all oppos wasted) for each skill level */
                GetThreeInts(f, &pRace_list[i].completion_bonus_opponents[0], &pRace_list[i].completion_bonus_opponents[1], &pRace_list[i].completion_bonus_opponents[2]);
            }
            /* Race description */
            GetALineAndDontArgue(f, pRace_list[i].description);
            if (DRStricmp(pRace_list[i].description, "none") == 0) {
                pRace_list[i].description[0] = '\0';
            }
            /* Expansion */
            pRace_list[i].expansion = GetAnInt(f) & 0x1;
            if (pRace_type_index < 0 || pRace_list[i].race_type == kRaceType_Carma1) {
                i++;
            }
            last_race = 0;
        }
    } while (!last_race);
    *pCount = i;
    PFfclose(f);
    if (gRace_groups != NULL) {
        BrMemFree(gRace_groups);
    }
    gRace_groups = BrMemAllocate((gCountRaceGroups == 0 ? 1 : gCountRaceGroups) * sizeof(tRace_group_spec), kMem_misc);
    gRace_groups[0].count_races = 0;
    gRace_groups[0].races = pRace_list;
    current_group = &gRace_groups[0];
    for (i = 0; i < *pCount; i++) {
        if (pRace_list[i].opponent_nastiness_level <= 0.0f) {
            pRace_list[i].opponent_nastiness_level = (br_scalar)((br_scalar)i / ((br_scalar)*pCount - 1.0)
                * (opponent_nastiness_last_race - opponent_nastiness_first_race)
                + opponent_nastiness_first_race);
        }
        count_opponents = pRace_list[i].count_opponents;
        if (count_opponents < 0) {
            count_opponents = (int)((br_scalar)i / ((br_scalar)*pCount - 1.0)
                * (opponent_count_last_race - opponent_count_first_race)
                + opponent_count_first_race);
        }
        pRace_list[i].count_opponents = 0;
        if (pRace_list[i].count_explicit_opponents < count_opponents) {
            factor = (br_scalar)((br_scalar)i / ((br_scalar)*pCount - 1.0));
            softness = factor * (opponent_softness_last_race - opponent_softness_first_race) + opponent_softness_first_race;
            hardness = factor * (opponent_hardness_last_race - opponent_hardness_first_race) + opponent_hardness_first_race - softness;
            for (j = pRace_list[i].count_explicit_opponents; j < count_opponents; j++) {
                hardness_oppo = (int)((br_scalar)(j - pRace_list[i].count_explicit_opponents)
                    / ((br_scalar)(count_opponents - pRace_list[i].count_explicit_opponents) - 1.0)
                    * hardness
                    + softness);
                if (hardness_oppo < 1) {
                    pRace_list[i].explicit_opponents[j] = -1;
                } else if (hardness_oppo > 5) {
                    pRace_list[i].explicit_opponents[j] = -5;
                } else {
                    pRace_list[i].explicit_opponents[j] = -hardness_oppo;
                }
            }
        } else {
            pRace_list[i].count_explicit_opponents = count_opponents;
        }
        pRace_list[i].count_explicit_opponents = count_opponents;
        pRace_list[i].group = current_group;
        if (pRace_list[i].is_boundary) {
            current_group->mission = &pRace_list[i];
            current_group++;
            if (current_group - gRace_groups < gCountRaceGroups) {
                current_group->count_races = 0;
                current_group->races = &pRace_list[i + 1];
            }
        } else {
            current_group->count_races++;
        }
    }
    gCurrent_race_group = gRace_groups;
    if (!gApplicationDataTwtMounted) {
        ClosePackFileAndSetTiffLoading(twt);
    }
}

// FUNCTION: CARMA2_HW 0x0048c860
// FUNCTION: CARMA2_SW 0x00489aa0
// FUNCTION: CARMA2_CHEAT 0x0048cc40
void C2_HOOK_FASTCALL LoadRaceInfo(int pRace_index, tRace_info* pRace_info) {
    int i;

    C2_HOOK_BUG_ON(REC2_ASIZE(pRace_info->initial_timer) != 3);

    pRace_info->index = pRace_index;
    pRace_info->race_spec = &gRace_list[pRace_index];
    if (gNet_mode == eNet_mode_none) {
        pRace_info->number_of_racers = pRace_info->race_spec->count_explicit_opponents;
    }
    pRace_info->total_laps = pRace_info->race_spec->count_laps;
    for (i = 0; i < (int)REC2_ASIZE(pRace_info->initial_timer); i++) {
        pRace_info->initial_timer[i] = pRace_info->race_spec->initial_timer[i];
        pRace_info->completion_bonus[i] = pRace_info->race_spec->completion_bonus[i];
        pRace_info->completion_bonus_peds[i] = pRace_info->race_spec->completion_bonus_peds[i];
        pRace_info->completion_bonus_opponents[i] = pRace_info->race_spec->completion_bonus_opponents[i];
    }
}

// FUNCTION: CARMA2_HW 0x0048c920
// FUNCTION: CARMA2_SW 0x00489b60
void C2_HOOK_FASTCALL FUN_0048c920(void) {
    /* Unused */
}

// FUNCTION: CARMA2_HW 0x0048c930
// FUNCTION: CARMA2_SW 0x00489b70
// FUNCTION: CARMA2_CHEAT 0x0048cd10
void C2_HOOK_FASTCALL LoadOpponents(void) {
    FILE* f;
    tPath_name the_path;
    int i;
    int j;
    int k;
    char s[256];
    char* str;
    tText_chunk* the_chunk;

    C2_HOOK_BUG_ON(sizeof(tOpponent) != 0x1c0);
    C2_HOOK_BUG_ON(sizeof(tText_chunk) != 52);
    C2_HOOK_BUG_ON(REC2_ASIZE(gNet_avail_names) != 4);

    PathCat(the_path, gApplication_path, "OPPONENT.TXT");
    f = DRfopen(the_path, "rt");
    if (f == NULL) {
        FatalError(kFatalError_CannotOpenOpponentsFile);
    }
    GetALineAndDontArgue(f, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%d", &gNumber_of_racers);
    gOpponents = BrMemAllocate(sizeof(tOpponent) * gNumber_of_racers, kMem_oppo_array);

    for (i = 0; i < gNumber_of_racers; i++) {
        PossibleService();
        GetALineAndDontArgue(f, gOpponents[i].name);
        if (strcmp(gOpponents[i].name, "END") == 0) {
            FatalError(kFatalError_OpponentCountMismatchesActualNumberOfOpponents);
        }
        GetALineAndDontArgue(f, s);
        strcpy(gOpponents[i].abbrev_name, strtok(s, "\t ,/"));
        GetALineAndDontArgue(f, gOpponents[i].car_name);
        /* Strength rating (1-5) */
        gOpponents[i].strength_rating = GetAnInt(f);
        /* Cost to buy it */
        gOpponents[i].price = GetAnInt(f);
        /* Network availability ('eagle', or 'all') */
        gOpponents[i].network_availability = GetALineAndInterpretCommand(f, gNet_avail_names, REC2_ASIZE(gNet_avail_names));

        gOpponents[i].mug_shot_image_data = NULL;
        gOpponents[i].grid_icon_image = NULL;
        gOpponents[i].stolen_car_image_data = NULL;

        /* vehicle filename */
        GetALineAndDontArgue(f, s);
        strcpy(gOpponents[i].car_file_name, strtok(s, "\t ,/"));

        /* vehicle description */
        GetALineAndDontArgue(f, gOpponents[i].line1_topspeed);
        GetALineAndDontArgue(f, gOpponents[i].line2_weight);
        GetALineAndDontArgue(f, gOpponents[i].line3_acceleration);
        GetALineAndDontArgue(f, gOpponents[i].line4_description);

        gOpponents[i].text_chunk_count = 0;
        gOpponents[i].text_chunks = BrMemAllocate(sizeof(tText_chunk) * gOpponents[i].text_chunk_count, kMem_oppo_text_chunk);
        for (j = 0, the_chunk = gOpponents[i].text_chunks; j < gOpponents[i].text_chunk_count; j++, the_chunk++) {
            PossibleService();
            GetPairOfInts(f, &the_chunk->x_coord, &the_chunk->y_coord);
            GetPairOfInts(f, &the_chunk->frame_cue, &the_chunk->frame_end);
            the_chunk->line_count = GetAnInt(f);
            while (the_chunk->line_count > (int)REC2_ASIZE(the_chunk->text)) {
                the_chunk->line_count--;
                GetALineAndDontArgue(f, s);
            }
            for (k = 0; k < the_chunk->line_count; k++) {
                GetALineAndDontArgue(f, s);
                the_chunk->text[k] = BrMemAllocate(strlen(s) + 1, kMem_oppo_text_str);
                strcpy(the_chunk->text[k], s);
            }
        }
        gOpponents[i].dead = 0;
        InitOpponentPsyche(i);
    }
    GetALineAndDontArgue(f, s);
    if (strcmp(s, "END") != 0) {
        FatalError(kFatalError_OpponentCountMismatchesActualNumberOfOpponents);
    }
    PFfclose(f);
}

// FUNCTION: CARMA2_HW 0x0048cd80
// FUNCTION: CARMA2_SW 0x00489fc0
// FUNCTION: CARMA2_CHEAT 0x0048d160
void C2_HOOK_FASTCALL AboutToLoadFirstCar(void) {

    InitFunkGrooveFlags();
    gGroove_funk_offset = 0;
}

// FUNCTION: CARMA2_HW 0x0048cda0
// FUNCTION: CARMA2_SW 0x00489fe0
// FUNCTION: CARMA2_CHEAT 0x0048d180
void C2_HOOK_FASTCALL LoadOpponentsCars(tRace_info* pRace_info) {
    int i;
    int j;
    tOpp_spec* opponent;
    int sod_counter;
    char buffer[256];

    C2_HOOK_BUG_ON(sizeof(tCar_spec) != 6500);

    sod_counter = 0;
    if (gNet_mode == eNet_mode_none) {
        AboutToLoadFirstCar();
        PrintMemoryDump(0, "JUST BEFORE LOADING YOUR CAR");
        LoadCar(gOpponents[gProgram_state.current_car_index].car_file_name, eDriver_local_human, &gProgram_state.current_car, 0, gProgram_state.player_name, &gOur_car_storage_space);
        SetCarStorageTexturingLevel(&gOur_car_storage_space, GetCarTexturingLevel(), eCTL_full);
        PrintMemoryDump(0, "IMMEDIATELY AFTER LOADING YOUR CAR");
    }

    gGroove_funk_offset = GROOVE_FUNK_MAX_PER_CAR;
    gCount_opponents = 0;
    if (gNet_mode == eNet_mode_none) {
        for (i = 0; i < pRace_info->number_of_racers; i++) {
            opponent = &pRace_info->opponent_list[i];
            PossibleService();
            if (opponent->index >= 0) {
                opponent->car_spec = BrMemAllocate(sizeof(tCar_spec), kMem_oppo_car_spec);
                if (DRStricmp("MAX DAMAGE", gOpponents[opponent->index].name) == 0) {
                    sod_counter++;
                    sprintf(buffer, "POOR SOD %d", sod_counter);
                    LoadCar(gOpponents[opponent->index].car_file_name, eDriver_oppo, opponent->car_spec, opponent->index, buffer, &gTheir_cars_storage_space);
                } else {
                    LoadCar(gOpponents[opponent->index].car_file_name, eDriver_oppo, opponent->car_spec, opponent->index, gOpponents[opponent->index].name, &gTheir_cars_storage_space);
                }
                PrintMemoryDump(0, "IMMEDIATELY AFTER LOADING AN OPPONENT");
            }
            if (gCurrent_race.race_spec->race_type == kRaceType_Cars) {
                if (gCurrent_race.race_spec->options.cars.count_opponents < 0) {
                    gCount_opponents++;
                    opponent->car_spec->is_race_goal = 1;
                } else {
                    for (j = 0; j < gCurrent_race.race_spec->options.cars.count_opponents; j++) {
                        if (opponent->index == gCurrent_race.race_spec->options.cars.opponents[j]) {
                            gCount_opponents++;
                            opponent->car_spec->is_race_goal = 1;
                            break;
                        }
                    }
                }
            }
        }
        SetCarStorageTexturingLevel(&gTheir_cars_storage_space, GetCarTexturingLevel(), eCTL_full);
    }
}

// FUNCTION: CARMA2_HW 0x0048cfc0
// FUNCTION: CARMA2_SW 0x0048a200
// FUNCTION: CARMA2_CHEAT 0x0048d3a0
void C2_HOOK_FASTCALL LoadMiscStrings(void) {
    int i;
    FILE *f;
    char s[256];
    tPath_name the_path;

    if (gPedTextTxtPath == NULL) {
        SetDefaultTextFileName();
    }
    PathCat(the_path, gApplication_path, gPedTextTxtPath);
    f = DRfopen(the_path, "rt");
    if (f == NULL) {
        FatalError(kFatalError_CannotOpenTEXT_TXT);
    }
    for (i = 0; i < (int)REC2_ASIZE(gMisc_strings); i++) {
        if (PFfeof(f)) {
            break;
        }
        GetALineAndDontArgue(f, s);
        gMisc_strings[i] = BrMemAllocate(strlen(s) + 1, kMem_misc_string);
        strcpy(gMisc_strings[i], s);
    }
    // Thousands delimiter
    gMisc_strings[294][1] = '\0';
    if (gMisc_strings[294][0] == 'C') {
        gMisc_strings[294][0] = ',';
    } else if (gMisc_strings[294][0] == 'P') {
        gMisc_strings[294][0] = '.';
    } else if (gMisc_strings[294][0] == 'S') {
        gMisc_strings[294][0] = ' ';
    }
    PFfclose(f);
}

// FUNCTION: CARMA2_HW 0x0048d0e0
// FUNCTION: CARMA2_SW 0x0048a320
// FUNCTION: CARMA2_CHEAT 0x0048d4c0
void C2_HOOK_FASTCALL FillInRaceInfo(tRace_info* pThe_race) {

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tProgram_state, track_file_name, 0x1a1e);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tRace_info, race_spec, 0x98);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tRace_list_spec, file_name, 0x60);

    strcpy(gProgram_state.track_file_name, pThe_race->race_spec->file_name);
}

// FUNCTION: CARMA2_HW 0x0048d110
// FUNCTION: CARMA2_SW 0x0048a350
// FUNCTION: CARMA2_CHEAT 0x0048d4f0
void C2_HOOK_FASTCALL ReadNetworkSettings(FILE* pF, tNet_game_options* pOptions) {

    pOptions->enable_text_messages = GetAnInt(pF);
    pOptions->show_players_on_map = GetAnInt(pF);
    pOptions->show_powerups_on_map = GetAnInt(pF);
    pOptions->powerup_respawn = GetAnInt(pF);
    pOptions->waste_to_transfer = GetAnInt(pF);
    pOptions->open_game = GetAnInt(pF);
    pOptions->grid_start = GetAnInt(pF);
    pOptions->race_sequence_type = GetAnInt(pF);
    pOptions->random_car_choice = GetAnInt(pF);
    pOptions->car_choice = GetAnInt(pF);
    pOptions->starting_credits = GetAnInt(pF);
    pOptions->starting_target = GetAnInt(pF);
}

// FUNCTION: CARMA2_HW 0x0048d7d0
// FUNCTION: CARMA2_SW 0x0048aa10
// FUNCTION: CARMA2_CHEAT 0x0048dbb0
int C2_HOOK_FASTCALL PrintNetOptions(FILE* pF, int pIndex) {

    fprintf(pF, "NETSETTINGS %d\n\n", pIndex);
    fprintf(pF, "%d // Allow the sending of Abuse-o-Matic(tm) text messages\n", gNet_settings[pIndex].enable_text_messages);
    fprintf(pF, "%d // Show cars on map\n", gNet_settings[pIndex].show_players_on_map);
    fprintf(pF, "%d // Show pickups on map\n", gNet_settings[pIndex].show_powerups_on_map);
    fprintf(pF, "%d // Pickup respawn\n", gNet_settings[pIndex].powerup_respawn);
    fprintf(pF, "%d // Waste to transfer\n", gNet_settings[pIndex].waste_to_transfer);
    fprintf(pF, "%d // Open game\n", gNet_settings[pIndex].open_game);
    fprintf(pF, "%d // Grid start\n", gNet_settings[pIndex].grid_start);
    fprintf(pF, "%d // Race order\n", gNet_settings[pIndex].race_sequence_type);
    fprintf(pF, "%d // Auto-goody\n", gNet_settings[pIndex].random_car_choice);
    fprintf(pF, "%d // Car choice mode\n", gNet_settings[pIndex].car_choice);
    fprintf(pF, "%d // Starting credits\n\n", gNet_settings[pIndex].starting_credits);
    fprintf(pF, "%d // Target\n\n", gNet_settings[pIndex].starting_target);
    return 0;
}

// FUNCTION: CARMA2_HW 0x0048d190
// FUNCTION: CARMA2_SW 0x0048a3d0
// FUNCTION: CARMA2_CHEAT 0x0048d570
int C2_HOOK_FASTCALL SaveOptions(void) {
    tPath_name the_path;
    FILE* f;

    PathCat(the_path, gApplication_path, "OPTIONS.TXT");
    PDFileUnlock(the_path);
    f = DRfopen(the_path, "wt");
    if (f == NULL) {
        return 0;
    }
    if (fprintf(f, "YonFactor %f\n", GetYonFactor()) < 0
        || fprintf(f, "SkyTextureOn %d\n", GetSkyTextureOn()) < 0
        || fprintf(f, "CarTexturingLevel %d\n", GetCarTexturingLevel()) < 0
        || fprintf(f, "RoadTexturingLevel %d\n", GetRoadTexturingLevel()) < 0
        || fprintf(f, "WallTexturingLevel %d\n", GetWallTexturingLevel()) < 0
        || fprintf(f, "ShadowLevel %d\n", GetShadowLevel()) < 0
        || fprintf(f, "DepthCueingOn %d\n", GetDepthCueingOn()) < 0
        || fprintf(f, "Yon %f\n", GetYon()) < 0
        || fprintf(f, "CarSimplificationLevel %d\n", GetCarSimplificationLevel()) < 0
        || fprintf(f, "AccessoryRendering %d\n", GetAccessoryRendering()) < 0
        || fprintf(f, "SmokeOn %d\n", GetSmokeOn()) < 0
        || fprintf(f, "SoundDetailLevel %d\n", GetSoundDetailLevel()) < 0
        || fprintf(f, "ScreenSize %d\n", GetScreenSize()) < 0
        || fprintf(f, "MapRenderX %f\n", gMap_render_x) < 0
        || fprintf(f, "MapRenderY %f\n", gMap_render_y) < 0
        || fprintf(f, "MapRenderWidth %f\n", gMap_render_width) < 0
        || fprintf(f, "MapRenderHeight %f\n", gMap_render_height) < 0
        || fprintf(f, "MapMode %d\n", 1) < 0
        || fprintf(f, "PlayerName 0\n%s\n", gProgram_state.player_name[0] != '\0' ? gProgram_state.player_name : "MAX DAMAGE") < 0
        || fprintf(f, "EVolume %d\n", gProgram_state.effects_volume) < 0
        || fprintf(f, "MVolume %d\n", gProgram_state.music_volume) < 0
        || fprintf(f, "KeyMapIndex %d\n", gKey_map_index) < 0
        || fprintf(f, "MapTrans %d\n", gMap_trans) < 0
        || fprintf(f, "HeadupMapX %d\n", gHeadup_map_x) < 0
        || fprintf(f, "HeadupMapY %d\n", gHeadup_map_y) < 0
        || fprintf(f, "HeadupMapW %d\n", gHeadup_map_w) < 0
        || fprintf(f, "HeadupMapH %d\n", gHeadup_map_h) < 0
        || fprintf(f, "CameraType %d\n", gCamera_type) < 0
        || fprintf(f, "ARCameraType %d\n", gAR_camera_type) < 0
        || fprintf(f, "GoreLevel %d\n", GetHowMuchBloodAndSnotToSmearAbout()) < 0
        || fprintf(f, "AnimalsOn %d\n", AreWeGoingToOutrageAnimalLoversAroundTheGlobe()) < 0
        || fprintf(f, "FlameThrowerOn %d\n", IsItOkayToFireHorribleBallsOfNastyNapalmDeathAtPerfectlyInnocentPassersByAndByInnocentIDoMeanInTheBiblicalSense()) < 0
        || fprintf(f, "MinesOn %d\n", IsItReallyOKThatWeDontMakeAnyEffortToProtectAnySadFuckersOutThereThatDontWishToSeeInnocentPeopleBlownToBitsByHighExplosiveMinesAndShells()) < 0
        || fprintf(f, "DronesOn %d\n", OtherPerambulatoryInstasificationIsEnablificated()) < 0
        || fprintf(f, "MiniMapVisible %i\n", gMini_map_visible) < 0
        || fprintf(f, "SkillLevel %d\n", gProgram_state.skill_level) < 0
        || fprintf(f, "AmbientSound %i\n", gAmbient_sound) < 0
        || fprintf(f, "AutoLoad %d\n", gAuto_load) < 0
        || fprintf(f, "RussellsFannies %d\n", gRussels_fannies) < 0
        || fprintf(f, "QuickTimeQuality 0\n%s\n", gQuick_time_quality) < 0
        || fprintf(f, "QuickTimeCompressor 0\n%s\n", gQuick_time_compressor) < 0
        || fprintf(f, "QuickTimeBanner %d\n%s\n", gQuick_time_banner_number, gQuick_time_banner_texture_name) < 0
        || fprintf(f, "QuickTimeTempPath 0\n%s\n", gQuick_time_temp_path) < 0
        || fprintf(f, "QuickTimeMoviePathStub 0\n%s\n", gQuick_time_movie_path_stub) < 0
        || fprintf(f, "NETGAMETYPE %d\n", gNet_last_game_type) < 0
        || PrintNetOptions(f, 0) < 0
        || PrintNetOptions(f, 1) < 0
        || PrintNetOptions(f, 2) < 0
        || PrintNetOptions(f, 3) < 0
        || PrintNetOptions(f, 4) < 0
        || PrintNetOptions(f, 5) < 0
        || PrintNetOptions(f, 6) < 0
        || PrintNetOptions(f, 7) < 0
        || PrintNetOptions(f, 8) < 0
        || fprintf(f, "HeadupDetailLevel %d\n", gHeadup_detail_level) < 0
        || PFfclose(f) != 0) {
        return 0;
    }
    return 1;
}

// FUNCTION: CARMA2_HW 0x0048d8f0
// FUNCTION: CARMA2_SW 0x0048ab30
// FUNCTION: CARMA2_CHEAT 0x0048dcd0
int C2_HOOK_FASTCALL RestoreOptions(void) {
    tPath_name the_path;
    FILE* f;
    float arg;
    char line[80];
    char token[80];
    char* s;

    gProgram_state.music_volume = 200;
    gProgram_state.effects_volume = 200;
    gProgram_state.skill_level = 1;
    gMap_render_x = 6.0;
    gMap_render_y = 6.0;
    gMap_render_width = 64.0;
    gMap_render_height = 40.0;
    gMap_trans = 0;
    gHeadup_map_x = 228;
    gHeadup_map_y = 150;
    gHeadup_map_w = 48;
    gHeadup_map_h = 48;
    gHeadup_detail_level = kMax_headup_detail_level;
    gMap_view = 1;
    gMini_map_visible = 1;

    DefaultNetSettings();
    SetQuickTimeDefaults();

    PathCat(the_path, gApplication_path, "OPTIONS.TXT");
    f = DRfopen(the_path, "rt");
    if (f == NULL) {
        return 0;
    }

    while (PFfgets(line, sizeof(line), f)) {
        if (sscanf(line, "%79s%f", token, &arg) == 2) {
            if (strcmp(token, "YonFactor") == 0) {
                SetYonFactor(arg);
            } else if (strcmp(token, "SkyTextureOn") == 0) {
                SetSkyTextureOn((int)arg);
            } else if (strcmp(token, "CarTexturingLevel") == 0) {
                SetCarTexturingLevel((tCar_texturing_level)arg);
            } else if (strcmp(token, "RoadTexturingLevel") == 0) {
                SetRoadTexturingLevel((tRoad_texturing_level)arg);
            } else if (strcmp(token, "WallTexturingLevel") == 0) {
                SetWallTexturingLevel((tWall_texturing_level)arg);
            } else if (strcmp(token, "ShadowLevel") == 0) {
                SetShadowLevel((tShadow_level)arg);
            } else if (strcmp(token, "DepthCueingOn") == 0) {
                SetDepthCueingOn((int)arg);
            } else if (strcmp(token, "Yon") == 0) {
                SetYon(arg);
            } else if (strcmp(token, "CarSimplificationLevel") == 0) {
                SetCarSimplificationLevel((int)arg);
            } else if (strcmp(token, "AccessoryRendering") == 0) {
                SetAccessoryRendering((int)arg);
            } else if (strcmp(token, "SmokeOn") == 0) {
                SetSmokeOn((int)arg);
            } else if (strcmp(token, "SoundDetailLevel") == 0) {
                SetSoundDetailLevel((int)arg);
            } else if (strcmp(token, "ScreenSize") == 0) {
                SetScreenSize((int)arg);
            } else if (strcmp(token, "MapRenderX") == 0) {
                gMap_render_x = arg;
            } else if (strcmp(token, "MapRenderY") == 0) {
                gMap_render_y = arg;
            } else if (strcmp(token, "MapRenderWidth") == 0) {
                gMap_render_width = arg;
            } else if (strcmp(token, "MapRenderHeight") == 0) {
                gMap_render_height = arg;
            } else if (strcmp(token, "MapMode") == 0) {
            } else if (strcmp(token, "MapTrans") == 0) {
                gMap_trans = (int)arg;
            } else if (strcmp(token, "HeadupMapX") == 0) {
                gHeadup_map_x = (int)arg;
            } else if (strcmp(token, "HeadupMapY") == 0) {
                gHeadup_map_y = (int)arg;
            } else if (strcmp(token, "HeadupMapW") == 0) {
                gHeadup_map_w = (int)arg;
            } else if (strcmp(token, "HeadupMapH") == 0) {
                gHeadup_map_h = (int)arg;
            } else if (strcmp(token, "PlayerName") == 0) {
                PFfgets(line, sizeof(line), f);
                s = strtok(line, "\n\r");
                strcpy(gProgram_state.player_name, s);
            } else if (strcmp(token, "EVolume") == 0) {
                gProgram_state.effects_volume = (int)arg;
            } else if (strcmp(token, "MVolume") == 0) {
                gProgram_state.music_volume = (int)arg;
            } else if (strcmp(token, "KeyMapIndex") == 0) {
                gKey_map_index = (int)arg;
            } else if (strcmp(token, "CameraType") == 0) {
                gAction_replay_camera_mode = gCamera_type = (int)arg;
            } else if (strcmp(token, "ARCameraType") == 0) {
                gAR_camera_type = (int)arg;
            } else if (strcmp(token, "GoreLevel") == 0) {
                SetGoreLevel((int)arg);
            } else if (strcmp(token, "AnimalsOn") == 0) {
                SetAnimalsOn((int)arg);
            } else if (strcmp(token, "FlameThrowerOn") == 0) {
                SetFlameThrowerOn((int)arg);
            } else if (strcmp(token, "MinesOn") == 0) {
                SetExplosivesOn((int)arg);
            } else if (strcmp(token, "DronesOn") == 0) {
                SetTrafficOn((int)arg);
            } else if (strcmp(token, "MiniMapVisible") == 0) {
                gMini_map_visible = (int)arg;
            } else if (strcmp(token, "SkillLevel") == 0) {
                gProgram_state.skill_level = (int)arg;
            } else if (strcmp(token, "AmbientSound") == 0) {
                gAmbient_sound = (int)arg;
            } else if (strcmp(token, "AutoLoad") == 0) {
                gAuto_load = (int)arg;
            } else if (strcmp(token, "RussellsFannies") == 0) {
                gRussels_fannies = (int)arg;
            } else if (strcmp(token, "QuickTimeQuality") == 0) {
                PFfgets(line, sizeof(line), f);
                s = strtok(line, "\n\r");
                strcpy(gQuick_time_quality, s);
            } else if (strcmp(token, "QuickTimeCompressor") == 0) {
                PFfgets(line, sizeof(line), f);
                s = strtok(line, "\n\r");
                strcpy(gQuick_time_compressor, s);
            } else if (strcmp(token, "QuickTimeBanner") == 0) {
                gQuick_time_banner_number = (int)arg;
                PFfgets(line, sizeof(line), f);
                s = strtok(line, "\n\r");
                strcpy(gQuick_time_banner_texture_name, s);
            } else if (strcmp(token, "QuickTimeTempPath") == 0) {
                PFfgets(line, sizeof(line), f);
                s = strtok(line, "\n\r");
                strcpy(gQuick_time_temp_path, s);
            } else if (strcmp(token, "QuickTimeMoviePathStub") == 0) {
                PFfgets(line, sizeof(line), f);
                s = strtok(line, "\n\r");
                strcpy(gQuick_time_movie_path_stub, s);
            } else if (strcmp(token, "NetName") == 0) {
                PFfgets(line, sizeof(line), f);
                s = strtok(line, "\n\r");
            } else if (strcmp(token, "NETGAMETYPE") == 0) {
                gNet_last_game_type = (int)arg;
            } else if (strcmp(token, "NETSETTINGS") == 0) {
                ReadNetworkSettings(f, &gNet_settings[(int)arg]);
            } else if (strcmp(token, "HeadupDetailLevel") == 0) {
                gHeadup_detail_level = (int)arg;
            }
        }
    }
    PFfclose(f);
    gMap_view = 1;
#ifdef REC2_HW
    gMap_render_x = 80.0f;
    gMap_render_y = 400.0f;
    gMap_render_width = 128.f;
    gMap_render_height = 80.f;
#endif
#ifdef REC2_SW
    if (gGraf_specs[gGraf_spec_index].total_width <= gHeadup_map_x + gHeadup_map_w
        || gGraf_specs[gGraf_spec_index].total_height <= gHeadup_map_y + gHeadup_map_h) {
        gHeadup_map_x = 228;
        gHeadup_map_y = 150;
        gHeadup_map_w = 48;
        gHeadup_map_h = 48;
    }
    gMap_render_x = 80.0f;
    gMap_render_y = 6.0f;
    gMap_render_width = 64.0f;
    gMap_render_height = 40.0f;
#endif
    return 1;
}

// FUNCTION: CARMA2_HW 0x0048e9e0
// FUNCTION: CARMA2_SW 0x0048bc80
void C2_HOOK_FASTCALL InitFunkGrooveFlags(void) {
    int i;

    C2_HOOK_BUG_ON(REC2_ASIZE(gFunk_groove_flags) != 30);

    // Starting from 1
    for (i = 1; i < REC2_ASIZE(gFunk_groove_flags); i++) {
        gFunk_groove_flags[i] = 0;
    }
}

// FUNCTION: CARMA2_HW 0x0048ea00
// FUNCTION: CARMA2_SW 0x0048bca0
// FUNCTION: CARMA2_CHEAT 0x0048ede0
void C2_HOOK_FASTCALL SetDefaultTextFileName(void) {
    gPedTextTxtPath = "TEXT.TXT";
}

// FUNCTION: CARMA2_HW 0x0048ea10
// FUNCTION: CARMA2_SW 0x0048bcb0
// FUNCTION: CARMA2_CHEAT 0x0048edf0
void C2_HOOK_FASTCALL ConfigureBloodPedTextTxtPath(void) {
    gPedTextTxtPath = "TEXT.TXT";
}

// FUNCTION: CARMA2_HW 0x0048ea20
// FUNCTION: CARMA2_SW 0x0048bcc0
// FUNCTION: CARMA2_CHEAT 0x0048ee00
void C2_HOOK_FASTCALL ConfigureZombiePedTextTxtPath(void) {
    gPedTextTxtPath = "ZOMTEXT.TXT";
}

// FUNCTION: CARMA2_HW 0x0048ea30
// FUNCTION: CARMA2_SW 0x0048bcd0
// FUNCTION: CARMA2_CHEAT 0x0048ee10
void C2_HOOK_FASTCALL ConfigureAlienPedTextTxtPath(void) {
    gPedTextTxtPath = "ALTEXT.TXT";
}
