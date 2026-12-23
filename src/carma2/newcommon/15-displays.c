/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "15-displays.h"

#include "08-loading1.h"
#include "10-loading2.h"
#include "16-graphics1.h"
#include "18-graphics2.h"
#include "18b-graphics2.h"
#include "19-font.h"
#include "25-grafdata.h"
#include "41-utility.h"
#include "53-controls.h"
#include "62-graphics3.h"
#include "63-loading3.h"
#include "70-packfile.h"
#include "globvars.h"
#include "globvrbm.h"
#include "globvrkm.h"
#include "globvrpb.h"
#include "platform.h"
#include "rec2_macros.h"

#include "c2_stdio.h"
#include "c2_string.h"
#include "17-world2.h"

#include <math.h>

// GLOBAL: CARMA2_HW 0x0067c500
// GLOBAL: CARMA2_SW 0x00676c70
// GLOBAL: CARMA2_CHEAT 0x00683da8
tHeadup gHeadups[37];

// GLOBAL: CARMA2_HW 0x0067fcd8
// GLOBAL: CARMA2_SW 0x0067a438
// GLOBAL: CARMA2_CHEAT 0x00687580
br_font* gBR_fonts[4];

// GLOBAL: CARMA2_HW 0x0067fd00
// GLOBAL: CARMA2_SW 0x0067a450
// GLOBAL: CARMA2_CHEAT 0x006875a8
br_pixelmap* gRevs[13];

// GLOBAL: CARMA2_HW 0x0074cf84
// GLOBAL: CARMA2_CHEAT 0x00754624
br_pixelmap* gArmour_colour_map;

// GLOBAL: CARMA2_HW 0x0067fcd0
// GLOBAL: CARMA2_CHEAT 0x00687578
br_pixelmap* gPowerbar;

// GLOBAL: CARMA2_HW 0x0074cab4
// GLOBAL: CARMA2_CHEAT 0x00754154
br_pixelmap* gPower_colour_map;

// GLOBAL: CARMA2_HW 0x0074cf5c
// GLOBAL: CARMA2_CHEAT 0x007545fc
br_pixelmap* gOffensive_colour_map;

// GLOBAL: CARMA2_HW 0x006815bc
// GLOBAL: CARMA2_CHEAT 0x00688e64
br_pixelmap* gIcon_test;

// GLOBAL: CARMA2_HW 0x006815c0
// GLOBAL: CARMA2_CHEAT 0x00688e68
int do_headup_material;

// GLOBAL: CARMA2_HW 0x0074ca1c
// GLOBAL: CARMA2_CHEAT 0x007540bc
br_pixelmap* gCurrent_rev;

// GLOBAL: CARMA2_HW 0x0067c4f8
// GLOBAL: CARMA2_CHEAT 0x00683da0
br_pixelmap* gHud_curve1;

// GLOBAL: CARMA2_HW 0x0067fcfc
// GLOBAL: CARMA2_CHEAT 0x006875a4
br_pixelmap* gHud_curve2;

// GLOBAL: CARMA2_HW 0x0067f87c
// GLOBAL: CARMA2_CHEAT 0x00687124
br_pixelmap* gHud_curve3;

// GLOBAL: CARMA2_HW 0x0067fcf4
// GLOBAL: CARMA2_CHEAT 0x0068759c
br_pixelmap* gGrey_top5;

// GLOBAL: CARMA2_HW 0x0074cf00
// GLOBAL: CARMA2_CHEAT 0x007545a0
br_pixelmap* gDamage_hud;

// GLOBAL: CARMA2_HW 0x0074ca80
// GLOBAL: CARMA2_CHEAT 0x00754120
br_pixelmap* gTimer_lhs;

// GLOBAL: CARMA2_HW 0x0074ca44
// GLOBAL: CARMA2_CHEAT 0x007540e4
br_pixelmap* gHud_timer_rhs;

// GLOBAL: CARMA2_HW 0x006815b8
// GLOBAL: CARMA2_SW 0x0067bcfc
// GLOBAL: CARMA2_CHEAT 0x00688e60
br_pixelmap* gIcon_armour;

// GLOBAL: CARMA2_HW 0x006815b4
// GLOBAL: CARMA2_SW 0x0067bcf8
// GLOBAL: CARMA2_CHEAT 0x00688e5c
br_pixelmap* gIcon_power;

// GLOBAL: CARMA2_HW 0x0067c4f0
// GLOBAL: CARMA2_SW 0x00676c68
// GLOBAL: CARMA2_CHEAT 0x00683d98
br_pixelmap* gIcon_offense;

// GLOBAL: CARMA2_HW 0x0067c4f4
// GLOBAL: CARMA2_SW 0x00676c6c
// GLOBAL: CARMA2_CHEAT 0x00683d9c
br_pixelmap* gIcon_greyBloc1;

// GLOBAL: CARMA2_HW 0x0067fce8
// GLOBAL: CARMA2_SW 0x0067a448
// GLOBAL: CARMA2_CHEAT 0x00687590
br_pixelmap* gIcon_litBloc1;

// GLOBAL: CARMA2_HW 0x0067fcd4
// GLOBAL: CARMA2_SW 0x0067a430
// GLOBAL: CARMA2_CHEAT 0x0068757c
br_pixelmap* gIcon_grnBlock1;

// GLOBAL: CARMA2_SW 0x00679ff0
br_pixelmap* gIcon_greyTop;

// GLOBAL: CARMA2_HW 0x0067fd40
// GLOBAL: CARMA2_SW 0x0067a488
// GLOBAL: CARMA2_CHEAT 0x006875e8
tHud_message gHud_messages[46];

// GLOBAL: CARMA2_HW 0x00655e54
// GLOBAL: CARMA2_SW 0x00650d3c
// GLOBAL: CARMA2_CHEAT 0x0065c6dc
int gHeadup_detail_level = 5;

// GLOBAL: CARMA2_HW 0x0067fcc0
// GLOBAL: CARMA2_SW 0x0067a428
// GLOBAL: CARMA2_CHEAT 0x00687568
tU32 gLast_fancy_headup;

// GLOBAL: CARMA2_HW 0x005913d4
// GLOBAL: CARMA2_SW 0x0058c3b4
// GLOBAL: CARMA2_CHEAT 0x00597d2c
int gLast_fancy_index = -1;

// GLOBAL: CARMA2_HW 0x0067fd34
// GLOBAL: CARMA2_SW 0x0067a484
// GLOBAL: CARMA2_CHEAT 0x006875dc
tU32 gLast_fancy_time;

// GLOBAL: CARMA2_HW 0x0067fcf8
// GLOBAL: CARMA2_SW 0x0067a44c
// GLOBAL: CARMA2_CHEAT 0x006875a0
tU32 gLast_centre_headup;

// GLOBAL: CARMA2_HW 0x005913d8
// GLOBAL: CARMA2_SW 0x0058c3b8
// GLOBAL: CARMA2_CHEAT 0x00597d30
int gLast_credit_headup__displays = -1;

// GLOBAL: CARMA2_HW 0x0067f874
// GLOBAL: CARMA2_SW 0x00679fe4
// GLOBAL: CARMA2_CHEAT 0x0068711c
tU32 gLast_earn_time;

// GLOBAL: CARMA2_HW 0x0067f878
// GLOBAL: CARMA2_SW 0x00679fe8
// GLOBAL: CARMA2_CHEAT 0x00687120
int gLast_credit_amount;

// GLOBAL: CARMA2_HW 0x005913dc
// GLOBAL: CARMA2_SW 0x0058c3bc
// GLOBAL: CARMA2_CHEAT 0x00597d34
int gLast_time_credit_headup = -1;

// GLOBAL: CARMA2_HW 0x005913e0
// GLOBAL: CARMA2_SW 0x0058c3c0
// GLOBAL: CARMA2_CHEAT 0x00597d38
int gPS_apo_level_changed[3] = { 1, 1, 1 };

// GLOBAL: CARMA2_HW 0x005913ec
// GLOBAL: CARMA2_SW 0x0058c3cc
// GLOBAL: CARMA2_CHEAT 0x00597d44
int gPrev_ps_apo_levels[3] = { -1, -1, -1 };

// GLOBAL: CARMA2_HW 0x005913f8
// GLOBAL: CARMA2_SW 0x0058c3d8
// GLOBAL: CARMA2_CHEAT 0x00597d50
int gPrev_ps_drawn_levels[3] = { -1, -1, -1 };

// GLOBAL: CARMA2_HW 0x0067fcc4
// GLOBAL: CARMA2_SW 0x0067a42c
// GLOBAL: CARMA2_CHEAT 0x0068756c
tU32 gLast_time_earn_time;

// GLOBAL: CARMA2_HW 0x0067f880
// GLOBAL: CARMA2_SW 0x00679fec
// GLOBAL: CARMA2_CHEAT 0x00687128
tU32 gLast_time_credit_amount;

// GLOBAL: CARMA2_HW 0x0079eaa4
// GLOBAL: CARMA2_SW 0x00795004
// GLOBAL: CARMA2_CHEAT 0x007a6144
int gNet_ped_headup;

// GLOBAL: CARMA2_HW 0x0079eac0
// GLOBAL: CARMA2_SW 0x00795020
// GLOBAL: CARMA2_CHEAT 0x007a6160
int gOld_times[10];

// GLOBAL: CARMA2_HW 0x0079eae8
// GLOBAL: CARMA2_SW 0x00795048
// GLOBAL: CARMA2_CHEAT 0x007a6188
int gNet_cash_headup;

// GLOBAL: CARMA2_HW 0x0079eb00
// GLOBAL: CARMA2_SW 0x00795060
// GLOBAL: CARMA2_CHEAT 0x007a61a0
char gHeadup_oppo_ped_text[64];

// GLOBAL: CARMA2_HW 0x0079eaa8
// GLOBAL: CARMA2_SW 0x00795008
// GLOBAL: CARMA2_CHEAT 0x007a6148
int gCredits_won_headup;

// GLOBAL: CARMA2_HW 0x0079eaec
// GLOBAL: CARMA2_SW 0x0079504c
// GLOBAL: CARMA2_CHEAT 0x007a618c
int gTimer_headup;

// GLOBAL: CARMA2_HW 0x0079eaf0
// GLOBAL: CARMA2_SW 0x00795050
// GLOBAL: CARMA2_CHEAT 0x007a6190
int gLaps_headup;

// GLOBAL: CARMA2_HW 0x0079eaf4
// GLOBAL: CARMA2_SW 0x00795054
// GLOBAL: CARMA2_CHEAT 0x007a6194
int gPed_kill_count_headup;

// GLOBAL: CARMA2_HW 0x0079eaf8
// GLOBAL: CARMA2_SW 0x00795058
// GLOBAL: CARMA2_CHEAT 0x007a6198
int gCar_kill_count_headup;

// GLOBAL: CARMA2_HW 0x0079eb40
// GLOBAL: CARMA2_SW 0x007950a0
// GLOBAL: CARMA2_CHEAT 0x007a61e0
int gTime_awarded_headup;


// GLOBAL: CARMA2_HW 0x0067f888
// GLOBAL: CARMA2_SW 0x00679ff4
// GLOBAL: CARMA2_CHEAT 0x00687130
int gQueued_headup_count;

// GLOBAL: CARMA2_HW 0x0067f890
// GLOBAL: CARMA2_SW 0x00679ff8
// GLOBAL: CARMA2_CHEAT 0x00687138
tQueued_headup gQueued_headups[4];


static void C2_HOOK_FASTCALL LoadHeadupMessageFile(void) {
    FILE* f;
    tPath_name path;
    int i;
    int count;

    PathCat(path, gApplication_path, "SCROLLERS.TXT");
    f = DRfopen(path, "rt");
    if (f == NULL) {
        BrFailure("Couldn't open ", path);
    }
    /*
     * # of Headup scrolly messages
     * Format:  Font index, Message string
     * N.B use underscore "_" where you want a space in the string
     **/
    count = GetAnInt(f);

    C2_HOOK_BUG_ON(sizeof(tHud_message) != 0x88);
    C2_HOOK_BUG_ON(REC2_ASIZE(gHud_messages) != 46);

    if (count > (int)REC2_ASIZE(gHud_messages)) {
        BrFailure("Error - Too many Headup messages ", path);
    }
    for (i = 0; i < count; i++) {
        char s[256];
        char *str;
        tHud_message *hud_message;
        int len;
        int j;

        hud_message = &gHud_messages[i];
        GetALineAndDontArgue(f, s);

        str = strtok(s, "\t ,/");
        sscanf(str, "%d", &hud_message->font1);

        str = strtok(NULL, "\t ,/");
        sscanf(str, "%d", &hud_message->font2);

        str = strtok(NULL, "\t ,/");
        strcpy(hud_message->message, str);

        len = strlen(hud_message->message);
        for (j = 0; j < len; j++) {
            if (hud_message->message[j] == '_') {
                hud_message->message[j] = ' ';
            }
        }
    }
    PFfclose(f);
}

// FUNCTION: CARMA2_HW 0x00449070
// FUNCTION: CARMA2_SW 0x00449490
// FUNCTION: CARMA2_CHEAT 0x00449580
void C2_HOOK_FASTCALL GetTimerString(char* pStr, undefined4 pArg3) {

    TimerString(gTimer, pStr, pArg3, 0, 0);
}

// FUNCTION: CARMA2_HW 0x00449090
// FUNCTION: CARMA2_SW 0x004494b0
// FUNCTION: CARMA2_CHEAT 0x004495a0
void C2_HOOK_FASTCALL InitHeadups(void) {
    int i;

    C2_HOOK_BUG_ON(REC2_ASIZE(gHeadups) != 37);
    for (i = 0; i < (int)REC2_ASIZE(gHeadups); i++) {
        gHeadups[i].type = eHeadup_unused;
    }

    gBR_fonts[0] = BrFontProp4x6;
    gBR_fonts[1] = BrFontProp7x9;
    gBR_fonts[2] = gFont_7;
    gBR_fonts[3] = gHeadup_font;
#ifdef REC2_SW
    gGraf_spec_index = 0;
#endif
    gRevs[ 0] = LoadPixelmap("rev1.tif");
    gRevs[ 1] = LoadPixelmap("rev2.tif");
    gRevs[ 2] = LoadPixelmap("rev3.tif");
    gRevs[ 3] = LoadPixelmap("rev4.tif");
    gRevs[ 4] = LoadPixelmap("rev5.tif");
    gRevs[ 5] = LoadPixelmap("rev6.tif");
    gRevs[ 6] = LoadPixelmap("rev7.tif");
    gRevs[ 7] = LoadPixelmap("rev8.tif");
    gRevs[ 8] = LoadPixelmap("rev9.tif");
    gRevs[ 9] = LoadPixelmap("rev10.tif");
    gRevs[10] = LoadPixelmap("rev11.tif");
    gRevs[11] = LoadPixelmap("rev12.tif");
    gRevs[12] = LoadPixelmap("rev13.tif");

#ifdef REC2_HW
    gPowerbar = LoadPixelmap("powerbar.tif");

    gArmour_colour_map = BrPixelmapAllocate(BR_PMT_RGBA_4444,
        gPowerbar->width, gPowerbar->height,
        NULL, 0);
    gArmour_colour_map->identifier = BrResStrDup(gArmour_colour_map, "Armour_area");
    BrMapAdd(gArmour_colour_map);

    gPower_colour_map = LoadPixelmap("powerbar.tif");
    BrMapAdd(gPower_colour_map);

    gOffensive_colour_map = LoadPixelmap("powerbar.tif");
    BrMapAdd(gOffensive_colour_map);

    gIcon_test = LoadPixelmap("icontest.tif");

    gCurrent_rev = gRevs[0];
    BrMapAdd(gRevs[0]);

    gHud_curve1 = LoadPixelmap("hudcurve1.tif");
    BrMapAdd(gHud_curve1);
    gHud_curve2 = LoadPixelmap("hudcurve2.tif");
    BrMapAdd(gHud_curve2);
    gHud_curve3 = LoadPixelmap("hudcurve3.tif");
    BrMapAdd(gHud_curve3);

    gGrey_top5 = LoadPixelmap("greytop5.tif");
    gDamage_hud = BrPixelmapAllocate(BR_PMT_RGBA_4444,
        gGrey_top5->width, gGrey_top5->height,
        NULL, 0);
    BrMapAdd(gDamage_hud);
    BrMapUpdate(gDamage_hud, BR_MAPU_ALL);

    gStatbarHUD5_material->colour_map = gDamage_hud;
    BrMaterialUpdate(gStatbarHUD5_material, BR_MATU_COLOURMAP);

    gTimer_lhs = LoadPixelmap("timerlhs.tif");
    BrMapAdd(gTimer_lhs);
    gTimerLeftHUD_material->colour_map = gTimer_lhs;
    BrMaterialUpdate(gTimerLeftHUD_material, BR_MATU_COLOURMAP);
    gTimerLeftHUD_model->vertices[1].p.v[0] = (float)gTimerLeftHUD_dim_x;
    gTimerLeftHUD_model->vertices[0].p.v[0] = gTimerLeftHUD_model->vertices[1].p.v[0];
    gTimerLeftHUD_model->vertices[3].p.v[1] = -(float)gTimerLeftHUD_dim_y;
    gTimerLeftHUD_model->vertices[0].p.v[1] = gTimerLeftHUD_model->vertices[3].p.v[1];
    gTimerLeftHUD_model->vertices[3].p.v[0] = (float)gTimerLeftHUD_dim_w + gTimerLeftHUD_model->vertices[1].p.v[0];
    gTimerLeftHUD_model->vertices[2].p.v[0] = gTimerLeftHUD_model->vertices[3].p.v[0];
    gTimerLeftHUD_model->vertices[2].p.v[1] = gTimerLeftHUD_model->vertices[3].p.v[1] - (float)gTimerLeftHUD_dim_h;
    gTimerLeftHUD_model->vertices[1].p.v[1] = gTimerLeftHUD_model->vertices[2].p.v[1];
    BrModelUpdate(gTimerLeftHUD_model, BR_MODU_VERTEX_POSITIONS);

    gHud_timer_rhs = LoadPixelmap("timerrhs.tif");
    BrMapAdd(gHud_timer_rhs);
    gTimerRightHUD_material->colour_map = gHud_timer_rhs;
    BrMaterialUpdate(gTimerRightHUD_material, BR_MATU_COLOURMAP);

    gTimerRightHUD_model->vertices[1].p.v[0] = (float)gTimerRightHUD_dim_x;
    gTimerRightHUD_model->vertices[0].p.v[0] = gTimerRightHUD_model->vertices[1].p.v[0];
    gTimerRightHUD_model->vertices[3].p.v[1] = -(float)gTimerRightHUD_dim_y;
    gTimerRightHUD_model->vertices[0].p.v[1] = gTimerRightHUD_model->vertices[3].p.v[1];
    gTimerRightHUD_model->vertices[3].p.v[0] = (float)gTimerRightHUD_dim_w + gTimerRightHUD_model->vertices[1].p.v[0];
    gTimerRightHUD_model->vertices[2].p.v[0] = gTimerRightHUD_model->vertices[3].p.v[0];
    gTimerRightHUD_model->vertices[2].p.v[1] = gTimerRightHUD_model->vertices[3].p.v[1] - (float)gTimerRightHUD_dim_h;
    gTimerRightHUD_model->vertices[1].p.v[1] = gTimerRightHUD_model->vertices[2].p.v[1];
    BrModelUpdate(gTimerRightHUD_model, BR_MODU_VERTEX_POSITIONS);
#endif

    gIcon_armour = LoadPixelmap("iconarmour.tif");
    gIcon_power = LoadPixelmap("iconpower.tif");
    gIcon_offense = LoadPixelmap("iconoffense.tif");
    gIcon_greyBloc1 = LoadPixelmap("greybloc1.tif");
    gIcon_litBloc1 = LoadPixelmap("litbloc1.tif");
    gIcon_grnBlock1 = LoadPixelmap("grnblock1.tif");
#ifdef REC2_SW
    gIcon_greyTop = LoadPixelmap("greytop.tif");
    gGraf_spec_index = 1;
#endif
    LoadHeadupMessageFile();
}

// FUNCTION: CARMA2_HW 0x00449630
// FUNCTION: CARMA2_SW 0x00449780
// FUNCTION: CARMA2_CHEAT 0x00449b40
void C2_HOOK_FASTCALL ClearHeadup(int pIndex) {
    gHeadups[pIndex].type = eHeadup_unused;
}

// FUNCTION: CARMA2_HW 0x00449650
// FUNCTION: CARMA2_SW 0x004497a0
// FUNCTION: CARMA2_CHEAT 0x00449b60
void C2_HOOK_FASTCALL ClearHeadupSlot(int pSlot_index) {
    int i;
    tHeadup* the_headup;

    C2_HOOK_BUG_ON(REC2_ASIZE(gHeadups) != 37);

    the_headup = gHeadups;
    for (i = 0; i < (int)REC2_ASIZE(gHeadups); i++, the_headup++) {
        if (the_headup->type != eHeadup_unused && the_headup->slot_index == pSlot_index) {
            ClearHeadup(i);
            return;
        }
    }
}

// FUNCTION: CARMA2_HW 0x00449690
// FUNCTION: CARMA2_SW 0x004497e0
// FUNCTION: CARMA2_CHEAT 0x00449ba0
void C2_HOOK_FASTCALL ClearHeadups(void) {
    int i;

    C2_HOOK_BUG_ON(REC2_ASIZE(gHeadups) != 37);
    C2_HOOK_BUG_ON(REC2_ASIZE(gOld_times) != 10);

    for (i = 0; i < (int)REC2_ASIZE(gHeadups); i++) {
        if (gHeadups[i].type != eHeadup_unused) {
            ClearHeadup(i);
        }
    }
    gLast_fancy_index = -1;
    gLast_credit_headup__displays = -1;
    gLast_time_credit_headup = -1;
    gLast_earn_time = 0;
    for (i = 0; i < (int)REC2_ASIZE(gOld_times); i++) {
        gOld_times[i] = 0;
    }
    gLast_fancy_time = 0;
    gLast_time_earn_time = 0;
    gQueued_headup_count = 0;
    gLast_centre_headup = 0;
}

// FUNCTION: CARMA2_HW 0x004496f0
// FUNCTION: CARMA2_SW 0x00449840
// FUNCTION: CARMA2_CHEAT 0x00449c00
void C2_HOOK_FASTCALL DimAFewBits(void) {
    int i;

#define DIM_INDEX (gProgram_state.cockpit_on && gProgram_state.cockpit_image_index >= 0)
    for (i = 0; i < gProgram_state.current_car.dim_count[DIM_INDEX]; i++) {
        DimRectangle(
            gBack_screen,
            gProgram_state.current_car.dim_left[DIM_INDEX][i],
            gProgram_state.current_car.dim_top[DIM_INDEX][i],
            gProgram_state.current_car.dim_right[DIM_INDEX][i],
            gProgram_state.current_car.dim_bottom[DIM_INDEX][i],
            1);
    }
#undef DIM_INDEX
}

inline void C2_HOOK_FASTCALL KillOldestQueuedHeadup(void) {

    gQueued_headup_count -= 1;
    memcpy(&gQueued_headups[0], &gQueued_headups[1], gQueued_headup_count * sizeof(tQueued_headup));
}

// STUB: CARMA2_HW 0x004497b0
// STUB: CARMA2_SW 0x00449900
// STUB: CARMA2_CHEAT 0x00449cc0
void C2_HOOK_FASTCALL ClearQueuedHeadups(void) {

    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00449830
// FUNCTION: CARMA2_SW 0x00449980
// FUNCTION: CARMA2_CHEAT 0x00449d40
void C2_HOOK_FASTCALL DoTestPowerHeadup(int pLevel, const char* pAPO_str) {
#if defined(REC2_SW)
    br_pixelmap* icon;
    int count_slots;
    int x;
    int y;
    int i;
    int j;
    int level;

    if (gHeadup_detail_level != 2 && gHeadup_detail_level != 5) {
        return;
    }
    switch (pAPO_str[0]) {
    case 'A':
        icon = gIcon_armour;
        if (gNet_mode != eNet_mode_none) {
            y = 1;
            x = 85;
            count_slots = gProgram_state.current_car.power_up_slots[0];
        } else {
            y = 25;
            x = 65;
            count_slots = gProgram_state.current_car.power_up_slots[0];
        }
        break;
    case 'P':
        icon = gIcon_power;
        if (gNet_mode != eNet_mode_none) {
            y = 14;
            x = 85;
            count_slots = gProgram_state.current_car.power_up_slots[1];
        } else {
            y = 25;
            x = 140;
            count_slots = gProgram_state.current_car.power_up_slots[1];
        }
        break;
    case 'O':
        icon = gIcon_offense;
        if (gNet_mode != eNet_mode_none) {
            y = 27;
            x = 85;
            count_slots = gProgram_state.current_car.power_up_slots[2];
        } else {
            y = 25;
            x = 215;
            count_slots = gProgram_state.current_car.power_up_slots[2];
        }
        break;
    }
    DRPixelmapRectangleMaskedCopy(gBack_screen, x, y, icon, 0, 0, icon->width, icon->height);
    count_slots -= pLevel;
    level = pLevel;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 10; j++) {
            if (level > 0) {
                DRPixelmapRectangleMaskedCopy(gBack_screen,
                    j * gIcon_litBloc1->width + icon->width + x + 2, y,
                    gIcon_litBloc1, 0, 0, gIcon_litBloc1->width, gIcon_litBloc1->height);
                level--;
            } else if (count_slots > 0) {
                DRPixelmapRectangleMaskedCopy(gBack_screen,
                    j * gIcon_grnBlock1->width + icon->width + x + 2, y,
                    gIcon_grnBlock1, 0, 0, gIcon_grnBlock1->width, gIcon_grnBlock1->height);
                count_slots--;
            } else {
                DRPixelmapRectangleMaskedCopy(gBack_screen,
                    j * gIcon_greyBloc1->width + icon->width + x + 2, y,
                    gIcon_greyBloc1, 0, 0, gIcon_greyBloc1->width, gIcon_greyBloc1->height);
            }
        }
        x--;
        y += 3;
    }
#else
    int changed;
    br_pixelmap* dest_pm;
    br_pixelmap* icon;
    int count_slots;
    int x;
    int y;
    int j;
    int level;

    switch (pAPO_str[0]) {
    case 'A':
        dest_pm = gArmour_colour_map;
        icon = gIcon_armour;
        x = 2;
        count_slots = gProgram_state.current_car.power_up_slots[0];
        if (pLevel == gPrev_ps_apo_levels[0] && count_slots == gPrev_ps_drawn_levels[0]) {
            changed = 0;
        } else {
            changed = 1;
        }
        gPS_apo_level_changed[0] = changed;
        gPrev_ps_apo_levels[0] = pLevel;
        gPrev_ps_drawn_levels[0] = count_slots;
        break;
    case 'P':
        dest_pm = gPower_colour_map;
        icon = gIcon_power;
        x = 2;
        count_slots = gProgram_state.current_car.power_up_slots[1];
        if (pLevel == gPrev_ps_apo_levels[1] && count_slots == gPrev_ps_drawn_levels[1]) {
            changed = 0;
        } else {
            changed = 1;
        }
        gPS_apo_level_changed[1] = changed;
        gPrev_ps_apo_levels[1] = pLevel;
        gPrev_ps_drawn_levels[1] = count_slots;
        break;
    case 'O':
        icon = gIcon_offense;
        x = 2;
        count_slots = gProgram_state.current_car.power_up_slots[2];
        dest_pm = gOffensive_colour_map;
        if (pLevel == gPrev_ps_apo_levels[2] && count_slots == gPrev_ps_drawn_levels[1]) {
            changed = 0;
        } else {
            changed = 1;
        }
        gPS_apo_level_changed[2] = changed;
        gPrev_ps_drawn_levels[2] = count_slots;
        gPrev_ps_apo_levels[2] = pLevel;
        break;
    }
    if (changed) {
        DRPixelmapCopy(dest_pm, gPowerbar);
        DRPixelmapRectangleMaskedCopy(dest_pm, x, 0, icon, 0, 0, icon->width, icon->height);
        count_slots -= pLevel;
        level = pLevel;
        for (y = 0; y < 15; y += 5) {
            for (j = 0; j < 10; j++) {
                if (level > 0) {
                    DRPixelmapRectangleMaskedCopy(dest_pm,
                        j * gIcon_litBloc1->width + x + icon->width + 2, y,
                        gIcon_litBloc1, 0, 0, gIcon_litBloc1->width, gIcon_litBloc1->height);
                    level--;
                } else if (count_slots > 0) {
                    DRPixelmapRectangleMaskedCopy(dest_pm,
                        j * gIcon_grnBlock1->width + x + icon->width + 2, y,
                        gIcon_grnBlock1, 0, 0, gIcon_grnBlock1->width, gIcon_grnBlock1->height);
                    count_slots--;
                } else {
                    DRPixelmapRectangleMaskedCopy(dest_pm,
                        j * gIcon_greyBloc1->width + x + icon->width + 2, y,
                        gIcon_greyBloc1, 0, 0, gIcon_greyBloc1->width, gIcon_greyBloc1->height);
                }
            }
            x -= 2;
        }
        switch (pAPO_str[0]) {
        case 'A':
            BrMapUpdate(gArmour_colour_map, BR_MAPU_ALL);
            gArmour_material->colour_map = gArmour_colour_map;
            BrMaterialUpdate(gArmour_material, BR_MATU_COLOURMAP);
            break;
        case 'P':
            BrMapUpdate(gPower_colour_map, BR_MAPU_ALL);
            gPower_material->colour_map = gPower_colour_map;
            BrMaterialUpdate(gPower_material, BR_MATU_COLOURMAP);
            break;
        case 'O':
            BrMapUpdate(gOffensive_colour_map, BR_MAPU_ALL);
            gOffence_material->colour_map = gOffensive_colour_map;
            BrMaterialUpdate(gOffence_material, BR_MATU_COLOURMAP);
            break;
        }
    }
    gArmour_actor->render_style = BR_RSTYLE_FACES;
    gPower_actor->render_style = BR_RSTYLE_FACES;
    gOffense_actor->render_style = BR_RSTYLE_FACES;
#endif
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x00449800
// FUNCTION: CARMA2_SW 0x00449950
// FUNCTION: CARMA2_CHEAT 0x00449d10
void C2_HOOK_FASTCALL DoPSPowerupHeadups(void) {
    DoTestPowerHeadup(gProgram_state.current_car.power_up_levels[0], "A");
    DoTestPowerHeadup(gProgram_state.current_car.power_up_levels[1], "P");
    DoTestPowerHeadup(gProgram_state.current_car.power_up_levels[2], "O");
}

// DoHeadups

// FUNCTION: CARMA2_HW 0x00449fa0
// FUNCTION: CARMA2_SW 0x0044a130
// FUNCTION: CARMA2_CHEAT 0x0044a4c0
int C2_HOOK_FASTCALL FindAHeadupHoleWoofBarkSoundsABitRude(int pSlot_index) {
    int i;
    int empty_one;
    tHeadup* the_headup;

    the_headup = gHeadups;
    empty_one = -1;
    for (i = 0; i < (int)REC2_ASIZE(gHeadups); i++, the_headup++) {
        if (pSlot_index >= 0 && the_headup->slot_index == pSlot_index) {
            return i;
        } else if (the_headup->type == eHeadup_unused) {
            empty_one = i;
        }
    }
    return empty_one;
}

inline int C2_HOOK_FASTCALL IsHeadupTextClever(char* pText) {

    while (*pText != '\0') {
        if (*(signed char*)pText++ < 0) {
            return 1;
        }
    }
    return 0;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0044a220
// FUNCTION: CARMA2_SW 0x0044a3b0
// FUNCTION: CARMA2_CHEAT 0x0044a740
int C2_HOOK_FASTCALL MungeHeadupWidth(tHeadup* pHeadup) {
    int width;

    width = 0;
    if (pHeadup->type == eHeadup_box_text) {
        return 0;
    }
    if (pHeadup->type == eHeadup_coloured_text) {
        pHeadup->clever = IsHeadupTextClever(pHeadup->data.text_info.text);
        switch (pHeadup->justification) {
        case eJust_left:
            pHeadup->x = pHeadup->original_x;
            break;
        case eJust_right:
            if (pHeadup->clever) {
                width = DRTextCleverWidth(pHeadup->data.coloured_text_info.coloured_font, pHeadup->data.text_info.text);
                pHeadup->x = pHeadup->original_x - width;
            } else {
                width = DRTextWidth(pHeadup->data.coloured_text_info.coloured_font, pHeadup->data.text_info.text);
                pHeadup->x = pHeadup->original_x - width;
            }
            break;
        case eJust_centre:
            if (pHeadup->clever) {
                width = DRTextCleverWidth(pHeadup->data.coloured_text_info.coloured_font, pHeadup->data.text_info.text);
                pHeadup->x = pHeadup->original_x - width / 2;
            } else {
                width = DRTextWidth(pHeadup->data.coloured_text_info.coloured_font, pHeadup->data.text_info.text);
                pHeadup->x = pHeadup->original_x - width / 2;
            }
            break;
        }
#ifdef REC2_HW
    } else if (pHeadup->type == eHeadup_fancy) {
        return 0;
#endif
    } else {
        pHeadup->clever = 0;
        switch (pHeadup->justification) {
        case eJust_left:
            pHeadup->x = pHeadup->original_x;
            break;
        case eJust_right:
            width = BrPixelmapTextWidth(gBack_screen, pHeadup->data.text_info.font, pHeadup->data.text_info.text);
            pHeadup->x = pHeadup->original_x - width;
            break;
        case eJust_centre:
            width = BrPixelmapTextWidth(gBack_screen, pHeadup->data.text_info.font, pHeadup->data.text_info.text);
            pHeadup->x = pHeadup->original_x - width / 2;
            break;
        }
    }
    return width;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00449fd0
// FUNCTION: CARMA2_SW 0x0044a160
// FUNCTION: CARMA2_CHEAT 0x0044a4f0
int C2_HOOK_FASTCALL NewTextHeadupSlot2(int pSlot_index, int pFlash_rate, int pLifetime, int pFont_index, const char* pText, int pQueue_it) {
    int index;
    tHeadup* the_headup;
    tHeadup_slot* headup_slot;
    tU32 time;

    time = PDGetTotalTime();
    if (pQueue_it && pSlot_index == 4 && time - gLast_centre_headup < 1000) {
        if (gQueued_headup_count == 4) {
            KillOldestQueuedHeadup();
        }
        gQueued_headups[gQueued_headup_count].flash_rate = pFlash_rate;
        gQueued_headups[gQueued_headup_count].lifetime = pLifetime;
        gQueued_headups[gQueued_headup_count].font_index = pFont_index;
        strcpy(gQueued_headups[gQueued_headup_count].text, pText);
        gQueued_headup_count++;
        index = -1;
    } else {
        index = FindAHeadupHoleWoofBarkSoundsABitRude(pSlot_index);
        if (index >= 0) {
            if (pSlot_index == 4) {
                gLast_centre_headup = time;
            }
            headup_slot = &gProgram_state.current_car.headup_slots[gProgram_state.cockpit_on][pSlot_index];
            the_headup = &gHeadups[index];
            the_headup->data.coloured_text_info.coloured_font = &gFonts[-pFont_index];
            if (pSlot_index == 4) {
                the_headup->type = eHeadup_box_text;
            } else {
                the_headup->type = eHeadup_coloured_text;
            }
            strcpy(the_headup->data.coloured_text_info.text, pText);

            the_headup->slot_index = pSlot_index;
            the_headup->justification = headup_slot->justification;
            if (pSlot_index >= 0) {
                the_headup->cockpit_anchored = headup_slot->cockpit_anchored;
            } else {
                the_headup->cockpit_anchored = 0;
            }
            the_headup->field_0x3c = headup_slot->field_0x28;
            the_headup->dimmed_background = headup_slot->dimmed_background;
            the_headup->dim_left = headup_slot->dim_left;
            the_headup->dim_top = headup_slot->dim_top;
            the_headup->dim_right = headup_slot->dim_right;
            the_headup->dim_bottom = headup_slot->dim_bottom;
            the_headup->original_x = headup_slot->x;
            the_headup->right_edge = MungeHeadupWidth(the_headup) + the_headup->x;
            the_headup->y = headup_slot->y;
            if (pFlash_rate) {
                the_headup->flash_period = 1000 / pFlash_rate;
            } else {
                the_headup->flash_period = 0;
            }
            the_headup->last_flash = 0;
            the_headup->flash_state = 0;
            if (pLifetime) {
                the_headup->end_time = GetTotalTime() + pLifetime;
            } else {
                the_headup->end_time = 0;
            }
        }
    }
    return index;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x0044a380
// FUNCTION: CARMA2_SW 0x0044a510
// FUNCTION: CARMA2_CHEAT 0x0044a8a0
int C2_HOOK_FASTCALL NewTextHeadupSlot(int pSlot_index, int pFlash_rate, int pLifetime, int pFont_index, const char* pText) {
    return NewTextHeadupSlot2(pSlot_index, pFlash_rate, pLifetime, pFont_index, pText, 1);
}

// FUNCTION: CARMA2_HW 0x0044a3a0
// FUNCTION: CARMA2_SW 0x0044a530
// FUNCTION: CARMA2_CHEAT 0x0044a8c0
int C2_HOOK_FASTCALL NewImageHeadupSlot(int pSlot_index, int pFlash_rate, int pLifetime, int pImage_index) {
    int index;
    int width;
    tHeadup* the_headup;
    tHeadup_slot* headup_slot;

    index = FindAHeadupHoleWoofBarkSoundsABitRude(pSlot_index);
    if (index >= 0) {
        headup_slot = &gProgram_state.current_car.headup_slots[gProgram_state.cockpit_on][pSlot_index];
        the_headup = &gHeadups[index];
        the_headup->type = eHeadup_image;
        the_headup->slot_index = pSlot_index;
        the_headup->justification = headup_slot->justification;
        if (pSlot_index >= 0) {
            the_headup->cockpit_anchored = headup_slot->cockpit_anchored;
        } else {
            the_headup->cockpit_anchored = 0;
        }
        the_headup->dimmed_background = headup_slot->dimmed_background;
        the_headup->dim_left = headup_slot->dim_left;
        the_headup->dim_top = headup_slot->dim_top;
        the_headup->dim_right = headup_slot->dim_right;
        the_headup->dim_bottom = headup_slot->dim_bottom;
        the_headup->original_x = headup_slot->x;

        switch (headup_slot->justification) {
        case eJust_left:
            the_headup->x = the_headup->original_x;
            break;
        case eJust_right:
            width = DRTextWidth(&gFonts[gHud_messages[pImage_index].font1], gHud_messages[pImage_index].message);
            the_headup->x = the_headup->original_x + width;
            break;
        case eJust_centre:
            width = DRTextWidth(&gFonts[gHud_messages[pImage_index].font1], gHud_messages[pImage_index].message);
            the_headup->x = the_headup->original_x + width / 2;
            break;
        }
        the_headup->y = headup_slot->y;
        if (pFlash_rate != 0) {
            the_headup->flash_period = 1000 / pFlash_rate;
        } else {
            the_headup->flash_period = 0;
        }
        the_headup->last_flash = 0;
        the_headup->flash_state = 0;
        if (pLifetime != 0) {
            the_headup->end_time = GetTotalTime() + pLifetime;
        } else {
            the_headup->end_time = 0;
        }
        strcpy(the_headup->data.fancy_info.text, gHud_messages[pImage_index].message);
        the_headup->data.fancy_info.font_index = gHud_messages[pImage_index].font2;
        the_headup->data.fancy_info.font = &gFonts[gHud_messages[pImage_index].font1];
        switch (the_headup->justification) {
        case eJust_left:
            the_headup->data.fancy_info.offset = 0;
            width = DRTextWidth(the_headup->data.fancy_info.font, the_headup->data.fancy_info.text);
            the_headup->data.fancy_info.end_offset = -width;
            break;
        case eJust_right:
            width = DRTextWidth(the_headup->data.fancy_info.font, the_headup->data.fancy_info.text);
            the_headup->data.fancy_info.offset = width;
            the_headup->data.fancy_info.end_offset = 0;
            break;
        case eJust_centre:
            width = DRTextWidth(the_headup->data.fancy_info.font, the_headup->data.fancy_info.text);
            the_headup->data.fancy_info.offset = width / 2;
            width = DRTextWidth(the_headup->data.fancy_info.font, the_headup->data.fancy_info.text);
            the_headup->data.fancy_info.end_offset = -(width / 2);
            break;
        }
    }
    return index;
}

// FUNCTION: CARMA2_HW 0x0044a600
// FUNCTION: CARMA2_SW 0x0044a790
// FUNCTION: CARMA2_CHEAT 0x0044ab20
void C2_HOOK_FASTCALL DoFancyHeadup(int pIndex) {
    tU32 the_time;
    int temp_ref;
    int center;
    int width;
    tHeadup* the_headup;

    center = gCurrent_graf_data->width / 2;
    the_time = GetTotalTime();
    if (gMap_view == 2) {
        return;
    }
    if (gLast_fancy_index >= 0 && the_time - gLast_fancy_time <= 2000 && gLast_fancy_index > pIndex) {
        return;
    }
    temp_ref = NewImageHeadupSlot(6, 0, 2000, pIndex + 10);
    if (temp_ref >= 0) {
        gLast_fancy_index = pIndex;
        gLast_fancy_headup = temp_ref;
        gLast_fancy_time = the_time;

        the_headup = &gHeadups[temp_ref];
        the_headup->type = eHeadup_fancy;
        the_headup->data.fancy_info.fancy_stage = 0;
        the_headup->data.fancy_info.field_0x108 = 0;
        switch (the_headup->justification) {
        case eJust_left:
            the_headup->data.fancy_info.offset = center;
            width = DRTextWidth(the_headup->data.fancy_info.font, the_headup->data.fancy_info.text);
            the_headup->data.fancy_info.end_offset = -width;
            break;
        case eJust_right:
            width = DRTextWidth(the_headup->data.fancy_info.font, the_headup->data.fancy_info.text);
            the_headup->data.fancy_info.end_offset = center;
            the_headup->data.fancy_info.offset = center + width;
            break;
        case eJust_centre:
            width = DRTextWidth(the_headup->data.fancy_info.font, the_headup->data.fancy_info.text);
            the_headup->data.fancy_info.offset = center + width / 2;
            width = DRTextWidth(the_headup->data.fancy_info.font, the_headup->data.fancy_info.text);
            the_headup->data.fancy_info.end_offset = -center - width / 2;
            break;
        }
    }
}

/* FIXME: this is the Mac build's MoveHeadupTo; rec2's current MoveHeadupTo (0x0044a8a0) has no Mac counterpart */
// FUNCTION: CARMA2_HW 0x0044a860
// FUNCTION: CARMA2_SW 0x0044a9f0
// FUNCTION: CARMA2_CHEAT 0x0044ad80
void C2_HOOK_FASTCALL MoveHeadupKeepingOffset(int pHeadup_index, int pNew_x, int pNew_y) {
    int delta_x;
    tHeadup* the_headup;

    if (pHeadup_index >= 0) {
        the_headup = &gHeadups[pHeadup_index];
        delta_x = the_headup->x - the_headup->original_x;
        the_headup->original_x = pNew_x;
        the_headup->x = pNew_x + delta_x;
        the_headup->y = pNew_y;
    }
}

// FUNCTION: CARMA2_HW 0x0044a8a0
void C2_HOOK_FASTCALL MoveHeadupTo(int pHeadup_index, int pNew_x, int pNew_y) {
    tHeadup* the_headup;

    if (pHeadup_index >= 0) {
        the_headup = &gHeadups[pHeadup_index];
        the_headup->justification = eJust_left;
        the_headup->original_x = pNew_x;
        the_headup->x = pNew_x;
        the_headup->y = pNew_y;
    }
}

// FUNCTION: CARMA2_HW 0x0044a8d0
// FUNCTION: CARMA2_SW 0x0044aa60
// FUNCTION: CARMA2_CHEAT 0x0044adf0
void C2_HOOK_FASTCALL ChangeHeadupText(int pHeadup_index, char* pNew_text) {
    tHeadup* the_headup;

    if (pHeadup_index < 0) {
        return;
    }
    the_headup = &gHeadups[pHeadup_index];
    strcpy(the_headup->data.text_info.text, pNew_text);
    MungeHeadupWidth(the_headup);
}

// FUNCTION: CARMA2_HW 0x0044a920
// FUNCTION: CARMA2_SW 0x0044aab0
// FUNCTION: CARMA2_CHEAT 0x0044ae40
void C2_HOOK_FASTCALL ChangeHeadupFont(int pHeadup_index, int pFont) {

    if (pHeadup_index >= 0) {
        gHeadups[pHeadup_index].data.fancy_info.font = &gFonts[-pFont];
    }
}

// FUNCTION: CARMA2_HW 0x0044a950
// FUNCTION: CARMA2_SW 0x0044aae0
// FUNCTION: CARMA2_CHEAT 0x0044ae70
void C2_HOOK_FASTCALL ChangeHeadupImage(int pHeadup_index, int pImage_index) {
    tHeadup* headup;
    br_pixelmap* image;

    if (pHeadup_index >= 0) {
        image = gHeadup_images[pImage_index];
        headup = &gHeadups[pHeadup_index];
        headup->data.image_info.image = image;
        switch (headup->justification) {
        case eJust_left:
            headup->x = headup->original_x;
            break;
        case eJust_right:
            headup->x = headup->original_x - image->width;
            return;
        case eJust_centre:
            headup->x = headup->original_x - (image->width >> 1);
            return;
        default:
            return;
        }
    }
}

// FUNCTION: CARMA2_HW 0x0044a9b0
// FUNCTION: CARMA2_SW 0x0044ab40
// FUNCTION: CARMA2_CHEAT 0x0044aed0
void C2_HOOK_FASTCALL ChangeHeadupColour(int pHeadup_index, int pNew_colour) {

    if (pHeadup_index < 0) {
    } else {
        gHeadups[pHeadup_index].data.text_info.colour = gColours[pNew_colour];
    }
}

// FUNCTION: CARMA2_HW 0x0044a9d0
// FUNCTION: CARMA2_SW 0x0044ab60
// FUNCTION: CARMA2_CHEAT 0x0044aef0
void C2_HOOK_FASTCALL DoDamageScreen(tU32 pThe_time) {
    int i;
    int y_pitch;
    int the_step;
    int the_wobble_x;
    int the_wobble_y;
    br_pixelmap* the_image;
    tDamage_unit* the_damage;
#ifdef REC2_SW
    int shift_x;
    int shift_y;
#endif

    if (&gProgram_state.current_car != gCar_to_view) {
        return;
    }
#ifdef REC2_SW
    if (gHeadup_detail_level == 0 || gHeadup_detail_level == 3) {
        return;
    }
    shift_x = 0;
    shift_y = 0;
#endif

    if (gProgram_state.cockpit_on && gProgram_state.cockpit_image_index >= 0) {
        if (gProgram_state.which_view != eView_forward) {
            return;
        }
        the_wobble_x = gScreen_wobble_x;
        the_wobble_y = gScreen_wobble_y;
    } else {
        the_wobble_x = gProgram_state.current_car.damage_x_offset;
        the_wobble_y = gProgram_state.current_car.damage_y_offset;
#ifdef REC2_SW
        if (gNet_mode != eNet_mode_none) {
            shift_x = 56 - gProgram_state.current_car.damage_background_x;
            shift_y = -gProgram_state.current_car.damage_background_y;
        }
        DRPixelmapBlendyCopy(gBack_screen,
            (br_int_16)(gProgram_state.current_car.damage_background_x + shift_x),
            (br_int_16)(gProgram_state.current_car.damage_background_y + shift_y),
            gProgram_state.current_car.damage_background);
#endif
    }

#ifdef REC2_HW
    DRPixelmapCopy(gDamage_hud, gGrey_top5);
#endif
    for (i = 0; i < (int)REC2_ASIZE(gProgram_state.current_car.damage_units); ++i) {
        if (i != eDamage_driver) {
            the_damage = &gProgram_state.current_car.damage_units[i];
            the_image = the_damage->images;
            the_step = 5 * the_damage->damage_level / 100;
            y_pitch = (the_image->height / 2) / 5;
            DRPixelmapRectangleMaskedCopy(
#ifdef REC2_SW
                gBack_screen,
                (br_int_16)(the_wobble_x + shift_x + the_damage->x_coord),
                (br_int_16)(the_wobble_y + shift_y + the_damage->y_coord),
#else
                gDamage_hud,
                (br_int_16)(the_wobble_x + the_damage->x_coord),
                (br_int_16)(the_wobble_y + the_damage->y_coord),
#endif
                the_image,
                0,
                (br_int_16)(y_pitch * (2 * the_step + ((pThe_time / the_damage->periods[the_step]) & 1))),
                (br_int_16)the_image->width,
                (br_int_16)y_pitch);
        }
    }
}

// DoInstruments

// FUNCTION: CARMA2_HW 0x0044b050
// FUNCTION: CARMA2_SW 0x0044b1e0
// FUNCTION: CARMA2_CHEAT 0x0044b5a0
void C2_HOOK_FASTCALL DoSteeringWheel(tU32 pThe_time) {
    br_pixelmap* hands_image;
    int hands_index;

    (void)pThe_time;

    if (gProgram_state.current_car_index != gProgram_state.current_car.index) {
        return;
    }
    if (gProgram_state.cockpit_on && gProgram_state.cockpit_image_index >= 0 && gProgram_state.which_view == eView_forward) {
        hands_index = (int)floor(gProgram_state.current_car.number_of_hands_images * (-gProgram_state.current_car.steering_angle / 10.f + 1.f) / 2.0);
        if (hands_index < 0) {
            hands_index = 0;
        } else if (hands_index >= gProgram_state.current_car.number_of_hands_images) {
            hands_index = gProgram_state.current_car.number_of_hands_images - 1;
        }
        hands_image = gProgram_state.current_car.lhands_images[hands_index];
        if (hands_image != NULL) {
            DRPixelmapRectangleMaskedCopy(gBack_screen,
                (br_int_16)(gProgram_state.current_car.lhands_x[hands_index] + gScreen_wobble_x),
                (br_int_16)(gProgram_state.current_car.lhands_y[hands_index] + gScreen_wobble_y),
                hands_image, 0, 0, (br_int_16)hands_image->width, (br_int_16)hands_image->height);
        }
        hands_image = gProgram_state.current_car.rhands_images[hands_index];
        if (hands_image != NULL) {
            DRPixelmapRectangleMaskedCopy(gBack_screen,
                (br_int_16)(gProgram_state.current_car.rhands_x[hands_index] + gScreen_wobble_x),
                (br_int_16)(gProgram_state.current_car.rhands_y[hands_index] + gScreen_wobble_y),
                hands_image, 0, 0, (br_int_16)hands_image->width, (br_int_16)hands_image->height);
        }
    }
}

// FUNCTION: CARMA2_HW 0x0044b170
// FUNCTION: CARMA2_SW 0x0044b300
// FUNCTION: CARMA2_CHEAT 0x0044b6c0
void C2_HOOK_FASTCALL ChangingView(void) {
    tU32 the_time;

    the_time = PDGetTotalTime() - gProgram_state.view_change_start;
    if (gProgram_state.new_view == eView_undefined) {
        return;
    }
    gScreen_wobble_x = 0;
    gScreen_wobble_y = 0;
    if (the_time > 175 && gProgram_state.which_view == gProgram_state.new_view) {
        if (gProgram_state.pending_view != eView_undefined) {
            switch (gProgram_state.pending_view) {
            case eView_left:
                LookLeft();
                break;
            case eView_forward:
                LookForward();
                break;
            case eView_right:
                LookRight();
                break;
            default:
                break;
            }
        } else {
            gProgram_state.new_view = eView_undefined;
        }
    } else if (the_time > 87) {
        gProgram_state.which_view = gProgram_state.new_view;
        switch (gProgram_state.new_view) {
        case eView_left:
            gProgram_state.cockpit_image_index = 1;
            break;
        case eView_forward:
            gProgram_state.cockpit_image_index = 0;
            break;
        case eView_right:
            gProgram_state.cockpit_image_index = 2;
            break;
        default:
            break;
        }
        AdjustRenderScreenSize();
        if (gProgram_state.old_view < gProgram_state.new_view) {
            gScreen_wobble_x = (int)((double)(175 - the_time) * (double)gCurrent_graf_data->cock_margin_x * (2. / 175.));
        } else {
            gScreen_wobble_x = (int)((double)(175 - the_time) * (double)gCurrent_graf_data->cock_margin_x * (-2. / 175.));
        }
    } else {
        if (gProgram_state.old_view < gProgram_state.new_view) {
            gScreen_wobble_x = (int)((double)the_time * (double)gCurrent_graf_data->cock_margin_x * (-2. / 175.));
        } else {
            gScreen_wobble_x = (int)((double)the_time * (double)gCurrent_graf_data->cock_margin_x * (2. / 175.));
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0044b300
// FUNCTION: CARMA2_SW 0x0044b490
// FUNCTION: CARMA2_CHEAT 0x0044b850
void C2_HOOK_FASTCALL EarnCredits2(int pAmount, const char* pPrefix_text) {
    char s[256];
    int original_amount;
    tU32 the_time;

    if (gRace_finished) {
        return;
    }
    the_time = GetTotalTime();
    if (pAmount == 0) {
        return;
    }
    if (gCredit_multiplier != 0) {
        pAmount *= gCredit_multiplier;
    }
    original_amount = pAmount;
    if (gLast_credit_headup__displays >= 0 && the_time - gLast_earn_time < 2000) {
        pAmount += gLast_credit_amount;
    }
    gLast_credit_amount = pAmount;
    if (pAmount > 1) {
        sprintf(s, "%s%d %s", pPrefix_text, pAmount, GetMiscString(eMiscString_credits));
    } else if (pAmount > 0) {
        sprintf(s, "%s1 %s", pPrefix_text, GetMiscString(eMiscString_credit));
    } else if (pAmount < -1) {
        sprintf(s, "%s%s %d %s", GetMiscString(eMiscString_lost_credits_prefix), pPrefix_text, -pAmount, GetMiscString(eMiscString_credits));
    } else {
        sprintf(s, "%s%s 1 %s", pPrefix_text, GetMiscString(eMiscString_lost_credits_prefix), GetMiscString(eMiscString_credit));
    }
    gProgram_state.credits += original_amount;
    gLast_credit_headup__displays = NewTextHeadupSlot2(4, 0, 2000, -4, s, 1);
    gLast_earn_time = the_time;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x0044b440
// FUNCTION: CARMA2_SW 0x0044b5d0
// FUNCTION: CARMA2_CHEAT 0x0044b990
void C2_HOOK_FASTCALL EarnCredits(int pAmount) {
    EarnCredits2(pAmount, "");
}

// FUNCTION: CARMA2_HW 0x0044b450
// FUNCTION: CARMA2_SW 0x0044b5e0
// FUNCTION: CARMA2_CHEAT 0x0044b9a0
void C2_HOOK_FASTCALL EarnCredits100(int pAmount) {
    EarnCredits(pAmount - (pAmount + 50) % 100 + 50);
}

// FUNCTION: CARMA2_HW 0x0044b470
// FUNCTION: CARMA2_SW 0x0044b600
// FUNCTION: CARMA2_CHEAT 0x0044b9c0
int C2_HOOK_FASTCALL SpendCredits(int pAmount) {
    int amount;

    amount = gProgram_state.credits - pAmount;
    gProgram_state.credits = amount;
    if (amount < 0) {
        gProgram_state.credits = 0;
        return amount;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x0044b490
// FUNCTION: CARMA2_SW 0x0044b620
// FUNCTION: CARMA2_CHEAT 0x0044b9e0
void C2_HOOK_FASTCALL AwardTime(tU32 pTime) {
    char s[256];
    tU32 original_amount;
    tU32 the_time;
    int i;

    if (gRace_finished || gFreeze_timer || gNet_mode != eNet_mode_none || gCurrent_race.race_spec->no_time_awards) {
        return;
    }
    the_time = GetTotalTime();
    if (pTime != 0) {
        for (i = REC2_ASIZE(gOld_times) - 1; i > 0; i--) {
            gOld_times[i] = gOld_times[i - 1];
        }
        gOld_times[0] = pTime;
        original_amount = pTime;
        if (gLast_time_credit_headup >= 0 && the_time - gLast_time_earn_time < 2000) {
            pTime += gLast_time_credit_amount;
        }
        gLast_time_credit_amount = pTime;
        gTimer += original_amount * 1000;
        s[0] = '+';
        TimerString(1000 * pTime, &s[1], 0, 0, 0);
        gLast_time_credit_headup = NewTextHeadupSlot2(11, 0, 2000, -2, s, 1);
        gLast_time_earn_time = the_time;
    }
}

// FUNCTION: CARMA2_HW 0x0044b590
// FUNCTION: CARMA2_SW 0x0044b720
// FUNCTION: CARMA2_CHEAT 0x0044bae0
void C2_HOOK_FASTCALL AwardTime5(tU32 pTime) {
    // FIXME: AwardTime should be inlined in matched build
#ifdef REC2_MATCHING
    char s[256];
    tU32 original_amount;
    tU32 the_time;
    int i;
    tU32 rounded_time;

    rounded_time = pTime - (pTime + 2) % 5 + 2;
    if (gRace_finished || gFreeze_timer || gNet_mode != eNet_mode_none || gCurrent_race.race_spec->no_time_awards) {
        return;
    }
    the_time = GetTotalTime();
    if (rounded_time != 0) {
        for (i = REC2_ASIZE(gOld_times) - 1; i > 0; i--) {
            gOld_times[i] = gOld_times[i - 1];
        }
        gOld_times[0] = rounded_time;
        original_amount = rounded_time;
        if (gLast_time_credit_headup >= 0 && the_time - gLast_time_earn_time < 2000) {
            rounded_time += gLast_time_credit_amount;
        }
        gLast_time_credit_amount = rounded_time;
        gTimer += original_amount * 1000;
        s[0] = '+';
        TimerString(1000 * rounded_time, &s[1], 0, 0, 0);
        gLast_time_credit_headup = NewTextHeadupSlot2(11, 0, 2000, -2, s, 1);
        gLast_time_earn_time = the_time;
    }
#else
    AwardTime(pTime - (pTime + 2) % 5 + 2);
#endif
}

// FUNCTION: CARMA2_HW 0x0044ba10
// FUNCTION: CARMA2_SW 0x0044b830
void C2_HOOK_FASTCALL FullScreenTimedMessage(const char* pText) {
    LoadFont(1);
    ClearEntireScreen();
    DRPixelmapText(gBack_screen, 20, 50, &gFonts[1], pText, 600);
    PDScreenBufferSwap(0);
    WaitFor(500);
}

// DoTestHeadup
#ifdef REC2_HW
// FUNCTION: CARMA2_HW 0x0044b6a0
// FUNCTION: CARMA2_CHEAT 0x0044bbf0
void C2_HOOK_FASTCALL DoTestHeadup(void) {

    do_headup_material = !do_headup_material;
    if (do_headup_material) {
        BrMapUpdate(gCurrent_rev, BR_MAPU_ALL);
        gStatbarHUD1_material->colour_map = gCurrent_rev;
        BrMaterialUpdate(gStatbarHUD1_material, BR_MATU_COLOURMAP);
    }
    if (!do_headup_material) {
        BrMapUpdate(gDamage_hud, BR_MAPU_ALL);
        gStatbarHUD5_material->colour_map = gDamage_hud;
        BrMaterialUpdate(gStatbarHUD5_material, BR_MATU_COLOURMAP);
    }
    if (gNet_mode != eNet_mode_none) {
        if (gHeadup_detail_level % 3 > 0) {
            BrMatrix34Translate(&gStatbarHUD5_actor->t.t.mat, -448.f, 0.f, 0.f);
            RenderThisHeadup(gStatbarHUD5_actor);
            RenderThisHeadup(gStatbarHUD1_actor);
            if (gHeadup_detail_level % 3 > 1) {
                BrMatrix34Translate(&gArmour_actor->t.t.mat, 48.f, 35.f, 0.f);
                BrMatrix34Translate(&gPower_actor->t.t.mat, -102.f, 5.f, 0.f);
                BrMatrix34Translate(&gOffense_actor->t.t.mat, -252.f, -25.f, 0.f);
                RenderThisHeadup(gArmour_actor);
                RenderThisHeadup(gPower_actor);
                RenderThisHeadup(gOffense_actor);
            }
        }
        if (gHeadup_detail_level > 2) {
            RenderThisHeadup(gHeadup_actor);
        }
    } else {
        BrMatrix34Translate(&gArmour_actor->t.t.mat, 0.f, 0.f, 0.f);
        BrMatrix34Translate(&gPower_actor->t.t.mat, 0.f, 0.f, 0.f);
        BrMatrix34Translate(&gOffense_actor->t.t.mat, 0.f, 0.f, 0.f);
        if (gHeadup_detail_level % 3 > 0) {
            BrMatrix34Translate(&gStatbarHUD1_actor->t.t.mat, 142.f, 0.f, 0.f);
            BrMatrix34Translate(&gStatbarHUD5_actor->t.t.mat, -178.f, 0.f, 0.f);
            RenderThisHeadup(gStatbarHUD1_actor);
            RenderThisHeadup(gStatbarHUD5_actor);
            RenderThisHeadup(gTimerLeftHUD_actor);
            RenderThisHeadup(gTimerRightHUD_actor);
            if (gHeadup_detail_level % 3 > 1) {
                RenderThisHeadup(gArmour_actor);
                RenderThisHeadup(gPower_actor);
                RenderThisHeadup(gOffense_actor);
                RenderThisHeadup(gStatbarRightHUD_actor);
                RenderThisHeadup(gStatbarHUD3_actor);
                BrMatrix34Translate(&gStatbarHUD1_actor->t.t.mat, 0.f, 0.f, 0.f);
                BrMatrix34Translate(&gStatbarHUD5_actor->t.t.mat, 0.f, 0.f, 0.f);
            } else {
                PolyFontText(gHeadup_oppo_ped_text, 335, 50, kPolyfont_ingame_medium_blue, eJust_centre, 0);
            }
        }
        if (gHeadup_detail_level > 2) {
            RenderThisHeadup(gHeadup_actor);
        }
    }
}
#endif

// FUNCTION: CARMA2_HW 0x0044ba60
// FUNCTION: CARMA2_CHEAT 0x0044bfb0
int C2_HOOK_FASTCALL HighResHeadupWidth(int pWidth) {
    int width;

    if (gDevious_2d && gTexture_power_of_2) {
        width = 1;
        while (width < pWidth) {
            width <<= 1;
        }
        return width;
    }
    return pWidth;
}

// FUNCTION: CARMA2_HW 0x0044ba90
// FUNCTION: CARMA2_CHEAT 0x0044bfe0
int C2_HOOK_FASTCALL HighResHeadupHeight(int pHeight) {
    int height;

    if (gDevious_2d && gTexture_power_of_2) {
        height = 1;
        while (height < pHeight) {
            height <<= 1;
        }
        return height;
    }
    return pHeight;
}

// FUNCTION: CARMA2_HW 0x0044bac0
// FUNCTION: CARMA2_SW 0x0044b8a0
// FUNCTION: CARMA2_CHEAT 0x0044c010
void C2_HOOK_FASTCALL DrawThisCarIconNow(int pCar_index, int pX, int pY) {
#ifdef REC2_HW
    gCar_icons_model_actor->material->colour_map = gTexture_maps[gCar_icons[pCar_index].index];
    BrMaterialUpdate(gCar_icons_model_actor->material, BR_MATU_COLOURMAP);
    gCar_icons_model_actor->model = gCar_icons[pCar_index].model;
    BrMatrix34Translate(&gCar_icons_model_actor->t.t.mat, (br_scalar)pX, (br_scalar)-pY, 0.0f);
    BrActorAdd(g2d_camera, gCar_icons_model_actor);
    BrZsbSceneRender(g2d_camera, g2d_camera, gBack_screen, gDepth_buffer);
    BrActorRemove(gCar_icons_model_actor);
#endif
#ifdef REC2_SW
    DRPixelmapRectangleMaskedCopy(gBack_screen,
        pX,
        pY,
        gIcons_pix,
        0,
        pCar_index * gCurrent_graf_data->car_icon_height,
        gIcons_pix->width,
        gCurrent_graf_data->car_icon_height);
#endif
}

