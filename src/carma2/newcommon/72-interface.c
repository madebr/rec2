/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "72-interface.h"

#include "01-network.h"
#include "02-init.h"
#include "03-racestrt.h"
#include "04-netgame.h"
#include "05-drmem.h"
#include "07-structur.h"
#include "08-loading1.h"
#include "10-loading2.h"
#include "12-menuoptions.h"
#include "15-displays.h"
#include "16-graphics1.h"
#include "18-graphics2.h"
#include "18b-graphics2.h"
#include "19-font.h"
#include "24-loadsave.h"
#include "28-world3.h"
#include "30-opponent.h"

#include "35-intrface.h"
#include "40-main.h"
#include "41-utility.h"
#include "42-input.h"
#include "52-errors.h"
#include "53-controls.h"
#include "63-loading3.h"
#include "66-tintedpoly.h"
#include "69-sound.h"
#include "70-packfile.h"
#include "72-interface-loadgame.h"
#include "72-interface-main.h"
#include "72-interface-netsync.h"
#include "72-interface-network.h"
#include "72-interface-networksummary.h"
#include "72-interface-newgame.h"
#include "72-interface-options.h"
#include "72-interface-quit.h"
#include "72-interface-startgame.h"
#include "72-interface-wrecks.h"
#include "globvars.h"
#include "globvrpb.h"
#include "joystick.h"
#include "platform.h"
#include "rec2_macros.h"
#include "rec2_types.h"

#include "c2_stdlib.h"
#include "c2_string.h"
#include <ctype.h>

// GLOBAL: CARMA2_HW 0x00688b1c
// GLOBAL: CARMA2_SW 0x0068307c
// GLOBAL: CARMA2_CHEAT 0x006903c4
int gNet_storage_space_initialized;

// GLOBAL: CARMA2_HW 0x0059c820
// GLOBAL: CARMA2_SW 0x00597750
// GLOBAL: CARMA2_CHEAT 0x005a30a0
tNet_mode gFrontend_net_mode = eNet_mode_thinking_about_it;

// GLOBAL: CARMA2_HW 0x00763940
// GLOBAL: CARMA2_SW 0x00759ea0
// GLOBAL: CARMA2_CHEAT 0x0076afe0
br_actor* gFrontend_billboard_actors[8] = { 0 };

// GLOBAL: CARMA2_HW 0x00763960
// GLOBAL: CARMA2_SW 0x00759ec0
// GLOBAL: CARMA2_CHEAT 0x0076b000
tNet_game_options gNet_settings[9] = { 0 };

#ifdef REC2_MATCHING
// GLOBAL: CARMA2_HW 0x00763b10
// GLOBAL: CARMA2_SW 0x0075a070
int gINT_00763b10 = 0;
#endif


// GLOBAL: CARMA2_HW 0x00688aa8
// GLOBAL: CARMA2_SW 0x00683008
// GLOBAL: CARMA2_CHEAT 0x00690350
tU32 gFrontend_net_current_roll;

// GLOBAL: CARMA2_HW 0x00686efc
// GLOBAL: CARMA2_SW 0x0068163c
// GLOBAL: CARMA2_CHEAT 0x0068e7a4
tU32 gFrontend_net_last_roll;

// GLOBAL: CARMA2_HW 0x00686ec0
// GLOBAL: CARMA2_SW 0x00681600
// GLOBAL: CARMA2_CHEAT 0x0068e768
int gPlayer_lookup_netsummary[14];

// GLOBAL: CARMA2_HW 0x00763b20
// GLOBAL: CARMA2_SW 0x0075a080
// GLOBAL: CARMA2_CHEAT 0x0076b1c0
tNet_game_options gFrontend_net_options;

// GLOBAL: CARMA2_HW 0x00764eec
// GLOBAL: CARMA2_SW 0x0075b44c
// GLOBAL: CARMA2_CHEAT 0x0076c58c
tFrontendMenuType gFrontend_next_menu;

// GLOBAL: CARMA2_HW 0x00764ee8
// GLOBAL: CARMA2_SW 0x0075b448
// GLOBAL: CARMA2_CHEAT 0x0076c588
int gFrontend_change_car_selected_car;

// GLOBAL: CARMA2_HW 0x00687040
// GLOBAL: CARMA2_SW 0x00681780
// GLOBAL: CARMA2_CHEAT 0x0068e8e8
int gFrontend_car_image_outdated;

// GLOBAL: CARMA2_HW 0x00686828
// GLOBAL: CARMA2_SW 0x00680f68
// GLOBAL: CARMA2_CHEAT 0x0068e0d0
int gFrontend_opponent_profile_pic_needs_update;

// GLOBAL: CARMA2_HW 0x00688b20
// GLOBAL: CARMA2_SW 0x00683080
// GLOBAL: CARMA2_CHEAT 0x006903c8
int gFrontend_suppress_mouse;

// GLOBAL: CARMA2_HW 0x00688ab0
// GLOBAL: CARMA2_SW 0x00683010
// GLOBAL: CARMA2_CHEAT 0x00690358
tConnected_items* gConnected_items;

// GLOBAL: CARMA2_HW 0x00686f08
// GLOBAL: CARMA2_SW 0x00681648
// GLOBAL: CARMA2_CHEAT 0x0068e7b0
int gCount_connected_items_indices;

// GLOBAL: CARMA2_HW 0x00687018
// GLOBAL: CARMA2_SW 0x00681758
// GLOBAL: CARMA2_CHEAT 0x0068e8c0
int gConnected_items_indices[6];

// GLOBAL: CARMA2_HW 0x00686508
// GLOBAL: CARMA2_SW 0x00680c48
// GLOBAL: CARMA2_CHEAT 0x0068ddb0
tStruct_00686508* gPTR_00686508;

// GLOBAL: CARMA2_HW 0x006864d0
// GLOBAL: CARMA2_SW 0x00680c10
// GLOBAL: CARMA2_CHEAT 0x0068dd78
tU32 gNet_synch_start;

// GLOBAL: CARMA2_HW 0x00686820
// GLOBAL: CARMA2_SW 0x00680f60
// GLOBAL: CARMA2_CHEAT 0x0068e0c8
tFrontend_slider* gCurrent_frontend_scrollbars;

// GLOBAL: CARMA2_HW 0x005d6410
// GLOBAL: CARMA2_SW 0x005d1340
// GLOBAL: CARMA2_CHEAT 0x005dcc90
tFrontend_spec gFrontend_CHANGE_CAR = {
    "ChangeCar",
    0,
    15,
    ChangeCarMenuInfunc,
    ChangeCarMenuOutfunc,
    FRONTEND_ChangeCarMenuHandler,
    &gFrontend_MAIN,
    0,
    0,
    0,
    5,
    0,
    4,
    {
        { 0x402, CarClickPrev, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x402, CarClickNext, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x404, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x404, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x404, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x404, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x402, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x402, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x402, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x402, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x402, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x402, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x402, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x7, ChangeCarOK, &gFrontend_MAIN, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x8, ChangeCarCancel, &gFrontend_MAIN, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
    },
};

// GLOBAL: CARMA2_HW 0x0063e528
// GLOBAL: CARMA2_SW 0x00639458
// GLOBAL: CARMA2_CHEAT 0x00644da8
tFrontend_spec gFrontend_GRAPHICS = {
    "Graphics",
    0,
    53,
    Graphics_Infunc,
    Graphics_Outfunc,
    Generic_MenuHandler,
    &gFrontend_OPTIONS,
    1,
    0,
    0,
    8,
    0,
    0,
    {
        { 0xf9, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x7, temp, (tFrontend_spec*)1, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x22, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x34, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x35, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x36, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x37, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x24, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x40, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x41, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x42, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x43, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x25, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x40, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x41, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x42, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x43, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x23, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x3b, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x3c, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x3d, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x28, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x44, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x45, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x46, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x2a, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x2b, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x2c, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x2d, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x26, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x38, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x39, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x27, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x38, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x39, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x29, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x38, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x39, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x2e, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x38, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x39, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x2f, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x38, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x39, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0xf8, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x38, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x39, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0xe2, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x38, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x39, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0xe3, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
        { 0x38, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
        { 0x39, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 1, 1 },
    },
};

// GLOBAL: CARMA2_HW 0x00604730
// GLOBAL: CARMA2_SW 0x005ff660
// GLOBAL: CARMA2_CHEAT 0x0060afb0
tFrontend_item_spec gDefault_last_interface_item = {
    0x401, temp, NULL, 0, 0, 0, 0, 0, 0, 0, 0, 1,
};

// GLOBAL: CARMA2_HW 0x006864f4
// GLOBAL: CARMA2_SW 0x00680c34
// GLOBAL: CARMA2_CHEAT 0x0068dd9c
int gFrontend_scrollbars_updated;

// GLOBAL: CARMA2_HW 0x006864f8
// GLOBAL: CARMA2_SW 0x00680c38
// GLOBAL: CARMA2_CHEAT 0x0068dda0
int gFrontend_controls_count_keys;

// GLOBAL: CARMA2_HW 0x00688440
// GLOBAL: CARMA2_SW 0x006829a0
// GLOBAL: CARMA2_CHEAT 0x0068fce8
int gOrig_key_map_index;

// GLOBAL: CARMA2_HW 0x00688444
// GLOBAL: CARMA2_SW 0x006829a4
// GLOBAL: CARMA2_CHEAT 0x0068fcec
int gFrontend_dragging_slider;

// GLOBAL: CARMA2_HW 0x006869e0
// GLOBAL: CARMA2_SW 0x00681120
// GLOBAL: CARMA2_CHEAT 0x0068e288
int gBackup_key_mappings[4][77] = { 0 };

// GLOBAL: CARMA2_HW 0x00686eb0
// GLOBAL: CARMA2_SW 0x006815f0
int gINT_00686eb0 = 0;

// GLOBAL: CARMA2_HW 0x00688700
// GLOBAL: CARMA2_SW 0x00682c60
// GLOBAL: CARMA2_CHEAT 0x0068ffa8
int gOrig_joystick_index;

// GLOBAL: CARMA2_HW 0x00688704
// GLOBAL: CARMA2_SW 0x00682c64
// GLOBAL: CARMA2_CHEAT 0x0068ffac
float gOriginal_joystick_x;

// GLOBAL: CARMA2_HW 0x00688708
// GLOBAL: CARMA2_SW 0x00682c68
// GLOBAL: CARMA2_CHEAT 0x0068ffb0
float gOriginal_joystick_y;

// GLOBAL: CARMA2_HW 0x0068870c
// GLOBAL: CARMA2_SW 0x00682c6c
// GLOBAL: CARMA2_CHEAT 0x0068ffb4
int gOriginal_joystick_fbb;

// GLOBAL: CARMA2_HW 0x00688710
// GLOBAL: CARMA2_SW 0x00682c70
// GLOBAL: CARMA2_CHEAT 0x0068ffb8
int gOriginal_joystick_dpad;

// GLOBAL: CARMA2_HW 0x00604900
// GLOBAL: CARMA2_SW 0x005ff830
// GLOBAL: CARMA2_CHEAT 0x0060b180
int gFrontend_controls_indices[15] = {
    12, 13, 17, 18, 22, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35
};

// GLOBAL: CARMA2_HW 0x00604940
// GLOBAL: CARMA2_SW 0x005ff870
// GLOBAL: CARMA2_CHEAT 0x0060b1c0
tFrontend_spec gFrontend_CONTROLS = {
    "Controls",
    0,
    68,
    Controls_Infunc,
    Controls_Outfunc,
    Generic_MenuHandler,
    &gFrontend_OPTIONS,
    0,
    0,
    0,
    7,
    0,
    0,
    {
        { 0x402, temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 1, 0, },
#ifdef REC2_SW
        { 0x402, temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 0, },
        { 0x402, temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 0, },
        { 0x402, temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 0, },
        { 0x402, temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 0, },
        { 0x402, temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 0, },
        { 0x402, temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 0, },
        { 0x402, temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 0, },
        { 0x402, temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 0, },
        { 0x402, temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 0, },
#else
        { 0x402, temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 1, },
        { 0x402, temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 1, },
        { 0x402, temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 1, },
        { 0x402, temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 1, },
        { 0x402, temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 1, },
        { 0x402, temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 1, },
        { 0x402, temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 1, },
        { 0x402, temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 1, },
        { 0x402, temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 1, },
#endif
        { 0x56,  Controls_JoystickToggle,       NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x57,  Controls_JoystickToggle,       NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x59,  temp,                          NULL,       0, 0,  0,  0, 0, 0, 0, 0, 1, },
        { 0x5b,  temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 1, },
        { 0x402, temp,                          NULL,       0, 0,  0,  0, 0, 0, 0, 1, 1, 1, 0, 1, 1, },
        { 0x402, temp,                          NULL,       0, 0,  0,  0, 0, 0, 0, 1, 1, 1, 0, 0, 0, },
        { 0x402, temp,                          NULL,       0, 0,  0,  0, 0, 0, 0, 1, 1, 1, 0, 0, 0, },
        { 0x5a,  temp,                          NULL,       0, 0,  0,  0, 0, 0, 0, 0, 1, 0, 0, 0, 0, },
        { 0x5c,  temp,                          NULL,       0, 0,  0,  0, 0, 0, 0, 0, 1, 0, 0, 0, 0, },
        { 0x402, temp,                          NULL,       0, 0,  0,  0, 0, 0, 0, 1, 1, 1, 0, 1, 1, },
        { 0x402, temp,                          NULL,       0, 0,  0,  0, 0, 0, 0, 1, 1, 1, 0, 0, 0, },
        { 0x402, temp,                          NULL,       0, 0,  0,  0, 0, 0, 0, 1, 1, 1, 0, 0, 0, },
        { 0x63,  temp,                          NULL,       0, 0,  0,  0, 0, 0, 0, 0, 1, 0, 0, 0, 0, },
        { 0x402, temp,                          NULL,       0, 0,  0,  0, 0, 0, 0, 1, 1, 1, 0, 1, 1, },
        { 0x402, temp,                          NULL,       0, 0,  0,  0, 0, 0, 0, 1, 1, 1, 0, 0, 0, },
        { 0x402, temp,                          NULL,       0, 0,  0,  0, 0, 0, 0, 1, 1, 1, 0, 0, 0, },
        { 0x61,  temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 1, },
        { 0x5f,  temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 1, },
        { 0x62,  temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 1, },
        { 0x61,  temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 1, },
        { 0x5f,  temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 1, },
        { 0x62,  temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 1, },
        { 0x61,  temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 1, },
        { 0x60,  temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 1, },
        { 0x62,  temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 1, },
        { 0xef,  temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 1, },
        { 0xf1,  Controls_JoystickDpadToggle,   NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0xf2,  Controls_JoystickDpadToggle,   NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x68,  temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 1, },
        { 0xf3,  Controls_SwitchKeymapSet,      NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0xf4,  Controls_SwitchKeymapSet,      NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0xf5,  Controls_SwitchKeymapSet,      NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0xf6,  Controls_SwitchKeymapSet,      NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x404, Controls_SlotActivated,        NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x404, Controls_SlotActivated,        NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x404, Controls_SlotActivated,        NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x404, Controls_SlotActivated,        NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x404, Controls_SlotActivated,        NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x404, Controls_SlotActivated,        NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x404, Controls_SlotActivated,        NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x404, Controls_SlotActivated,        NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x404, Controls_SlotActivated,        NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x404, Controls_SlotActivated,        NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x404, Controls_SlotActivated,        NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x404, Controls_SlotActivated,        NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x404, Controls_SlotActivated,        NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x404, Controls_SlotActivated,        NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x404, Controls_SlotActivated,        NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x404, Controls_SlotActivated,        NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x404, Controls_SlotActivated,        NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x404, Controls_SlotActivated,        NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x404, Controls_SlotActivated,        NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x404, Controls_SlotActivated,        NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x403, Controls_KeyUp,                NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0x403, Controls_KeyDown,              NULL,       0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0xee,  temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 1, },
        { 0xf0,  temp,                          NULL,       0, 17, 18, 0, 0, 0, 0, 0, 1, },
        { 0x7,   Controls_Ok,                   (void*)1,   0, 0,  0,  0, 0, 0, 0, 1, 1, },
    },
};

// GLOBAL: CARMA2_HW 0x00686f68
// GLOBAL: CARMA2_SW 0x006816a8
// GLOBAL: CARMA2_CHEAT 0x0068e810
tFrontend_slider gControls_slider_1;

// GLOBAL: CARMA2_HW 0x006883c8
// GLOBAL: CARMA2_SW 0x00682928
// GLOBAL: CARMA2_CHEAT 0x0068fc70
tFrontend_slider gControls_slider_2;

// GLOBAL: CARMA2_HW 0x00688ac0
// GLOBAL: CARMA2_SW 0x00683020
// GLOBAL: CARMA2_CHEAT 0x00690368
tFrontend_slider gControls_slider_3;

// GLOBAL: CARMA2_HW 0x006864fc
// GLOBAL: CARMA2_SW 0x00680c3c
// GLOBAL: CARMA2_CHEAT 0x0068dda4
int gFrontend_netsummary_first_iteration;

// GLOBAL: CARMA2_HW 0x00688718
// GLOBAL: CARMA2_SW 0x00682c78
// GLOBAL: CARMA2_CHEAT 0x0068ffc0
tJoinable_game gGames_to_join[6] = { 0 };

// GLOBAL: CARMA2_HW 0x00688748
// GLOBAL: CARMA2_SW 0x00682ca8
// GLOBAL: CARMA2_CHEAT 0x0068fff0
int gINT_00688748 = 0;

// GLOBAL: CARMA2_HW 0x00688760
// GLOBAL: CARMA2_SW 0x00682cc0
// GLOBAL: CARMA2_CHEAT 0x00690008
int gLast_graph_sel;

// GLOBAL: CARMA2_HW 0x00686850
// GLOBAL: CARMA2_SW 0x00680f90
// GLOBAL: CARMA2_CHEAT 0x0068e0f8
br_pixelmap* gFrontend_images[100];

// GLOBAL: CARMA2_HW 0x00687248
// GLOBAL: CARMA2_SW 0x006817a8
// GLOBAL: CARMA2_CHEAT 0x0068eaf0
tFrontend_brender_item gFrontend_brender_items[100]; /* FIXME: parametrize size + index of last item */

// GLOBAL: CARMA2_HW 0x00688770
// GLOBAL: CARMA2_SW 0x00682cd0
// GLOBAL: CARMA2_CHEAT 0x00690018
int gFrontend_selected_item_index;

// GLOBAL: CARMA2_HW 0x00688780
// GLOBAL: CARMA2_SW 0x00682ce0
// GLOBAL: CARMA2_CHEAT 0x00690028
tSave_game gStashed_save_game;

// GLOBAL: CARMA2_HW 0x0068b8a0
// GLOBAL: CARMA2_SW 0x00685e00
// GLOBAL: CARMA2_CHEAT 0x00693148
tRace_group_spec* gRace_groups;

// GLOBAL: CARMA2_HW 0x00688af4
// GLOBAL: CARMA2_SW 0x00683054
// GLOBAL: CARMA2_CHEAT 0x0069039c
char* gFrontend_current_input;

// GLOBAL: CARMA2_HW 0x00688af8
// GLOBAL: CARMA2_SW 0x00683058
// GLOBAL: CARMA2_CHEAT 0x006903a0
float gFrontend_wreck_bought_car_dz;

// GLOBAL: CARMA2_HW 0x0068723c
// GLOBAL: CARMA2_SW 0x0068179c
// GLOBAL: CARMA2_CHEAT 0x0068eae4
int gFrontend_text_input_item_index;

// GLOBAL: CARMA2_HW 0x00763900
// GLOBAL: CARMA2_SW 0x00759e60
// GLOBAL: CARMA2_CHEAT 0x0076afa0
char gFrontend_original_player_name[32];

// GLOBAL: CARMA2_HW 0x0059b0d8
// GLOBAL: CARMA2_SW 0x00596008
// GLOBAL: CARMA2_CHEAT 0x005a1958
int gINT_0059b0d8 = -1;

// GLOBAL: CARMA2_HW 0x0059b0dc
// GLOBAL: CARMA2_SW 0x0059600c
// GLOBAL: CARMA2_CHEAT 0x005a195c
int gFrontend_wrecks_rotate_prev_x = -1;

// GLOBAL: CARMA2_HW 0x0059b0e0
// GLOBAL: CARMA2_SW 0x00596010
// GLOBAL: CARMA2_CHEAT 0x005a1960
int gFrontend_wrecks_rotate_prev_y = -1;

// GLOBAL: CARMA2_HW 0x0059b0d0
// GLOBAL: CARMA2_SW 0x00596000
// GLOBAL: CARMA2_CHEAT 0x005a1950
int gFrontend_stuff_not_loaded = 1;

// GLOBAL: CARMA2_HW 0x0059b0d4
// GLOBAL: CARMA2_SW 0x00596004
// GLOBAL: CARMA2_CHEAT 0x005a1954
int gFrontend_maximum_input_length = 9;

// GLOBAL: CARMA2_HW 0x00763924
// GLOBAL: CARMA2_SW 0x00759e84
// GLOBAL: CARMA2_CHEAT 0x0076afc4
int gHierarchy_has_actor;

// GLOBAL: CARMA2_HW 0x00763920
// GLOBAL: CARMA2_SW 0x00759e80
// GLOBAL: CARMA2_CHEAT 0x0076afc0
tNet_game_type gFrontend_game_type;

// GLOBAL: CARMA2_HW 0x00763928
// GLOBAL: CARMA2_SW 0x00759e88
// GLOBAL: CARMA2_CHEAT 0x0076afc8
int gPicked_wreck;

// GLOBAL: CARMA2_HW 0x00763b5c
// GLOBAL: CARMA2_SW 0x0075a0bc
// GLOBAL: CARMA2_CHEAT 0x0076b1fc
tWreck_gallery_car_info gWreck_gallery_car_infos[30];

// GLOBAL: CARMA2_HW 0x00688aec
// GLOBAL: CARMA2_SW 0x0068304c
// GLOBAL: CARMA2_CHEAT 0x00690394
br_actor* gFrontend_wrecks_actor;

// GLOBAL: CARMA2_HW 0x00688af0
// GLOBAL: CARMA2_SW 0x00683050
// GLOBAL: CARMA2_CHEAT 0x00690398
br_actor* gFrontend_wrecks_camera;

// GLOBAL: CARMA2_HW 0x00688afc
// GLOBAL: CARMA2_SW 0x0068305c
// GLOBAL: CARMA2_CHEAT 0x006903a4
int gFrontend_wrecks_hscroll;

// GLOBAL: CARMA2_HW 0x007635e4
// GLOBAL: CARMA2_SW 0x00759b44
// GLOBAL: CARMA2_CHEAT 0x0076ac84
br_pixelmap* gFrontend_wrecks_pixelmap;

// GLOBAL: CARMA2_HW 0x007635ec
// GLOBAL: CARMA2_SW 0x00759b4c
// GLOBAL: CARMA2_CHEAT 0x0076ac8c
tU32 gFrontend_wrecks_previous_update;

// GLOBAL: CARMA2_HW 0x00763600
// GLOBAL: CARMA2_SW 0x00759b60
// GLOBAL: CARMA2_CHEAT 0x0076aca0
char gFrontend_host_join_buffer[256];

// GLOBAL: CARMA2_HW 0x00763714
// GLOBAL: CARMA2_SW 0x00759c74
// GLOBAL: CARMA2_CHEAT 0x0076adb4
tNet_game_details* gGame_to_join;

// GLOBAL: CARMA2_HW 0x007638a8
// GLOBAL: CARMA2_SW 0x00759e08
// GLOBAL: CARMA2_CHEAT 0x0076af48
const char* gFrontend_has_joined_text;

// GLOBAL: CARMA2_HW 0x007638e0
// GLOBAL: CARMA2_SW 0x00759e40
// GLOBAL: CARMA2_CHEAT 0x0076af80
int gFrontend_net_car_index;

// GLOBAL: CARMA2_HW 0x00763844
// GLOBAL: CARMA2_SW 0x00759da4
// GLOBAL: CARMA2_CHEAT 0x0076aee4
br_actor* gFrontend_wrecks_light;

// GLOBAL: CARMA2_HW 0x00686834
// GLOBAL: CARMA2_SW 0x00680f74
// GLOBAL: CARMA2_CHEAT 0x0068e0dc
tU32 gCredits_scroll_start;

// GLOBAL: CARMA2_HW 0x006883c0
// GLOBAL: CARMA2_SW 0x00682920
// GLOBAL: CARMA2_CHEAT 0x0068fc68
int gCredits_line_count;

// GLOBAL: CARMA2_HW 0x00686f04
// GLOBAL: CARMA2_SW 0x00681644
// GLOBAL: CARMA2_CHEAT 0x0068e7ac
int* gCredits_heights;

// GLOBAL: CARMA2_HW 0x00687238
// GLOBAL: CARMA2_SW 0x00681798
// GLOBAL: CARMA2_CHEAT 0x0068eae0
int* gCredits_throbs;

// GLOBAL: CARMA2_HW 0x00688448
// GLOBAL: CARMA2_SW 0x006829a8
// GLOBAL: CARMA2_CHEAT 0x0068fcf0
char** gCredits_texts;

// GLOBAL: CARMA2_HW 0x0068843c
// GLOBAL: CARMA2_SW 0x0068299c
// GLOBAL: CARMA2_CHEAT 0x0068fce4
tU32 gFrontend_last_scroll;

// GLOBAL: CARMA2_HW 0x0068682c
// GLOBAL: CARMA2_SW 0x00680f6c
// GLOBAL: CARMA2_CHEAT 0x0068e0d4
int* gCredits_fonts;

// GLOBAL: CARMA2_HW 0x00686f90
// GLOBAL: CARMA2_SW 0x006816d0
// GLOBAL: CARMA2_CHEAT 0x0068e838
int gCredits_total_height;

// GLOBAL: CARMA2_HW 0x006886d0
// GLOBAL: CARMA2_SW 0x00682c30
// GLOBAL: CARMA2_CHEAT 0x0068ff78
double gFrontend_throb_factor;

// GLOBAL: CARMA2_HW 0x00688b10
// GLOBAL: CARMA2_SW 0x00683070
// GLOBAL: CARMA2_CHEAT 0x006903b8
br_actor* gFrontend_menu_camera;

// GLOBAL: CARMA2_HW 0x007638ac
// GLOBAL: CARMA2_SW 0x00759e0c
// GLOBAL: CARMA2_CHEAT 0x0076af4c
int gFrontend_load_game_index_top;

// GLOBAL: CARMA2_HW 0x00763898
// GLOBAL: CARMA2_SW 0x00759df8
// GLOBAL: CARMA2_CHEAT 0x0076af38
int gFrontend_scroll_time_left;

// GLOBAL: CARMA2_HW 0x0076389c
// GLOBAL: CARMA2_SW 0x00759dfc
// GLOBAL: CARMA2_CHEAT 0x0076af3c
int gFrontend_scroll_time_increment;

// GLOBAL: CARMA2_HW 0x00764e98
// GLOBAL: CARMA2_SW 0x0075b3f8
// GLOBAL: CARMA2_CHEAT 0x0076c538
int gRace_index;

// GLOBAL: CARMA2_HW 0x00764e9c
// GLOBAL: CARMA2_SW 0x0075b3fc
// GLOBAL: CARMA2_CHEAT 0x0076c53c
int gFrontend_count_saved_games;

// GLOBAL: CARMA2_HW 0x00763890
// GLOBAL: CARMA2_SW 0x00759df0
// GLOBAL: CARMA2_CHEAT 0x0076af30
int gFrontend_wrecks_current;

// GLOBAL: CARMA2_HW 0x00763894
// GLOBAL: CARMA2_SW 0x00759df4
// GLOBAL: CARMA2_CHEAT 0x0076af34
tU32 gFrontend_scroll_last_update;

// GLOBAL: CARMA2_HW 0x00688b00
// GLOBAL: CARMA2_SW 0x00683060
// GLOBAL: CARMA2_CHEAT 0x006903a8
int gFrontend_wrecks_pending_hscroll;

// GLOBAL: CARMA2_HW 0x00688b04
// GLOBAL: CARMA2_SW 0x00683064
// GLOBAL: CARMA2_CHEAT 0x006903ac
int gFrontend_mouse_down;

// GLOBAL: CARMA2_HW 0x0068875c
// GLOBAL: CARMA2_SW 0x00682cbc
// GLOBAL: CARMA2_CHEAT 0x00690004
tU32 gFrontend_time_last_input;

// GLOBAL: CARMA2_HW 0x00764ee4
// GLOBAL: CARMA2_SW 0x0075b444
// GLOBAL: CARMA2_CHEAT 0x0076c584
int gNet_join_host_result;  // FIXME: use union instead?

// GLOBAL: CARMA2_HW 0x00688b08
// GLOBAL: CARMA2_SW 0x00683068
// GLOBAL: CARMA2_CHEAT 0x006903b0
int gPrev_frontend_mouse_down;

// GLOBAL: CARMA2_HW 0x006883a8
// GLOBAL: CARMA2_SW 0x00682908
// GLOBAL: CARMA2_CHEAT 0x0068fc50
int gFrontend_leave_current_menu;

// GLOBAL: CARMA2_HW 0x006883b0
// GLOBAL: CARMA2_SW 0x00682910
// GLOBAL: CARMA2_CHEAT 0x0068fc58
tStruct_00686508 gUNK_006883b0;

// GLOBAL: CARMA2_HW 0x00688abc
// GLOBAL: CARMA2_SW 0x0068301c
// GLOBAL: CARMA2_CHEAT 0x00690364
tFrontend_spec* gCurrent_frontend_spec;

// GLOBAL: CARMA2_HW 0x007635f0
// GLOBAL: CARMA2_SW 0x00759b50
// GLOBAL: CARMA2_CHEAT 0x0076ac90
br_uint_32 gFrontend_APO_Colour_1;

// GLOBAL: CARMA2_HW 0x007635e0
// GLOBAL: CARMA2_SW 0x00759b40
// GLOBAL: CARMA2_CHEAT 0x0076ac80
br_uint_32 gFrontend_APO_Colour_2;

// GLOBAL: CARMA2_HW 0x00763700
// GLOBAL: CARMA2_SW 0x00759c60
// GLOBAL: CARMA2_CHEAT 0x0076ada0
br_uint_32 gFrontend_APO_Colour_3;

// GLOBAL: CARMA2_HW 0x00763720
// GLOBAL: CARMA2_SW 0x00759c80
// GLOBAL: CARMA2_CHEAT 0x0076adc0
tWreck_gallery_sell_info gWreck_gallery_sell_infos[32];

// GLOBAL: CARMA2_HW 0x0068650c
// GLOBAL: CARMA2_SW 0x00680c4c
// GLOBAL: CARMA2_CHEAT 0x0068ddb4
br_actor* gFrontend_actor;

// GLOBAL: CARMA2_HW 0x00686f10
// GLOBAL: CARMA2_SW 0x00681650
// GLOBAL: CARMA2_CHEAT 0x0068e7b8
br_material* gFrontend_backdrop_materials[3];

// GLOBAL: CARMA2_HW 0x00686f20
// GLOBAL: CARMA2_SW 0x00681660
// GLOBAL: CARMA2_CHEAT 0x0068e7c8
br_token_value gFrontend_backdrop1_material_prims[3];

// GLOBAL: CARMA2_HW 0x00686f38
// GLOBAL: CARMA2_SW 0x00681678
// GLOBAL: CARMA2_CHEAT 0x0068e7e0
br_token_value gFrontend_backdrop2_material_prims[3];

// GLOBAL: CARMA2_HW 0x00686f50
// GLOBAL: CARMA2_SW 0x00681690
// GLOBAL: CARMA2_CHEAT 0x0068e7f8
br_token_value gFrontend_backdrop0_material_prims[3];

// GLOBAL: CARMA2_HW 0x00686f94
// GLOBAL: CARMA2_SW 0x006816d4
// GLOBAL: CARMA2_CHEAT 0x0068e83c
br_actor* gFrontend_camera;

// GLOBAL: CARMA2_HW 0x00687030
// GLOBAL: CARMA2_SW 0x00681770
// GLOBAL: CARMA2_CHEAT 0x0068e8d8
br_actor* gFrontend_backdrop_actors[3];

// GLOBAL: CARMA2_HW 0x0068703c
// GLOBAL: CARMA2_SW 0x0068177c
// GLOBAL: CARMA2_CHEAT 0x0068e8e4
undefined4 gDAT_0068703c;

// GLOBAL: CARMA2_HW 0x0068683c
// GLOBAL: CARMA2_SW 0x00680f7c
// GLOBAL: CARMA2_CHEAT 0x0068e0e4
int gFrontend_count_brender_items;

// GLOBAL: CARMA2_HW 0x00764ee0
// GLOBAL: CARMA2_SW 0x0075b440
// GLOBAL: CARMA2_CHEAT 0x0076c580
int gFrontend_remove_current_backdrop;

// GLOBAL: CARMA2_HW 0x00686f8c
// GLOBAL: CARMA2_SW 0x006816cc
// GLOBAL: CARMA2_CHEAT 0x0068e834
br_pixelmap* gFrontend_backdrop;

// GLOBAL: CARMA2_HW 0x00688ae8
// GLOBAL: CARMA2_SW 0x00683048
// GLOBAL: CARMA2_CHEAT 0x00690390
br_colour gFrontend_some_color;

// GLOBAL: CARMA2_HW 0x006870b8
// GLOBAL: CARMA2_CHEAT 0x0068e960
tFrontend_model gFrontend_A_models[13];

// GLOBAL: CARMA2_HW 0x00687188
// GLOBAL: CARMA2_CHEAT 0x0068ea30
tFrontend_model gFrontend_B_models[11];

// GLOBAL: CARMA2_HW 0x00687058
// GLOBAL: CARMA2_CHEAT 0x0068e900
tFrontend_model gFrontend_C_models[6];

// GLOBAL: CARMA2_HW 0x00688378
// GLOBAL: CARMA2_SW 0x006828d8
// GLOBAL: CARMA2_CHEAT 0x0068fc20
br_model* gFrontend_A_model_from;

// GLOBAL: CARMA2_HW 0x0068844c
// GLOBAL: CARMA2_SW 0x006829ac
// GLOBAL: CARMA2_CHEAT 0x0068fcf4
br_model* gFrontend_A_model_to;

// GLOBAL: CARMA2_HW 0x00688768
// GLOBAL: CARMA2_SW 0x00682cc8
// GLOBAL: CARMA2_CHEAT 0x00690010
br_model* gFrontend_B_model_from;

// GLOBAL: CARMA2_HW 0x006886e0
// GLOBAL: CARMA2_SW 0x00682c40
// GLOBAL: CARMA2_CHEAT 0x0068ff88
br_model* gFrontend_B_model_to;

// GLOBAL: CARMA2_HW 0x006886e8
// GLOBAL: CARMA2_SW 0x00682c48
// GLOBAL: CARMA2_CHEAT 0x0068ff90
tStruct_00686508 gUNK_006886e8;

// GLOBAL: CARMA2_HW 0x00686504
// GLOBAL: CARMA2_SW 0x00680c44
// GLOBAL: CARMA2_CHEAT 0x0068ddac
br_model* gFrontend_C_model_from;

// GLOBAL: CARMA2_HW 0x006864e0
// GLOBAL: CARMA2_SW 0x00680c20
// GLOBAL: CARMA2_CHEAT 0x0068dd88
int gFrontend_backdrop0_opacity_mode;

// GLOBAL: CARMA2_HW 0x006864dc
// GLOBAL: CARMA2_SW 0x00680c1c
// GLOBAL: CARMA2_CHEAT 0x0068dd84
int gFrontend_backdrop1_opacity_mode;

// GLOBAL: CARMA2_HW 0x006864d4
// GLOBAL: CARMA2_SW 0x00680c14
// GLOBAL: CARMA2_CHEAT 0x0068dd7c
int gFrontend_backdrop2_opacity_mode;

// GLOBAL: CARMA2_HW 0x00686ef8
// GLOBAL: CARMA2_SW 0x00681638
// GLOBAL: CARMA2_CHEAT 0x0068e7a0
int gFrontend_interpolate_steps_left;

// GLOBAL: CARMA2_HW 0x00763820
// GLOBAL: CARMA2_CHEAT 0x0076aec0
tFrontend_slider gOptions_sound_slider;

// GLOBAL: CARMA2_HW 0x00688ae4
// GLOBAL: CARMA2_SW 0x00683044
// GLOBAL: CARMA2_CHEAT 0x0069038c
int gValid_stashed_save_game; // FIXME: rename variable?

// GLOBAL: CARMA2_HW 0x00688408
// GLOBAL: CARMA2_SW 0x00682968
// GLOBAL: CARMA2_CHEAT 0x0068fcb0
tConnected_items gControls_scroller;

// GLOBAL: CARMA2_HW 0x00688458
// GLOBAL: CARMA2_SW 0x006829b8
// GLOBAL: CARMA2_CHEAT 0x0068fd00
char* gKey_names[153] = { 0 };

// GLOBAL: CARMA2_HW 0x006886bc
// GLOBAL: CARMA2_SW 0x00682c1c
// GLOBAL: CARMA2_CHEAT 0x0068ff64
br_model* gFrontend_C_model_to = NULL;

// GLOBAL: CARMA2_HW 0x00604888
// GLOBAL: CARMA2_SW 0x005ff7b8
// GLOBAL: CARMA2_CHEAT 0x0060b108
const int gControls_frontend_to_key_mapping_lut[29] = {
    49, 50, 47, 48, 54, 45, 60, 58, 56, 46,
    57, 67, 68, 69, 71, 61, 62, 63, 64, 74,
    59, 70, 72, 73, 75, 76, 35, 65, 66,
};

inline void C2_HOOK_FASTCALL SetGameTarget(tNet_game_type* pGame_type, tNet_game_options* pGame_options) {
}

// FUNCTION: CARMA2_HW 0x00468140
// FUNCTION: CARMA2_SW 0x00467ec0
// FUNCTION: CARMA2_CHEAT 0x00468560
inline void C2_HOOK_FASTCALL SetOptions(tNet_game_type pGame_type, tNet_game_options* pGame_options) {
    C2_HOOK_BUG_ON(REC2_ASIZE(gNet_grid_starts) != 10);

    pGame_options->show_players_on_map = gNet_settings[0].show_players_on_map;
    pGame_options->enable_text_messages = gNet_settings[0].enable_text_messages;
    pGame_options->show_powerups_on_map = gNet_settings[0].show_powerups_on_map;
    pGame_options->powerup_respawn = gNet_settings[0].powerup_respawn;
    pGame_options->open_game = gNet_settings[pGame_type + 1].open_game;
    pGame_options->starting_credits = gNet_settings[0].starting_credits;
    pGame_options->grid_start = gNet_settings[pGame_type + 1].grid_start || gNet_grid_starts[pGame_type + 1];
    pGame_options->waste_to_transfer = gNet_settings[pGame_type + 1].waste_to_transfer;
    pGame_options->random_car_choice = gNet_settings[pGame_type + 1].random_car_choice;
    pGame_options->race_sequence_type = gNet_settings[0].race_sequence_type;
    pGame_options->car_choice = gNet_settings[0].car_choice;
    pGame_options->starting_target = gNet_settings[pGame_type + 1].starting_target;
}

inline void C2_HOOK_FASTCALL ReadNetGameChoices(tNet_game_type* pGame_type, tNet_game_options* pGame_options, int* pRace_index) {

    SetOptions(*pGame_type, pGame_options);
    SetGameTarget(pGame_type, pGame_options);
    *pRace_index = PickNetRace(-1, pGame_options->race_sequence_type);
}

// FUNCTION: CARMA2_HW 0x004662c0
// FUNCTION: CARMA2_SW 0x00466050
// FUNCTION: CARMA2_CHEAT 0x00466740
int C2_HOOK_FASTCALL PickARandomCar(void) {
    int i;
    int cars[2 * REC2_ASIZE(gCar_details)];
    int array_size;

    C2_HOOK_BUG_ON(REC2_ASIZE(cars) != 120);

    array_size = 0;
    for (i = 0; i < gNumber_of_racers; i++) {
        if (gCar_details[i].ownership == eCar_owner_none) {
            cars[array_size] = i;
            array_size++;
            if (gOpponents[i].network_availability == eNet_avail_all) {
                cars[array_size] = i;
                array_size++;
            }
        }
    }
    return cars[IRandomBetween(0, array_size - 1)];
}

// RequestCarDetails

// FUNCTION: CARMA2_HW 0x00466330
// FUNCTION: CARMA2_SW 0x004660c0
// FUNCTION: CARMA2_CHEAT 0x004667b0
void C2_HOOK_FASTCALL PollCarDetails(tNet_game_details* pNet_game) {
    tNet_message* message;

    if (gReceived_car_details) {
        gReceived_car_details = 0;
        if (gNet_mode == eNet_mode_none) {
            gNet_mode = eNet_mode_thinking_about_it;
        }
        message = NetBuildGuaranteedMessage(eNet_message_chunk_poll_car_details, 0);
        NetGuaranteedSendMessageToHost(pNet_game, message, NULL);
    }
}

// FUNCTION: CARMA2_HW 0x00466370
// FUNCTION: CARMA2_SW 0x00466100
// FUNCTION: CARMA2_CHEAT 0x004667f0
void C2_HOOK_FASTCALL SetNetAvailability(tNet_game_options* pOptions) {
    int i;

    for (i = 0; i < gNumber_of_racers; i++) {
        switch (gOpponents[i].network_availability) {
        case eNet_avail_never:
            gCar_details[i].ownership = eCar_owner_not_allowed;
            break;
        case eNet_avail_eagle:
            if (pOptions->car_choice == eNet_car_all || pOptions->car_choice == eNet_car_eagle) {
                gCar_details[i].ownership = eCar_owner_none;
            } else {
                gCar_details[i].ownership = eCar_owner_not_allowed;
            }
            break;
        case eNet_avail_all:
            if (pOptions->car_choice == eNet_car_all || pOptions->car_choice == eNet_car_novelty) {
                gCar_details[i].ownership = eCar_owner_none;
            } else {
                gCar_details[i].ownership = eCar_owner_not_allowed;
            }
            break;
        default:
            break;
        }
    }
}

// FUNCTION: CARMA2_HW 0x004663e0
// FUNCTION: CARMA2_SW 0x00466170
// FUNCTION: CARMA2_CHEAT 0x00466860
void C2_HOOK_FASTCALL DefaultNetSettings(void) {
    FILE* file;
    tNet_game_options* pOptions;
    tPath_name the_path;
    int i;

    PathCat(the_path, gApplication_path, "NETDEFLT.TXT");
    file = DRfopen(the_path, "rt");
    if (file == NULL) {
        return;
    }
    ReadNetworkSettings(file, &gNet_settings[0]);
    PFrewind(file);
    for (i = 1; i < (int)REC2_ASIZE(gNet_settings); i++) {
        pOptions = &gNet_settings[i];
        ReadNetworkSettings(file, pOptions);
    }
    PFfclose(file);
}

void C2_HOOK_FASTCALL DisposeJoinableGame(int pIndex) {

    NetDisposeGameDetails(gGames_to_join[pIndex].game);
    gGames_to_join[pIndex].game = NULL;
}

inline void C2_HOOK_FASTCALL InitGamesToJoin(void) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gGames_to_join); i++) {
        gGames_to_join[i].game = NULL;
    }
}

void C2_HOOK_FASTCALL DisposeJoinList(int pException) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gGames_to_join); i++) {
        if (i != pException && gGames_to_join[i].game != NULL) {
            DisposeJoinableGame(i);
        }
    }
}

// FUNCTION: CARMA2_HW 0x004681d0
// FUNCTION: CARMA2_SW 0x00467f50
// FUNCTION: CARMA2_CHEAT 0x004685f0
void C2_HOOK_FASTCALL AddToJoinList(tNet_game_details* pGame) {
    int i;
    int slot_to_use;
    tU32 this_game_ID;

    slot_to_use = -1;
    this_game_ID = NetExtractGameID(pGame);
    for (i = 0; i < (int)REC2_ASIZE(gGames_to_join); i++) {
        if (gGames_to_join[i].game != NULL) {
            if (NetExtractGameID(gGames_to_join[i].game) == this_game_ID) {
                DisposeJoinableGame(i);
                slot_to_use = i;
                break;
            }
        }
    }
    if (slot_to_use < 0) {
        for (i = 0; i < (int)REC2_ASIZE(gGames_to_join); i++) {
            if (gGames_to_join[i].game == NULL) {
                slot_to_use = i;
                break;
            }
        }
    }
    if (slot_to_use >= 0) {
        gGames_to_join[slot_to_use].game = pGame;
        gGames_to_join[slot_to_use].time = PDGetTotalTime();
    }
}

void C2_HOOK_FASTCALL FillInRaceDescription(char* pText, int pRace_index) {
    const tRace_list_spec* race;

    race = &gRace_list[pRace_index];

    strcpy(pText, gRace_list[pRace_index].description);
    MungeMetaCharactersChar(pText, 'R', '\r');
    MungeMetaCharactersNum(pText, 'O', race->count_explicit_opponents);
    MungeMetaCharactersNum(pText, 'L', race->count_laps);
}

// FUNCTION: CARMA2_HW 0x00466450
// FUNCTION: CARMA2_SW 0x004661e0
// FUNCTION: CARMA2_CHEAT 0x004668d0
int C2_HOOK_FASTCALL temp(tFrontend_spec* pFrontend) {

    return 0;
}

// FUNCTION: CARMA2_HW 0x00466ce0
// FUNCTION: CARMA2_SW 0x00466a70
// FUNCTION: CARMA2_CHEAT 0x00467130
void C2_HOOK_FASTCALL MungeButtonModels(tFrontend_spec* pFrontend, int pButton_index) {
    int item_index;
    int i;

    for (i = 0; i < pFrontend->scrollers[pButton_index].nbDisplayedAtOnce; i++) {
        item_index = pFrontend->scrollers[pButton_index].indexFirstScrollableItem + i;
        gFrontend_brender_items[item_index].model->vertices[2].p.v[0] = gFrontend_brender_items[item_index].model->vertices[3].p.v[0] = gFrontend_brender_items[item_index].model->vertices[1].p.v[0] + pFrontend->items[item_index].width;
        gFrontend_brender_items[item_index].model->vertices[1].p.v[1] = gFrontend_brender_items[item_index].model->vertices[2].p.v[1] = gFrontend_brender_items[item_index].model->vertices[3].p.v[1] - pFrontend->items[item_index].height;
        BrModelUpdate(gFrontend_brender_items[item_index].model, BR_MODU_VERTEX_POSITIONS);
    }
}

inline void C2_HOOK_FASTCALL ScrollUp(tFrontend_spec* pFrontend, int pScroller) {

    if (pFrontend->scrollers[pScroller].indexTopItem > pFrontend->scrollers[pScroller].indexFirstScrollableItem) {
        pFrontend->scrollers[pScroller].indexTopItem -= 1;
    }
}

inline void C2_HOOK_FASTCALL ScrollDn(tFrontend_spec* pFrontend, int pScroller) {
#ifdef REC2_SW

    if (pFrontend->scrollers[pScroller].indexTopItem + pFrontend->scrollers[pScroller].nbDisplayedAtOnce < pFrontend->scrollers[pScroller].indexFirstScrollableItem + pFrontend->scrollers[pScroller].count) {
        pFrontend->scrollers[pScroller].indexTopItem += 1;
    }
#else
    int top;

    top = pFrontend->scrollers[pScroller].indexTopItem;
    if (top + pFrontend->scrollers[pScroller].nbDisplayedAtOnce < pFrontend->scrollers[pScroller].count + pFrontend->scrollers[pScroller].indexFirstScrollableItem) {
        pFrontend->scrollers[pScroller].indexTopItem = top + 1;
    }
#endif
}

// int C2_HOOK_FASTCALL GetItemAtMousePos(tFrontend_spec *pFrontend, int pX, int pY); // Moved for inlining purposes

static void C2_HOOK_FASTCALL SetLevelBar(tFrontend_spec* pFrontend, int pLevel_index, int pSelected_item) {
    int i;

    for (i = pFrontend->levels[pLevel_index - 1].first_item_id; i <= pFrontend->levels[pLevel_index - 1].last_item_id; i++) {

        if (i <= pSelected_item) {
            BrPixelmapCopy(gFrontend_brender_items[i].field_0xc, gFrontend_images[4]);
            BrPixelmapCopy(gFrontend_brender_items[i].field_0x10, gFrontend_images[4]);
        } else {
            BrPixelmapCopy(gFrontend_brender_items[i].field_0xc, gFrontend_images[5]);
            BrPixelmapCopy(gFrontend_brender_items[i].field_0x10, gFrontend_images[5]);
        }
        pFrontend->items[i].radioButton_selected = 0;
    }
    pFrontend->items[pSelected_item].radioButton_selected = 1;
}

// FUNCTION: CARMA2_HW 0x00467890
// FUNCTION: CARMA2_SW 0x00467610
// FUNCTION: CARMA2_CHEAT 0x00467ce0
void C2_HOOK_FASTCALL ToggleSelection(tFrontend_spec* pFrontend) {
    int i;
    int group;

    group = pFrontend->items[gFrontend_selected_item_index].group;
    if (group != 0) {
        for (i = 0; i < pFrontend->count_items; i++) {
            if (pFrontend->items[i].group == group && pFrontend->items[gFrontend_selected_item_index].selectable != kFrontendSelectableButton) {
                pFrontend->items[i].radioButton_selected = 0;
            }
        }
        if (pFrontend->items[gFrontend_selected_item_index].selectable != kFrontendSelectableButton) {
            pFrontend->items[gFrontend_selected_item_index].radioButton_selected = !pFrontend->items[gFrontend_selected_item_index].radioButton_selected;
            DRS3StartSound(gEffects_outlet, eSoundId_Done);
        }
    } else {
        if (pFrontend->items[gFrontend_selected_item_index].idLevelBar != 0) {
            SetLevelBar(pFrontend, pFrontend->items[gFrontend_selected_item_index].idLevelBar, gFrontend_selected_item_index);
        }
    }
}

// FUNCTION: CARMA2_HW 0x004666f0
// FUNCTION: CARMA2_SW 0x00466480
// FUNCTION: CARMA2_CHEAT 0x00466b70
void C2_HOOK_FASTCALL FuckWithWidths(tFrontend_spec* pFrontend) {
    int i;
    const char* text;

    // item = pFrontend->items;
    for (i = 0; i < pFrontend->count_items; i++) {
#ifdef REC2_FIX_BUGS
        text = NULL;
#endif

        if (pFrontend->items[i].stringId > 0x400) {
            if (pFrontend->items[i].stringId == 0x404) {
                text = pFrontend->items[i].text;
            } else {
                continue;
            }
        } else {
            text = IString_Get(pFrontend->items[i].stringId);
        }
        if (text != NULL && !pFrontend->items[i].wrapText) {
            pFrontend->items[i].width = PolyFontTextWidth(pFrontend->items[i].unlitFont, text);
            pFrontend->items[i].height = PolyFontHeight(pFrontend->items[i].unlitFont);
        }
    }
}

// FUNCTION: CARMA2_HW 0x0046abf0
// FUNCTION: CARMA2_SW 0x0046a930
// FUNCTION: CARMA2_CHEAT 0x0046afa0
br_pixelmap* C2_HOOK_FASTCALL GetThisFuckingPixelmapPleaseMrTwatter(const char* pFolder, const char* pName) {
    br_pixelmap* pixelmaps[1000];
    br_pixelmap* result;
    FILE* f;
    tPath_name the_path;
    char* str;
    size_t count;
    size_t i;

    result = NULL;
#ifdef REC2_HW
    PathCat(the_path, pFolder, "PIXIES.P16");
#endif
#ifdef REC2_SW
    PathCat(the_path, pFolder, "PIXIES.P08");
#endif
    f = PFfopen(the_path, "rb");
    if (f != NULL) {
        PFfclose(f);
        count = BrPixelmapLoadMany(the_path, pixelmaps, REC2_ASIZE(pixelmaps));
        strcpy(the_path, pName);
        str = strchr(the_path, '.');
        *str = '\0';
        for (i = 0; i < count; i++) {
            if (pixelmaps[i] != NULL) {
                if (DRStricmp(pixelmaps[i]->identifier, the_path) == 0) {
                    result = pixelmaps[i];
                } else {
                    BrPixelmapFree(pixelmaps[i]);
                    pixelmaps[i] = NULL;
                }
            }
        }
#ifdef REC2_V102A
        EnsurePixelmapAllowed(result, 0);
#endif
        return result;
    } else {
        PathCat(the_path, pFolder, pName);
        result = DRImageLoad(the_path);
#ifdef REC2_V102A
        EnsurePixelmapAllowed(result, 0);
#endif
        return result;
    }
}

// FUNCTION: CARMA2_HW 0x0046ad00
// FUNCTION: CARMA2_SW 0x0046aa40
int C2_HOOK_FASTCALL FUN_0046ad00(tFrontend_spec* pFrontend) {
    if (!pFrontend->loaded) {
        LoadMenuSettings(pFrontend);
        FuckWithWidths(pFrontend);
        if (pFrontend->previous != NULL) {
            pFrontend->previous->isPreviousSomeOtherMenu = 1;
        }
    }
    gFrontend_scrollbars_updated = 0;
    EdgeTriggerModeOff();
    WaitForNoKeys();
    EdgeTriggerModeOn();
    if (gProgram_state.racing != 0) {
        pFrontend->items[0].enabled = kFrontendItemEnabled_enabled;
        pFrontend->items[1].enabled = kFrontendItemEnabled_enabled;
        if (gNet_mode == eNet_mode_none) {
            pFrontend->items[5].enabled = kFrontendItemEnabled_disabled;
        } else {
            pFrontend->items[5].enabled = kFrontendItemEnabled_enabled;
        }
    } else {
        pFrontend->items[0].enabled = kFrontendItemEnabled_disabled;
        pFrontend->items[1].enabled = kFrontendItemEnabled_disabled;
    }
    return 1;
}

// FUNCTION: CARMA2_HW 0x0046ada0
// FUNCTION: CARMA2_SW 0x0046aae0
// FUNCTION: CARMA2_CHEAT 0x0046b140
int C2_HOOK_FASTCALL FUN_0046ada0(tFrontend_spec* pFrontend) {
    return 1;
}

// FUNCTION: CARMA2_HW 0x00466760
// FUNCTION: CARMA2_SW 0x004664f0
// FUNCTION: CARMA2_CHEAT 0x00466be0
void C2_HOOK_FASTCALL LoadMenuSettings(tFrontend_spec* pFrontend) {
    tPath_name path;
    char buffer[256];
    char* str;
    FILE* f;
    int count;
    int version;
    int item_count;
    int len_text;
    int i;
    int j;

    C2_HOOK_BUG_ON(sizeof(tFrontend_spec) != 0xb8c8);
    C2_HOOK_BUG_ON(sizeof(tFrontend_item_spec) != 0x158);
    C2_HOOK_BUG_ON(sizeof(tFrontend_scroller_spec) != 0x34);
    C2_HOOK_BUG_ON(sizeof(tFrontend_radio_spec) != 0x2c);
    C2_HOOK_BUG_ON(offsetof(tFrontend_spec, items) != 0x130);
    C2_HOOK_BUG_ON(offsetof(tFrontend_spec, scrollers) != 0x8794);
    C2_HOOK_BUG_ON(offsetof(tFrontend_spec, radios) != 0x9be8);
    C2_HOOK_BUG_ON(offsetof(tFrontend_spec, levels) != 0xaf24);

    PathCat(path, gApplication_path, "INTRFACE");
    PathCat(path, path, pFrontend->name);
    strcat(path, ".TXT");

    f = DRfopen(path, "rt");
    if (f == NULL) {
#ifdef REC2_FIX_BUGS
        FatalError(kFatalError_Mysterious_SS, pFrontend->name, path);
#else
        FatalError(kFatalError_Mysterious_SS);
#endif
    }
    pFrontend->loaded = 1;
    GetALineAndDontArgue(f, buffer);
    str = strtok(buffer, "\t ,/");
    if (DRStricmp(str, "VERSION") != 0) {
        FatalError(kFatalError_FileMustStartWith_SS, pFrontend->name, "VERSION");
    }
    str = strtok(NULL, "\t ,/");
    count = sscanf(str, "%d", &version);
    if (count == 0 || version != 3) {
        FatalError(kFatalError_CantCopeWithVersionFor_SS, str, pFrontend->name);
    }
    GetAString(f, pFrontend->name);
    item_count = GetAnInt(f);
    if (item_count != pFrontend->count_items) {
        BrFailure("Error - Menu item number mismatch ", pFrontend->name);
    }
    pFrontend->count_groups = GetAnInt(f);
    GetAString(f, pFrontend->backdrop_name);
    for (i = 0; i < item_count; i++) {
        GetAString(f, pFrontend->items[i].text);
        if (DRStricmp("XXX", pFrontend->items[i].text) == 0) {
            strcpy(pFrontend->items[i].text, "");
        }
        len_text = strlen(pFrontend->items[i].text);
        for (j = 0; j < len_text; j++) {
            if (pFrontend->items[i].text[j] == '_') {
                pFrontend->items[i].text[j] = ' ';
            }
        }
        GetPairOfInts(f, &pFrontend->items[i].x, &pFrontend->items[i].y);
        pFrontend->items[i].x2 = pFrontend->items[i].x;
        pFrontend->items[i].y2 = pFrontend->items[i].y;
        GetPairOfInts(f, &pFrontend->items[i].width, &pFrontend->items[i].height);
        GetPairOfInts(f, &pFrontend->items[i].unlitFont, &pFrontend->items[i].highFont);
        pFrontend->items[i].map_index = GetAnInt(f);
        pFrontend->items[i].greyedBackdrop = GetAnInt(f);
        pFrontend->items[i].selectable = GetAnInt(f);
        pFrontend->items[i].group = GetAnInt(f);
        pFrontend->items[i].idLevelBar = GetAnInt(f);
        pFrontend->items[i].wrapText = GetAnInt(f);
        pFrontend->items[i].glowDisabled = GetAnInt(f);
    }
    // Copy item 99 (=last index)
    // FIXME: stringid = 0x401 (==> find out function of this item)
    memcpy(&pFrontend->items[REC2_ASIZE(pFrontend->items) - 1], &gDefault_last_interface_item, sizeof(tFrontend_item_spec));

    pFrontend->count_scrollers = GetAnInt(f);
    if (pFrontend->count_scrollers != 0) {
        for (i = 0; i < pFrontend->count_scrollers; i++) {
            GetPairOfInts(f, &pFrontend->scrollers[i].id, &pFrontend->scrollers[i].count);
            GetPairOfInts(f, &pFrontend->scrollers[i].nbDisplayedAtOnce, &pFrontend->scrollers[i].indexTopItem);
            GetPairOfInts(f, &pFrontend->scrollers[i].indexFirstScrollableItem, &pFrontend->scrollers[i].indexLastScrollableItem);
            pFrontend->scrollers[i].greyedOutBackdrop = GetAnInt(f);
            GetPairOfInts(f, &pFrontend->scrollers[i].x_greyArea, &pFrontend->scrollers[i].y_greyArea);
            GetPairOfInts(f, &pFrontend->scrollers[i].width_greyArea, &pFrontend->scrollers[i].height_greyArea);
            count = pFrontend->scrollers[i].nbDisplayedAtOnce;
            for (j = pFrontend->scrollers[i].indexTopItem; j <= pFrontend->scrollers[i].indexLastScrollableItem; j++) {
                pFrontend->items[j].visible = count > 0;
                count --;
            }
            pFrontend->scrollers[i].indexOfItemAtTop = pFrontend->scrollers[i].indexTopItem;
        }
    }

    pFrontend->count_radios = GetAnInt(f);
    if (pFrontend->count_radios != 0) {
        for (i = 0; i < pFrontend->count_radios; i++) {
            GetPairOfInts(f, &pFrontend->radios[i].id, &pFrontend->radios[i].count);
            GetPairOfInts(f, &pFrontend->radios[i].indexFirstItem, &pFrontend->radios[i].indexLastItem);
            GetPairOfInts(f, &pFrontend->radios[i].indexSelected, &pFrontend->radios[i].greyboxRequested);
            GetPairOfInts(f, &pFrontend->radios[i].x_greybox, &pFrontend->radios[i].y_greybox);
            GetPairOfInts(f, &pFrontend->radios[i].width_greybox, &pFrontend->radios[i].height_greybox);
        }
    }

    pFrontend->count_levels = GetAnInt(f);
    if (pFrontend->count_levels != 0) {
        for (i = 0; i < pFrontend->count_levels; i++) {
            GetPairOfInts(f, &pFrontend->levels[i].field_0x00, &pFrontend->levels[i].field_0x04);
            GetPairOfInts(f, &pFrontend->levels[i].first_item_id, &pFrontend->levels[i].last_item_id);
        }
    }

#ifdef REC2_FIX_BUGS
    PFfclose(f);
#else
    fclose(f);
#endif
}

inline void C2_HOOK_FASTCALL LoadMenuImages(void) {
    int i;
    char s[256];
    char s2[256];
    FILE* f;
    int count;

    for (i = 1; i < 8; i++) {
        gFrontend_images[i] = LoadPixelmap("64by64.tif");
    }
    PathCat(s, gApplication_path, "INTRFACE");
    PathCat(s, s, "MENUIMAGES.TXT");

    f = DRfopen(s, "rt");
    if (f == NULL) {
        FatalError(kFatalError_Mysterious_SS);
    }

    count = GetAnInt(f);
    for (i = 0; i < count; i++) {
        GetAString(f, s2);
        strcpy(s, s2);
        strcat(s, ".TIF");
        gFrontend_images[i + 8] = LoadPixelmap(s);
    }
}

inline void C2_HOOK_FASTCALL LoadMenuModels(void) {
    char s[256];
    char s2[256];
    char s3[256];
    FILE* f;
    int count;
    int i;

    PathCat(s, gApplication_path, "INTRFACE");
    PathCat(s2, s, "MENUMODELS.TXT");
    f = DRfopen(s2, "rt");
    if (f == NULL) {
        FatalError(kFatalError_Mysterious_SS);
    }

    C2_HOOK_BUG_ON(sizeof(tFrontend_model) != 16);
    PathCat(s, gApplication_path, "INTRFACE");

    count = GetAnInt(f);
    for (i = 0; i < count; i++) {
        GetAString(f, s3);
#ifdef REC2_HW
        PathCat(s2, s, s3);
        strcat(s2, ".DAT");
        gFrontend_A_models[i].model = BrModelLoad(s2);
        gFrontend_A_models[i].model->flags |= BR_MODF_KEEP_ORIGINAL;
        BrModelAdd(gFrontend_A_models[i].model);
        if (i == 0) {
            gFrontend_backdrop_actors[0]->model = BrModelLoad(s2);
            gFrontend_backdrop_actors[0]->model->flags |= BR_MODF_KEEP_ORIGINAL;
            BrModelAdd(gFrontend_backdrop_actors[0]->model);
            BrMatrix34Translate(&gFrontend_backdrop_actors[0]->t.t.mat, 300.f, -250.f, -2.5f);
            BrMatrix34PreScale(&gFrontend_backdrop_actors[0]->t.t.mat, 1.25f, 1.25f, 1.0f);
            gFrontend_backdrop_actors[0]->render_style = BR_RSTYLE_FACES;
        }
#endif
    }

    count = GetAnInt(f);
    for (i = 0; i < count; i++) {
        GetAString(f, s3);
#ifdef REC2_HW
        PathCat(s2, s, s3);
        strcat(s2, ".DAT");
        gFrontend_B_models[i].model = BrModelLoad(s2);
        gFrontend_B_models[i].model->flags |= BR_MODF_KEEP_ORIGINAL;
        BrModelAdd(gFrontend_B_models[i].model);
        if (i == 0) {
            gFrontend_backdrop_actors[1]->model = BrModelLoad(s2);
            gFrontend_backdrop_actors[1]->model->flags |= BR_MODF_KEEP_ORIGINAL;
            BrModelAdd(gFrontend_backdrop_actors[1]->model);
            BrMatrix34Translate(&gFrontend_backdrop_actors[1]->t.t.mat, 300.f, -250.f, -2.5f);
            BrMatrix34PreScale(&gFrontend_backdrop_actors[1]->t.t.mat, 1.25f, 1.25f, 1.0f);
            gFrontend_backdrop_actors[1]->render_style = BR_RSTYLE_FACES;
        }
#endif
    }

    count = GetAnInt(f);
    for (i = 0; i < count; i++) {
        GetAString(f, s3);
#ifdef REC2_HW
        PathCat(s2, s, s3);
        strcat(s2, ".DAT");
        gFrontend_C_models[i].model = BrModelLoad(s2);
        gFrontend_C_models[i].model->flags |= BR_MODF_KEEP_ORIGINAL;
        BrModelAdd(gFrontend_C_models[i].model);
        if (i == 0) {
            gFrontend_backdrop_actors[2]->model = BrModelLoad(s2);
            gFrontend_backdrop_actors[2]->model->flags |= BR_MODF_KEEP_ORIGINAL;
            BrModelAdd(gFrontend_backdrop_actors[2]->model);
            BrMatrix34Translate(&gFrontend_backdrop_actors[2]->t.t.mat, 300.f, -250.f, -2.5f);
            BrMatrix34PreScale(&gFrontend_backdrop_actors[2]->t.t.mat, 1.25f, 1.25f, 1.0f);
            gFrontend_backdrop_actors[2]->render_style = BR_RSTYLE_FACES;
        }
#endif
    }
}

void C2_HOOK_FASTCALL DefaultInfunc(tFrontend_spec* pFrontend) {

    if (!pFrontend->loaded) {
        LoadMenuSettings(pFrontend);
        FuckWithWidths(pFrontend);
        if (pFrontend->previous != NULL) {
            pFrontend->previous->isPreviousSomeOtherMenu = 1;
        }
    }
    gFrontend_scrollbars_updated = 0;
    EdgeTriggerModeOff();
    WaitForNoKeys();
    EdgeTriggerModeOn();
}

// FUNCTION: CARMA2_HW 0x00466b60
// FUNCTION: CARMA2_SW 0x004668f0
// FUNCTION: CARMA2_CHEAT 0x00466fe0
int C2_HOOK_FASTCALL GameMenuInfunc(tFrontend_spec* pFrontend) {

    DefaultInfunc(pFrontend);
    return 1;
}

inline int C2_HOOK_FASTCALL FindNextActiveItem(tFrontend_spec* pFrontend, int pStart_index) {
    int i;

    for (i = pStart_index + 1; i <= pFrontend->count_items - 1; i++) {
        tFrontend_item_spec* item = &pFrontend->items[i];

        if (item->enabled > 0 && item->visible) {
            return i;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00467a30
// FUNCTION: CARMA2_SW 0x004677b0
// FUNCTION: CARMA2_CHEAT 0x00467e80
int C2_HOOK_FASTCALL FindPrevActiveItem(tFrontend_spec* pFrontend, int pStart_index) {
    int i;

    for (i = pStart_index - 1; i >= 0; i--) {
        tFrontend_item_spec *item = &pFrontend->items[i];

        if (item->enabled > 0 && item->visible) {
            return i;
        }
    }
    return FindPrevActiveItem(pFrontend, pFrontend->count_items);
}

int C2_HOOK_FASTCALL RaceIndex(const char* pName) {
    int i;

    for (i = 0; i < gNumber_of_races; i++) {
        if (DRStricmp(pName, gRace_list[i].name) == 0) {
            return i;
        }
    }
#ifndef REC2_MATCHING
    return 0;
#endif
}

// FUNCTION: CARMA2_HW 0x00466bb0
// FUNCTION: CARMA2_SW 0x00466940
// FUNCTION: CARMA2_CHEAT 0x00467030
int C2_HOOK_FASTCALL FuckingMakeTheFuckingRaceAndGroupsDisplayHaveTheRightCuntingStuffInIt(tFrontend_spec* pFrontend) {
    int race_index;

    race_index = gProgram_state.current_race_index;
#ifdef REC2_CHEAT
    pFrontend->items[7].enabled = kFrontendItemEnabled_enabled;
#else
    if (!gIs_boundary_race && !gProgram_state.game_completed) {
        pFrontend->items[7].enabled = kFrontendItemEnabled_disabled;
    } else {
        pFrontend->items[7].enabled = kFrontendItemEnabled_enabled;
    }
#endif
    (void)div(race_index, 4);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00467b30
// FUNCTION: CARMA2_SW 0x004678b0
// FUNCTION: CARMA2_CHEAT 0x00467f80
void C2_HOOK_FASTCALL RefreshRacesScroller(tFrontend_spec* pFrontend) {
    char group_text[12];
    int group;
    int i;
    int race_i;

    group = (gCurrent_race_group - gRace_groups) % 10 + 1;
    sprintf(group_text, "%s %d", IString_Get(78), group);
    strcpy(pFrontend->items[2].text, group_text);

    race_i = 4 * (group - 1);
    for (i = pFrontend->scrollers[0].indexFirstScrollableItem; i <= pFrontend->scrollers[0].indexLastScrollableItem; i++, race_i++) {
        tFrontend_item_spec* item = &pFrontend->items[i];

        strcpy(item->text, gRace_list[race_i].name);
        if (race_i == gProgram_state.current_race_index) {
            item->radioButton_selected = 1;
        } else {
            item->radioButton_selected = 0;

        }
        if (gRace_list[race_i].is_boundary) {
            item->unlitFont = 2;
            item->highFont = 3;
        } else {
            item->unlitFont = 0;
            item->highFont = 1;
        }
    }
    FuckWithWidths(pFrontend);
    FuckingMakeTheFuckingRaceAndGroupsDisplayHaveTheRightCuntingStuffInIt(pFrontend);
    MungeButtonModels(pFrontend, 0);
}

inline void C2_HOOK_FASTCALL NetworkUpdateSelectedGameInfo(tFrontend_spec* pFrontend) {
    int netgame_index;
    int len;
    const char* stage_text;
    const char* open_text;
    char s[256];

    netgame_index = 0;
    if (gFrontend_selected_item_index >= pFrontend->scrollers[2].indexFirstScrollableItem
            && gFrontend_selected_item_index <= pFrontend->scrollers[2].indexLastScrollableItem) {
        netgame_index = gFrontend_selected_item_index - pFrontend->scrollers[2].indexFirstScrollableItem;
    }
    if (gGames_to_join[netgame_index].game != NULL
            && gGames_to_join[netgame_index].game->type >= 0
            && gGames_to_join[netgame_index].game->type <= 7) {

        if (PDGetTotalTime() - gGames_to_join[netgame_index].time >= 15000) {
            DisposeJoinableGame(netgame_index);
            return;
        }
        len = sprintf(s, "Game: %s @R", gGames_to_join[netgame_index].game->pd_net_info.addr + 14);
        len += sprintf(s + len, "Type: %s @R", GetMiscString(eMiscString_network_type_start + gGames_to_join[netgame_index].game->type));
        len += sprintf(s + len, "Players: %d @R", gGames_to_join[netgame_index].game->num_players);
        stage_text = GetMiscString(eMiscString_netgame_stage_start + gGames_to_join[netgame_index].game->status.stage);
        open_text = GetMiscString(eMiscString_closed + gGames_to_join[netgame_index].game->options.open_game);
        sprintf(s + len, "Status: %s, %s ", stage_text, open_text);
        sprintf(pFrontend->items[30].text, "%s", s);
        MungeMetaCharactersChar(pFrontend->items[30].text, 'R', '\r');
    }
}

inline void C2_HOOK_FASTCALL UpdateNetTrackScroller(tFrontend_spec* pFrontend) {
    int i;
    int race_index;

    race_index = pFrontend->scrollers[1].indexTopItem - pFrontend->scrollers[1].indexFirstScrollableItem;
    for (i = pFrontend->scrollers[1].indexFirstScrollableItem; i < pFrontend->scrollers[1].indexFirstScrollableItem + pFrontend->scrollers[1].nbDisplayedAtOnce; i++) {
        strcpy(pFrontend->items[i].text, gRace_list[race_index].name);
        race_index++;
    }
}

inline void C2_HOOK_FASTCALL RefreshNetRacesScroller(tFrontend_spec* pFrontend) {
    int i;
    int race_index;

    race_index = pFrontend->scrollers[1].indexTopItem - pFrontend->scrollers[1].indexFirstScrollableItem;
    for (i = pFrontend->scrollers[1].indexFirstScrollableItem; i <= pFrontend->scrollers[1].indexLastScrollableItem; i++) {
        strcpy(pFrontend->items[i].text, gRace_list[race_index].name);
        race_index++;
    }
    FuckWithWidths(pFrontend);
    MungeButtonModels(pFrontend, 0);
}

// FUNCTION: CARMA2_HW 0x00466c00
// FUNCTION: CARMA2_SW 0x00466990
// FUNCTION: CARMA2_CHEAT 0x00467050
int C2_HOOK_FASTCALL NetRaceUp(tFrontend_spec* pFrontend) {

    gFrontend_net_current_roll = PDGetTotalTime();
    if ((int)(gFrontend_net_current_roll - gFrontend_net_last_roll) < 300) {
        return 0;
    }
    gFrontend_net_last_roll = gFrontend_net_current_roll;
    ScrollUp(pFrontend, 1);
    RefreshNetRacesScroller(pFrontend);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00466da0
// FUNCTION: CARMA2_SW 0x00466b30
// FUNCTION: CARMA2_CHEAT 0x004671f0
int C2_HOOK_FASTCALL NetRaceDn(tFrontend_spec* pFrontend) {
    gFrontend_net_current_roll = PDGetTotalTime();
    if ((int)(gFrontend_net_current_roll - gFrontend_net_last_roll) < 300) {
        return 0;
    }
    gFrontend_net_last_roll = gFrontend_net_current_roll;
    ScrollDn(pFrontend, 1);
    RefreshNetRacesScroller(pFrontend);
    return 0;
}

inline void C2_HOOK_FASTCALL SaveSinglePlayerState(void) {

    if (!gValid_stashed_save_game) {
        MakeSavedGame(&gStashed_save_game);
    }
    gValid_stashed_save_game = 1;
}

inline void C2_HOOK_FASTCALL RestoreSinglePlayerState(void) {

    LoadRaces(gRace_list, &gNumber_of_races, -1);
    DoLoadGame2(&gStashed_save_game);
    gValid_stashed_save_game = 0;
}

// FUNCTION: CARMA2_HW 0x00466e90
// FUNCTION: CARMA2_SW 0x00466c20
// FUNCTION: CARMA2_CHEAT 0x004672e0
void C2_HOOK_FASTCALL MaybeRestoreSavedGame(void) {

    if (gValid_stashed_save_game) {
        RestoreSinglePlayerState();
    }
}

inline void C2_HOOK_FASTCALL NetworkJoinUpdateScroller(tFrontend_spec* pFrontend) {
    int have_game;
    int i;

    have_game = 0;
    PossibleService();
    for (i = 0; i < (int)REC2_ASIZE(gGames_to_join); i++) {
        if (gGames_to_join[i].game != NULL) {
            have_game = 1;
        }
    }
    if (have_game) {
        int first = pFrontend->scrollers[2].indexFirstScrollableItem;
        for (i = first; i <= pFrontend->scrollers[2].indexLastScrollableItem; i++) {
            if (gGames_to_join[i - first].time != 0 && gGames_to_join[i - first].game != NULL) {
                /* FIXME: the game name is not part of tPD_net_player_info */
                sprintf(pFrontend->items[i].text, "%s", &gGames_to_join[i - first].game->pd_net_info.addr[14]);
                pFrontend->items[i].enabled = kFrontendItemEnabled_enabled;
            } else {
                sprintf(pFrontend->items[i].text, "%s", " ");
                pFrontend->items[i].enabled = kFrontendItemEnabled_disabled;
            }
        }
        pFrontend->items[29].enabled = kFrontendItemEnabled_enabled;
    } else {
        sprintf(pFrontend->items[20].text, "%s", IString_Get(253));
        strcpy(pFrontend->items[21].text, " ");
        strcpy(pFrontend->items[22].text, " ");
        strcpy(pFrontend->items[23].text, " ");
        pFrontend->items[29].enabled = kFrontendItemEnabled_disabled;
        pFrontend->items[20].enabled = kFrontendItemEnabled_disabled;
        pFrontend->items[21].enabled = kFrontendItemEnabled_disabled;
        pFrontend->items[22].enabled = kFrontendItemEnabled_disabled;
        pFrontend->items[23].enabled = kFrontendItemEnabled_disabled;
    }
    FuckWithWidths(pFrontend);
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00467a70
// FUNCTION: CARMA2_SW 0x004677f0
// FUNCTION: CARMA2_CHEAT 0x00467ec0
void C2_HOOK_FASTCALL UpdateScrollPositions(tFrontend_spec* pFrontend) {

    if (gCurrent_frontend_spec == &gFrontend_MAIN) {
        RefreshRacesScroller(pFrontend);
    }
    if (gCurrent_frontend_spec == &gFrontend_NETWORK) {
        RefreshNetRacesScroller(pFrontend);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x00466ec0
// FUNCTION: CARMA2_SW 0x00466c50
// FUNCTION: CARMA2_CHEAT 0x00467310
int C2_HOOK_FASTCALL ToggleTyping(tFrontend_spec* pFrontend) {

    if (gTyping) {
        EdgeTriggerModeOff();
        WaitForNoKeys();
        EdgeTriggerModeOn();
        FrontEndShowMouse();
        gTyping = 0;
        StopGettingInputString();
        pFrontend->items[gFrontend_text_input_item_index].unlitFont = 1;
        pFrontend->items[gFrontend_text_input_item_index].highFont = 1;
        gFrontend_original_player_name[0] = '\0';
        SaveOptions();
    } else {
        FrontEndHideMouse();
        gTyping = 1;
        gFrontend_text_input_item_index = gFrontend_selected_item_index;
        pFrontend->items[gFrontend_text_input_item_index].unlitFont = 2;
        pFrontend->items[gFrontend_text_input_item_index].highFont = 3;
        strcpy(pFrontend->items[gFrontend_text_input_item_index].text, gProgram_state.player_name);
        strcpy(gFrontend_original_player_name, gProgram_state.player_name);
        StartGettingInputString(pFrontend->items[gFrontend_text_input_item_index].text, 8);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00467050
// FUNCTION: CARMA2_SW 0x00466de0
// FUNCTION: CARMA2_CHEAT 0x004674a0
int C2_HOOK_FASTCALL NewGameToggleTyping(tFrontend_spec* pFrontend) {

    ToggleTyping(pFrontend);
    if (!gTyping && strlen(pFrontend->items[gFrontend_selected_item_index].text) != 0) {

        strcpy(gProgram_state.player_name, pFrontend->items[gFrontend_selected_item_index].text);
        SaveOptions();
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004670c0
// FUNCTION: CARMA2_SW 0x00466e50
// FUNCTION: CARMA2_CHEAT 0x00467510
int C2_HOOK_FASTCALL NetGameToggleTyping(tFrontend_spec* pFrontend) {

    ToggleTyping(pFrontend);
    if (!gTyping && strlen(pFrontend->items[gFrontend_selected_item_index].text) != 0) {
        strcpy(gProgram_state.player_name, pFrontend->items[gFrontend_selected_item_index].text);
        SaveOptions();
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00467130
// FUNCTION: CARMA2_SW 0x00466ec0
// FUNCTION: CARMA2_CHEAT 0x00467580
int C2_HOOK_FASTCALL ChooseSkill(tFrontend_spec* pFrontend) {

    (void)pFrontend;
    switch (gFrontend_selected_item_index) {
    case 2:
        gProgram_state.skill_level = 0;
        InitGameAccordingToSkillLevel();
        break;
    case 3:
        gProgram_state.skill_level = 1;
        InitGameAccordingToSkillLevel();
        break;
    case 4:
        gProgram_state.skill_level = 2;
        InitGameAccordingToSkillLevel();
        break;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00467180
// FUNCTION: CARMA2_SW 0x00466f10
// FUNCTION: CARMA2_CHEAT 0x004675d0
int C2_HOOK_FASTCALL NewGameOutfunc(tFrontend_spec* pFrontend) {

    SaveOptions();
    InitGameAccordingToSkillLevel();
    DRS3StartSound(gEffects_outlet, eSoundId_Swingout);
    return 0;
}

// FUNCTION: CARMA2_HW 0x004671a0
// FUNCTION: CARMA2_SW 0x00466f30
// FUNCTION: CARMA2_CHEAT 0x004675f0
int C2_HOOK_FASTCALL NewGameInfunc(tFrontend_spec* pFrontend) {

    EdgeTriggerModeOff();
    WaitForNoKeys();
    EdgeTriggerModeOn();
    DRS3StartSound(gEffects_outlet, eSoundId_Swingin);
    switch (gProgram_state.skill_level) {
    case 0:
        pFrontend->items[2].enabled = kFrontendItemEnabled_enabled;
        pFrontend->items[2].radioButton_selected = 1;
        break;
    case 1:
    default:
        pFrontend->items[3].enabled = kFrontendItemEnabled_enabled;
        pFrontend->items[3].radioButton_selected = 1;
        gProgram_state.skill_level = 1;
        break;
    case 2:
        pFrontend->items[4].enabled = kFrontendItemEnabled_enabled;
        pFrontend->items[4].radioButton_selected = 1;
        break;
    }
    pFrontend->items[5].enabled = kFrontendItemEnabled_enabled;
    pFrontend->default_item = 5;
    gFrontend_selected_item_index = 5;
    DefaultInfunc(pFrontend);
    gMouse_in_use = 0;
    return 0;
}

// FUNCTION: CARMA2_HW 0x00467270
// FUNCTION: CARMA2_SW 0x00467000
// FUNCTION: CARMA2_CHEAT 0x004676c0
int C2_HOOK_FASTCALL StartFudge(tFrontend_spec* pFrontend) {
    if (gProgram_state.field_0x2c) {
        return 5;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x00467280
// FUNCTION: CARMA2_SW 0x00467010
// FUNCTION: CARMA2_CHEAT 0x004676d0
int C2_HOOK_FASTCALL FRONTEND_NewGameMenuHandler(tFrontend_spec* pFrontend) {
    int original_selected_index;
    int the_key;
    int mouse_button;
    int item_under_mouse;
    int mouse_x;
    int mouse_y;
    int i;

    original_selected_index = gFrontend_selected_item_index;
    gTyping_slot = -1;
    EdgeTriggerModeOn();
    KillSplashScreen();
    if (gTyping) {
        the_key = ProcessInputString();
        FuckWithWidths(pFrontend);
        if (the_key < 0) {
            NewGameToggleTyping(pFrontend);
            SaveOptions();
        }
    } else {
        PollKeys();
        EdgeTriggerModeOff();
        the_key = PDAnyKeyDown();
        if (the_key != -1 && the_key != 4) {
            gMouse_in_use = 0;
            ResetInterfaceTimeout();
        }
        EdgeTriggerModeOn();
        mouse_button = 0;
        if (gMouse_in_use) {
            ResetInterfaceTimeout();
            GetMousePosition(&mouse_x, &mouse_y);
            mouse_button = EitherMouseButtonDown();
            item_under_mouse = GetItemAtMousePos(gCurrent_frontend_spec, mouse_x, mouse_y);
            if (item_under_mouse != -1) {
                gFrontend_selected_item_index = item_under_mouse;
            } else {
                gFrontend_selected_item_index = 99;
            }
        }
        if (PDKeyDown(72) || PDKeyDown(89)) {
            gFrontend_selected_item_index = FindPrevActiveItem(gCurrent_frontend_spec, gFrontend_selected_item_index);
            if (!gMouse_in_use
                    && gFrontend_selected_item_index >= gCurrent_frontend_spec->scrollers[0].indexFirstScrollableItem
                    && gFrontend_selected_item_index <= gCurrent_frontend_spec->scrollers[0].indexLastScrollableItem) {
                ToggleSelection(pFrontend);
                if (pFrontend->items[gFrontend_selected_item_index].action != NULL) {
                    pFrontend->items[gFrontend_selected_item_index].action(pFrontend);
                }
            }
        }
        if (PDKeyDown(73) || PDKeyDown(83)) {
            if (gFrontend_selected_item_index < pFrontend->count_items - 1) {
                gFrontend_selected_item_index = FindNextActiveItem(gCurrent_frontend_spec, gFrontend_selected_item_index);
            } else {
                gFrontend_selected_item_index = -1;
                gFrontend_selected_item_index = FindNextActiveItem(gCurrent_frontend_spec, gFrontend_selected_item_index);
            }
            if (!gMouse_in_use
                    && gFrontend_selected_item_index >= gCurrent_frontend_spec->scrollers[0].indexFirstScrollableItem
                    && gFrontend_selected_item_index <= gCurrent_frontend_spec->scrollers[0].indexLastScrollableItem) {
                ToggleSelection(pFrontend);
                if (pFrontend->items[gFrontend_selected_item_index].action != NULL) {
                    pFrontend->items[gFrontend_selected_item_index].action(pFrontend);
                }
            }
        }
        if (PDKeyDown(63)) {
            gCurrent_frontend_spec->default_item = gFrontend_selected_item_index;
            FRONTEND_DestroyMenu(pFrontend);
            gCurrent_frontend_spec = &gFrontend_MAIN;
            FRONTEND_CreateMenu(gCurrent_frontend_spec);
#ifdef REC2_HW
            Morph_Initialise(pFrontend, gCurrent_frontend_spec);
#endif
            gFrontend_selected_item_index = gCurrent_frontend_spec->default_item;
            for (i = 0; i < gCurrent_frontend_spec->count_scrollers; i++) {
                gCurrent_frontend_spec->scrollers[i].indexTopItem = gCurrent_frontend_spec->scrollers[i].indexOfItemAtTop;
            }
            UpdateScrollPositions(gCurrent_frontend_spec);
            DRS3StartSound(gEffects_outlet, eSoundId_EscEsc);
            return 0;
        }
        if (PDKeyDown(51) || PDKeyDown(52) || (mouse_button != 0 && item_under_mouse != -1)) {
            ToggleSelection(pFrontend);
            if (pFrontend->items[gFrontend_selected_item_index].field_0xc == 2) {
                return 2;
            }
            if (pFrontend->items[gFrontend_selected_item_index].action != NULL) {
                pFrontend->items[gFrontend_selected_item_index].action(pFrontend);
                if (mouse_button == 2) {
                    return 1;
                }
            }
            if (pFrontend->items[gFrontend_selected_item_index].menuInfo != NULL) {
                gCurrent_frontend_spec->default_item = gFrontend_selected_item_index;
                for (i = 0; i < gCurrent_frontend_spec->count_scrollers; i++) {
                    gCurrent_frontend_spec->scrollers[i].indexOfItemAtTop = gCurrent_frontend_spec->scrollers[i].indexTopItem;
                }
                FRONTEND_DestroyMenu(pFrontend);
                gCurrent_frontend_spec = pFrontend->items[gFrontend_selected_item_index].menuInfo;
#ifdef REC2_HW
                Morph_Initialise(pFrontend, gCurrent_frontend_spec);
#endif
                FRONTEND_CreateMenu(gCurrent_frontend_spec);
                if (gCurrent_frontend_spec == &gFrontend_QUIT) {
                    gFrontend_selected_item_index = 0;
                } else {
                    gFrontend_selected_item_index = gCurrent_frontend_spec->default_item;
                }
                for (i = 0; i < gCurrent_frontend_spec->count_scrollers; i++) {
                    gCurrent_frontend_spec->scrollers[i].indexTopItem = gCurrent_frontend_spec->scrollers[i].indexOfItemAtTop;
                }
                UpdateScrollPositions(gCurrent_frontend_spec);
            }
            DRS3StartSound(gEffects_outlet, eSoundId_Done);
            return pFrontend->items[original_selected_index].field_0xc;
        }
    }
    ServiceGame();
    return 0;
}

inline void C2_HOOK_FASTCALL UpdateNetGameTypeScroller(tFrontend_spec* pFrontend) {
    int i;
    int text_index;
    int string_index;

    text_index = pFrontend->scrollers[0].indexTopItem - pFrontend->scrollers[0].indexFirstScrollableItem;
    for (i = pFrontend->scrollers[0].indexFirstScrollableItem; i < pFrontend->scrollers[0].indexFirstScrollableItem + pFrontend->scrollers[0].nbDisplayedAtOnce; i++) {
        if (text_index >= 2) {
            string_index = text_index + 1;
        } else {
            string_index = text_index;
        }
        strcpy(pFrontend->items[i].text, GetMiscString(eMiscString_network_type_start + string_index));
        text_index++;
    }
    FuckWithWidths(pFrontend);
}

// FUNCTION: CARMA2_HW 0x00467ce0
// FUNCTION: CARMA2_SW 0x00467a60
// FUNCTION: CARMA2_CHEAT 0x00468110
int C2_HOOK_FASTCALL NetGameTypeUp(tFrontend_spec* pFrontend) {

    if (PDGetTotalTime() - gFrontend_last_scroll > 400) {
        gFrontend_last_scroll = PDGetTotalTime();
        ScrollUp(pFrontend, 0);
    }
    UpdateNetGameTypeScroller(pFrontend);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00467dc0
// FUNCTION: CARMA2_SW 0x00467b40
// FUNCTION: CARMA2_CHEAT 0x004681f0
int C2_HOOK_FASTCALL NetGameTypeDn(tFrontend_spec* pFrontend) {

    if (PDGetTotalTime() - gFrontend_last_scroll > 400) {
        gFrontend_last_scroll = PDGetTotalTime();
        ScrollDn(pFrontend, 0);
    }
    UpdateNetGameTypeScroller(pFrontend);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00467eb0
// FUNCTION: CARMA2_SW 0x00467c30
// FUNCTION: CARMA2_CHEAT 0x004682e0
int C2_HOOK_FASTCALL MultiplayerSetup(tFrontend_spec* pFrontend) {

    gFrontend_net_initialized = !NetInitialise();
    if (gFrontend_net_initialized) {
        gPending_race = -1;
        gStart_race_sent = 0;
        gCurrent_race.number_of_racers = 0;
        gLast_host_query = 0;
        AboutToLoadFirstCar();
    }
    return 0;
}

inline void C2_HOOK_FASTCALL NetworkJoinSetup(void) {

    gDAT_0068703c = 0;
    SetAlwaysTyping();
    InitGamesToJoin();
    NetStartProducingJoinList(AddToJoinList);
}

// FUNCTION: CARMA2_HW 0x00467ef0
// FUNCTION: CARMA2_SW 0x00467c70
// FUNCTION: CARMA2_CHEAT 0x00468320
int C2_HOOK_FASTCALL NetworkJoinMenuInfunc(tFrontend_spec* pFrontend) {
    int i;

    if (!pFrontend->loaded) {
        LoadMenuSettings(pFrontend);
    }
    SaveSinglePlayerState();
    pFrontend->items[30].text[0] = '\0';
    ReadNetGameChoices(&gFrontend_game_type, &gFrontend_net_options, &gRace_index);
    LoadRaces(gRace_list, &gNumber_of_races, gFrontend_game_type);
    strcpy(pFrontend->items[26].text, gProgram_state.player_name);
    FuckWithWidths(pFrontend);
    ResetInterfaceTimeout();
    for (i = 0; i < pFrontend->count_items; i++) {
        pFrontend->items[i].visible = 1;
#ifdef REC2_V102A
        if (i == 19 || i == 24) {
            pFrontend->items[i].visible = 0;
            pFrontend->items[i].enabled = kFrontendItemEnabled_default;
        }
#endif
    }
    UpdateNetTrackScroller(pFrontend);
    UpdateNetGameTypeScroller(pFrontend);
    NetworkJoinSetup();
    return 0;
}

void C2_HOOK_FASTCALL StopAllThatJoinyStuffThisInstant(void) {

    C2_HOOK_BUG_ON(REC2_ASIZE(gGames_to_join) != 6);
    NetEndJoinList();
    DisposeJoinList(gLast_graph_sel);
}

// FUNCTION: CARMA2_HW 0x00468260
// FUNCTION: CARMA2_SW 0x00467fe0
// FUNCTION: CARMA2_CHEAT 0x00468680
int C2_HOOK_FASTCALL NetworkJoinMenuOutfunc(tFrontend_spec* pFrontend) {

    StopAllThatJoinyStuffThisInstant();
    return 0;
}

// FUNCTION: CARMA2_HW 0x004682c0
// FUNCTION: CARMA2_SW 0x00468040
// FUNCTION: CARMA2_CHEAT 0x004686e0
int C2_HOOK_FASTCALL NetJoinChooseThisGame(tFrontend_spec* pFrontend) {
    int sel;

    sel = gFrontend_selected_item_index - pFrontend->scrollers[2].indexFirstScrollableItem;
    if (sel < 0 || gGames_to_join[sel].game == NULL || (!gGames_to_join[sel].game->options.open_game && !gGames_to_join[sel].game->no_races_yet) || gGames_to_join[sel].game->num_players >= kMax_netplayers) {
        gLast_graph_sel = -1;
    } else {
        gLast_graph_sel = sel;
    }
    pFrontend->items[17].enabled = kFrontendItemEnabled_disabled;
    NetworkUpdateSelectedGameInfo(pFrontend);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00468d70
// FUNCTION: CARMA2_SW 0x00468af0
// FUNCTION: CARMA2_CHEAT 0x00469190
int C2_HOOK_FASTCALL ChooseNetCar(tNet_game_details* pNet_game, tNet_game_options* pOptions, int* pCar_index, int pIm_the_host_so_fuck_off) {

    if (!pIm_the_host_so_fuck_off) {
        return 1;
    }
    gNet_options = pOptions;
    SetNetAvailability(pOptions);
    *pCar_index = PickARandomCar();
    if (pIm_the_host_so_fuck_off && *pCar_index >= 0) {
        gCar_details[*pCar_index].ownership = eCar_owner_someone;
    }
    return 1;
}

// FUNCTION: CARMA2_HW 0x00468750
// FUNCTION: CARMA2_SW 0x004684d0
// FUNCTION: CARMA2_CHEAT 0x00468b70
void C2_HOOK_FASTCALL InitNetStorageSpace(void) {
    int i;

    for (i = 0; i < kMax_netplayers; i++) {
        gCurrent_race.opponent_list[i].car_spec = NULL;
    }
    gNet_storage_space_initialized = 1;
    InitialiseStorageSpace(0, &gNet_cars_storage_space, 2000, 50, 2000, 2000, 50);
}

inline void C2_HOOK_FASTCALL DisposeNetStorageSpace(void) {

    if (gNet_storage_space_initialized) {
        DisposeStorageSpace(&gNet_cars_storage_space);
    }
    gNet_storage_space_initialized = 0;
}

inline void C2_HOOK_FASTCALL SetUpOtherNetThings(tNet_game_details* pNet_game) {

    gProgram_state.skill_level = 1;
    InitGame(pNet_game->start_race);
}

inline int C2_HOOK_FASTCALL DoMultiplayerStartStuff(tNet_mode pNet_mode) {

    if (pNet_mode == eNet_mode_thinking_about_it) {
        if (gGame_to_join == NULL) {
            return 0;
        }
        SolidPolyFontText("Joining a game", 200, 100, 1, eJust_left, 1);
        gFrontend_net_car_index = -1;
        do {
            gNet_join_host_result = 0;
            if (ChooseNetCar(gGame_to_join, &gGame_to_join->options, &gFrontend_net_car_index, 0)) {
                InitNetStorageSpace();
                gNet_join_host_result = NetJoinGame(gGame_to_join, gProgram_state.player_name, gFrontend_net_car_index);
                if (gNet_join_host_result == 0) {
                    LoadRaces(gRace_list, &gNumber_of_races, gCurrent_net_game->type);
                    SetUpOtherNetThings(gGame_to_join);
                    ReenableNetService();
                    gFrontend_has_joined_text = GetMiscString(eMiscString_has_joined_the_game);
                    strcpy(gFrontend_host_join_buffer, gProgram_state.player_name);
                    strcat(gFrontend_host_join_buffer, " ");
                    strcat(gFrontend_host_join_buffer, gFrontend_has_joined_text);
                    NetSendHeadupToAllPlayers(gFrontend_host_join_buffer);
                    gNet_join_host_result = 1;
                } else {
                    DisposeNetStorageSpace();
                }
            }
        } while (gNet_join_host_result == -4);
        if (gNet_join_host_result > 0) {
            return 1;
        }
        NetDisposeGameDetails(gGame_to_join);
        return 0;
    } else {
        gFrontend_net_car_index = -1;
        gRace_index = gProgram_state.current_race_index;
        if (ChooseNetCar(gCurrent_net_game, &gFrontend_net_options, &gFrontend_net_car_index, 1)) {
            InitNetStorageSpace();
            if (NetHostGame(gFrontend_game_type, &gFrontend_net_options, gRace_index, gProgram_state.player_name, gFrontend_net_car_index) != NULL) {
                SetUpOtherNetThings(gCurrent_net_game);
                ReenableNetService();
                return 1;
            }
            DisposeNetStorageSpace();
            ReenableNetService();
            NetLeaveGame(gCurrent_net_game);
        }
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x00468460
// FUNCTION: CARMA2_SW 0x004681e0
// FUNCTION: CARMA2_CHEAT 0x00468880
int C2_HOOK_FASTCALL NetworkJoinGoAhead(tFrontend_spec* pFrontend) {

    ClearAlwaysTyping();
    if (gLast_graph_sel < 0) {
        return 0;
    }
    StopAllThatJoinyStuffThisInstant();
    SaveOptions();
    gGame_to_join = gGames_to_join[gLast_graph_sel].game;
    if (DoMultiplayerStartStuff(gFrontend_net_mode)) {
        return 1;
    }
    InitGamesToJoin();
    gLast_graph_sel = -1;
    NetStartProducingJoinList(AddToJoinList);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00468790
// FUNCTION: CARMA2_SW 0x00468510
// FUNCTION: CARMA2_CHEAT 0x00468bb0
int C2_HOOK_FASTCALL NetSetRaceType(tFrontend_spec* pFrontend) {
    int game_type;

    game_type = pFrontend->scrollers[0].indexTopItem - pFrontend->scrollers[0].indexFirstScrollableItem;
    switch (gFrontend_selected_item_index) {
    case 3:
        break;
    case 4:
        game_type += 1;
        break;
    case 5:
        game_type += 2;
        break;
    case 6:
        game_type += 3;
        break;
    }
    if (game_type >= 2) {
        game_type += 1;
    }
    gFrontend_game_type = game_type;
    pFrontend->items[17].enabled = kFrontendItemEnabled_enabled;
    pFrontend->items[29].enabled = kFrontendItemEnabled_disabled;
    gNet_last_game_type = gFrontend_game_type;
    SaveOptions();
    ReadNetGameChoices(&gFrontend_game_type, &gFrontend_net_options, &gRace_index);
    LoadRaces(gRace_list, &gNumber_of_races, gFrontend_game_type);
    sprintf(pFrontend->items[30].text, "%s", GetMiscString(eMiscString_network_type_description_start + gFrontend_game_type));
    MungeMetaCharactersChar(pFrontend->items[30].text, 'R', '\r');
    pFrontend->scrollers[1].indexTopItem = pFrontend->scrollers[1].indexFirstScrollableItem;
    pFrontend->scrollers[1].count = gNumber_of_races;
    UpdateNetTrackScroller(pFrontend);
    UpdateNetGameTypeScroller(pFrontend);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00468a50
// FUNCTION: CARMA2_SW 0x004687d0
// FUNCTION: CARMA2_CHEAT 0x00468e70
int C2_HOOK_FASTCALL NetworkStartJoin(tFrontend_spec* pFrontend) {

    gFrontend_net_mode = eNet_mode_thinking_about_it;
    return NetworkJoinGoAhead(pFrontend);
}

// FUNCTION: CARMA2_HW 0x00468e80
// FUNCTION: CARMA2_SW 0x00468c00
// FUNCTION: CARMA2_CHEAT 0x004692a0
int C2_HOOK_FASTCALL NetworkStartHost(tFrontend_spec* pFrontend) {

    gFrontend_net_mode = eNet_mode_host;
    return NetworkJoinGoAhead(pFrontend);
}

// FUNCTION: CARMA2_HW 0x004691a0
// FUNCTION: CARMA2_SW 0x00468f20
// FUNCTION: CARMA2_CHEAT 0x004695c0
int C2_HOOK_FASTCALL NetHostChooseThisRace(tFrontend_spec* pFrontend) {

    pFrontend->items[17].enabled = kFrontendItemEnabled_enabled;
    pFrontend->items[29].enabled = kFrontendItemEnabled_disabled;
    gProgram_state.current_race_index = RaceIndex(pFrontend->items[gFrontend_selected_item_index].text);
    FillInRaceDescription(pFrontend->items[30].text, gProgram_state.current_race_index);
    FuckWithWidths(pFrontend);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00469280
// FUNCTION: CARMA2_SW 0x00469000
// FUNCTION: CARMA2_CHEAT 0x004696a0
int C2_HOOK_FASTCALL NetCancel(tFrontend_spec* pFrontend) {

    StopAllThatJoinyStuffThisInstant();
    ShutdownNetIfRequired();
    gNet_mode = eNet_mode_none;
    LoadRaces(gRace_list, &gNumber_of_races, -1);
    InitGame(gDev_initial_race);
    MaybeRestoreSavedGame();
    return 0;
}

// FUNCTION: CARMA2_HW 0x00469320
// FUNCTION: CARMA2_SW 0x004690a0
// FUNCTION: CARMA2_CHEAT 0x00469740
int C2_HOOK_FASTCALL FRONTEND_NetworkJoinMenuHandler(tFrontend_spec* pFrontend) {
    int original_selected_index;
    int the_key;
    int mouse_button;
    int item_under_mouse;
    int mouse_x;
    int mouse_y;
    int result;
    int i;

    original_selected_index = gFrontend_selected_item_index;
    gTyping_slot = -1;
    EdgeTriggerModeOn();
    KillSplashScreen();
    if (gTyping) {
        the_key = ProcessInputString();
        FuckWithWidths(pFrontend);
        if (the_key < 0) {
            NetGameToggleTyping(pFrontend);
        }
    } else {
        PollKeys();
        EdgeTriggerModeOff();
        the_key = PDAnyKeyDown();
        if (the_key != -1 && the_key != 4) {
            gMouse_in_use = 0;
            ResetInterfaceTimeout();
        }
        EdgeTriggerModeOn();
        mouse_button = 0;
        if (gMouse_in_use) {
            ResetInterfaceTimeout();
            GetMousePosition(&mouse_x, &mouse_y);
            mouse_button = EitherMouseButtonDown();
            item_under_mouse = GetItemAtMousePos(gCurrent_frontend_spec, mouse_x, mouse_y);
            if (item_under_mouse != -1) {
                gFrontend_selected_item_index = item_under_mouse;
            } else {
                gFrontend_selected_item_index = 21;
            }
        }
        if (PDKeyDown(72) || PDKeyDown(89)) {
            gFrontend_selected_item_index = FindPrevActiveItem(gCurrent_frontend_spec, gFrontend_selected_item_index);
            if (!gMouse_in_use
                    && gFrontend_selected_item_index >= gCurrent_frontend_spec->scrollers[0].indexFirstScrollableItem
                    && gFrontend_selected_item_index <= gCurrent_frontend_spec->scrollers[0].indexLastScrollableItem) {
                ToggleSelection(pFrontend);
                if (pFrontend->items[gFrontend_selected_item_index].action != NULL) {
                    pFrontend->items[gFrontend_selected_item_index].action(pFrontend);
                }
            }
        }
        if (PDKeyDown(73) || PDKeyDown(83)) {
            if (gFrontend_selected_item_index < pFrontend->count_items - 1) {
                gFrontend_selected_item_index = FindNextActiveItem(gCurrent_frontend_spec, gFrontend_selected_item_index);
            } else {
                gFrontend_selected_item_index = -1;
                gFrontend_selected_item_index = FindNextActiveItem(gCurrent_frontend_spec, gFrontend_selected_item_index);
            }
            if (!gMouse_in_use
                    && gFrontend_selected_item_index >= gCurrent_frontend_spec->scrollers[0].indexFirstScrollableItem
                    && gFrontend_selected_item_index <= gCurrent_frontend_spec->scrollers[0].indexLastScrollableItem) {
                ToggleSelection(pFrontend);
                if (pFrontend->items[gFrontend_selected_item_index].action != NULL) {
                    pFrontend->items[gFrontend_selected_item_index].action(pFrontend);
                }
            }
        }
        if (PDKeyDown(63)) {
            ShutdownNetIfRequired();
            MaybeRestoreSavedGame();
            gCurrent_frontend_spec->default_item = gFrontend_selected_item_index;
            FRONTEND_DestroyMenu(pFrontend);
            gCurrent_frontend_spec = pFrontend->previous;
            FRONTEND_CreateMenu(gCurrent_frontend_spec);
#ifdef REC2_HW
            Morph_Initialise(pFrontend, gCurrent_frontend_spec);
#endif
            gFrontend_selected_item_index = gCurrent_frontend_spec->default_item;
            for (i = 0; i < gCurrent_frontend_spec->count_scrollers; i++) {
                gCurrent_frontend_spec->scrollers[i].indexTopItem = gCurrent_frontend_spec->scrollers[i].indexOfItemAtTop;
            }
            UpdateScrollPositions(gCurrent_frontend_spec);
            return 0;
        }
        if (PDKeyDown(51) || PDKeyDown(52) || (mouse_button == 1 && item_under_mouse != -1)) {
            ToggleSelection(pFrontend);
            if (!gMouse_in_use
                    && gFrontend_selected_item_index >= gCurrent_frontend_spec->scrollers[0].indexFirstScrollableItem
                    && gFrontend_selected_item_index <= gCurrent_frontend_spec->scrollers[0].indexLastScrollableItem) {
                gFrontend_selected_item_index = 21;
            }
            if (pFrontend->items[gFrontend_selected_item_index].field_0xc == 2) {
                return 2;
            }
            if (pFrontend->items[gFrontend_selected_item_index].field_0xc == 1) {
                gFrontend_leave_current_menu = 1;
            }
            if (pFrontend->items[gFrontend_selected_item_index].action != NULL) {
                result = pFrontend->items[gFrontend_selected_item_index].action(pFrontend);
            } else {
                result = pFrontend->items[original_selected_index].field_0xc;
            }
            if (pFrontend->items[gFrontend_selected_item_index].menuInfo != NULL) {
                gCurrent_frontend_spec->default_item = gFrontend_selected_item_index;
                for (i = 0; i < gCurrent_frontend_spec->count_scrollers; i++) {
                    gCurrent_frontend_spec->scrollers[i].indexOfItemAtTop = gCurrent_frontend_spec->scrollers[i].indexTopItem;
                }
                FRONTEND_DestroyMenu(pFrontend);
                gCurrent_frontend_spec = pFrontend->items[gFrontend_selected_item_index].menuInfo;
                FRONTEND_CreateMenu(gCurrent_frontend_spec);
                if (gCurrent_frontend_spec != pFrontend->previous) {
                    gCurrent_frontend_spec->previous = pFrontend;
                }
#ifdef REC2_HW
                Morph_Initialise(pFrontend, gCurrent_frontend_spec);
#endif
                if (gCurrent_frontend_spec == &gFrontend_QUIT) {
                    gFrontend_selected_item_index = 0;
                } else {
                    gFrontend_selected_item_index = gCurrent_frontend_spec->default_item;
                }
                for (i = 0; i < gCurrent_frontend_spec->count_scrollers; i++) {
                    gCurrent_frontend_spec->scrollers[i].indexTopItem = gCurrent_frontend_spec->scrollers[i].indexOfItemAtTop;
                }
                UpdateScrollPositions(gCurrent_frontend_spec);
            }
            return result;
        }
    }
    ServiceGame();
    NetworkJoinUpdateScroller(pFrontend);
    if (gFrontend_leave_current_menu) {
        return 1;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x00469a30
// FUNCTION: CARMA2_SW 0x00469790
// FUNCTION: CARMA2_CHEAT 0x00469e50
int C2_HOOK_FASTCALL OnePlayerSetup(tFrontend_spec* pFrontend) {

    return 0;
}

// FUNCTION: CARMA2_HW 0x0046aa20
// FUNCTION: CARMA2_SW 0x0046a760
// FUNCTION: CARMA2_CHEAT 0x0046add0
void C2_HOOK_FASTCALL MenuSetCarImage(int pCar_index, int pBrender_index) {
    char* car_file_name;
    char* pos_dot;
    char pack_filename[40];
    char pm_name[20];
    tPath_name pack_path;
    tTWTVFS twt;
    int i;

    car_file_name = gOpponents[pCar_index].car_file_name;
    pos_dot = strrchr(car_file_name, '.');
    PathCat(pack_path, gApplication_path, "INTRFACE");
    PathCat(pack_path, pack_path, "CARIMAGE");
    strcpy(pack_filename, gOpponents[pCar_index].car_file_name);
    pack_filename[strlen(pack_filename) - 4] = '\0';
    strcat(pack_filename, "CI");
    PathCat(pack_path, pack_path, pack_filename);
    twt = OpenPackFileAndSetTiffLoading(pack_path);
    for (i = 0; i < 6; i++) {
        sprintf(pm_name, "%.*s%c.TIF", (int)(pos_dot - car_file_name), car_file_name, 'A' + i);
        BrMapRemove(gFrontend_images[i + 1]);
        BrPixelmapFree(gFrontend_images[i + 1]);
        gFrontend_images[i + 1] = GetThisFuckingPixelmapPleaseMrTwatter(pack_path, pm_name);
        if (gFrontend_images[i + 1] == NULL) {
            gFrontend_images[i + 1] = LoadPixelmap("64by64.tif");
        }
        BrPixelmapCopy(gFrontend_brender_items[pBrender_index + i].field_0xc, gFrontend_images[i + 1]);
        BrPixelmapCopy(gFrontend_brender_items[pBrender_index + i].field_0x10, gFrontend_brender_items[pBrender_index + i].field_0xc);
        BrMapUpdate(gFrontend_brender_items[pBrender_index + i].field_0xc, BR_MAPU_ALL);
        BrMaterialUpdate(gFrontend_brender_items[pBrender_index + i].material, BR_MATU_COLOURMAP);
    }
    ClosePackFileAndSetTiffLoading(twt);
}

// FUNCTION: CARMA2_HW 0x0046b820
// FUNCTION: CARMA2_SW 0x0046b560
// FUNCTION: CARMA2_CHEAT 0x0046bbc0
void C2_HOOK_FASTCALL MenuSetDriverImage(int pOpponent_index, int pFrontend_index) {
    char* abbrev_name;
    char* pos_dot;
    char pack_filename[40];
    char pm_name[20];
    tPath_name pack_path;
    tTWTVFS twt;

    abbrev_name = gOpponents[pOpponent_index].abbrev_name;
    pos_dot = strrchr(abbrev_name, '.');
    PathCat(pack_path, gApplication_path, "INTRFACE");
    PathCat(pack_path, pack_path, "CARIMAGE");
    strcpy(pack_filename, gOpponents[pOpponent_index].car_file_name);
    pack_filename[strlen(pack_filename) - 4] = '\0';
    strcat(pack_filename, "CI");
    PathCat(pack_path, pack_path, pack_filename);
    twt = OpenPackFileAndSetTiffLoading(pack_path);
    sprintf(pm_name, "%.*s%c%c.TIF", (int)(pos_dot - abbrev_name), abbrev_name, '6', '4');
    BrMapRemove(gFrontend_images[7]);
    BrPixelmapFree(gFrontend_images[7]);
    gFrontend_images[7] = GetThisFuckingPixelmapPleaseMrTwatter(pack_path, pm_name);
    if (gFrontend_images[7] == NULL) {
        gFrontend_images[7] = LoadPixelmap("64by64.tif");
    }
    BrPixelmapCopy(gFrontend_brender_items[pFrontend_index].field_0xc, gFrontend_images[7]);
    BrPixelmapCopy(gFrontend_brender_items[pFrontend_index].field_0x10, gFrontend_brender_items[pFrontend_index].field_0xc);
    BrMapUpdate(gFrontend_brender_items[pFrontend_index].field_0xc, BR_MAPU_ALL);
    ClosePackFileAndSetTiffLoading(twt);
    gFrontend_brender_items[pFrontend_index].model->vertices[0].p.v[2] = -1.0f;
    gFrontend_brender_items[pFrontend_index].model->vertices[1].p.v[2] = -1.0f;
    gFrontend_brender_items[pFrontend_index].model->vertices[2].p.v[2] = -1.0f;
    gFrontend_brender_items[pFrontend_index].model->vertices[3].p.v[2] = -1.0f;
    BrModelUpdate(gFrontend_brender_items[pFrontend_index].model, BR_MODU_VERTEX_POSITIONS);
}

// FUNCTION: CARMA2_HW 0x00469a40
// FUNCTION: CARMA2_SW 0x004697a0
// FUNCTION: CARMA2_CHEAT 0x00469e60
int C2_HOOK_FASTCALL MainMenuInfunc(tFrontend_spec* pFrontend) {
    char group_name[12];
    br_camera* camera;
    tFrontend_item_spec* item;
    int group;
    int race_index;
    int i;

    DefaultInfunc(pFrontend);
    ResetInterfaceTimeout();
    group = (gCurrent_race_group - gRace_groups) % 10 + 1;
    sprintf(group_name, "%s %d", IString_Get(eInterfaceString_mission), group);
    strcpy(pFrontend->items[2].text, group_name);
    for (race_index = 4 * (group - 1), i = pFrontend->scrollers[0].indexFirstScrollableItem; i <= pFrontend->scrollers[0].indexLastScrollableItem; race_index++, i++) {
        item = &pFrontend->items[i];
        strcpy(item->text, gRace_list[race_index].name);
        if (race_index == gProgram_state.current_race_index) {
            item->radioButton_selected = 1;
        } else {
            item->radioButton_selected = 0;
        }
        if (gRace_list[race_index].is_boundary) {
            item->unlitFont = 2;
            item->highFont = 3;
        } else {
            item->unlitFont = 0;
            item->highFont = 1;
        }
    }
    FuckingMakeTheFuckingRaceAndGroupsDisplayHaveTheRightCuntingStuffInIt(pFrontend);
    FillInRaceDescription(pFrontend->items[22].text, gProgram_state.current_race_index);
    strcpy(pFrontend->items[18].text, gProgram_state.player_name);
    strcpy(pFrontend->items[20].text, gOpponents[gProgram_state.current_car_index].car_name);
    strcpy(pFrontend->items[23].text, MungeCommas(gProgram_state.credits));
    gFrontend_car_image_outdated = 1;
    pFrontend->isPreviousSomeOtherMenu = 1;
    gMouse_in_use = 0;
    gFrontend_menu_camera = BrActorAllocate(BR_ACTOR_CAMERA, NULL);
    camera = gFrontend_menu_camera->type_data;
    camera->type = BR_CAMERA_PARALLEL;
    camera->field_of_view = BR_ANGLE_DEG(90);
    camera->hither_z = 1.0f;
    camera->yon_z = 3.0f;
    camera->width = 640.0f;
    camera->height = 480.0f;
    gFrontend_billboard_actors[0] = CreateAPOactor();
    gFrontend_APO_Colour_1 = FudgeBRenderIntoTheNinetiesWithSomeProperFuckingColourSupport(gFrontend_billboard_actors[0]->material->colour_map, 0xff, 0x80, 0x00, 0xff);
    gFrontend_APO_Colour_2 = FudgeBRenderIntoTheNinetiesWithSomeProperFuckingColourSupport(gFrontend_billboard_actors[0]->material->colour_map, 0x00, 0x00, 0x80, 0xff);
    gFrontend_APO_Colour_3 = FudgeBRenderIntoTheNinetiesWithSomeProperFuckingColourSupport(gFrontend_billboard_actors[0]->material->colour_map, 0x00, 0x00, 0xff, 0xff);
    FuckWithWidths(pFrontend);
    return 1;
}

// FUNCTION: CARMA2_HW 0x00469df0
// FUNCTION: CARMA2_SW 0x00469b50
// FUNCTION: CARMA2_CHEAT 0x0046a1f0
int C2_HOOK_FASTCALL MainMenuOutfunc(tFrontend_spec* pFrontend) {

    KillAPOactor(gFrontend_billboard_actors[0]);
    BrActorFree(gFrontend_menu_camera);
    gFrontend_menu_camera = NULL;
    SaveOptions();
    return 1;
}

// FUNCTION: CARMA2_HW 0x00469ea0
// FUNCTION: CARMA2_SW 0x00469c00
// FUNCTION: CARMA2_CHEAT 0x0046a2a0
int C2_HOOK_FASTCALL MainMenuSelectRace(tFrontend_spec* pFrontend) {
    char group_name[12];
    int race_index;

    race_index = RaceIndex(pFrontend->items[gFrontend_selected_item_index].text);
    gProgram_state.current_race_index = race_index;;
    pFrontend->items[22].highFont = 11;
    pFrontend->items[22].unlitFont = 11;
    if (!gMouse_in_use) {
        FillInRaceDescription(pFrontend->items[22].text, race_index);
    }
    gCurrent_race_group = gRace_list[gProgram_state.current_race_index].group;
    sprintf(group_name, "%s %d", IString_Get(eInterfaceString_mission), (gCurrent_race_group - gRace_groups) % 10 + 1);
    strcpy(pFrontend->items[2].text, group_name);
    FuckWithWidths(pFrontend);
    return 0;
}

// FUNCTION: CARMA2_HW 0x0046a010
// FUNCTION: CARMA2_SW 0x00469d70
// FUNCTION: CARMA2_CHEAT 0x0046a410
int C2_HOOK_FASTCALL testUp(tFrontend_spec* pFrontend) {

    if (PDGetTotalTime() - gFrontend_last_scroll > 400) {
        gFrontend_last_scroll = PDGetTotalTime();
        if ((gCurrent_race_group - gRace_groups) % 10 > 0) {
            gCurrent_race_group -= 1;
        }
        RefreshRacesScroller(pFrontend);
        FuckWithWidths(pFrontend);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0046a080
// FUNCTION: CARMA2_SW 0x00469de0
// FUNCTION: CARMA2_CHEAT 0x0046a480
int C2_HOOK_FASTCALL testDn(tFrontend_spec* pFrontend) {

    if (PDGetTotalTime() - gFrontend_last_scroll > 400) {
        gFrontend_last_scroll = PDGetTotalTime();
        if ((gCurrent_race_group - gRace_groups) % 10 < 9) {
            gCurrent_race_group += 1;
        }
        RefreshRacesScroller(pFrontend);
    }
    return 0;
}

#ifdef REC2_V101A
#define MAIN_MENU_VERSION "v1.01a"
#else
#define MAIN_MENU_VERSION "v1.02a"
#endif

// FUNCTION: CARMA2_HW 0x0046a0e0
// FUNCTION: CARMA2_SW 0x00469e40
// FUNCTION: CARMA2_CHEAT 0x0046a4e0
int C2_HOOK_FASTCALL FRONTEND_MainMenuHandler(tFrontend_spec* pFrontend) {
    int i;

#ifdef REC2_CHEAT
    pFrontend->items[7].enabled = kFrontendItemEnabled_enabled;
#else
    if (!gProgram_state.game_completed) {
        pFrontend->items[3].enabled = kFrontendItemEnabled_default;
        pFrontend->items[3].visible = 0;
        pFrontend->items[8].enabled = kFrontendItemEnabled_default;
        pFrontend->items[8].visible = 0;
    } else {
        pFrontend->items[3].enabled = kFrontendItemEnabled_enabled;
        pFrontend->items[3].visible = 1;
        pFrontend->items[8].enabled = kFrontendItemEnabled_enabled;
        pFrontend->items[8].visible = 1;
    }
    if (!gIs_boundary_race && !gProgram_state.game_completed) {
        pFrontend->items[7].enabled = kFrontendItemEnabled_disabled;
    } else {
        pFrontend->items[7].enabled = kFrontendItemEnabled_enabled;
    }
#endif
    TransparentPolyFontTextInABox(kPolyfont_hand_green_10pt_lit, MAIN_MENU_VERSION,
        gBack_screen->width - PolyFontTextWidth(kPolyfont_hand_green_10pt_lit, MAIN_MENU_VERSION) - 4,
        gBack_screen->height - PolyFontHeight(kPolyfont_hand_green_10pt_lit) - 4,
        gBack_screen->width,
        gBack_screen->height,
        eJust_left, 1, 150.0);
    if (gFrontend_selected_item_index == 0) {
        pFrontend->default_item = 21;
        gFrontend_selected_item_index = 21;
    }
    if (gFrontend_car_image_outdated) {
        MenuSetCarImage(gProgram_state.current_car_index, 10);
        gFrontend_car_image_outdated = 0;
    }
    for (i = gCurrent_frontend_spec->scrollers[0].indexFirstScrollableItem; i <= gCurrent_frontend_spec->scrollers[0].indexLastScrollableItem; i++) {
        tFrontend_item_spec* item;
        int race_index;

        item = &pFrontend->items[i];
        race_index = RaceIndex(item->text);
        if (gRace_list[race_index].count_opponents != 0) {
            char buf[2];

            sprintf(buf, "%c", '\x1f');
            SolidPolyFontText(buf, item->x - 10, item->y, kPolyfont_hand_red_15pt_lit, eJust_centre, 1);
        }
    }
    gTyping_slot = -1;
    EdgeTriggerModeOn();
    KillSplashScreen();
    if (gTyping) {
        int input;

        input = ProcessInputString();
        FuckWithWidths(pFrontend);
        if (input < 0) {
            NewGameToggleTyping(pFrontend);
        }
        FuckWithWidths(pFrontend);
    } else {
        int key;
        int mouse_button;
        int item_at_mouse_pos = -1;

        PollKeys();
        EdgeTriggerModeOff();
        key = PDAnyKeyDown();
        if (key != -1 && key != 4) {
            gMouse_in_use = 0;
            ResetInterfaceTimeout();
        }
        EdgeTriggerModeOn();

        mouse_button = 0;
        if (gMouse_in_use) {
            int mouse_x;
            int mouse_y;

            gFrontend_selected_item_index = 0;
            ResetInterfaceTimeout();
            GetMousePosition(&mouse_x, &mouse_y);
            mouse_button = EitherMouseButtonDown();
            item_at_mouse_pos = GetItemAtMousePos(gCurrent_frontend_spec, mouse_x, mouse_y);
            if (item_at_mouse_pos != -1) {
                gFrontend_selected_item_index = item_at_mouse_pos;
            } else {
                gFrontend_selected_item_index = 99;
            }
            if (gFrontend_selected_item_index > 3 && gFrontend_selected_item_index < 8
                    && pFrontend->items[gFrontend_selected_item_index].enabled > 0) {
                int race_index;

                race_index = RaceIndex(pFrontend->items[gFrontend_selected_item_index].text);
                FillInRaceDescription(pFrontend->items[22].text, race_index);
            }
        }
        if (PDKeyDown(72) || PDKeyDown(89)) {
            if (gFrontend_selected_item_index == 15) {
                gFrontend_selected_item_index = 10;
            }
            gFrontend_selected_item_index = FindPrevActiveItem(gCurrent_frontend_spec, gFrontend_selected_item_index);

            if (!gMouse_in_use) {
                if (gFrontend_selected_item_index >= gCurrent_frontend_spec->scrollers[0].indexFirstScrollableItem
                        && gFrontend_selected_item_index <= gCurrent_frontend_spec->scrollers[0].indexLastScrollableItem) {
                    ToggleSelection(pFrontend);
                    if (pFrontend->items[gFrontend_selected_item_index].action != NULL) {
                        pFrontend->items[gFrontend_selected_item_index].action(pFrontend);
                    }
                }
            }
        }
        if (PDKeyDown(73) || PDKeyDown(83)) {
            if (gFrontend_selected_item_index < 21) {
                if (gFrontend_selected_item_index == 10) {
                    gFrontend_selected_item_index = 15;
                }
                gFrontend_selected_item_index = FindNextActiveItem(gCurrent_frontend_spec, gFrontend_selected_item_index);
            } else {
                gFrontend_selected_item_index = -1;
                gFrontend_selected_item_index = FindNextActiveItem(gCurrent_frontend_spec, gFrontend_selected_item_index);
            }
            if (!gMouse_in_use) {
                if (gFrontend_selected_item_index >= gCurrent_frontend_spec->scrollers[0].indexFirstScrollableItem &&
                        gFrontend_selected_item_index <= gCurrent_frontend_spec->scrollers[0].indexLastScrollableItem) {
                    ToggleSelection(pFrontend);
                    if (pFrontend->items[gFrontend_selected_item_index].action != NULL) {
                        pFrontend->items[gFrontend_selected_item_index].action(pFrontend);
                    }
                }
            }
        }
        if (PDKeyDown(63)) {
            gCurrent_frontend_spec->default_item = gFrontend_selected_item_index;
            for (i = 0; i < gCurrent_frontend_spec->count_scrollers; i++) {
                gCurrent_frontend_spec->scrollers[i].indexOfItemAtTop =
                    gCurrent_frontend_spec->scrollers[i].indexTopItem;
            }
            FRONTEND_DestroyMenu(pFrontend);
            gCurrent_frontend_spec = &gFrontend_OPTIONS;
            FRONTEND_CreateMenu(&gFrontend_OPTIONS);
            if (gCurrent_frontend_spec != pFrontend->previous) {
                gCurrent_frontend_spec->previous = pFrontend;
            }
#ifdef REC2_HW
            Morph_Initialise(pFrontend, gCurrent_frontend_spec);
#endif
            for (i = 0; i < gCurrent_frontend_spec->count_scrollers; i++) {
                gCurrent_frontend_spec->scrollers[i].indexTopItem = gCurrent_frontend_spec->scrollers[i].indexOfItemAtTop;
            }
            UpdateScrollPositions(gCurrent_frontend_spec);
            gFrontend_selected_item_index = gCurrent_frontend_spec->default_item;
            if (gProgram_state.racing) {
                if (gNet_mode != eNet_mode_none && gCurrent_frontend_spec->default_item == 5) {
                    gFrontend_selected_item_index = 3;
                }
            } else if (gCurrent_frontend_spec->default_item >= 3 && gCurrent_frontend_spec->default_item <= 30) {
                gFrontend_selected_item_index = 3;
            }
        }
        if (PDKeyDown(51) || PDKeyDown(52) || (mouse_button != 0 && item_at_mouse_pos != -1)) {
            int result;

            ToggleSelection(pFrontend);
            if (!gMouse_in_use
                    && gFrontend_selected_item_index >= gCurrent_frontend_spec->scrollers[0].indexFirstScrollableItem
                    && gFrontend_selected_item_index <= gCurrent_frontend_spec->scrollers[0].indexLastScrollableItem) {
                gFrontend_selected_item_index = 21;
            }
            if (pFrontend->items[gFrontend_selected_item_index].field_0xc == 2) {
                return 2;
            } else if (pFrontend->items[gFrontend_selected_item_index].field_0xc == 1) {
                gFrontend_leave_current_menu = 1;
            }
            if (pFrontend->items[gFrontend_selected_item_index].action != NULL) {
                result = pFrontend->items[gFrontend_selected_item_index].action(pFrontend);
                if (mouse_button == 2 && gFrontend_selected_item_index >= 4 && gFrontend_selected_item_index < 8) {
                    if (gProgram_state.field_0x2c != 0) {
                        return 1;
                    }
                    gFrontend_next_menu = kFrontend_menu_newgame;
                    return 3;
                }
            } else {
                result = pFrontend->items[gFrontend_selected_item_index].field_0xc;
            }
            if (result == 5) {
                return 1;
            }
            if (pFrontend->items[gFrontend_selected_item_index].menuInfo == NULL) {
                return result;
            }
            gCurrent_frontend_spec->default_item = gFrontend_selected_item_index;
            for (i = 0; i < gCurrent_frontend_spec->count_scrollers; i++) {
                gCurrent_frontend_spec->scrollers[i].indexOfItemAtTop = gCurrent_frontend_spec->scrollers[i].indexTopItem;
            }
            FRONTEND_DestroyMenu(pFrontend);
            gCurrent_frontend_spec = pFrontend->items[gFrontend_selected_item_index].menuInfo;
            FRONTEND_CreateMenu(gCurrent_frontend_spec);
            if (gCurrent_frontend_spec != pFrontend->previous) {
                gCurrent_frontend_spec->previous = pFrontend;
            }
#ifdef REC2_HW
            Morph_Initialise(pFrontend, gCurrent_frontend_spec);
#endif
            if (gCurrent_frontend_spec == &gFrontend_QUIT) {
                gFrontend_selected_item_index = 0;
            } else {
                gFrontend_selected_item_index = gCurrent_frontend_spec->default_item;
            }

            if (gCurrent_frontend_spec == &gFrontend_OPTIONS) {
                if (gProgram_state.racing) {
                    if (gNet_mode != eNet_mode_none && gCurrent_frontend_spec->default_item == 5) {
                        gFrontend_selected_item_index = 3;
                    }
                } else {
                    if (gCurrent_frontend_spec->default_item < 3) {
                        gFrontend_selected_item_index = 3;
                    }
                }
            }
            for (i = 0; i < gCurrent_frontend_spec->count_scrollers; i++) {
                gCurrent_frontend_spec->scrollers[i].indexTopItem = gCurrent_frontend_spec->scrollers[i].indexOfItemAtTop;
            }
            UpdateScrollPositions(gCurrent_frontend_spec);
            return result;
        }
    }
    ServiceGame();
    CheckForCheatingGits();
    if (gFrontend_leave_current_menu) {
        return 1;
    } else {
        return 0;
    }
}

#undef MAIN_MENU_VERSION

// FUNCTION: CARMA2_HW 0x0046b6a0
// FUNCTION: CARMA2_SW 0x0046b3c0
// FUNCTION: CARMA2_CHEAT 0x0046ba40
void C2_HOOK_FASTCALL UpdateCarInfo(tFrontend_spec* pFrontend) {

    strcpy(pFrontend->items[2].text, gOpponents[gProgram_state.cars_available[gFrontend_change_car_selected_car]].car_name);
    strcpy(pFrontend->items[3].text, gOpponents[gProgram_state.cars_available[gFrontend_change_car_selected_car]].name);
    strcpy(pFrontend->items[5].text, gOpponents[gProgram_state.cars_available[gFrontend_change_car_selected_car]].line4_description);
    sprintf(pFrontend->items[4].text, "%s @R%s @R%s",
        gOpponents[gProgram_state.cars_available[gFrontend_change_car_selected_car]].line1_topspeed,
        gOpponents[gProgram_state.cars_available[gFrontend_change_car_selected_car]].line2_weight,
        gOpponents[gProgram_state.cars_available[gFrontend_change_car_selected_car]].line3_acceleration);
    MungeMetaCharactersChar(pFrontend->items[4].text, 'R', '\r');
    FuckWithWidths(pFrontend);
    if (gFrontend_car_image_outdated && gFrontend_opponent_profile_pic_needs_update) {
        MenuSetDriverImage(gProgram_state.cars_available[gFrontend_change_car_selected_car], 12);
        MenuSetCarImage(gProgram_state.cars_available[gFrontend_change_car_selected_car], 6);
        gFrontend_opponent_profile_pic_needs_update = 0;
        gFrontend_car_image_outdated = 0;
#ifdef REC2_SW
        gFrontend_brender_items[12].material->flags = BR_MATF_ALWAYS_VISIBLE;
        BrMaterialUpdate(gFrontend_brender_items[0xc].material, BR_MATU_ALL);
#endif
    }
}

// FUNCTION: CARMA2_HW 0x0046b4e0
// FUNCTION: CARMA2_SW 0x0046b200
// FUNCTION: CARMA2_CHEAT 0x0046b880
int C2_HOOK_FASTCALL ChangeCarMenuInfunc(tFrontend_spec* pFrontend) {
    int i;
    int count;

    gFrontend_change_car_selected_car = 0;
    if (gProgram_state.number_of_cars >= 2 || gProgram_state.game_completed) {
        pFrontend->items[0].enabled = kFrontendItemEnabled_enabled;
        pFrontend->items[1].enabled = kFrontendItemEnabled_enabled;
    } else {
        pFrontend->items[0].enabled = kFrontendItemEnabled_default;
        pFrontend->items[1].enabled = kFrontendItemEnabled_default;
    }
    DefaultInfunc(pFrontend);
    gFrontend_time_last_input = PDGetTotalTime();
    gFrontend_car_image_outdated = 1;
    gFrontend_opponent_profile_pic_needs_update = 1;
    FuckWithWidths(pFrontend);
    for (i = 0; i < gProgram_state.number_of_cars; i++) {
        if (gProgram_state.cars_available[i] == gProgram_state.current_car_index) {
            gFrontend_change_car_selected_car = i;
            break;
        }
    }
    if (gProgram_state.game_completed) {
        count = 0;
        for (i = 0; i < gNumber_of_racers; i++) {
            if (gOpponents[i].network_availability != eNet_avail_never) {
                gProgram_state.cars_available[count] = i;
                count += 1;
            }
        }
        gProgram_state.number_of_cars = count;
    }
    gFrontend_scroll_time_increment = 50;
    gFrontend_scroll_last_update = PDGetTotalTime();
    gFrontend_scroll_time_left = 0;
    gPrev_frontend_mouse_down = 0;
    gFrontend_mouse_down = 0;
    return 1;
}

// FUNCTION: CARMA2_HW 0x0046b610
// FUNCTION: CARMA2_SW 0x0046b330
// FUNCTION: CARMA2_CHEAT 0x0046b9b0
int C2_HOOK_FASTCALL ChangeCarCancel(tFrontend_spec* pFrontend) {

    return 0;
}

// FUNCTION: CARMA2_HW 0x0046b620
// FUNCTION: CARMA2_SW 0x0046b340
// FUNCTION: CARMA2_CHEAT 0x0046b9c0
int C2_HOOK_FASTCALL ChangeCarOK(tFrontend_spec* pFrontend) {

    gProgram_state.current_car_index = gProgram_state.cars_available[gFrontend_change_car_selected_car];
    return 0;
}

// FUNCTION: CARMA2_HW 0x0046b640
// FUNCTION: CARMA2_SW 0x0046b360
// FUNCTION: CARMA2_CHEAT 0x0046b9e0
int C2_HOOK_FASTCALL CarClickPrev(tFrontend_spec* pFrontend) {
    if (gFrontend_scroll_time_left == 0) {
        gFrontend_change_car_selected_car -= 1;
        if (gFrontend_change_car_selected_car < 0) {
            gFrontend_change_car_selected_car = gProgram_state.number_of_cars - 1;
        }
        gFrontend_opponent_profile_pic_needs_update = 1;
        gFrontend_car_image_outdated = 1;
        DRS3StartSound(gEffects_outlet, eSoundId_LeftButton);
        UpdateCarInfo(pFrontend);
        gFrontend_scroll_time_left += gFrontend_scroll_time_increment;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0046ba00
// FUNCTION: CARMA2_SW 0x0046b740
// FUNCTION: CARMA2_CHEAT 0x0046bda0
int C2_HOOK_FASTCALL CarClickNext(tFrontend_spec* pFrontend) {
    if (gFrontend_scroll_time_left == 0) {
        gFrontend_change_car_selected_car += 1;
        if (gFrontend_change_car_selected_car >= gProgram_state.number_of_cars) {
            gFrontend_change_car_selected_car = 0;
        }
        gFrontend_opponent_profile_pic_needs_update = 1;
        gFrontend_car_image_outdated = 1;
        DRS3StartSound(gEffects_outlet, eSoundId_LeftButton);
        UpdateCarInfo(pFrontend);
        gFrontend_scroll_time_left += gFrontend_scroll_time_increment;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0046ba70
// FUNCTION: CARMA2_CHEAT 0x0046be10
int C2_HOOK_FASTCALL ChangeCarMenuOutfunc(tFrontend_spec* pFrontend) {

    return 1;
}

// FUNCTION: CARMA2_HW 0x0046ba80
// FUNCTION: CARMA2_SW 0x0046b7c0
// FUNCTION: CARMA2_CHEAT 0x0046be20
int C2_HOOK_FASTCALL FRONTEND_ChangeCarMenuHandler(tFrontend_spec* pFrontend) {
    tU32 now;
    tU32 elapsed;
    int mouse_x;
    int mouse_y;
    int i;

    if (gFrontend_car_image_outdated || gFrontend_opponent_profile_pic_needs_update) {
        UpdateCarInfo(pFrontend);
    }
    PollKeys();
    now = PDGetTotalTime();
    elapsed = now - gFrontend_scroll_last_update;
    gFrontend_scroll_last_update = now;
    gFrontend_scroll_time_left -= elapsed;
    if (gFrontend_scroll_time_left < 0) {
        gFrontend_scroll_time_left = 0;
    }
    gFrontend_scroll_time_increment = 50;
    if (gMouse_in_use) {
        ResetInterfaceTimeout();
        GetMousePosition(&mouse_x, &mouse_y);
        gFrontend_selected_item_index = GetItemAtMousePos(pFrontend, mouse_x, mouse_y);
        if (gFrontend_selected_item_index == -1) {
            gFrontend_selected_item_index = 2;
        }
        gPrev_frontend_mouse_down = gFrontend_mouse_down;
        gFrontend_mouse_down = EitherMouseButtonDown();
        if (gFrontend_mouse_down && !gPrev_frontend_mouse_down) {
            gFrontend_scroll_time_increment = 300;
        } else {
            gFrontend_scroll_time_increment = 100;
        }
    }
    if (PDKeyDown(51) || PDKeyDown(52) || gFrontend_mouse_down) {
        ToggleSelection(pFrontend);
        if (pFrontend->items[gFrontend_selected_item_index].field_0xc == 2) {
            return 2;
        } else if (pFrontend->items[gFrontend_selected_item_index].field_0xc == 1) {
            gFrontend_leave_current_menu = 1;
        }
        if (pFrontend->items[gFrontend_selected_item_index].action != NULL) {
            pFrontend->items[gFrontend_selected_item_index].action(pFrontend);
        }
        if (pFrontend->items[gFrontend_selected_item_index].menuInfo != NULL) {
            gCurrent_frontend_spec->default_item = gFrontend_selected_item_index;
            FRONTEND_DestroyMenu(pFrontend);
            gCurrent_frontend_spec = pFrontend->items[gFrontend_selected_item_index].menuInfo;
            FRONTEND_CreateMenu(gCurrent_frontend_spec);
            if (gCurrent_frontend_spec != pFrontend->previous) {
                gCurrent_frontend_spec->previous = pFrontend;
            }
#ifdef REC2_HW
            Morph_Initialise(pFrontend, gCurrent_frontend_spec);
#endif
            if (gCurrent_frontend_spec == &gFrontend_QUIT) {
                gFrontend_selected_item_index = 0;
            } else {
                gFrontend_selected_item_index = gCurrent_frontend_spec->default_item;
            }
            for (i = 0; i < gCurrent_frontend_spec->count_scrollers; i++) {
                gCurrent_frontend_spec->scrollers[i].indexTopItem = gCurrent_frontend_spec->scrollers[i].indexOfItemAtTop;
            }
            UpdateScrollPositions(gCurrent_frontend_spec);
        }
    }
    if (gFrontend_leave_current_menu) {
        return 1;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x0046bcb0
// FUNCTION: CARMA2_SW 0x0046b9e0
// FUNCTION: CARMA2_CHEAT 0x0046c050
int C2_HOOK_FASTCALL StartGameInfunc(tFrontend_spec* pFrontend) {
    char backdrop_name[sizeof(pFrontend->backdrop_name)];

    C2_HOOK_STATIC_ASSERT_STRUCT_MEMBER_SIZE(tFrontend_spec, backdrop_name, 256);

    if (!pFrontend->loaded) {
        strcpy(backdrop_name, pFrontend->backdrop_name);
        LoadMenuSettings(pFrontend);
        strcpy(pFrontend->backdrop_name, backdrop_name);
        FuckWithWidths(pFrontend);
        if (pFrontend->previous != NULL) {
            pFrontend->previous->isPreviousSomeOtherMenu = 1;
        }
    }
    gFrontend_scrollbars_updated = 0;
    pFrontend->unknownLastInt = 0;
    return 1;
}

// FUNCTION: CARMA2_HW 0x0046bd50
// FUNCTION: CARMA2_CHEAT 0x0046c0f0
int C2_HOOK_FASTCALL FRONTEND_StartGameMenuHandler(tFrontend_spec* pFrontend) {

    return 1;
}

// FUNCTION: CARMA2_HW 0x0046bd60
// FUNCTION: CARMA2_SW 0x0046ba90
// FUNCTION: CARMA2_CHEAT 0x0046c100
int C2_HOOK_FASTCALL CreditsScreenInfunc(tFrontend_spec* pFrontend) {
    tPath_name interface_path;
    tPath_name credits_path;
    char s[100];
    char small_buf[11];
    FILE* f;
    int i;

    if (!pFrontend->loaded) {
        LoadMenuSettings(pFrontend);
    }
    FuckWithWidths(pFrontend);
    PathCat(interface_path, gApplication_path, "INTRFACE");
    PathCat(credits_path, interface_path, "creditslist.txt");
    f = DRfopen(credits_path, "rt");
    if (f == NULL) {
        FatalError(kFatalError_Mysterious_SS);
    }
    gCredits_line_count = GetAnInt(f);
    gCredits_texts = malloc(sizeof(*gCredits_texts) * gCredits_line_count);
    gCredits_fonts = malloc(sizeof(*gCredits_fonts) * gCredits_line_count);
    gCredits_heights = malloc(sizeof(*gCredits_heights) * gCredits_line_count);
    gCredits_throbs = malloc(sizeof(*gCredits_throbs) * gCredits_line_count);
    gCredits_throbs[0] = 0;
    gCredits_fonts[0] = kPolyfont_hand_red_15pt_lit;
    gCredits_heights[0] = 0;
    gCredits_total_height = 0;
    GetALineAndDontArgue(f, s);
    i = 0;
    while (i < gCredits_line_count) {
        if (strncmp(s, "FONT", 4) == 0) {
            strncpy(small_buf, &s[5], sizeof(small_buf) - 1);
            gCredits_fonts[i] = atoi(small_buf);
        } else if (strncmp(s, "SPACE", 5) == 0) {
            strncpy(small_buf, &s[6], sizeof(small_buf) - 1);
            gCredits_heights[i] += (int)(PolyFontHeight(gCredits_fonts[i]) * atof(small_buf));
        } else if (strncmp(s, "THROB", 5) == 0) {
            strncpy(small_buf, &s[6], sizeof(small_buf) - 1);
            if (strncmp(small_buf, "ON", 2) == 0) {
                gCredits_throbs[i] = 1;
            } else {
                gCredits_throbs[i] = 0;
            }
        } else {
            gCredits_texts[i] = malloc(strlen(s) + 1);
            strcpy(gCredits_texts[i], s);
            gCredits_heights[i] += PolyFontHeight(gCredits_fonts[i]);
            gCredits_total_height += gCredits_heights[i];
            i++;
            if (i < gCredits_line_count) {
                gCredits_fonts[i] = gCredits_fonts[i - 1];
                gCredits_throbs[i] = gCredits_throbs[i - 1];
                gCredits_heights[i] = 0;
            }
        }
        GetALineAndDontArgue(f, s);
    }
    gCredits_total_height += 480;
    gCredits_scroll_start = PDGetTotalTime();
    StartMusicTrack(9998);
    gFrontend_selected_item_index = 0;
    return 1;
}

// FUNCTION: CARMA2_HW 0x0046c090
// FUNCTION: CARMA2_SW 0x0046bdc0
// FUNCTION: CARMA2_CHEAT 0x0046c430
int C2_HOOK_FASTCALL CreditsScreenOutfunc(tFrontend_spec* pFrontend) {
    int i;

    for (i = 0; i < gCredits_line_count; i++) {
        free(gCredits_texts[i]);
    }
    free(gCredits_texts);
    return 1;
}

// FUNCTION: CARMA2_HW 0x0046c0d0
// FUNCTION: CARMA2_SW 0x0046be00
// FUNCTION: CARMA2_CHEAT 0x0046c470
int C2_HOOK_FASTCALL FRONTEND_GenericMenuHandler(tFrontend_spec* pFrontend) {
    int original_selected_index;
    int the_key;
    int mouse_button;
    int item_under_mouse;
    int mouse_x;
    int mouse_y;
    int i;

    original_selected_index = gFrontend_selected_item_index;
    gTyping_slot = -1;
    EdgeTriggerModeOn();
    KillSplashScreen();
    if (pFrontend->tick != NULL) {
        int result;

        result = pFrontend->tick(pFrontend);
        if (result != 0) {
            return result;
        }
    } else {
        PollKeys();
        EdgeTriggerModeOff();
        the_key = PDAnyKeyDown();
        if (the_key != -1 && the_key != 4) {
            gMouse_in_use = 0;
            ResetInterfaceTimeout();
        }
        EdgeTriggerModeOn();
        mouse_button = 0;
        if (gMouse_in_use) {
            ResetInterfaceTimeout();
            GetMousePosition(&mouse_x, &mouse_y);
            mouse_button = EitherMouseButtonDown();
            item_under_mouse = GetItemAtMousePos(gCurrent_frontend_spec, mouse_x, mouse_y);
            if (item_under_mouse != -1) {
                gFrontend_selected_item_index = item_under_mouse;
            } else {
                gFrontend_selected_item_index = 99;
            }
        }
        if (PDKeyDown(72) || PDKeyDown(89)) {
            gFrontend_selected_item_index = FindPrevActiveItem(gCurrent_frontend_spec, gFrontend_selected_item_index);
            if (!gMouse_in_use
                    && gFrontend_selected_item_index >= gCurrent_frontend_spec->scrollers[0].indexFirstScrollableItem
                    && gFrontend_selected_item_index <= gCurrent_frontend_spec->scrollers[0].indexLastScrollableItem) {
                ToggleSelection(pFrontend);
                if (pFrontend->items[gFrontend_selected_item_index].action != NULL) {
                    pFrontend->items[gFrontend_selected_item_index].action(pFrontend);
                }
            }
        }
        if (PDKeyDown(73) || PDKeyDown(83)) {
            if (gFrontend_selected_item_index < pFrontend->count_items - 1) {
                gFrontend_selected_item_index = FindNextActiveItem(gCurrent_frontend_spec, gFrontend_selected_item_index);
            } else {
                gFrontend_selected_item_index = -1;
                gFrontend_selected_item_index = FindNextActiveItem(gCurrent_frontend_spec, gFrontend_selected_item_index);
            }
            if (!gMouse_in_use
                    && gFrontend_selected_item_index >= gCurrent_frontend_spec->scrollers[0].indexFirstScrollableItem
                    && gFrontend_selected_item_index <= gCurrent_frontend_spec->scrollers[0].indexLastScrollableItem) {
                ToggleSelection(pFrontend);
                if (pFrontend->items[gFrontend_selected_item_index].action != NULL) {
                    pFrontend->items[gFrontend_selected_item_index].action(pFrontend);
                }
            }
        }
        if (PDKeyDown(63)) {
            if (pFrontend->previous == NULL) {
                return 2;
            }
            gCurrent_frontend_spec->default_item = gFrontend_selected_item_index;
            FRONTEND_DestroyMenu(pFrontend);
            gCurrent_frontend_spec = pFrontend->previous;
            FRONTEND_CreateMenu(gCurrent_frontend_spec);
#ifdef REC2_HW
            Morph_Initialise(pFrontend, gCurrent_frontend_spec);
#endif
            gFrontend_selected_item_index = gCurrent_frontend_spec->default_item;
            for (i = 0; i < gCurrent_frontend_spec->count_scrollers; i++) {
                gCurrent_frontend_spec->scrollers[i].indexTopItem = gCurrent_frontend_spec->scrollers[i].indexOfItemAtTop;
            }
            UpdateScrollPositions(gCurrent_frontend_spec);
            return 0;
        }
        if (PDKeyDown(51) || PDKeyDown(52) || (mouse_button == 1 && item_under_mouse != -1)) {
            ToggleSelection(pFrontend);
            if (pFrontend->items[gFrontend_selected_item_index].field_0xc == 2) {
                return 2;
            }
            if (pFrontend->items[gFrontend_selected_item_index].field_0xc == 1) {
                gFrontend_leave_current_menu = 1;
            }
            if (pFrontend->items[gFrontend_selected_item_index].action != NULL) {
                pFrontend->items[gFrontend_selected_item_index].action(pFrontend);
            }
            if (pFrontend->items[gFrontend_selected_item_index].menuInfo != NULL) {
                gCurrent_frontend_spec->default_item = gFrontend_selected_item_index;
                for (i = 0; i < gCurrent_frontend_spec->count_scrollers; i++) {
                    gCurrent_frontend_spec->scrollers[i].indexOfItemAtTop = gCurrent_frontend_spec->scrollers[i].indexTopItem;
                }
                FRONTEND_DestroyMenu(pFrontend);
                gCurrent_frontend_spec = pFrontend->items[gFrontend_selected_item_index].menuInfo;
                FRONTEND_CreateMenu(gCurrent_frontend_spec);
                if (gCurrent_frontend_spec != pFrontend->previous) {
                    gCurrent_frontend_spec->previous = pFrontend;
                }
#ifdef REC2_HW
                Morph_Initialise(pFrontend, gCurrent_frontend_spec);
#endif
                if (gCurrent_frontend_spec == &gFrontend_QUIT) {
                    gFrontend_selected_item_index = 0;
                } else {
                    gFrontend_selected_item_index = gCurrent_frontend_spec->default_item;
                }
                for (i = 0; i < gCurrent_frontend_spec->count_scrollers; i++) {
                    gCurrent_frontend_spec->scrollers[i].indexTopItem = gCurrent_frontend_spec->scrollers[i].indexOfItemAtTop;
                }
                UpdateScrollPositions(gCurrent_frontend_spec);
            }
            return pFrontend->items[original_selected_index].field_0xc;
        }
    }
    ServiceGame();
    if (gFrontend_leave_current_menu) {
        return 1;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x0046c5c0
// FUNCTION: CARMA2_SW 0x0046c2d0
// FUNCTION: CARMA2_CHEAT 0x0046c960
void C2_HOOK_FASTCALL FRONTEND_CreateMenuButton(tFrontend_brender_item* pFrontend_brender_item, tS16 pX, tS16 pY, tS16 pWidth, tS16 pHeight, br_colour pColour, br_pixelmap* pMap, const char* pText) {
    float map_x;
    float map_y;

    C2_HOOK_BUG_ON(sizeof(tFrontend_brender_item) != 44);

    pFrontend_brender_item->actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    pFrontend_brender_item->model = BrModelAllocate("ButtonModel", 4, 2);
    pFrontend_brender_item->material = BrMaterialAllocate("ButtonMaterial");
    if (pFrontend_brender_item->model == NULL || pFrontend_brender_item->material == NULL || pFrontend_brender_item->actor == NULL) {
#ifdef REC2_FIX_BUGS
        FatalError(kFatalError_OOM_S, "");
#else
        FatalError(kFatalError_OOM_S);
#endif
    }
#ifdef REC2_HW
#define BUTTON_PIXELMAP_FORMAT BR_PMT_RGBA_4444
#define BUTTON_BACKGROUND BR_COLOUR_RGBA(0, 0, 0x80, 0)
#endif
#ifdef REC2_SW
#define BUTTON_PIXELMAP_FORMAT BR_PMT_INDEX_8
#define BUTTON_BACKGROUND 0
#endif
    if (pMap == NULL) {
        pFrontend_brender_item->field_0x10 = BrPixelmapAllocate(BUTTON_PIXELMAP_FORMAT, 8, 8, NULL, 0);
        BrPixelmapFill(pFrontend_brender_item->field_0x10, BUTTON_BACKGROUND);
        pFrontend_brender_item->field_0xc = BrPixelmapAllocate(BUTTON_PIXELMAP_FORMAT, 8, 8, NULL, 0);
        BrPixelmapCopy(pFrontend_brender_item->field_0xc, pFrontend_brender_item->field_0x10);
        pFrontend_brender_item->field_0xc->identifier = BrResStrDup(pFrontend_brender_item->field_0xc, pText);
        BrMapAdd(pFrontend_brender_item->field_0xc);
    } else {
        pFrontend_brender_item->field_0x10 = BrPixelmapAllocate(BUTTON_PIXELMAP_FORMAT, pMap->width, pMap->height, NULL, 0);
        BrPixelmapCopy(pFrontend_brender_item->field_0x10, pMap);
        pFrontend_brender_item->field_0xc = BrPixelmapAllocate(BUTTON_PIXELMAP_FORMAT, pMap->width, pMap->height, NULL, 0);
        BrPixelmapCopy(pFrontend_brender_item->field_0xc, pFrontend_brender_item->field_0x10);
        BrMapAdd(pFrontend_brender_item->field_0xc);
    }
#undef BUTTON_PIXELMAP_FORMAT
#undef BUTTON_PIXELMAP_FORMAT
#ifdef REC2_HW
    pFrontend_brender_item->prims[0].t = BRT_BLEND_B;
    pFrontend_brender_item->prims[0].v.b = 1;
    pFrontend_brender_item->prims[1].t = BRT_OPACITY_X;
    pFrontend_brender_item->prims[1].v.x = BR_FIXED_INT(0x80);
    pFrontend_brender_item->prims[2].t = BR_NULL_TOKEN;
    pFrontend_brender_item->prims[2].v.u32 = 0;
    pFrontend_brender_item->material->extra_prim = pFrontend_brender_item->prims;
#endif
    pFrontend_brender_item->actor->model = pFrontend_brender_item->model;
    pFrontend_brender_item->actor->material = pFrontend_brender_item->material;
    pFrontend_brender_item->actor->identifier = BrResStrDup(pFrontend_brender_item->actor, "Button");;
    BrMaterialAdd(pFrontend_brender_item->material);
    pFrontend_brender_item->material->colour = pColour;
    pFrontend_brender_item->material->flags = BR_MATF_ALWAYS_VISIBLE | BR_MATF_FORCE_FRONT;
    pFrontend_brender_item->material->colour_map = pFrontend_brender_item->field_0xc;
    BrMaterialUpdate(pFrontend_brender_item->material, BR_MATU_ALL);
    pFrontend_brender_item->model->flags |= BR_MODF_KEEP_ORIGINAL;

    pFrontend_brender_item->model->vertices[0].p.v[0] = pFrontend_brender_item->model->vertices[1].p.v[0] = (float)pX;
    pFrontend_brender_item->model->vertices[0].p.v[1] = pFrontend_brender_item->model->vertices[3].p.v[1] = -((float)pY);
    pFrontend_brender_item->model->vertices[2].p.v[0] = pFrontend_brender_item->model->vertices[3].p.v[0] = pFrontend_brender_item->model->vertices[1].p.v[0] + (float)pWidth;
    pFrontend_brender_item->model->vertices[1].p.v[1] = pFrontend_brender_item->model->vertices[2].p.v[1] = pFrontend_brender_item->model->vertices[3].p.v[1] - (float)pHeight;
    pFrontend_brender_item->model->vertices[0].p.v[2] = -1.1f;
    pFrontend_brender_item->model->vertices[1].p.v[2] = -1.1f;
    pFrontend_brender_item->model->vertices[2].p.v[2] = -1.1f;
    pFrontend_brender_item->model->vertices[3].p.v[2] = -1.1f;
    pFrontend_brender_item->model->faces[0].vertices[0] = 0;
    pFrontend_brender_item->model->faces[0].vertices[1] = 1;
    pFrontend_brender_item->model->faces[0].vertices[2] = 2;
    pFrontend_brender_item->model->faces[1].vertices[0] = 2;
    pFrontend_brender_item->model->faces[1].vertices[1] = 3;
    pFrontend_brender_item->model->faces[1].vertices[2] = 0;
    BrModelAdd(pFrontend_brender_item->model);
#ifdef REC2_HW
    if (pMap != NULL) {
        map_x = (float)pWidth / (float)HighResHeadupWidth(pMap->width);
        map_y = (float)pHeight / (float)HighResHeadupWidth(pMap->height);
    } else {
        map_x = (float)pWidth / (float)HighResHeadupWidth(8);
        map_y = (float)pHeight / (float)HighResHeadupWidth(8);
    }
#endif
#ifdef REC2_SW
    map_x = (float)pWidth / (float)pFrontend_brender_item->field_0xc->width;
    map_y = (float)pHeight / (float)pFrontend_brender_item->field_0xc->height;
#endif
    BrVector2Set(&pFrontend_brender_item->model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&pFrontend_brender_item->model->vertices[1].map, 0.0f, map_y);
    BrVector2Set(&pFrontend_brender_item->model->vertices[2].map, map_x, map_y);
    BrVector2Set(&pFrontend_brender_item->model->vertices[3].map, map_x, 0.0f);
    BrModelUpdate(pFrontend_brender_item->model, BR_MODU_ALL);
    BrActorAdd(gFrontend_actor, pFrontend_brender_item->actor);
    pFrontend_brender_item->actor->render_style = BR_RSTYLE_NONE;
}

// FUNCTION: CARMA2_HW 0x0046c970
// FUNCTION: CARMA2_SW 0x0046c610
// FUNCTION: CARMA2_CHEAT 0x0046cd10
int C2_HOOK_FASTCALL FRONTEND_CreateMenu(tFrontend_spec* pFrontend_spec) {
    char s[256];
    char s2[256];
    const char* name;
    tTWTVFS twt;
    int count_items;
    int i;

    name = pFrontend_spec->backdrop_name;
    sprintf(s, "START OF FRONTEND_CreateMenu for menu \'%s\'", name);
    PrintMemoryDump(0, s);
    if (pFrontend_spec->create != NULL) {
        pFrontend_spec->create(pFrontend_spec);
    }
    gFrontend_count_brender_items = 0;
    count_items = pFrontend_spec->count_items;
    if (name != NULL && strlen(name) != 0) {
        if (!gFrontend_remove_current_backdrop) {

            PathCat(s2, gApplication_path, "INTRFACE");
            PathCat(s2, s2, "BACKDROP");
            strcpy(s, name);
            s[strlen(s) - 4] = '\0';
            PathCat(s2, s2, s);
            twt = OpenPackFileAndSetTiffLoading(s2);
#ifdef REC2_SW
            strcat(s, "l.tif");
#endif
            gFrontend_backdrop = GetThisFuckingPixelmapPleaseMrTwatter(s2, name);
            ClosePackFileAndSetTiffLoading(twt);

            if (gFrontend_backdrop == NULL) {
                BrFailure("FRONTEND: Error loading background graphics.", 0);
            }
            PixelmapSwapByteOrder(gFrontend_backdrop);
#ifdef REC2_V102A
            BrMapAdd(gFrontend_backdrop);
#endif
        } else if (gFrontend_backdrop != NULL) {

#ifdef REC2_V102A
            BrMapRemove(gFrontend_backdrop);
#endif
            BrPixelmapFree(gFrontend_backdrop);

            PathCat(s2, gApplication_path, "INTRFACE");
            PathCat(s2, s2, "BACKDROP");
            strcpy(s, name);
            s[strlen(s) - 4] = '\0';
            PathCat(s2, s2, s);
            twt = OpenPackFileAndSetTiffLoading(s2);
#ifdef REC2_SW
            strcat(s, "l.tif");
#endif
            gFrontend_backdrop = GetThisFuckingPixelmapPleaseMrTwatter(s2, name);
            ClosePackFileAndSetTiffLoading(twt);

            if (gFrontend_backdrop == NULL) {
                BrFailure("FRONTEND: Error loading background graphics.", 0);
            }
            PixelmapSwapByteOrder(gFrontend_backdrop);
#ifdef REC2_V102A
            BrMapAdd(gFrontend_backdrop);
#endif
        }
    }
    StartMouseCursor();
    for (i = 0; i < count_items; i++) {
        br_pixelmap* map;

        if (pFrontend_spec->items[i].map_index != 0) {
            map = gFrontend_images[pFrontend_spec->items[i].map_index];
        } else {
            map = NULL;
        }
        if (i == gFrontend_selected_item_index) {
            FRONTEND_CreateMenuButton(
                &gFrontend_brender_items[gFrontend_count_brender_items],
                (tS16)pFrontend_spec->items[i].x,
                pFrontend_spec->items[i].y,
                pFrontend_spec->items[i].width,
                pFrontend_spec->items[i].height,
                gFrontend_some_color,
                map,
                pFrontend_spec->items[i].text);
        } else {
            FRONTEND_CreateMenuButton(
                &gFrontend_brender_items[gFrontend_count_brender_items],
                (tS16)pFrontend_spec->items[i].x,
                pFrontend_spec->items[i].y,
                pFrontend_spec->items[i].width,
                pFrontend_spec->items[i].height,
                gFrontend_some_color,
                map,
                pFrontend_spec->items[i].text);
        }
        gFrontend_count_brender_items++;
    }
    ResetInterfaceTimeout();
    FRONTEND_CreateMenuButton(&gFrontend_brender_items[99],
        0,
        0,
        0,
        0,
        gFrontend_some_color,
        NULL,
        "");
    if (gMouse_in_use) {
        gFrontend_selected_item_index = 99;
    } else {
        gFrontend_selected_item_index = 0;
    }
    sprintf(s, "END OF FRONTEND_CreateMenu for menu \'%s\'", pFrontend_spec->name);
    PrintMemoryDump(0, s);
    return 1;
}

// FUNCTION: CARMA2_HW 0x0046ccb0
// FUNCTION: CARMA2_SW 0x0046c9a0
// FUNCTION: CARMA2_CHEAT 0x0046d020
int C2_HOOK_FASTCALL FRONTEND_DestroyMenu(tFrontend_spec* pFrontend) {
    char s[256];
    tU8 i;

    sprintf(s, "START OF FRONTEND_DestroyMenu for menu '%s'", pFrontend->name);
    PrintMemoryDump(0, s);
    if (pFrontend->destroy != NULL) {
        pFrontend->destroy(pFrontend);
    }
#ifdef REC2_HW
    while (gFrontend_actor->children != NULL && strcmp("Backdrop", gFrontend_actor->children->identifier) != 0) {
        BrActorRemove(gFrontend_actor->children);
    }
#endif
#ifdef REC2_SW
    while (gFrontend_actor->children != NULL && gFrontend_actor->children->type == BR_ACTOR_MODEL) {
        BrActorRemove(gFrontend_actor->children);
    }
#endif
    for (i = 0; i < gFrontend_count_brender_items; i++) {

        BrMaterialRemove(gFrontend_brender_items[i].material);
        BrModelRemove(gFrontend_brender_items[i].model);
        gFrontend_brender_items[i].actor->render_style = BR_RSTYLE_NONE;
        BrMaterialFree(gFrontend_brender_items[i].material);
        gFrontend_brender_items[i].material = NULL;
        BrModelFree(gFrontend_brender_items[i].model);
        gFrontend_brender_items[i].model = NULL;
        BrActorFree(gFrontend_brender_items[i].actor);
        gFrontend_brender_items[i].actor = NULL;
        if (gFrontend_brender_items[i].field_0xc != NULL) {
            BrMapRemove(gFrontend_brender_items[i].field_0xc);
            BrPixelmapFree(gFrontend_brender_items[i].field_0xc);
            gFrontend_brender_items[i].field_0xc = NULL;
        }
        if (gFrontend_brender_items[i].field_0x10 != NULL) {
            BrPixelmapFree(gFrontend_brender_items[i].field_0x10);
            gFrontend_brender_items[i].field_0x10 = NULL;
        }
    }
    /* FIXME: parametrize last item */
    BrMaterialRemove(gFrontend_brender_items[99].material);
    BrModelRemove(gFrontend_brender_items[99].model);
    gFrontend_brender_items[99].actor->render_style = BR_RSTYLE_NONE;
    BrMaterialFree(gFrontend_brender_items[99].material);
    gFrontend_brender_items[99].material = NULL;
    BrModelFree(gFrontend_brender_items[99].model);
    gFrontend_brender_items[99].model = NULL;
    BrActorFree(gFrontend_brender_items[99].actor);
    gFrontend_brender_items[99].actor = NULL;
    EndMouseCursor();
    sprintf(s, "END OF FRONTEND_DestroyMenu for menu '%s'", pFrontend->name);
    PrintMemoryDump(0, s);
    return 1;
}

// FUNCTION: CARMA2_HW 0x0046cec0
// FUNCTION: CARMA2_SW 0x0046cb80
// FUNCTION: CARMA2_CHEAT 0x0046d230
void C2_HOOK_FASTCALL FRONTEND_PingPongFlash(void) {
    int time;

    time = (int)PDGetTotalTime() % 750;
    if (time < 375) {
        gFrontend_throb_factor = (double)time / (750.0 / 2.0);
    } else {
        gFrontend_throb_factor = (double)(750 - time) / (750.0 / 2.0);
    }
}

inline void C2_HOOK_FASTCALL Generic_MungeActiveItems(tFrontend_spec* pFrontend) {
    int i;
    int offset;
    tConnected_items* connected_items;

    gCount_connected_items_indices = 0;
    if (gFrontend_selected_item_index != -1) {
        offset = 0;
        for (connected_items = gConnected_items; connected_items != NULL; connected_items = connected_items->next) {
            for (i = 0; i < connected_items->count_ranges; i++) {
                if (gFrontend_selected_item_index >= connected_items->range_starts[i]
                        && gFrontend_selected_item_index < connected_items->range_starts[i] + connected_items->range_length) {
                    offset = gFrontend_selected_item_index - connected_items->range_starts[i] + 1;
                    break;
                }
            }
            if (offset != 0) {
                break;
            }
        }
        if (offset != 0) {
            offset--;
            for (i = 0; i < connected_items->count_ranges; i++) {
                gConnected_items_indices[gCount_connected_items_indices] = offset + connected_items->range_starts[i];
                pFrontend->items[offset + connected_items->range_starts[i]].flags |= 0x1;
                gCount_connected_items_indices++;
            }
        } else {
            gCount_connected_items_indices = 1;
            gConnected_items_indices[0] = gFrontend_selected_item_index;
            pFrontend->items[gFrontend_selected_item_index].flags |= 0x1;
        }
    }
}

inline void C2_HOOK_FASTCALL Generic_UnMungeActiveItems(tFrontend_spec* pFrontend) {
    int i;

    for (i = 0; i < gCount_connected_items_indices; i++) {
        pFrontend->items[gConnected_items_indices[i]].flags &= ~0x1;
    }
    gCount_connected_items_indices = 0;
}

// FUNCTION: CARMA2_HW 0x0046e020
// FUNCTION: CARMA2_SW 0x0046d6c0
// FUNCTION: CARMA2_CHEAT 0x0046e390
void C2_HOOK_FASTCALL FRONTEND_DrawMenu(tFrontend_spec* pFrontend) {
    int i;
    br_fixed_ls blend_x;
    tFrontend_brender_item* brender_item;
    tFrontend_item_spec* item;
    const char* text;

    if (gFrontend_leave_current_menu || pFrontend->count_items <= 0) {
        return;
    }
    Generic_MungeActiveItems(pFrontend);
    for (i = 0; i < gFrontend_count_brender_items; i++) {
        brender_item = &gFrontend_brender_items[i];
        item = &pFrontend->items[i];
        if (item->visible) {
            brender_item->actor->render_style = BR_RSTYLE_FACES;
            if (item->stringId > 0x400) {
                text = item->text;
            } else {
                text = IString_Get(item->stringId);
            }
            if (item->flags & 0x1) {
                if (text != NULL) {
                    TransparentPolyFontTextInABox(item->unlitFont, text,
                        item->x, item->y, item->x + item->width, item->y + item->height, eJust_left, 1, 0.6);
                }
                if (item->radioButton_selected) {
                    TransparentPolyFontTextInABox(item->highFont, text,
                        item->x, item->y, item->x + item->width, item->y + item->height, eJust_left, 1, 0.3 - gFrontend_throb_factor * -0.7);
                } else {
                    TransparentPolyFontTextInABox(item->highFont, text,
                        item->x, item->y, item->x + item->width, item->y + item->height, eJust_left, 1, gFrontend_throb_factor * 0.6);
                }
            } else if (item->enabled < 0) {
                if (item->map_index && brender_item->prims[1].v.x != BR_FIXED_INT(0x40)) {
                    brender_item->prims[1].v.x = BR_FIXED_INT(0x40);
                    BrMaterialUpdate(brender_item->material, BR_MATU_EXTRA_PRIM);
                }
                if (text != NULL) {
                    TransparentPolyFontTextInABox(item->unlitFont, text,
                        item->x, item->y, item->x + item->width, item->y + item->height, eJust_left, 1, 0.4);
                }
            } else {
                if (item->radioButton_selected) {
                    if (text != NULL) {
                        SolidPolyFontTextInABox(item->highFont, text,
                            item->x, item->y, item->x + item->width, item->y + item->height, eJust_centre, 1);
                    }
                } else {
                    if (text != NULL) {
                        SolidPolyFontTextInABox(item->unlitFont, text,
                            item->x, item->y, item->x + item->width, item->y + item->height, eJust_left, 1);
                    }
                }
                brender_item->prims[1].v.x = BR_FIXED_INT(0x80);
                BrMaterialUpdate(brender_item->material, BR_MATU_EXTRA_PRIM);
            }
        } else {
            brender_item->actor->render_style = BR_RSTYLE_NONE;
        }
    }
    blend_x = BR_FIXED_INT((int)((0.3 - gFrontend_throb_factor * -0.7) * 255.0));
    gFrontend_brender_items[gFrontend_selected_item_index].prims[1].v.x = blend_x;
    BrMaterialUpdate(gFrontend_brender_items[gFrontend_selected_item_index].material, BR_MATU_ALL);
    if (pFrontend->items[gFrontend_selected_item_index].glowDisabled != 0) {
        for (i = 0; i < gFrontend_count_brender_items; i++) {
            if (pFrontend->items[i].glowDisabled == pFrontend->items[gFrontend_selected_item_index].glowDisabled
                    && gFrontend_brender_items[i].prims[1].v.x != blend_x) {
                gFrontend_brender_items[i].prims[1].v.x = blend_x;
                BrMaterialUpdate(gFrontend_brender_items[i].material, BR_MATU_EXTRA_PRIM);
            }
        }
    }
    FRONTEND_PingPongFlash();
    PossibleService();
    Generic_UnMungeActiveItems(pFrontend);
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x0046cf10
// FUNCTION: CARMA2_SW 0x0046cbd0
// FUNCTION: CARMA2_CHEAT 0x0046d280
void C2_HOOK_FASTCALL FRONTEND_Setup2D(void) {
    br_camera* camera;

    gFrontend_actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    gFrontend_camera = BrActorAllocate(BR_ACTOR_CAMERA, NULL);
    camera = gFrontend_camera->type_data;
    camera->type = BR_CAMERA_PARALLEL;
    camera->field_of_view = BR_ANGLE_DEG(45);
    camera->hither_z = 1.0f;
    camera->yon_z = 3.0f;
    camera->width = 640.0f;
    camera->height = 480.0f;
    BrActorAdd(gFrontend_actor, gFrontend_camera);
#ifdef REC2_HW
    gFrontend_backdrop0_material_prims[0].t = BRT_BLEND_B;
    gFrontend_backdrop0_material_prims[0].v.b = 1;
    gFrontend_backdrop0_material_prims[1].t = BRT_OPACITY_X;
    gFrontend_backdrop0_material_prims[1].v.x = BR_FIXED_INT(176);
    gFrontend_backdrop0_material_prims[2].t = BR_NULL_TOKEN;
    gFrontend_backdrop0_material_prims[2].v.u32 = 0;
    gFrontend_backdrop1_material_prims[0].t = BRT_BLEND_B;
    gFrontend_backdrop1_material_prims[0].v.b = 1;
    gFrontend_backdrop1_material_prims[1].t = BRT_OPACITY_X;
    gFrontend_backdrop1_material_prims[1].v.x = BR_FIXED_INT(176);
    gFrontend_backdrop1_material_prims[2].t = BR_NULL_TOKEN;
    gFrontend_backdrop1_material_prims[2].v.u32 = 0;
    gFrontend_backdrop2_material_prims[0].t = BRT_BLEND_B;
    gFrontend_backdrop2_material_prims[0].v.b = 1;
    gFrontend_backdrop2_material_prims[1].t = BRT_OPACITY_X;
    gFrontend_backdrop2_material_prims[1].v.x = BR_FIXED_INT(176);
    gFrontend_backdrop2_material_prims[2].t = BR_NULL_TOKEN;
    gFrontend_backdrop2_material_prims[2].v.u32 = 0;
    gFrontend_backdrop_materials[0] = BrMaterialAllocate("Backdrop_material1");
    gFrontend_backdrop_materials[1] = BrMaterialAllocate("Backdrop_material2");
    gFrontend_backdrop_materials[2] = BrMaterialAllocate("Backdrop_material3");
    gFrontend_backdrop_actors[0] = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    gFrontend_backdrop_actors[1] = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    gFrontend_backdrop_actors[2] = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    gFrontend_backdrop_materials[0]->colour = 0;
    gFrontend_backdrop_materials[1]->colour = 0;
    gFrontend_backdrop_materials[2]->colour = 0;
    gFrontend_backdrop_materials[0]->index_base = 0;
    gFrontend_backdrop_materials[1]->index_base = 0;
    gFrontend_backdrop_materials[2]->index_base = 0;
    gFrontend_backdrop_materials[0]->index_range = 1;
    gFrontend_backdrop_materials[1]->index_range = 1;
    gFrontend_backdrop_materials[2]->index_range = 1;
    gFrontend_backdrop_materials[0]->extra_prim = gFrontend_backdrop0_material_prims;
    gFrontend_backdrop_materials[1]->extra_prim = gFrontend_backdrop1_material_prims;
    gFrontend_backdrop_materials[2]->extra_prim = gFrontend_backdrop2_material_prims;
    BrMaterialAdd(gFrontend_backdrop_materials[0]);
    BrMaterialAdd(gFrontend_backdrop_materials[1]);
    BrMaterialAdd(gFrontend_backdrop_materials[2]);
    gFrontend_backdrop_actors[0]->material = gFrontend_backdrop_materials[0];
    gFrontend_backdrop_actors[0]->identifier = BrResStrDup(gFrontend_backdrop_actors[0], "Backdrop");
    gFrontend_backdrop_actors[1]->material = gFrontend_backdrop_materials[1];
    gFrontend_backdrop_actors[1]->identifier = BrResStrDup(gFrontend_backdrop_actors[1], "Backdrop");
    gFrontend_backdrop_actors[2]->material = gFrontend_backdrop_materials[2];
    gFrontend_backdrop_actors[2]->identifier = BrResStrDup(gFrontend_backdrop_actors[2], "Backdrop");
    BrActorAdd(gFrontend_actor, gFrontend_backdrop_actors[0]);
    BrActorAdd(gFrontend_actor, gFrontend_backdrop_actors[1]);
    BrActorAdd(gFrontend_actor, gFrontend_backdrop_actors[2]);
#endif
}

// FUNCTION: CARMA2_HW 0x0046d1c0
// FUNCTION: CARMA2_SW 0x0046cc40
// FUNCTION: CARMA2_CHEAT 0x0046d530
void C2_HOOK_FASTCALL FRONTEND_Setup(tFrontendMenuType pType) {

    PrintMemoryDump(0, "START OF FRONTEND_Setup");
    LoadInterfaceStuff(gProgram_state.racing);
    if (gFrontend_stuff_not_loaded) {
        IString_Load();
        InitPolyFonts();
        LoadMenuImages();
        PrintMemoryDump(0, "AFTER LoadMenuImages");
        FRONTEND_Setup2D();
        LoadMenuModels();
        PrintMemoryDump(0, "AFTER LoadMenuModels");
        gFrontend_stuff_not_loaded = 0;
    }
    switch (pType) {
    case kFrontend_menu_main:
        FRONTEND_CreateMenu(&gFrontend_MAIN);
        gCurrent_frontend_spec = &gFrontend_MAIN;
        break;
    case kFrontend_menu_options:
        FRONTEND_CreateMenu(&gFrontend_OPTIONS);
        gCurrent_frontend_spec = &gFrontend_OPTIONS;
        break;
    case kFrontend_menu_wrecks:
        FRONTEND_CreateMenu(&gFrontend_WRECKS);
        gCurrent_frontend_spec = &gFrontend_WRECKS;
        break;
    case kFrontend_menu_netsync:
        FRONTEND_CreateMenu(&gFrontend_NETSYNC);
        gCurrent_frontend_spec = &gFrontend_NETSYNC;
        break;
    case kFrontend_menu_networksummary:
        FRONTEND_CreateMenu(&gFrontend_NETWORK_SUMMARY);
        gCurrent_frontend_spec = &gFrontend_NETWORK_SUMMARY;
        break;
    case kFrontend_menu_credits:
        FRONTEND_CreateMenu(&gFrontend_CREDITS);
        gCurrent_frontend_spec = &gFrontend_CREDITS;
        break;
    case kFrontend_menu_newgame:
        FRONTEND_CreateMenu(&gFrontend_NEWGAME);
        gCurrent_frontend_spec = &gFrontend_NEWGAME;
        break;
    }
    PrintMemoryDump(0, "AFTER FRONTEND_CreateMenu");

    gCurrent_frontend_spec->previous = NULL;

#ifdef REC2_HW
    gFrontend_A_model_from = gFrontend_A_models[0].model;
    gFrontend_A_model_to = gFrontend_A_models[gCurrent_frontend_spec->model_A_index].model;
    gFrontend_backdrop0_opacity_mode = gCurrent_frontend_spec->model_A_index != 0 ? 1 : -2;
    gFrontend_B_model_from = gFrontend_B_models[0].model;
    gFrontend_B_model_to = gFrontend_B_models[gCurrent_frontend_spec->model_B_index].model;
    gFrontend_backdrop1_opacity_mode = gCurrent_frontend_spec->model_B_index != 0 ? 1 : -2;
    gFrontend_C_model_from = gFrontend_C_models[0].model;
    gFrontend_C_model_to = gFrontend_C_models[gCurrent_frontend_spec->model_C_index].model;
    gFrontend_backdrop2_opacity_mode = gCurrent_frontend_spec->model_C_index != 0 ? 1 : -2;
    gFrontend_interpolate_steps_left = 16;
#endif

    PrintMemoryDump(0, "END OF FRONTEND_Setup");
}

inline int C2_HOOK_FASTCALL FRONTEND_Redraw(void) {
    int i;

    gBack_screen->origin_x = 0;
    gBack_screen->origin_y = 0;
    if (gFrontend_backdrop != NULL) {
        DrPixelmapRectangleCopyPossibleLock(gBack_screen, 0, 0, gFrontend_backdrop, 0, 0, gFrontend_backdrop->width, gFrontend_backdrop->height);
    }
    BrPixelmapFill(gDepth_buffer, -1);
    for (i = 0; i < gFrontend_count_brender_items; i++) {
        if (gCurrent_frontend_spec->items[i].visible) {
            gFrontend_brender_items[i].actor->render_style = BR_RSTYLE_FACES;
        } else {
            gFrontend_brender_items[i].actor->render_style = BR_RSTYLE_NONE;
        }
    }
#ifdef REC2_CHEAT
    if (!PDKeyDown(36))
#endif
    {
        BrZsbSceneRender(gFrontend_actor, gFrontend_camera, gBack_screen, gDepth_buffer);
        FRONTEND_DrawMenu(gCurrent_frontend_spec);
    }
    MaybeDoMouseCursor();
    PDScreenBufferSwap(0);
    return 0;
}

// FUNCTION: CARMA2_HW 0x0046d8b0
// FUNCTION: CARMA2_SW 0x0046cfb0
// FUNCTION: CARMA2_CHEAT 0x0046dc20
void C2_HOOK_FASTCALL MaybeDoMouseCursor(void) {

    if (!gFrontend_suppress_mouse) {
#ifdef REC2_HW
        PossibleLock(1);
#endif
        DoMouseCursor();
#ifdef REC2_HW
        PossibleUnlock(1);
#endif
    }
}

void C2_HOOK_FASTCALL ResetInterfaceTimeout(void) {

    gFrontend_time_last_input = PDGetTotalTime();
}

// FUNCTION: CARMA2_HW 0x0046d8e0
// FUNCTION: CARMA2_SW 0x0046cfc0
// FUNCTION: CARMA2_CHEAT 0x0046dc50
int C2_HOOK_FASTCALL FRONTEND_Main(tFrontendMenuType pFrontend_type) {
    // GLOBAL: CARMA2_HW 0x0076370c
    // GLOBAL: CARMA2_SW 0x00759c6c
    // GLOBAL: CARMA2_CHEAT 0x0076adac
    static int back_screen_base_x;
    // GLOBAL: CARMA2_HW 0x00763710
    // GLOBAL: CARMA2_SW 0x00759c70
    // GLOBAL: CARMA2_CHEAT 0x0076adb0
    static int back_screen_base_y;
    // GLOBAL: CARMA2_HW 0x00763704
    // GLOBAL: CARMA2_SW 0x00759c64
    // GLOBAL: CARMA2_CHEAT 0x0076ada4
    static int back_screen_origin_x;
    // GLOBAL: CARMA2_HW 0x00763708
    // GLOBAL: CARMA2_SW 0x00759c68
    // GLOBAL: CARMA2_CHEAT 0x0076ada8
    static int back_screen_origin_y;
    int step;

    if (gSound_enabled) {
        DRS3StopAllOutletSoundsExceptCDA();
    }
    SwitchToHiresMode();
    WaitForNoKeys();
    gFrontend_remove_current_backdrop = 0;
#ifdef REC2_HW
    TurnTintedPolyOff(gHud_tinted1);
    TurnTintedPolyOff(gHud_tinted2);
    TurnTintedPolyOff(gHud_tinted3);
#endif
    FRONTEND_Setup(pFrontend_type);
    gFrontend_remove_current_backdrop = 1;
    gFrontend_leave_current_menu = 0;
    ResetInterfaceTimeout();
    Generic_LinkInEffect();
    gCurrent_frontend_spec->unknownLastInt = 0;
    for (;;) {
        gBack_screen->origin_x = 0;
        gBack_screen->origin_y = 0;
        if (gFrontend_backdrop != NULL) {
            DrPixelmapRectangleCopyPossibleLock(gBack_screen, 0, 0, gFrontend_backdrop, 0, 0, gFrontend_backdrop->width, gFrontend_backdrop->height);
        }
        if (gCurrent_frontend_spec != &gFrontend_LOAD_GAME
                && gCurrent_frontend_spec != &gFrontend_NETSYNC
                && gCurrent_frontend_spec != &gFrontend_NETWORK_SUMMARY
                && gFrontend_interpolate_steps_left == 0) {
            gCurrent_frontend_spec->unknownLastInt = FRONTEND_GenericMenuHandler(gCurrent_frontend_spec);
        }
        BrPixelmapFill(gDepth_buffer, 0xffffffff);
        gBack_screen->origin_x = 0;
        gBack_screen->origin_y = 0;
        if (gFrontend_interpolate_steps_left > 0) {
            step = 16 - gFrontend_interpolate_steps_left + 1;

            MorphBlob(gFrontend_A_model_from, gFrontend_A_model_to, gFrontend_backdrop_actors[0]->model, step, 16);
            if (gFrontend_backdrop0_opacity_mode == -1) {
                gFrontend_backdrop0_material_prims[1].v.x = BR_FIXED_INT(176 * (16 - step) / 16);
            } else if (gFrontend_backdrop0_opacity_mode == 1) {
                gFrontend_backdrop0_material_prims[1].v.x = BR_FIXED_INT(176 * step / 16);
            } else if (gFrontend_backdrop0_opacity_mode == -2) {
                gFrontend_backdrop0_material_prims[1].v.x = BR_FIXED_INT(0);
            }
            BrMaterialUpdate(gFrontend_backdrop_materials[0], BR_MATU_ALL);

            MorphBlob(gFrontend_B_model_from, gFrontend_B_model_to, gFrontend_backdrop_actors[1]->model, step, 16);
            if (gFrontend_backdrop1_opacity_mode == -1) {
                gFrontend_backdrop1_material_prims[1].v.x = BR_FIXED_INT(176 * (16 - step) / 16);
            } else if (gFrontend_backdrop1_opacity_mode == 1) {
                gFrontend_backdrop1_material_prims[1].v.x = BR_FIXED_INT(176 * step / 16);
            } else if (gFrontend_backdrop1_opacity_mode == -2) {
                gFrontend_backdrop1_material_prims[1].v.x = BR_FIXED_INT(0);
            }
            BrMaterialUpdate(gFrontend_backdrop_materials[1], BR_MATU_ALL);

            MorphBlob(gFrontend_C_model_from, gFrontend_C_model_to, gFrontend_backdrop_actors[2]->model, step, 16);
            if (gFrontend_backdrop2_opacity_mode == -1) {
                gFrontend_backdrop2_material_prims[1].v.x = BR_FIXED_INT(176 * (16 - step) / 16);
            } else if (gFrontend_backdrop2_opacity_mode == 1) {
                gFrontend_backdrop2_material_prims[1].v.x = BR_FIXED_INT(176 * step / 16);
            } else if (gFrontend_backdrop2_opacity_mode == -2) {
                gFrontend_backdrop2_material_prims[1].v.x = BR_FIXED_INT(0);
            }
            BrMaterialUpdate(gFrontend_backdrop_materials[2], BR_MATU_ALL);
        }
        BrZsbSceneRender(gFrontend_actor, gFrontend_camera, gBack_screen, gDepth_buffer);
        if (gCurrent_frontend_spec == &gFrontend_LOAD_GAME
                || gCurrent_frontend_spec == &gFrontend_NETSYNC
                || gCurrent_frontend_spec == &gFrontend_NETWORK_SUMMARY) {
            if (gFrontend_interpolate_steps_left == 0) {
                gCurrent_frontend_spec->unknownLastInt = FRONTEND_GenericMenuHandler(gCurrent_frontend_spec);
            }
        }
        if (gFrontend_interpolate_steps_left == 0) {
            if (gCurrent_frontend_spec == &gFrontend_WRECKS && gFrontend_wrecks_actor != NULL) {
                back_screen_base_x = gBack_screen->base_x;
                back_screen_base_y = gBack_screen->base_y;
                back_screen_origin_x = gBack_screen->origin_x;
                back_screen_origin_y = gBack_screen->origin_y;
                gBack_screen->base_x = 0;
                gBack_screen->base_y = 0;
                gBack_screen->origin_x = 320;
                gBack_screen->origin_y = 120;
                BrZsbSceneRender(gFrontend_wrecks_actor, gFrontend_wrecks_camera, gFrontend_wrecks_pixelmap, gDepth_buffer);
                gBack_screen->base_x = back_screen_base_x;
                gBack_screen->base_y = back_screen_base_y;
                gBack_screen->origin_x = back_screen_origin_x;
                gBack_screen->origin_y = back_screen_origin_y;
            }
            if (gCurrent_frontend_spec == &gFrontend_MAIN && gFrontend_menu_camera != NULL) {
                BuildAPO(gCurrent_APO_levels[0], gCurrent_APO_potential_levels[0], 0, 0);
                BuildAPO(gCurrent_APO_levels[1], gCurrent_APO_potential_levels[1], 0, 1);
                BuildAPO(gCurrent_APO_levels[2], gCurrent_APO_potential_levels[2], 0, 2);
                PrepareAPO(0);
                PrintAPO(95, 348, 0, 0);
                PrintAPO(146, 348, 0, 1);
                PrintAPO(195, 348, 0, 2);
            }
            if (gCurrent_frontend_spec == &gFrontend_CREDITS) {
                ScrollCredits();
            }
            FRONTEND_DrawMenu(gCurrent_frontend_spec);
            if (gCurrent_frontend_spec->unknownLastInt == 0) {
                MaybeDoMouseCursor();
            }
        } else {
            gFrontend_interpolate_steps_left--;
        }
        PDScreenBufferSwap(0);
        if (gCurrent_frontend_spec->unknownLastInt == 1 && gCurrent_frontend_spec != &gFrontend_START_GAME) {
            FRONTEND_DestroyMenu(gCurrent_frontend_spec);
            strcpy(gFrontend_START_GAME.backdrop_name, gCurrent_frontend_spec->backdrop_name);
#ifdef REC2_HW
            Morph_Initialise(gCurrent_frontend_spec, &gFrontend_START_GAME);
#endif
            gCurrent_frontend_spec = &gFrontend_START_GAME;
            FRONTEND_CreateMenu(&gFrontend_START_GAME);
        }
        if (gCurrent_frontend_spec->unknownLastInt == 3) {
            FRONTEND_DestroyMenu(gCurrent_frontend_spec);
            FRONTEND_Setup(gFrontend_next_menu);
            gCurrent_frontend_spec->unknownLastInt = 0;
        }
        if (gCurrent_frontend_spec->unknownLastInt != 0) {
            break;
        }
    }
    FRONTEND_DestroyMenu(gCurrent_frontend_spec);
    if (gFrontend_backdrop != NULL) {
        BrMapRemove(gFrontend_backdrop);
        BrPixelmapFree(gFrontend_backdrop);
    }
    DisposeInterfaceFonts();
    if (gCurrent_frontend_spec->unknownLastInt != 2) {
        return 1;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x0046e470
// FUNCTION: CARMA2_SW 0x0046db10
// FUNCTION: CARMA2_CHEAT 0x0046e800
int C2_HOOK_FASTCALL ProcessInputString(void) {
    int len;
    int key;
    int ch;

    if (gFrontend_current_input == NULL) {
        return 0;
    }

    len = strlen(gFrontend_current_input);
    if (len > gFrontend_maximum_input_length) {
        gFrontend_current_input[len - 1] = '\0';
        return -1;
    }
    PollKeys();
    key = PDAnyKeyDown();
    if (key == 50) {
        if (len > 0) {
            gFrontend_current_input[len - 1] = '\0';
        }
        return 1;
    }
    if (key == 63) {
        strcpy(gFrontend_current_input, gFrontend_original_player_name);
        return -2;
    }
    if (key == 51) {
        if (len == 0) {
            strcpy(gFrontend_current_input, gFrontend_original_player_name);
        }
        return -1;
    }
    ch = PDGetKeyboardCharacter();
    if (ch != 0) {
        dr_dprintf("FRONTEND: Got char %d", ch);
        ch = (tU8)PDConvertToASCIILessThan128(ch);
        dr_dprintf("FRONTEND: Char converted to %d", ch);
        if (ch > 0x1f && ch != 0x7f) {
            gFrontend_current_input[len + 0] = ch;
            gFrontend_current_input[len + 1] = '\0';
            dr_dprintf("FRONTEND: Adding char %d to string. String now '%s'", ch, gFrontend_current_input);
            return 1;
        }
        dr_dprintf("FRONTEND: Invalid Char", ch);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0046e5c0
// FUNCTION: CARMA2_CHEAT 0x0046e950
int C2_HOOK_FASTCALL StopGettingInputString(void) {

    gFrontend_current_input = NULL;
    return 0;
}

// FUNCTION: CARMA2_HW 0x0046e5d0
// FUNCTION: CARMA2_CHEAT 0x0046e960
int C2_HOOK_FASTCALL StartGettingInputString(char* pBuffer, int pBuffer_size) {

    PDClearKeyboardBuffer();
    gINT_0059b0d8 = -1;
    gFrontend_maximum_input_length = pBuffer_size;
    gFrontend_current_input = pBuffer;
    DodgyPause(200);
    return 1;
}

// FUNCTION: CARMA2_HW 0x0046e620
// FUNCTION: CARMA2_SW 0x0046dcc0
// FUNCTION: CARMA2_CHEAT 0x0046e9b0
void C2_HOOK_FASTCALL DisposeWrecksGallery(void) {
    int i;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tWreck_gallery_car_info, actor, 0x10);
    C2_HOOK_BUG_ON(sizeof(tWreck_gallery_car_info) != 0xa4);

    for (i = 0; i < gFrontend_wrecks_car_count; i++) {
        BrActorRemove(gWreck_gallery_car_infos[i].actor);
    }
    if (gFrontend_wrecks_camera != NULL) {
        if (gFrontend_wrecks_camera->parent != NULL) {
            BrActorRemove(gFrontend_wrecks_camera);
        }
        BrActorFree(gFrontend_wrecks_camera);
    }
    if (gFrontend_wrecks_actor != NULL) {
        if (gFrontend_wrecks_actor->parent != NULL) {
            BrActorRemove(gFrontend_wrecks_actor);
        }
        BrActorFree(gFrontend_wrecks_actor);
    }
    gFrontend_wrecks_actor = NULL;
    gFrontend_wrecks_camera = NULL;
}

// FUNCTION: CARMA2_HW 0x0046e6c0
// FUNCTION: CARMA2_SW 0x0046dd60
// FUNCTION: CARMA2_CHEAT 0x0046ea50
int C2_HOOK_FASTCALL ScrollToNextCar(tFrontend_spec* pFrontend) {

    if (gFrontend_wreck_bought_car_dz == 0.f
            && gFrontend_wrecks_pending_hscroll == 0
            && (gFrontend_wrecks_rotate_prev_x == -1 || gFrontend_wrecks_rotate_prev_y == -1)) {
        gFrontend_wrecks_pending_hscroll = -30;
        DRS3StartSound(gEffects_outlet, eSoundId_LeftButton);
        gFrontend_opponent_profile_pic_needs_update = 1;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0046e720
// FUNCTION: CARMA2_SW 0x0046ddc0
// FUNCTION: CARMA2_CHEAT 0x0046eab0
int C2_HOOK_FASTCALL ScrollToPrevCar(tFrontend_spec* pFrontend) {

    if (gFrontend_wreck_bought_car_dz == 0.f
            && gFrontend_wrecks_pending_hscroll == 0
            && (gFrontend_wrecks_rotate_prev_x == -1 || gFrontend_wrecks_rotate_prev_y == -1)) {
        gFrontend_wrecks_pending_hscroll = 30;
        DRS3StartSound(gEffects_outlet, eSoundId_LeftButton);
        gFrontend_opponent_profile_pic_needs_update = 1;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0046e780
// FUNCTION: CARMA2_SW 0x0046de20
// FUNCTION: CARMA2_CHEAT 0x0046eb10
int C2_HOOK_FASTCALL BuyCurrentCar(tFrontend_spec* pFrontend) {
    tCar_spec* car;
    tOpponent_spec* opponent;

    C2_HOOK_BUG_ON(sizeof(tWreck_gallery_sell_info) != 0x8);

    if (gFrontend_wreck_bought_car_dz != 0.f) {
        return 0;
    }
    if (gWreck_gallery_sell_infos[gFrontend_wrecks_current].sold) {
        return 0;
    }
    car = GetCarSpec(eVehicle_opponent, gFrontend_wrecks_current);
    opponent = GetOpponentSpecFromCarSpec(car);
    gProgram_state.cars_available[gProgram_state.number_of_cars] = car->index;
    gProgram_state.number_of_cars += 1;
    gProgram_state.current_car_index = car->index;
    gProgram_state.credits -= gOpponents[opponent->index].price;
    gFrontend_wreck_bought_car_dz = 0.001f;
    DRS3StartSound(gEffects_outlet, eSoundId_Done);
    return 0;
}

// FUNCTION: CARMA2_HW 0x0046e830
// FUNCTION: CARMA2_SW 0x0046ded0
// FUNCTION: CARMA2_CHEAT 0x0046ebc0
int C2_HOOK_FASTCALL WrecksInFunc(tFrontend_spec* pFrontend) {
    int car_count;
    int i;

    C2_HOOK_BUG_ON(sizeof(gWreck_gallery_sell_infos) != 0x100);
    C2_HOOK_BUG_ON(sizeof(tWreck_gallery_car_info) != 0xa4);

    gCurrent_frontend_spec = pFrontend;
    DRS3StartSound(gEffects_outlet, eSoundId_Swingin);
    if (!pFrontend->loaded) {
        LoadMenuSettings(pFrontend);
    }
    gFrontend_wrecks_actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    gFrontend_wrecks_camera = BrActorAllocate(BR_ACTOR_CAMERA, NULL);
    gFrontend_wrecks_light = BrActorAllocate(BR_ACTOR_LIGHT, NULL);

    ((br_camera*)gFrontend_wrecks_camera->type_data)->aspect = 1.6346154f;
    ((br_camera*)gFrontend_wrecks_camera->type_data)->field_of_view = BR_ANGLE_DEG(55);
    ((br_camera*)gFrontend_wrecks_camera->type_data)->hither_z = 1.f;
    ((br_camera*)gFrontend_wrecks_camera->type_data)->yon_z = 100.f;
    ((br_camera*)gFrontend_wrecks_camera->type_data)->type = BR_CAMERA_PERSPECTIVE_FOV;
    ((br_camera*)gFrontend_wrecks_camera->type_data)->width = 640.f;
    ((br_camera*)gFrontend_wrecks_camera->type_data)->height = 480.f;
    BrActorAdd(gFrontend_wrecks_actor, gFrontend_wrecks_camera);

    gFrontend_wrecks_pixelmap = BrPixelmapAllocateSub(gBack_screen, 65, 55, 510, 312);
    gFrontend_wrecks_pixelmap->origin_x = 255;
    gFrontend_wrecks_pixelmap->origin_y = 120;

    BrMatrix34RotateY(&gFrontend_wrecks_camera->t.t.mat, BR_ANGLE_DEG(180));
    BrMatrix34PostTranslate(&gFrontend_wrecks_camera->t.t.mat, 0.f, 0.f, -3.f);

    car_count = GetCarCount(eVehicle_opponent);
    gFrontend_wrecks_car_count = 0;
    for (i = 0; i < car_count; i++) {
        tCar_spec* car;
        br_actor* actor;

        car = GetCarSpec(eVehicle_opponent, i);
        actor = car->car_master_actor;
        actor->render_style = BR_RSTYLE_FACES;
        if (actor->parent != NULL) {
            BrActorRemove(actor);
        }
        BrActorAdd(gFrontend_wrecks_actor, actor);
        gWreck_gallery_car_infos[gFrontend_wrecks_car_count].original_matrix = actor->t.t.mat;
        BrMatrix34Identity(&actor->t.t.mat);
        BrMatrix34Identity(&gWreck_gallery_car_infos[gFrontend_wrecks_car_count].field_0x14);
        BrMatrix34Identity(&gWreck_gallery_car_infos[gFrontend_wrecks_car_count].field_0x74);
        gWreck_gallery_car_infos[gFrontend_wrecks_car_count].actor = actor;
        gFrontend_wrecks_car_count++;
    }
    memset(gWreck_gallery_sell_infos, 0, sizeof(gWreck_gallery_sell_infos));
    gFrontend_wreck_bought_car_dz = 0;

    gFrontend_selected_item_index = 0;
    gFrontend_wrecks_current = 0;
    gFrontend_wrecks_hscroll = 0;
    gFrontend_wrecks_pending_hscroll = 0;
    gFrontend_wrecks_previous_update = PDGetTotalTime();
    gFrontend_wrecks_rotate_prev_x = -1;
    gFrontend_wrecks_rotate_prev_y = -1;
    FuckWithWidths(pFrontend);
    gFrontend_opponent_profile_pic_needs_update = 1;
#ifdef REC2_SW
    pFrontend->items[1].visible = 0;
    pFrontend->items[11].visible = 0;
    pFrontend->items[1].enabled = kFrontendItemEnabled_default;
    pFrontend->items[11].enabled = kFrontendItemEnabled_default;
#endif
    return 1;
}

// FUNCTION: CARMA2_HW 0x0046eab0
// FUNCTION: CARMA2_SW 0x0046e170
// FUNCTION: CARMA2_CHEAT 0x0046ee40
int C2_HOOK_FASTCALL KeepInRange(int pIndex, int pRange) {

    C2_HOOK_ASSERT(pRange > 0);

    while (pIndex < 0) {
        pIndex += pRange;
    }
    while (pIndex >= pRange) {
        pIndex -= pRange;
    }
    return pIndex;
}

// FUNCTION: CARMA2_HW 0x0046ead0
// FUNCTION: CARMA2_SW 0x0046e190
// FUNCTION: CARMA2_CHEAT 0x0046ee60
int C2_HOOK_FASTCALL WrecksOutFunc(tFrontend_spec* pFrontend) {

    DisposeWrecksGallery();
    DRS3StartSound(gEffects_outlet, eSoundId_Swingout);
    return 1;
}

// WrecksUpdateFunc

// GotItAlready

// GetCarSelectedByMouse

// FUNCTION: CARMA2_HW 0x0046f4f0
// FUNCTION: CARMA2_SW 0x0046eba0
// FUNCTION: CARMA2_CHEAT 0x0046f880
int C2_HOOK_CDECL WreckPick(br_actor* pActor, br_model* pModel, br_material* pMaterial, br_vector3* pRay_pos, br_vector3* pRay_dir, br_scalar pT_near, br_scalar pT_far, void* pArg) {
    int i;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tWreck_gallery_car_info, actor, 0x10);
    C2_HOOK_BUG_ON(sizeof(tWreck_gallery_car_info) != 0xa4);

    for (i = 0; i < gFrontend_wrecks_car_count; i++) {
        gHierarchy_has_actor = 0;
        BrActorEnum(gWreck_gallery_car_infos[i].actor, HeirarchyPick, pActor);
        if (gHierarchy_has_actor) {
            gPicked_wreck = i;
            return 1;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0046f560
// FUNCTION: CARMA2_SW 0x0046ec10
// FUNCTION: CARMA2_CHEAT 0x0046f8f0
intptr_t C2_HOOK_CDECL HeirarchyPick(br_actor* a, void* ref) {

    if (a == (br_actor*)ref) {
        gHierarchy_has_actor = 1;
    }
    BrActorEnum(a, HeirarchyPick, ref);
    return 0;
}

// FUNCTION: CARMA2_HW 0x0046f590
// FUNCTION: CARMA2_SW 0x0046ec40
// FUNCTION: CARMA2_CHEAT 0x0046f920
void C2_HOOK_FASTCALL DodgyPause(tU32 pTime) {
    tU32 start;

    start = PDGetTotalTime();
    while (PDGetTotalTime() < start + pTime) {
        /* brrrr */
    }
}

// FUNCTION: CARMA2_HW 0x0046f5b0
// FUNCTION: CARMA2_SW 0x0046ec60
// FUNCTION: CARMA2_CHEAT 0x0046f940
void C2_HOOK_FASTCALL MorphBlob(br_model* pModel_from, br_model* pModel_to, br_model* pModel, int pStep, int pCount_steps) {
    float t;
    int i;

    t = (float)pStep / (float)pCount_steps;
    for (i = 0; i < pModel->nvertices; i++) {

        pModel->vertices[i].p.v[0] = pModel_from->vertices[i].p.v[0] + (pModel_to->vertices[i].p.v[0] - pModel_from->vertices[i].p.v[0]) * t;
        pModel->vertices[i].p.v[1] = pModel_from->vertices[i].p.v[1] + (pModel_to->vertices[i].p.v[1] - pModel_from->vertices[i].p.v[1]) * t;
    }
    BrModelUpdate(pModel, BR_MODU_VERTEX_POSITIONS);
}

// FUNCTION: CARMA2_HW 0x0046f630
// FUNCTION: CARMA2_SW 0x0046ece0
// FUNCTION: CARMA2_CHEAT 0x0046f9c0
void C2_HOOK_FASTCALL ScrollCredits(void) {
    int y;
    int i;

    y = (int)(430.0 - (float)(int)(PDGetTotalTime() - gCredits_scroll_start) * 0.03);
    for (i = 0; i < gCredits_line_count; i++) {
        y += gCredits_heights[i];
        if (y < 430 && y > 30) {
            if (gCredits_throbs[i]) {

                SolidPolyFontText(gCredits_texts[i], 320, y, gCredits_fonts[i] - 1, eJust_centre, 1);
#ifdef REC2_HW
                TransparentPolyFontText(gCredits_texts[i], 320, y, gCredits_fonts[i], eJust_centre, 1, gFrontend_throb_factor);
#endif
#ifdef REC2_SW
                if (gFrontend_throb_factor <= 0.5) {
                    PolyFontText(gCredits_texts[i], 320, y, gCredits_fonts[i] - 1, eJust_centre, 1);
                } else {
                    PolyFontText(gCredits_texts[i], 320, y, gCredits_fonts[i], eJust_centre, 1);
                }
#endif
            } else {
                SolidPolyFontText(gCredits_texts[i], 320, y, gCredits_fonts[i], eJust_centre, 1);
            }
        }
    }
    if ((float)(int)(PDGetTotalTime() - gCredits_scroll_start) * 0.03 > (float)gCredits_total_height) {
        gCredits_scroll_start = PDGetTotalTime();
    }
}

// FUNCTION: CARMA2_HW 0x0046f750
// FUNCTION: CARMA2_SW 0x0046ee00
// FUNCTION: CARMA2_CHEAT 0x0046fae0
int C2_HOOK_FASTCALL LoadGameInFunc(tFrontend_spec* pFrontend) {
    br_camera* camera;
    int i;

    DefaultInfunc(pFrontend);
    ResetInterfaceTimeout();
    gFrontend_count_saved_games = StartSavedGamesList();
    gFrontend_load_game_index_top = 0;
    gFrontend_scroll_time_left = 0;
    gFrontend_scroll_time_increment = 25;
    gFrontend_scroll_last_update = PDGetTotalTime();

    gFrontend_menu_camera = BrActorAllocate(BR_ACTOR_CAMERA, NULL);
    camera = gFrontend_menu_camera->type_data;
    camera->type = BR_CAMERA_PARALLEL;
    camera->field_of_view = BR_ANGLE_DEG(90);
    camera->hither_z = 1.0f;
    camera->yon_z = 3.0f;
    camera->width = 640.0f;
    camera->height = 480.0f;

    for (i = 0; i < (int)REC2_ASIZE(gFrontend_billboard_actors); i++) {
        gFrontend_billboard_actors[i] = CreateAPOactor();
    }
    gFrontend_APO_Colour_1 = FudgeBRenderIntoTheNinetiesWithSomeProperFuckingColourSupport(
        gFrontend_billboard_actors[0]->material->colour_map, 0xff, 0x80, 0x00, 0xff);
    gFrontend_APO_Colour_2 = FudgeBRenderIntoTheNinetiesWithSomeProperFuckingColourSupport(
        gFrontend_billboard_actors[0]->material->colour_map, 0x00, 0x00, 0x80, 0xff);
    gFrontend_APO_Colour_3 = FudgeBRenderIntoTheNinetiesWithSomeProperFuckingColourSupport(
        gFrontend_billboard_actors[0]->material->colour_map, 0x00, 0x00, 0xff, 0xff);
    DRS3StartSound(gEffects_outlet, eSoundId_Swingin);
    return 0;
}

// FUNCTION: CARMA2_HW 0x0046f8a0
// FUNCTION: CARMA2_SW 0x0046ef50
// FUNCTION: CARMA2_CHEAT 0x0046fc30
br_actor* C2_HOOK_FASTCALL CreateAPOactor(void) {
    br_pixelmap* map;
    br_actor* actor;
    br_material* material;
    br_model* model;

    map = BrPixelmapAllocate(gBack_screen->type, 64, 64, NULL, 0);
    model = BrModelAllocate("Billboard Model", 4, 2);
    material = BrMaterialAllocate("Billboard Material");
    actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    actor->identifier = "Billboard Actor";
    actor->model = model;
    actor->material = material;
    actor->render_style = BR_RSTYLE_FACES;
    model->faces[0].vertices[0] = 0;
    model->faces[0].vertices[1] = 1;
    model->faces[0].vertices[2] = 2;
    model->faces[1].vertices[0] = 1;
    model->faces[1].vertices[1] = 3;
    model->faces[1].vertices[2] = 2;
    model->faces[0].material = NULL;
    model->faces[1].material = NULL;
    BrVector3Set(&model->vertices[0].p,  0.0f,   0.0f, -1.05f);
    BrVector3Set(&model->vertices[1].p, 40.0f,   0.0f, -1.05f);
    BrVector3Set(&model->vertices[2].p,  0.0f, -12.0f, -1.05f);
    BrVector3Set(&model->vertices[3].p, 40.0f, -12.0f, -1.05f);
    material->colour = 0;
    material->colour_map = map;
    material->flags = BR_MATF_ALWAYS_VISIBLE;
    model->flags |= BR_MODF_KEEP_ORIGINAL;
    BrMapAdd(map);
    BrMaterialAdd(material);
    BrModelAdd(model);
    return actor;
}

// FUNCTION: CARMA2_HW 0x0046f9e0
// FUNCTION: CARMA2_SW 0x0046f090
// FUNCTION: CARMA2_CHEAT 0x0046fd70
void C2_HOOK_FASTCALL KillAPOactor(br_actor* pActor) {

    if (pActor != NULL) {

        if (pActor->material->colour_map != NULL) {
            BrMapRemove(pActor->material->colour_map);
            BrPixelmapFree(pActor->material->colour_map);
        }
        if (pActor->material != NULL) {
            BrMaterialRemove(pActor->material);
            BrMaterialFree(pActor->material);
        }
        if (pActor->model != NULL) {
            BrModelRemove(pActor->model);
            BrModelFree(pActor->model);
        }
        if (pActor->parent != NULL) {
            BrActorRemove(pActor);
        }
        BrActorFree(pActor);
    }
}

// FUNCTION: CARMA2_HW 0x0046fa60
// FUNCTION: CARMA2_SW 0x0046f110
// FUNCTION: CARMA2_CHEAT 0x0046fdf0
int C2_HOOK_FASTCALL LoadGameOutFunc(tFrontend_spec* pFrontend) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gFrontend_billboard_actors); i++) {
        KillAPOactor(gFrontend_billboard_actors[i]);
    }
    BrActorFree(gFrontend_menu_camera);
    gFrontend_menu_camera = NULL;
    EndSavedGamesList();
    DRS3StartSound(gEffects_outlet, eSoundId_Swingout);
    return 0;
}

// FUNCTION: CARMA2_HW 0x0046fb30
// FUNCTION: CARMA2_SW 0x0046f1e0
// FUNCTION: CARMA2_CHEAT 0x0046fec0
int C2_HOOK_FASTCALL LoadGameScrollUp(tFrontend_spec* pFrontend) {

    if (gFrontend_load_game_index_top > 0 && gFrontend_scroll_time_left == 0) {
        gFrontend_load_game_index_top -= 1;
        DRS3StartSound(gEffects_outlet, eSoundId_LeftButton);
        gFrontend_scroll_time_left += gFrontend_scroll_time_increment;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0046fb80
// FUNCTION: CARMA2_SW 0x0046f230
// FUNCTION: CARMA2_CHEAT 0x0046ff10
int C2_HOOK_FASTCALL LoadGameScrollDown(tFrontend_spec* pFrontend) {

    if (gFrontend_load_game_index_top + 8 < gFrontend_count_saved_games && gFrontend_scroll_time_left == 0) {
        gFrontend_load_game_index_top += 1;
        DRS3StartSound(gEffects_outlet, eSoundId_LeftButton);
        gFrontend_scroll_time_left += gFrontend_scroll_time_increment;
    }
    return 0;
}

#define LOAD_SLOT_N(FRONTEND, N) \
    if (gFrontend_load_game_index_top + (N) + 1 > gFrontend_count_saved_games) { \
        pFrontend->items[N + 1].menuInfo = NULL; \
        return 0; \
    } \
    TryToLoadGame(N); \
    if (gProgram_state.racing) { \
        return 1; \
    } \
    gFrontend_next_menu = kFrontend_menu_main; \
    return 3;

// FUNCTION: CARMA2_HW 0x0046fbd0
// FUNCTION: CARMA2_SW 0x0046f280
// FUNCTION: CARMA2_CHEAT 0x0046ff60
int C2_HOOK_FASTCALL LoadSlot1(tFrontend_spec* pFrontend) {

    LOAD_SLOT_N(pFrontend, 0);
}

// FUNCTION: CARMA2_HW 0x0046fc50
// FUNCTION: CARMA2_SW 0x0046f300
// FUNCTION: CARMA2_CHEAT 0x0046ffe0
int C2_HOOK_FASTCALL LoadSlot2(tFrontend_spec* pFrontend) {

    LOAD_SLOT_N(pFrontend, 1);
}

// FUNCTION: CARMA2_HW 0x0046fcd0
// FUNCTION: CARMA2_SW 0x0046f380
// FUNCTION: CARMA2_CHEAT 0x00470060
int C2_HOOK_FASTCALL LoadSlot3(tFrontend_spec* pFrontend) {

    LOAD_SLOT_N(pFrontend, 2);
}

// FUNCTION: CARMA2_HW 0x0046fd50
// FUNCTION: CARMA2_SW 0x0046f400
// FUNCTION: CARMA2_CHEAT 0x004700e0
int C2_HOOK_FASTCALL LoadSlot4(tFrontend_spec* pFrontend) {

    LOAD_SLOT_N(pFrontend, 3);
}

// FUNCTION: CARMA2_HW 0x0046fdd0
// FUNCTION: CARMA2_SW 0x0046f480
// FUNCTION: CARMA2_CHEAT 0x00470160
int C2_HOOK_FASTCALL LoadSlot5(tFrontend_spec* pFrontend) {

    LOAD_SLOT_N(pFrontend, 4);
}

// FUNCTION: CARMA2_HW 0x0046fe50
// FUNCTION: CARMA2_SW 0x0046f500
// FUNCTION: CARMA2_CHEAT 0x004701e0
int C2_HOOK_FASTCALL LoadSlot6(tFrontend_spec* pFrontend) {

    LOAD_SLOT_N(pFrontend, 5);
}

// FUNCTION: CARMA2_HW 0x0046fed0
// FUNCTION: CARMA2_SW 0x0046f580
// FUNCTION: CARMA2_CHEAT 0x00470260
int C2_HOOK_FASTCALL LoadSlot7(tFrontend_spec* pFrontend) {

    LOAD_SLOT_N(pFrontend, 6);
}

// FUNCTION: CARMA2_HW 0x0046ff50
// FUNCTION: CARMA2_SW 0x0046f600
// FUNCTION: CARMA2_CHEAT 0x004702e0
int C2_HOOK_FASTCALL LoadSlot8(tFrontend_spec* pFrontend) {

    LOAD_SLOT_N(pFrontend, 7);
}

#undef LOAD_SLOT_N

// FUNCTION: CARMA2_HW 0x0046ffd0
// FUNCTION: CARMA2_SW 0x0046f680
// FUNCTION: CARMA2_CHEAT 0x00470360
int C2_HOOK_FASTCALL TryToLoadGame(int pN) {

    if (!DoLoadGame(gFrontend_load_game_index_top + pN)) {
        DRS3StartSound(gEffects_outlet, eSoundId_CantAffordPart);
        return 0;
    } else {
        gAbandon_game = 1;
        gNo_credits_APO_restore = 1;
        DRS3StartSound(gEffects_outlet, eSoundId_Done);
        return 1;
    }
}

// FUNCTION: CARMA2_HW 0x00470020
// FUNCTION: CARMA2_SW 0x0046f6d0
// FUNCTION: CARMA2_CHEAT 0x004703b0
int C2_HOOK_FASTCALL LoadGameUpdateFunc(tFrontend_spec* pFrontend) {
    int selected_item_index;
    tU32 prev;
    tU32 elapsed;
    int mouse_x;
    int mouse_y;
    int i;

    ServiceGame();
    selected_item_index = gFrontend_selected_item_index;
    prev = PDGetTotalTime();
    elapsed = prev - gFrontend_scroll_last_update;
    gFrontend_scroll_last_update = prev;
    gFrontend_scroll_time_left -= elapsed;
    if (gFrontend_scroll_time_left < 0) {
        gFrontend_scroll_time_left = 0;
    }
    gFrontend_mouse_down = 0;
    gFrontend_scroll_time_increment = 50;
    if (gMouse_in_use) {

        gFrontend_selected_item_index = 0;
        ResetInterfaceTimeout();
        GetMousePosition(&mouse_x, &mouse_y);
        gNet_join_host_result = GetItemAtMousePos(pFrontend, mouse_x, mouse_y);
        if (gNet_join_host_result != -1) {
            gFrontend_selected_item_index = gNet_join_host_result;
        }
        gPrev_frontend_mouse_down = gFrontend_mouse_down;
        gFrontend_mouse_down = EitherMouseButtonDown();
        if (gFrontend_mouse_down && !gPrev_frontend_mouse_down) {
            gFrontend_scroll_time_increment = 175;
        } else {
            gFrontend_scroll_time_increment = 25;
        }
    }
    if (gFrontend_load_game_index_top > 0) {
        pFrontend->items[17].enabled = kFrontendItemEnabled_enabled;
    } else {
        pFrontend->items[17].enabled = kFrontendItemEnabled_disabled;
    }
    if (gFrontend_load_game_index_top + 8 < gFrontend_count_saved_games) {
        pFrontend->items[18].enabled = kFrontendItemEnabled_enabled;
    } else {
        pFrontend->items[18].enabled = kFrontendItemEnabled_disabled;
    }
    for (i = 0; i < 8; i++) {
        int j;
        int font;
        tSave_game* save_game;
        char* text_ptr;
        char text[128];
        char date_str[16];
        char time_str[16];
        int len_date;

        font = (i == gFrontend_selected_item_index - 1) ? kPolyfont_hand_green_15pt_lit : kPolyfont_hand_green_15pt_unlit;
        save_game = GetNthSavedGame(gFrontend_load_game_index_top + i);
        if (save_game == NULL) {
            continue;
        }
        memset(text, 0, sizeof(text));
        strcpy(date_str, save_game->date);
        strcpy(time_str, save_game->time);

        len_date = strlen(date_str);
        text_ptr = text;
        for (j = 0; j < len_date; j++) {

            if (isalnum(date_str[j])) {
                *text_ptr++ = date_str[j];
            } else if (date_str[j] == '/') {
                *text_ptr++ = '-';
            }
        }
        SolidPolyFontText(text, 42, 125 + i * 27, font, eJust_left, 1);

#ifdef __GNUC__
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wstringop-truncation"
#endif

        memset(text, 0, sizeof(text));
        strncpy(text, time_str, 5);

#ifdef __GNUC__
#pragma GCC diagnostic pop
#endif

        SolidPolyFontText(text, 120, 125 + i * 27, font, eJust_left, 1);

        memset(text, 0, sizeof(text));
        strcpy(text, save_game->player_name);
        PolyClipName(text, font, 127);
        SolidPolyFontText(text, 190, 125 + i * 27, font, 0, 1);

        if (save_game->game_completed) {
            sprintf(text, "! %i", 1 + (gRace_list[save_game->current_race_index].group - gRace_groups));
        } else if (save_game->is_boundary_race) {
            sprintf(text, "%c %i", '\x1f', 1 + (gRace_list[save_game->current_race_index].group - gRace_groups));
        } else {
            sprintf(text, "%i", 1 + (gRace_list[save_game->current_race_index].group - gRace_groups));
        }
        SolidPolyFontText(text, 325, 125 + i * 27, font, eJust_right, 1);

        SolidPolyFontText(MungeCommas(save_game->credits), 366, 125 + i * 27, font, eJust_left, 1);

        BuildAPO(save_game->apo_levels[0], save_game->apo_potential[0], i, 0);
        BuildAPO(save_game->apo_levels[1], save_game->apo_potential[1], i, 1);
        BuildAPO(save_game->apo_levels[2], save_game->apo_potential[2], i, 2);
        PrepareAPO(i);
        PrintAPO(450, 128 + i * 27, i, 0);
        PrintAPO(500, 128 + i * 27, i, 1);
        PrintAPO(550, 128 + i * 27, i, 2);
        sprintf(pFrontend->items[15].text, "%i-%i (%i)",
            gFrontend_load_game_index_top + 1,
            gFrontend_load_game_index_top + 8,
            gFrontend_count_saved_games);
    }

    if (PDKeyDown(51) || PDKeyDown(52) || (gFrontend_mouse_down && gNet_join_host_result != -1)) {
        int result;
        tFrontend_spec* next;
        int go_back;

        ToggleSelection(pFrontend);
        if (pFrontend->items[gFrontend_selected_item_index].field_0xc == 2) {
            return 2;
        } else if (pFrontend->items[gFrontend_selected_item_index].field_0xc == 1) {
            gFrontend_leave_current_menu = 1;
        }
        if (pFrontend->items[gFrontend_selected_item_index].action != NULL) {
            result = pFrontend->items[gFrontend_selected_item_index].action(pFrontend);
        } else {
            result = pFrontend->items[selected_item_index].field_0xc;
        }
        if (pFrontend->items[gFrontend_selected_item_index].menuInfo == (tFrontend_spec*)(uintptr_t)0x1) {
            next = pFrontend->previous;
            go_back = 1;
        } else {
            next = pFrontend->items[gFrontend_selected_item_index].menuInfo;
            go_back = 0;
        }
        if (pFrontend->items[gFrontend_selected_item_index].action != NULL) {
            if (next == NULL && pFrontend->items[gFrontend_selected_item_index].action != temp) {
                DRS3StartSound(gEffects_outlet, eSoundId_Done);
            }
            pFrontend->items[gFrontend_selected_item_index].action(pFrontend);
        }
        if (next != NULL) {
            if (!go_back) {
                Generic_LinkInEffect();
            } else {
                Generic_LinkOutEffect();
            }
            gCurrent_frontend_spec->default_item = gFrontend_selected_item_index;
            for (i = 0; i < gCurrent_frontend_spec->count_scrollers; i++) {
                gCurrent_frontend_spec->scrollers[i].indexOfItemAtTop = gCurrent_frontend_spec->scrollers[i].indexTopItem;
            }
            FRONTEND_DestroyMenu(pFrontend);
            gCurrent_frontend_spec = next;
            FRONTEND_CreateMenu(next);
            if (gCurrent_frontend_spec != pFrontend->previous) {
                gCurrent_frontend_spec->previous = pFrontend;
            }
#ifdef REC2_HW
            Morph_Initialise(pFrontend, gCurrent_frontend_spec);
#endif
            if (gCurrent_frontend_spec == &gFrontend_QUIT) {
                gFrontend_selected_item_index = 0;
            } else {
                gFrontend_selected_item_index = gCurrent_frontend_spec->default_item;
            }
            for (i = 0; i < gCurrent_frontend_spec->count_scrollers; i++) {
                gCurrent_frontend_spec->scrollers[i].indexTopItem = gCurrent_frontend_spec->scrollers[i].indexOfItemAtTop;
            }
            UpdateScrollPositions(gCurrent_frontend_spec);
            return result;
        } else {
            return go_back ? 1 : result;
        }
    } else {
        return gFrontend_leave_current_menu ? 1 : 0;
    }
}

// FUNCTION: CARMA2_HW 0x00470860
// FUNCTION: CARMA2_SW 0x0046ff10
// FUNCTION: CARMA2_CHEAT 0x00470bf0
void C2_HOOK_FASTCALL PrepareAPO(int pActor_index) {
    br_material* material;
    br_model* model;

    material = gFrontend_billboard_actors[pActor_index]->material;
    model = gFrontend_billboard_actors[pActor_index]->model;
    BrMapUpdate(material->colour_map, BR_MAPU_ALL);
    BrMaterialUpdate(material, BR_MATU_ALL);
    BrModelUpdate(model, BR_MODU_VERTICES);
}

// FUNCTION: CARMA2_HW 0x004708a0
// FUNCTION: CARMA2_SW 0x0046ff50
// FUNCTION: CARMA2_CHEAT 0x00470c30
void C2_HOOK_FASTCALL PrintAPO(int pX, int pY, int pIndex, int pTex_index) {
    br_model *model;
    float map_left;
    float map_right;

    model = gFrontend_billboard_actors[pIndex]->model;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'float ', possible loss of data
#endif
    map_left = (float)(pTex_index + 0) * 3.0 / 16.0;
    map_right = (float)(pTex_index + 1) * 3.0 / 16.0;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
    BrVector2Set(&model->vertices[0].map, 0.0f,   map_left);
    BrVector2Set(&model->vertices[1].map, 10.0f / 16.0f, map_left);
    BrVector2Set(&model->vertices[2].map, 0.0f, map_right);
    BrVector2Set(&model->vertices[3].map, 10.0f / 16.0f, map_right);
    BrModelUpdate(model, BR_MODU_VERTEX_MAPPING);
    BrVector3Set(&gFrontend_billboard_actors[pIndex]->t.t.translate.t, (float)pX, (float)-pY, 0.0f);
    BrActorAdd(gFrontend_menu_camera, gFrontend_billboard_actors[pIndex]);
    BrZbSceneRender(gFrontend_menu_camera, gFrontend_menu_camera, gBack_screen, gDepth_buffer);
    BrActorRemove(gFrontend_billboard_actors[pIndex]);
}

// FUNCTION: CARMA2_HW 0x004709b0
// FUNCTION: CARMA2_SW 0x00470060
// FUNCTION: CARMA2_CHEAT 0x00470d40
void C2_HOOK_FASTCALL BuildAPO(int pCurrent, int pPotential, int pActor_index, int pAPO) {
    br_pixelmap* map;
    int x;
    int y;
    br_colour c;
    int i;

    map = gFrontend_billboard_actors[pActor_index]->material->colour_map;

    if (pAPO == 0) {
        BrPixelmapFill(map, 0);
    }

    for (i = 0; i < 3 * 10; i++) {

        x = 4 * (i % 10);
        y = 0 + 4 * (i / 10);

        if (i >= pPotential) {
#ifdef REC2_HW
            c = gFrontend_APO_Colour_2;
#endif
#ifdef REC2_SW
            c = 160;
#endif
        } else if (i >= pCurrent) {
#ifdef REC2_HW
            c = gFrontend_APO_Colour_3;
#endif
#ifdef REC2_SW
            c = 162;
#endif
        } else {
#ifdef REC2_HW
            c = gFrontend_APO_Colour_1;
#endif
#ifdef REC2_SW
            c = 21;
#endif
        }

        BrPixelmapRectangleFill(map, x, y + 3 * 4 * pAPO, 3, 3, c);
    }
}

// FUNCTION: CARMA2_HW 0x00470a50
// FUNCTION: CARMA2_SW 0x00470100
// FUNCTION: CARMA2_CHEAT 0x00470de0
void C2_HOOK_FASTCALL PolyClipName(char *pText, int pFont, int pWidth) {

    while (PolyFontTextWidth(pFont, pText) > pWidth) {
        pText[strlen(pText) + -1] = '\0';
    }
}

// FUNCTION: CARMA2_HW 0x00471ba0
// FUNCTION: CARMA2_SW 0x00471100
// FUNCTION: CARMA2_CHEAT 0x00471f30
int C2_HOOK_FASTCALL Ians_GetItemAtMousePos(tFrontend_spec* pFrontend, int pX, int pY) {
    tFrontend_slider* slider;
    br_vertex* vertices;
    tFrontend_item_spec* item;
    tFrontend_brender_item* brender_item;
    int i;

    item = gCurrent_frontend_spec->items;
    brender_item = gFrontend_brender_items;
    for (i = 0; i < pFrontend->count_items; i++, brender_item++, item++) {
        vertices = brender_item->model->vertices;
        if (pX >= vertices[1].p.v[0] && pX <= vertices[3].p.v[0]
                && pY >= -vertices[0].p.v[1] && pY <= -vertices[1].p.v[1]
                && item->visible
                && item->enabled >= 1) {
            return i;
        }
    }
    for (slider = gCurrent_frontend_scrollbars; slider != NULL; slider = slider->next) {
        for (i = 0; i < 3; i++) {
            vertices = gFrontend_brender_items[slider->itemid_start + i].model->vertices;
            if (pX >= vertices[1].p.v[0] && pX <= vertices[3].p.v[0]
                    && pY >= -vertices[0].p.v[1] && pY <= -vertices[1].p.v[1]) {
                return slider->itemid_start + i;
            }
        }
    }
    return -1;
}

inline int C2_HOOK_FASTCALL TranslateSliderItem(tFrontend_slider* pScroller, int pIndex) {

    if (pIndex < pScroller->itemid_left_reference || pIndex >= pScroller->itemid_left_reference + 3) {
        return pScroller->itemid_left_reference + 2;
    } else {
        return pIndex;
    }
}

inline tFrontend_slider* C2_HOOK_FASTCALL GetActiveSlider(void) {
    tFrontend_slider* slider;

    for (slider = gCurrent_frontend_scrollbars; slider != NULL; slider = slider->next) {
        if ((slider->flags & 0x1) == 0) {
            if (gFrontend_selected_item_index >= slider->itemid_left_reference
                    && gFrontend_selected_item_index < slider->itemid_left_reference + 3) {
                return slider;
            }
            if (gFrontend_selected_item_index >= slider->itemid_start
                    && gFrontend_selected_item_index < slider->itemid_start + 3) {
                return slider;
            }
        }
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x00471cf0
// FUNCTION: CARMA2_SW 0x00471250
// FUNCTION: CARMA2_CHEAT 0x00472080
tFrontend_slider* C2_HOOK_FASTCALL GetAnyActiveSlider(void) {
    tFrontend_slider* slider;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tFrontend_slider, itemid_left_reference, 0x4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tFrontend_slider, itemid_start, 0x8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tFrontend_slider, next, 0x20);

    for (slider = gCurrent_frontend_scrollbars; slider != NULL; slider = slider->next) {
        if (gFrontend_selected_item_index >= slider->itemid_left_reference
                && gFrontend_selected_item_index < slider->itemid_left_reference + 3) {
            return slider;
        }
        if (gFrontend_selected_item_index >= slider->itemid_start
                && gFrontend_selected_item_index < slider->itemid_start + 3) {
            return slider;
        }
    }
    return NULL;
}

inline void C2_HOOK_FASTCALL PrepareSliders(tFrontend_spec* pFrontend) {
    tFrontend_slider* slider;
    br_model* model;
    int pos;

    for (slider = gCurrent_frontend_scrollbars; slider != NULL; slider = slider->next) {
        pFrontend->items[slider->itemid_start].x = pFrontend->items[slider->itemid_left_reference].x;
        pFrontend->items[slider->itemid_start].width = 8;
        pFrontend->items[slider->itemid_start + 1].x = pFrontend->items[slider->itemid_left_reference].x + 8;
        pFrontend->items[slider->itemid_start + 1].width = slider->width;
        pFrontend->items[slider->itemid_start + 2].x = pFrontend->items[slider->itemid_left_reference].x + slider->width + 8;
        pFrontend->items[slider->itemid_start + 2].width = 8;
        if (slider->value < 0.0f) {
            slider->value = 0.0f;
        } else if (slider->value > 1.0) {
            slider->value = 1.0f;
        }
        model = gFrontend_brender_items[slider->itemid_left_reference + 1].model;
        pos = (int)(model->vertices[1].p.v[0] + slider->width * slider->value);
        model->vertices[2].p.v[0] = model->vertices[3].p.v[0] = (float)pos;
        BrModelUpdate(model, BR_MODU_VERTEX_POSITIONS);
        model = gFrontend_brender_items[slider->itemid_left_reference + 2].model;
        model->vertices[0].p.v[0] = model->vertices[1].p.v[0] = (float)pos;
        model->vertices[2].p.v[0] = model->vertices[3].p.v[0] = (float)(pos + 8);
        BrModelUpdate(model, BR_MODU_VERTEX_POSITIONS);
    }
}

#ifdef REC2_HW
// FUNCTION: CARMA2_HW 0x00470a90
// FUNCTION: CARMA2_CHEAT 0x00470e20
void C2_HOOK_FASTCALL Morph_Initialise(tFrontend_spec* pCurrent, tFrontend_spec* pNext) {

    gFrontend_A_model_from = gFrontend_A_models[pCurrent->model_A_index].model;
    gFrontend_A_model_to = gFrontend_A_models[pNext->model_A_index].model;
    if (pCurrent->model_A_index == 0) {
        gFrontend_backdrop0_opacity_mode = pNext->model_A_index != 0 ? 1 : -2;
    } else {
        gFrontend_backdrop0_opacity_mode = pNext->model_A_index != 0 ? 0 : -1;
    }

    gFrontend_B_model_from = gFrontend_B_models[pCurrent->model_B_index].model;
    gFrontend_B_model_to = gFrontend_B_models[pNext->model_B_index].model;
    if (pCurrent->model_B_index == 0) {
        gFrontend_backdrop1_opacity_mode = pNext->model_B_index != 0 ? 1 : -2;
    } else {
        gFrontend_backdrop1_opacity_mode = pNext->model_B_index != 0 ? 0 : -1;
    }

    gFrontend_C_model_from = gFrontend_C_models[pCurrent->model_C_index].model;
    gFrontend_C_model_to = gFrontend_C_models[pNext->model_C_index].model;
    if (pCurrent->model_C_index == 0) {
        gFrontend_backdrop2_opacity_mode = pNext->model_C_index != 0 ? 1 : -2;
    } else {
        gFrontend_backdrop2_opacity_mode = pNext->model_C_index != 0 ? 0 : -1;
    }

    gFrontend_interpolate_steps_left = 16;
}
#endif

// FUNCTION: CARMA2_HW 0x00470bb0
// FUNCTION: CARMA2_CHEAT 0x00470f40
int C2_HOOK_FASTCALL Generic_Infunc(tFrontend_spec* pFrontend) {

    DefaultInfunc(pFrontend);
    gCurrent_frontend_scrollbars = NULL;
    gConnected_items = NULL;
    gPTR_00686508 = NULL;
    return 0;
}

// FUNCTION: CARMA2_HW 0x00470c10
// FUNCTION: CARMA2_CHEAT 0x00470fa0
int C2_HOOK_FASTCALL Generic_Outfunc(tFrontend_spec* pFrontend) {

    return 0;
}

inline void C2_HOOK_FASTCALL Generic_EventEffect(void) {

    DRS3StartSound(gEffects_outlet, eSoundId_Done);
}

void C2_HOOK_FASTCALL Generic_LinkInEffect(void) {

    DRS3StartSound(gEffects_outlet, eSoundId_Swingin);
}

void C2_HOOK_FASTCALL Generic_LinkOutEffect(void) {

    DRS3StartSound(gEffects_outlet, eSoundId_Swingout);
}

// FUNCTION: CARMA2_HW 0x00471d30
// FUNCTION: CARMA2_SW 0x00471290
// FUNCTION: CARMA2_CHEAT 0x004720c0
tConnected_items* C2_HOOK_FASTCALL GetScrollSet(int pItem) {
    tConnected_items* scrollset;
    int i;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tConnected_items, range_length, 0x4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tConnected_items, count_ranges, 0xc);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tConnected_items, range_starts, 0x10);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tConnected_items, next, 0x2c);

    for (scrollset = gConnected_items; scrollset != NULL; scrollset = scrollset->next) {
        for (i = 0; i < scrollset->count_ranges; i++) {
            if (pItem >= scrollset->range_starts[i]
                    && pItem < scrollset->range_starts[i] + scrollset->range_length) {
                return scrollset;
            }
        }
    }
    return NULL;
}

void C2_HOOK_FASTCALL ScrollSet_DisplayEntry(tConnected_items* pScroll_set, int pIndex) {

    if (pIndex < pScroll_set->field_0x8 || pIndex >= pScroll_set->field_0x8 + pScroll_set->range_length) {
        pScroll_set->field_0x8 = pIndex;
        if (pIndex >= pScroll_set->field_0x0 - pScroll_set->range_length) {
            pScroll_set->field_0x8 = pScroll_set->field_0x0 - pScroll_set->range_length;
        }
    }
}

int C2_HOOK_FASTCALL ScrollSet_GetItem(tConnected_items* pScroll_set, int pIndex) {

    if (pIndex < pScroll_set->field_0x8 || pIndex > pScroll_set->field_0x8 + pScroll_set->range_length) {
        return -1;
    } else {
        return pIndex - pScroll_set->field_0x8 + pScroll_set->range_starts[0];
    }
}

// FUNCTION: CARMA2_SW 0x004712d0
inline tStruct_00686508* C2_HOOK_FASTCALL GetUpdown(int pItem) {
    tStruct_00686508* up_down;

    for (up_down = gPTR_00686508; up_down != NULL; up_down = up_down->next) {
        if (pItem == up_down->field_0x0 || pItem == up_down->field_0x4 || pItem == up_down->field_0x8) {
            return up_down;
        }
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x00471d70
// FUNCTION: CARMA2_SW 0x00471300
// FUNCTION: CARMA2_CHEAT 0x00472100
int C2_HOOK_FASTCALL ScrollSet_TranslateItemToIndex(tConnected_items* pConnected, int pItem) {
    int offset;
    int i;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tConnected_items, range_length, 0x4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tConnected_items, field_0x8, 0x8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tConnected_items, count_ranges, 0xc);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tConnected_items, range_starts, 0x10);

    offset = -1;
    for (i = 0; i < pConnected->count_ranges; i++) {
        if (pItem >= pConnected->range_starts[i]
                && pItem < pConnected->range_starts[i] + pConnected->range_length) {
            offset = pItem - pConnected->range_starts[i];
            break;
        }
    }
    if (offset == -1) {
        return -1;
    }
    return pConnected->field_0x8 + offset;
}

// FUNCTION: CARMA2_HW 0x00471dd0
// FUNCTION: CARMA2_SW 0x00471360
// FUNCTION: CARMA2_CHEAT 0x00472160
int C2_HOOK_FASTCALL Generic_FindNextActiveItem(tFrontend_spec* pFrontend, int pItem) {
    int original_selected_item_index;
    tFrontend_slider* start_active_slider;
    int start_item_group;
    tStruct_00686508* start_up_down;
    tConnected_items* connected;
    tFrontend_slider* next_active_slider;
    tStruct_00686508* next_up_down;
    int i;
    int index;

    original_selected_item_index = gFrontend_selected_item_index;
    gFrontend_selected_item_index = pItem;
    start_active_slider = GetAnyActiveSlider();
    start_item_group = pFrontend->items[gFrontend_selected_item_index].group;
    start_up_down = GetUpdown(pItem);
    for (connected = gConnected_items; connected != NULL; connected = connected->next) {
        for (i = 0; i < connected->count_ranges; i++) {
            if (pItem == connected->range_starts[i] + connected->range_length - 1) {
                break;
            }
        }
        if (i < connected->count_ranges) {
            break;
        }
    }
    if (connected != NULL) {
        index = ScrollSet_TranslateItemToIndex(connected, pItem);
        if (index == connected->field_0x8 + connected->range_length - 1 && connected->field_0x8 + connected->range_length < connected->field_0x0) {
            connected->field_0x8 += 1;
            RefreshScrollSet(pFrontend);
            return pItem;
        }
    }
    for (i = 1; i < pFrontend->count_items; i++) {
        index = (pItem + i) % pFrontend->count_items;
        if (pFrontend->items[index].enabled < kFrontendItemEnabled_enabled) {
            continue;
        }
        if (!pFrontend->items[index].visible) {
            continue;
        }
        gFrontend_selected_item_index = index;
        next_active_slider = GetAnyActiveSlider();
        if (start_active_slider != NULL && next_active_slider == start_active_slider) {
            continue;
        }
        if (next_active_slider != NULL && (next_active_slider->flags & 0x1)) {
            continue;
        }
        if (pFrontend->count_groups != 0 && start_item_group != 0 && start_item_group == pFrontend->items[index].group) {
            continue;
        }
        if (connected != NULL && GetScrollSet(index) == connected) {
            continue;
        }
        if (start_up_down != NULL) {
            next_up_down = GetUpdown(index);
            if (start_up_down == next_up_down) {
                continue;
            }
            if (next_up_down != NULL && next_up_down->field_0x0 != index) {
                continue;
            }
        }
        gFrontend_selected_item_index = original_selected_item_index;
        return index;
    }
    gFrontend_selected_item_index = original_selected_item_index;
    return 0;
}

inline int C2_HOOK_FASTCALL Generic_FindPrevActiveItem(tFrontend_spec* pFrontend, int pItem) {
    int original_selected_item_index;
    tFrontend_slider* start_active_slider;
    int start_item_group;
    tStruct_00686508* start_up_down;
    tConnected_items* connected;
    tFrontend_slider* prev_active_slider;
    tStruct_00686508* prev_up_down;
    int prev_group;
    int i;
    int j;
    int index;

    original_selected_item_index = gFrontend_selected_item_index;
    gFrontend_selected_item_index = pItem;
    start_active_slider = GetAnyActiveSlider();
    start_item_group = pFrontend->items[gFrontend_selected_item_index].group;
    start_up_down = GetUpdown(pItem);
    for (connected = gConnected_items; connected != NULL; connected = connected->next) {
        for (i = 0; i < connected->count_ranges; i++) {
            if (pItem == connected->range_starts[i]) {
                break;
            }
        }
        if (i < connected->count_ranges) {
            break;
        }
    }
    if (connected != NULL) {
        index = ScrollSet_TranslateItemToIndex(connected, pItem);
        if (index == connected->field_0x8 && connected->field_0x8 > 0) {
            connected->field_0x8 -= 1;
            RefreshScrollSet(pFrontend);
            return pItem;
        }
    }
    for (i = 1; i < pFrontend->count_items; i++) {
        index = pItem - i;
        if (index < 0) {
            index += pFrontend->count_items;
        }
        if (pFrontend->items[index].enabled < kFrontendItemEnabled_enabled) {
            continue;
        }
        if (!pFrontend->items[index].visible) {
            continue;
        }
        gFrontend_selected_item_index = index;
        prev_active_slider = GetAnyActiveSlider();
        if (start_active_slider != NULL && prev_active_slider == start_active_slider) {
            continue;
        }
        if (prev_active_slider != NULL && (prev_active_slider->flags & 0x1)) {
            continue;
        }
        if (pFrontend->count_groups != 0 && start_item_group != 0) {
            prev_group = pFrontend->items[index].group;
            if (start_item_group == prev_group) {
                continue;
            }
            if (prev_group != 0) {
                j = index - 1;
                if (j < 0) {
                    j = pFrontend->count_items - 1;
                }
                while (pFrontend->items[j].group == prev_group) {
                    index = j;
                    j = index - 1;
                    if (j < 0) {
                        j = pFrontend->count_items - 1;
                    }
                }
            }
        } else if (pFrontend->count_groups != 0) {
            prev_group = pFrontend->items[index].group;
            if (prev_group != 0) {
                j = index - 1;
                if (j < 0) {
                    j = pFrontend->count_items - 1;
                }
                while (pFrontend->items[j].group == prev_group) {
                    index = j;
                    j = index - 1;
                    if (j < 0) {
                        j = pFrontend->count_items - 1;
                    }
                }
            }
        }
        if (connected != NULL && GetScrollSet(index) == connected) {
            continue;
        }
        prev_up_down = GetUpdown(index);
        if (start_up_down != NULL && start_up_down == prev_up_down) {
            continue;
        }
        if (prev_up_down != NULL && prev_up_down->field_0x0 != index) {
            continue;
        }
        gFrontend_selected_item_index = original_selected_item_index;
        return index;
    }
    gFrontend_selected_item_index = original_selected_item_index;
    return 0;
}

// void C2_HOOK_FASTCALL Generic_MungeActiveItems(tFrontend_spec* pFrontend); // Moved for inlining purposes

// void C2_HOOK_FASTCALL Generic_UnMungeActiveItems(tFrontend_spec* pFrontend); // Moved for inlining purposes

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00470c20
// FUNCTION: CARMA2_SW 0x004701b0
// FUNCTION: CARMA2_CHEAT 0x00470fb0
int C2_HOOK_FASTCALL Generic_MenuHandler(tFrontend_spec* pFrontend) {
    int timeout;
    int original_item;
    int selected_item;
    int mouse_item;
    int mouse_x;
    int mouse_y;
    int button_down;
    int slider_dragged;
    int key;
    int value_changed;
    int new_pos;
    int pos;
    int item;
    int group;
    int i;
    int result;
    int going_back;
    br_model* model;
    tFrontend_slider* slider;
    tStruct_00686508* up_down;
    tFrontend_spec* next_menu;

#ifdef REC2_FIX_BUGS
    mouse_item = -1;
    slider_dragged = 0;
    new_pos = 0;
#endif

    timeout = 0;
    if (gTyping) {
        key = ProcessInputString();
        FuckWithWidths(pFrontend);
        if (key < 0) {
            NewGameToggleTyping(pFrontend);
        }
        FuckWithWidths(pFrontend);
    } else {
        if (pFrontend->timeout != 0 && PDGetTotalTime() >= gFrontend_time_last_input + pFrontend->timeout) {
            timeout = 1;
        }
        if (!gFrontend_scrollbars_updated) {
            gFrontend_scrollbars_updated = 1;
            PrepareSliders(pFrontend);
        }
        original_item = gFrontend_selected_item_index;
        button_down = 0;
        gTyping_slot = -1;
        EdgeTriggerModeOn();
        KillSplashScreen();
        PollKeys();
        EdgeTriggerModeOff();
        key = PDAnyKeyDown();
        if (key != -1 && key != 4) {
            gMouse_in_use = 0;
            ResetInterfaceTimeout();
        }
        EdgeTriggerModeOn();
        selected_item = gFrontend_selected_item_index;
        if (gFrontend_dragging_slider) {
            GetMousePosition(&mouse_x, &mouse_y);
            if (!EitherMouseButtonDown()) {
                gFrontend_dragging_slider = 0;
                if (gMouse_in_use) {
                    ResetInterfaceTimeout();
                    button_down = EitherMouseButtonDown();
                    if (button_down != 0) {
                        slider_dragged = 1;
                    } else {
                        slider_dragged = 0;
                    }
                    selected_item = 99;
                    gFrontend_selected_item_index = Ians_GetItemAtMousePos(gCurrent_frontend_spec, mouse_x, mouse_y);
                    if (gFrontend_selected_item_index == -1) {
                        gFrontend_selected_item_index = 99;
                    }
                    mouse_item = GetItemAtMousePos(gCurrent_frontend_spec, mouse_x, mouse_y);
                    if (mouse_item != -1) {
                        selected_item = mouse_item;
                    }
                }
            } else {
                slider_dragged = 1;
            }
        } else if (gMouse_in_use) {
            GetMousePosition(&mouse_x, &mouse_y);
            button_down = EitherMouseButtonDown();
            if (button_down != 0) {
                ResetInterfaceTimeout();
            }
            if (original_item != mouse_x || original_item != mouse_y) {
                ResetInterfaceTimeout();
            }
            if (button_down != 0) {
                slider_dragged = 1;
            } else {
                slider_dragged = 0;
            }
            selected_item = 99;
            gFrontend_selected_item_index = Ians_GetItemAtMousePos(gCurrent_frontend_spec, mouse_x, mouse_y);
            if (gFrontend_selected_item_index == -1) {
                gFrontend_selected_item_index = 99;
            }
            mouse_item = GetItemAtMousePos(gCurrent_frontend_spec, mouse_x, mouse_y);
            if (mouse_item != -1) {
                selected_item = mouse_item;
            }
        }
        slider = GetActiveSlider();
        if (slider != NULL) {
            if (slider_dragged == 1) {
                value_changed = 1;
                new_pos = mouse_x - gCurrent_frontend_spec->items[slider->itemid_left_reference + 1].x;
            } else if (PDKeyDown(70)) {
                value_changed = 1;
                new_pos = (int)(slider->width * slider->value - slider->width / 10);
            } else if (PDKeyDown(71)) {
                value_changed = 1;
                new_pos = (int)(slider->width * slider->value + slider->width / 10);
            } else {
                value_changed = 0;
            }
            if (value_changed) {
                gFrontend_dragging_slider = 1;
                if (new_pos < 0) {
                    new_pos = 0;
                } else if (new_pos > slider->width) {
                    new_pos = slider->width;
                }
                model = gFrontend_brender_items[slider->itemid_left_reference + 1].model;
                pos = (int)(model->vertices[1].p.v[0] + (float)new_pos);
                model->vertices[2].p.v[0] = model->vertices[3].p.v[0] = (float)pos;
                BrModelUpdate(model, BR_MODU_VERTEX_POSITIONS);
                model = gFrontend_brender_items[slider->itemid_left_reference + 2].model;
                model->vertices[0].p.v[0] = model->vertices[1].p.v[0] = (float)pos;
                model->vertices[2].p.v[0] = model->vertices[3].p.v[0] = (float)(pos + 8);
                BrModelUpdate(model, BR_MODU_VERTEX_POSITIONS);
                slider->value = (float)new_pos / (float)slider->width;
                if (slider->callback != NULL) {
                    slider->callback(slider);
                }
            }
            selected_item = TranslateSliderItem(slider, gFrontend_selected_item_index);
        }
        gFrontend_selected_item_index = selected_item;

        if (PDKeyDown(72) || PDKeyDown(89)) {
            Generic_EventEffect();
            gFrontend_selected_item_index = Generic_FindPrevActiveItem(gCurrent_frontend_spec, gFrontend_selected_item_index);
            if (!gMouse_in_use
                    && gFrontend_selected_item_index >= gCurrent_frontend_spec->scrollers[0].indexFirstScrollableItem
                    && gFrontend_selected_item_index <= gCurrent_frontend_spec->scrollers[0].indexLastScrollableItem) {
                ToggleSelection(pFrontend);
                if (pFrontend->items[gFrontend_selected_item_index].action != NULL) {
                    pFrontend->items[gFrontend_selected_item_index].action(pFrontend);
                }
            }
            slider = GetActiveSlider();
            if (slider != NULL) {
                gFrontend_selected_item_index = TranslateSliderItem(slider, gFrontend_selected_item_index);
            }
        }
        if (PDKeyDown(73) || PDKeyDown(83)) {
            Generic_EventEffect();
            if (gFrontend_selected_item_index >= pFrontend->count_items - 1) {
                gFrontend_selected_item_index = -1;
            }
            gFrontend_selected_item_index = Generic_FindNextActiveItem(gCurrent_frontend_spec, gFrontend_selected_item_index);
            if (!gMouse_in_use
                    && gFrontend_selected_item_index >= gCurrent_frontend_spec->scrollers[0].indexFirstScrollableItem
                    && gFrontend_selected_item_index <= gCurrent_frontend_spec->scrollers[0].indexLastScrollableItem) {
                ToggleSelection(pFrontend);
                if (pFrontend->items[gFrontend_selected_item_index].action != NULL) {
                    pFrontend->items[gFrontend_selected_item_index].action(pFrontend);
                }
            }
            slider = GetActiveSlider();
            if (slider != NULL) {
                gFrontend_selected_item_index = TranslateSliderItem(slider, gFrontend_selected_item_index);
            }
        } else if (PDKeyDown(70) || PDKeyDown(85)) {
            up_down = GetUpdown(gFrontend_selected_item_index);
            if (up_down != NULL && pFrontend->items[up_down->field_0x8].action != NULL) {
                item = gFrontend_selected_item_index;
                gFrontend_selected_item_index = up_down->field_0x8;
                pFrontend->items[up_down->field_0x8].action(pFrontend);
                gFrontend_selected_item_index = item;
            }
            group = pFrontend->items[gFrontend_selected_item_index].group;
            if (group != 0) {
                if (gFrontend_selected_item_index == pFrontend->radios[group - 1].indexFirstItem) {
                    gFrontend_selected_item_index = pFrontend->radios[group - 1].indexLastItem;
                } else {
                    gFrontend_selected_item_index -= 1;
                }
            }
        } else if (PDKeyDown(71) || PDKeyDown(87)) {
            up_down = GetUpdown(gFrontend_selected_item_index);
            if (up_down != NULL && pFrontend->items[up_down->field_0x4].action != NULL) {
                item = gFrontend_selected_item_index;
                gFrontend_selected_item_index = up_down->field_0x4;
                pFrontend->items[up_down->field_0x4].action(pFrontend);
                gFrontend_selected_item_index = item;
            }
            group = pFrontend->items[gFrontend_selected_item_index].group;
            if (group != 0) {
                if (gFrontend_selected_item_index == pFrontend->radios[group - 1].indexLastItem) {
                    gFrontend_selected_item_index = pFrontend->radios[group - 1].indexFirstItem;
                } else {
                    gFrontend_selected_item_index += 1;
                }
            }
        }

        if (timeout || PDKeyDown(63)) {
            if (pFrontend == &gFrontend_CONTROLS && Controls_Ok(pFrontend) == 4) {
                return 0;
            }
            Generic_LinkOutEffect();
            if (pFrontend->previous != NULL) {
                gCurrent_frontend_spec->default_item = gFrontend_selected_item_index;
                FRONTEND_DestroyMenu(pFrontend);
                gCurrent_frontend_spec = pFrontend->previous;
                FRONTEND_CreateMenu(gCurrent_frontend_spec);
                gFrontend_selected_item_index = gCurrent_frontend_spec->default_item;
                for (i = 0; i < gCurrent_frontend_spec->count_scrollers; i++) {
                    gCurrent_frontend_spec->scrollers[i].indexTopItem = gCurrent_frontend_spec->scrollers[i].indexOfItemAtTop;
                }
                UpdateScrollPositions(gCurrent_frontend_spec);
#ifdef REC2_HW
                Morph_Initialise(pFrontend, gCurrent_frontend_spec);
#endif
                return 0;
            } else {
                return 1;
            }
        } else if (PDKeyDown(51) || PDKeyDown(52) || (button_down == 1 && mouse_item != -1)) {
            ToggleSelection(pFrontend);
            if (pFrontend->items[gFrontend_selected_item_index].field_0xc == 1) {
                gFrontend_leave_current_menu = 1;
            }
            next_menu = pFrontend->items[gFrontend_selected_item_index].menuInfo;
            if (next_menu == (tFrontend_spec*)1) {
                going_back = 1;
                next_menu = pFrontend->previous;
            } else {
                going_back = 0;
            }
            if (pFrontend->items[gFrontend_selected_item_index].action != NULL) {
                if (next_menu == NULL && pFrontend->items[gFrontend_selected_item_index].action != temp) {
                    Generic_EventEffect();
                }
                result = pFrontend->items[gFrontend_selected_item_index].action(pFrontend);
            } else {
                result = pFrontend->items[original_item].field_0xc;
            }
            if (result == 4) {
                return 0;
            }
            if (next_menu != NULL) {
                if (!going_back) {
                    Generic_LinkInEffect();
                } else {
                    Generic_LinkOutEffect();
                }
                gCurrent_frontend_spec->default_item = gFrontend_selected_item_index;
                for (i = 0; i < gCurrent_frontend_spec->count_scrollers; i++) {
                    gCurrent_frontend_spec->scrollers[i].indexOfItemAtTop = gCurrent_frontend_spec->scrollers[i].indexTopItem;
                }
                FRONTEND_DestroyMenu(pFrontend);
                gCurrent_frontend_spec = next_menu;
                FRONTEND_CreateMenu(next_menu);
                if (gCurrent_frontend_spec != pFrontend->previous) {
                    gCurrent_frontend_spec->previous = pFrontend;
                }
#ifdef REC2_HW
                Morph_Initialise(pFrontend, gCurrent_frontend_spec);
#endif
                if (gCurrent_frontend_spec == &gFrontend_QUIT) {
                    gFrontend_selected_item_index = 0;
                } else {
                    gFrontend_selected_item_index = gCurrent_frontend_spec->default_item;
                }
                for (i = 0; i < gCurrent_frontend_spec->count_scrollers; i++) {
                    gCurrent_frontend_spec->scrollers[i].indexTopItem = gCurrent_frontend_spec->scrollers[i].indexOfItemAtTop;
                }
                UpdateScrollPositions(gCurrent_frontend_spec);
                return result;
            }
            if (going_back) {
                return 1;
            } else {
                return result;
            }
        }
    }
    ServiceGame();
    if (gFrontend_leave_current_menu) {
        return 1;
    } else {
        return 0;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004b4020
void C2_HOOK_FASTCALL StripControls(char* pStr) {
    int i;
    int len;

    len = strlen(pStr);
    for (i = 0; i < len; i++) {
        if ((tU8)pStr[i] < 0x20 /* ' ' */) {
#ifdef REC2_FIX_BUGS
            memmove(&pStr[i], &pStr[i + 1], (len - i) * sizeof(char));
#else
            memcpy(&pStr[i], &pStr[i + 1], (len - i) * sizeof(char));
#endif
            len--;
#ifdef REC2_FIX_BUGS
            /* correctly handle stripping consecutive control characters */
            i--;
#endif
        }
    }
}

inline void C2_HOOK_FASTCALL BackupKeyMappings(void) {
    int i;

    C2_HOOK_BUG_ON(REC2_ASIZE(gBackup_key_mappings) != 4);
    C2_HOOK_BUG_ON(sizeof(gKey_mapping) != 4 * 77);

    gOrig_key_map_index = gKey_map_index;
    for (i = 0; i < (int)REC2_ASIZE(gBackup_key_mappings); i++) {
        gKey_map_index = i;
        LoadKeyMapping();
        memcpy(gBackup_key_mappings[i], gKey_mapping, sizeof(gKey_mapping));
    }
    gKey_map_index = gOrig_key_map_index;
    memcpy(gKey_mapping, gBackup_key_mappings[gKey_map_index], sizeof(gKey_mapping));
}

inline void C2_HOOK_FASTCALL LoadKeyNames(void) {
    int i;
    FILE* f;
    tPath_name the_path;
    char s[256];

    PathCat(the_path, gApplication_path, "KEYNAMES.TXT");
    f = DRfopen(the_path, "rt");
    if (f == NULL) {
        FatalError(kFatalError_CantOpenKeyNamesFile);
    }
    for (i = 0; i < (int)REC2_ASIZE(gKey_names); i++) {
        PFfgets(s, sizeof(s), f);
        StripControls(s);
        gKey_names[i] = BrMemAllocate(strlen(s) + 1, kMem_misc);
        strcpy(gKey_names[i], s);
    }
    PFfclose(f);
}

void C2_HOOK_FASTCALL DisposeKeyNames(void) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gKey_names); i++) {
        BrMemFree(gKey_names[i]);
    }
}

// FUNCTION: CARMA2_HW 0x00487e10
// FUNCTION: CARMA2_SW 0x00484f40
// FUNCTION: CARMA2_CHEAT 0x004881f0
void C2_HOOK_FASTCALL LoadKeyMapping(void) {
    FILE* f;
    tPath_name the_path;
    int i;

    PathCat(the_path, gApplication_path, "KEYMAP_X.TXT");
    the_path[strlen(the_path) - 5] = '0' + gKey_map_index;
    f = DRfopen(the_path, "rt");
    if (f == NULL) {
        FatalError(kFatalError_CouldNotOpenKeyMapFile);
    }

    for (i = 0; i < (int)REC2_ASIZE(gKey_mapping); i++) {
        fscanf(f, "%d", &gKey_mapping[i]);
    }
    PFfclose(f);
}

void C2_HOOK_FASTCALL SaveKeyMapping(void) {
    FILE* f;
    tPath_name the_path;
    int i;

    PathCat(the_path, gApplication_path, "KEYMAP_X.TXT");
    the_path[strlen(the_path) - 5] = '0' + gKey_map_index;
    PDFileUnlock(the_path);
    f = DRfopen(the_path, "wb");
    if (f == NULL) {
        FatalError(kFatalError_CouldNotOpenKeyMapFile);
    }
    for (i = 0; i < (int)REC2_ASIZE(gKey_mapping); i++) {
        fprintf(f, "%d", gKey_mapping[i]);
        fputc('\r', f);
        fputc('\n', f);
    }
    PFfclose(f);
}

void C2_HOOK_FASTCALL ChengeKeyMapIndex(int pIndex) {

    SaveKeyMapping();
    gKey_map_index = pIndex;
    LoadKeyMapping();
}

// FUNCTION: CARMA2_HW 0x004720e0
// FUNCTION: CARMA2_SW 0x00471670
// FUNCTION: CARMA2_CHEAT 0x00472470
void C2_HOOK_FASTCALL RefreshScrollSet(tFrontend_spec* pFrontend) {
    int i;

    for (i = 0; i < gControls_scroller.range_length; i++) {

        strcpy(pFrontend->items[43 + i].text, GetMiscString(i + 140 + gControls_scroller.field_0x8));
        strcpy(pFrontend->items[53 + i].text, gKey_names[gKey_mapping[gControls_frontend_to_key_mapping_lut[i + gControls_scroller.field_0x8]] + 2]);
    }
    if (gControls_scroller.field_0x8) {
        pFrontend->items[63].visible = 1;
    } else {
        pFrontend->items[63].visible = 0;
    }
    if (gControls_scroller.field_0x8 == gControls_scroller.field_0x0 - gControls_scroller.range_length) {
        pFrontend->items[64].visible = 0;
    } else {
        pFrontend->items[64].visible = 1;
    }

    FuckWithWidths(pFrontend);
}

inline int C2_HOOK_FASTCALL DetermineKeyArrayIndex(void) {
    int index;

    index = gFrontend_selected_item_index;
    if (gFrontend_selected_item_index >= 53) {
        index = gFrontend_selected_item_index - 10;
    }
    return index - 43 + gControls_scroller.field_0x8;
}

inline void C2_HOOK_FASTCALL Joystick_BackupSettings(void) {

    gOrig_joystick_index = gJoystick_index;
    gJoystick_index = 0;
    gOriginal_joystick_x = GetJoystickX();
    gOriginal_joystick_y = GetJoystickY();
    gOriginal_joystick_fbb = GetJoystickFBBGain();
    gOriginal_joystick_dpad = PDIsJoystickDPadEnabled();
    gJoystick_index = gOrig_joystick_index;
}

// FUNCTION: CARMA2_HW 0x004721e0
// FUNCTION: CARMA2_SW 0x00471770
// FUNCTION: CARMA2_CHEAT 0x00472570
int C2_HOOK_FASTCALL Controls_JoystickToggle(tFrontend_spec* pFrontend) {

    if (gFrontend_selected_item_index == 10) {
        EnableJoysticks();
    } else {
        DisableJoysticks();
    }
    DisplayJoystickSettings(pFrontend);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00472400
// FUNCTION: CARMA2_SW 0x00471990
// FUNCTION: CARMA2_CHEAT 0x00472790
int C2_HOOK_FASTCALL Controls_JoystickDpadToggle(tFrontend_spec* pFrontend) {

    if (gFrontend_selected_item_index == 36) {
        SetJoystickDPadEnabled(1);
    } else {
        SetJoystickDPadEnabled(0);
    }
    DisplayJoystickSettings(pFrontend);
    return 0;
}

// FUNCTION: CARMA2_HW 0x004729d0
// FUNCTION: CARMA2_SW 0x00471f60
// FUNCTION: CARMA2_CHEAT 0x00472d60
void C2_HOOK_FASTCALL Slider_XProc(tFrontend_slider* pSlider) {

    SetJoystickX((pSlider->field_0x18 - pSlider->field_0x14) * pSlider->value);
}

// FUNCTION: CARMA2_HW 0x004729f0
// FUNCTION: CARMA2_SW 0x00471f80
// FUNCTION: CARMA2_CHEAT 0x00472d80
void C2_HOOK_FASTCALL Slider_YProc(tFrontend_slider* pSlider) {

    SetJoystickY((pSlider->field_0x18 - pSlider->field_0x14) * pSlider->value);
}

// FUNCTION: CARMA2_HW 0x00472a10
// FUNCTION: CARMA2_SW 0x00471fa0
// FUNCTION: CARMA2_CHEAT 0x00472da0
void C2_HOOK_FASTCALL Slider_ForceProc(tFrontend_slider* pSlider) {

    SetJoystickFFBGain((int)(pSlider->value * 100.0));
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00472210
// FUNCTION: CARMA2_SW 0x004717a0
// FUNCTION: CARMA2_CHEAT 0x004725a0
void C2_HOOK_FASTCALL DisplayJoystickSettings(tFrontend_spec *pFrontend) {
    float x;

    C2_HOOK_BUG_ON(REC2_ASIZE(gFrontend_controls_indices) != 15);

    if (gJoystick_index == -1) {
        int i;

        pFrontend->items[10].unlitFont = 0;
        pFrontend->items[10].highFont = 0;
        pFrontend->items[11].unlitFont = 1;
        pFrontend->items[11].highFont = 1;
        gControls_slider_1.flags = 1;
        gControls_slider_2.flags = 1;
        gControls_slider_3.flags = 1;

        for (i = 0; i < 3; i++) {
            pFrontend->items[ 1 + i].enabled = kFrontendItemEnabled_disabled;
            pFrontend->items[ 4 + i].enabled = kFrontendItemEnabled_disabled;
            pFrontend->items[ 7 + i].enabled = kFrontendItemEnabled_disabled;
            pFrontend->items[14 + i].enabled = kFrontendItemEnabled_disabled;
            pFrontend->items[19 + i].enabled = kFrontendItemEnabled_disabled;
            pFrontend->items[23 + i].enabled = kFrontendItemEnabled_disabled;
        }
        for (i = 0; i < (int)REC2_ASIZE(gFrontend_controls_indices); i++) {

            pFrontend->items[gFrontend_controls_indices[i]].enabled = kFrontendItemEnabled_disabled;
        }
        pFrontend->items[36].enabled = kFrontendItemEnabled_disabled;
        pFrontend->items[37].enabled = kFrontendItemEnabled_disabled;
    } else {
        int i;

        pFrontend->items[10].unlitFont = 1;
        pFrontend->items[10].highFont = 1;
        pFrontend->items[11].unlitFont = 0;
        pFrontend->items[11].highFont = 0;
        gControls_slider_1.flags = 0;
        gControls_slider_2.flags = 0;
        gControls_slider_3.flags = 0;

        for (i = 0; i < 3; i++) {
            pFrontend->items[ 1 + i].enabled = kFrontendItemEnabled_enabled;
            pFrontend->items[ 4 + i].enabled = kFrontendItemEnabled_enabled;
            pFrontend->items[ 7 + i].enabled = kFrontendItemEnabled_enabled;
            pFrontend->items[14 + i].enabled = kFrontendItemEnabled_enabled;
            pFrontend->items[19 + i].enabled = kFrontendItemEnabled_enabled;
            pFrontend->items[23 + i].enabled = kFrontendItemEnabled_enabled;
        }
        for (i = 0; i < (int)REC2_ASIZE(gFrontend_controls_indices); i++) {

            pFrontend->items[gFrontend_controls_indices[i]].enabled = kFrontendItemEnabled_enabled;
        }
        pFrontend->items[36].enabled = kFrontendItemEnabled_enabled;
        pFrontend->items[37].enabled = kFrontendItemEnabled_enabled;
    }

    x = GetJoystickX();
    gControls_slider_1.value = x / (gControls_slider_1.field_0x18 - gControls_slider_1.field_0x14) + gControls_slider_1.field_0x14;
    x = GetJoystickY();
    gControls_slider_2.value = x / (gControls_slider_2.field_0x18 - gControls_slider_2.field_0x14) + gControls_slider_2.field_0x14;
    gControls_slider_3.value = (float)(GetJoystickFBBGain() / 100.0);
    if (PDIsJoystickDPadEnabled()) {
        pFrontend->items[36].unlitFont = 1;
        pFrontend->items[36].highFont = 1;
        pFrontend->items[37].unlitFont = 0;
        pFrontend->items[37].highFont = 0;
    } else {
        pFrontend->items[36].unlitFont = 0;
        pFrontend->items[36].highFont = 0;
        pFrontend->items[37].unlitFont = 1;
        pFrontend->items[37].highFont = 1;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// SaveAllJoystickData

// FUNCTION: CARMA2_HW 0x00472440
// FUNCTION: CARMA2_SW 0x004719d0
// FUNCTION: CARMA2_CHEAT 0x004727d0
int C2_HOOK_FASTCALL Controls_SwitchKeymapSet(tFrontend_spec* pFrontend) {

    ChengeKeyMapIndex(gFrontend_selected_item_index - 39);
    SelectThisItemIn(pFrontend, 2, gKey_map_index + 39);
    RefreshScrollSet(pFrontend);
    FuckWithWidths(pFrontend);
    return 0;
}

// FUNCTION: CARMA2_HW 0x004725a0
// FUNCTION: CARMA2_SW 0x00471b30
// FUNCTION: CARMA2_CHEAT 0x00472930
int C2_HOOK_FASTCALL Controls_KeyUp(tFrontend_spec* pFrontend) {

    if (gControls_scroller.field_0x8 != 0) {
        gControls_scroller.field_0x8 -= 1;
        RefreshScrollSet(pFrontend);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004725c0
// FUNCTION: CARMA2_SW 0x00471b50
// FUNCTION: CARMA2_CHEAT 0x00472950
int C2_HOOK_FASTCALL Controls_KeyDown(tFrontend_spec* pFrontend) {

    if (gControls_scroller.field_0x8 < gControls_scroller.field_0x0 - gControls_scroller.range_length) {
        gControls_scroller.field_0x8 += 1;
        RefreshScrollSet(pFrontend);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004725f0
// FUNCTION: CARMA2_SW 0x00471b80
// FUNCTION: CARMA2_CHEAT 0x00472980
int C2_HOOK_FASTCALL Controls_Infunc(tFrontend_spec* pFrontend) {

    Generic_Infunc(pFrontend);
    LoadKeyNames();
    gFrontend_controls_count_keys = REC2_ASIZE(gControls_frontend_to_key_mapping_lut);
    BackupKeyMappings();
    Joystick_BackupSettings();
    SelectThisItemIn(pFrontend, 1, 39 + gKey_map_index);

    gControls_scroller.field_0x0 = gFrontend_controls_count_keys;
    gControls_scroller.range_length = 10;
    gControls_scroller.field_0x8 = 0;
    gControls_scroller.count_ranges = 2;
    gControls_scroller.range_starts[0] = 43;
    gControls_scroller.range_starts[1] = 53;
    gControls_scroller.next = NULL;
    gConnected_items = &gControls_scroller;

    gControls_slider_1.flags = 0;
    gControls_slider_1.itemid_left_reference = 14;
    gControls_slider_1.itemid_start = 1;
    gControls_slider_1.width = 236;
    gControls_slider_1.callback = Slider_XProc;
    gControls_slider_1.field_0x14 = 0.f;
    gControls_slider_1.field_0x18 = 2.f;

    gControls_slider_2.flags = 0;
    gControls_slider_2.itemid_left_reference = 19;
    gControls_slider_2.itemid_start = 4;
    gControls_slider_2.width = 236;
    gControls_slider_2.callback = Slider_YProc;
    gControls_slider_2.field_0x14 = 0.f;
    gControls_slider_2.field_0x18 = 2.f;

    gControls_slider_3.flags = 0;
    gControls_slider_3.itemid_left_reference = 23;
    gControls_slider_3.itemid_start = 7;
    gControls_slider_3.width = 236;
    gControls_slider_3.callback = Slider_ForceProc;
    gControls_slider_3.field_0x14 = 0.f;
    gControls_slider_3.field_0x18 = 1.f;

    gControls_slider_1.next = &gControls_slider_2;
    gControls_slider_2.next = &gControls_slider_3;
    gControls_slider_3.next = NULL;
    gCurrent_frontend_scrollbars = &gControls_slider_1;
    DisplayJoystickSettings(pFrontend);
    RefreshScrollSet(pFrontend);
    return 1;
}

// FUNCTION: CARMA2_HW 0x00472a30
// FUNCTION: CARMA2_SW 0x00471fc0
// FUNCTION: CARMA2_CHEAT 0x00472dc0
int C2_HOOK_FASTCALL Controls_Outfunc(tFrontend_spec* pFrontend) {

    Generic_Outfunc(pFrontend);
    DisposeKeyNames();
    SaveKeyMapping();
    return 1;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00472b00
// FUNCTION: CARMA2_SW 0x00472090
// FUNCTION: CARMA2_CHEAT 0x00472e90
int C2_HOOK_FASTCALL Controls_SlotActivated(tFrontend_spec* pFrontend) {
    int key_array_index;
    float dy;
    int match;
    int key;
    int i;
    int j;

    key_array_index = DetermineKeyArrayIndex();
    CyclePollKeys();
    PollKeys();
    WaitForNoKeys();
    pFrontend->items[0].visible = 1;
    dy = (float)(17 * (key_array_index - gControls_scroller.field_0x8));
    gFrontend_brender_items[0].model->vertices[0].p.v[1] = gFrontend_brender_items[0].model->vertices[3].p.v[1] = -(pFrontend->items[0].y + dy);
    gFrontend_brender_items[0].model->vertices[1].p.v[1] = gFrontend_brender_items[0].model->vertices[2].p.v[1] = -(pFrontend->items[0].y + dy + 20.0f);
    BrModelUpdate(gFrontend_brender_items[0].model, BR_MODU_VERTEX_POSITIONS);
    match = -1;
    for (;;) {
        FRONTEND_Redraw();
        key = PDAnyKeyDown();
        if (key != -1 && key != 63) {
            for (i = 28; i <= 76; i++) {
                if (gKey_mapping[i] == key && i != gControls_frontend_to_key_mapping_lut[key_array_index]) {
                    for (j = 0; j < gFrontend_controls_count_keys; j++) {
                        if (gControls_frontend_to_key_mapping_lut[j] == i) {
                            gKey_mapping[i] = -2;
                            match = j;
                            break;
                        }
                    }
                    if (match < 0) {
                        DRS3StartSound(gEffects_outlet, eSoundId_CantAffordPart);
                        key = -1;
                        break;
                    }
                }
            }
        }
        CyclePollKeys();
        PollKeys();
        ServiceGame();
        if (key != -1 || EitherMouseButtonDown()) {
            pFrontend->items[0].visible = 0;
            DRS3StartSound(gEffects_outlet, eSoundId_Done);
            WaitForNoKeys();
            if (key != 63 && key != -1) {
                gKey_mapping[gControls_frontend_to_key_mapping_lut[key_array_index]] = key;
            }
            RefreshScrollSet(pFrontend);
            return 0;
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x00472d80
// FUNCTION: CARMA2_SW 0x004722f0
// FUNCTION: CARMA2_CHEAT 0x00473120
int C2_HOOK_FASTCALL Controls_Ok(tFrontend_spec* pFrontend) {
    int i;
    int prev_item;

    C2_HOOK_BUG_ON(REC2_ASIZE(gKey_mapping) != 77);

    gINT_00688748 = -1;
    WaitForNoKeys();
    for (i = 28; i <= (int)REC2_ASIZE(gKey_mapping) - 1; i++) {
        if (gKey_mapping[i] == -2) {
            gINT_00688748 = i;
            break;
        }
    }
    if (gJoystick_index == -1) {
        for (i = 28; i <= (int)REC2_ASIZE(gKey_mapping) - 1; i++) {
            if (gKey_mapping[i] >= 107 && gKey_mapping[i] < 139) {
                gINT_00688748 = i;
            } else if (gKey_mapping[i] >= 139 && gKey_mapping[i] < 143) {
                gINT_00688748 = i;
            }
        }
    }
    if (gINT_00688748 != -1) {
        for (i = 0; i < gFrontend_controls_count_keys; i++) {
            if (gControls_frontend_to_key_mapping_lut[i] == gINT_00688748) {
                break;
            }
        }
        ScrollSet_DisplayEntry(&gControls_scroller, i);
        RefreshScrollSet(pFrontend);
        prev_item = gFrontend_selected_item_index;
        i = ScrollSet_GetItem(&gControls_scroller, i);
        gFrontend_selected_item_index = i;
        if (i == -1) {
            PDFatalError("Screwed up in Controls_Ok().");
            return 0;
        }
        Controls_SlotActivated(pFrontend);
        gFrontend_selected_item_index = prev_item;
        return 4;
    }
    SaveJoystickPreferences();
    return 0;
}

inline void C2_HOOK_FASTCALL DisplayNetworkOptions(tFrontend_spec* pFrontend) {

    if (gFrontend_net_options.show_players_on_map) {
        SelectThisItemIn(pFrontend, 1, 2);
    } else {
        SelectThisItemIn(pFrontend, 1, 3);
    }
    if (gFrontend_net_options.powerup_respawn) {
        SelectThisItemIn(pFrontend, 2, 5);
    } else {
        SelectThisItemIn(pFrontend, 2, 6);
    }
    if (gFrontend_net_options.open_game) {
        SelectThisItemIn(pFrontend, 3, 8);
    } else {
        SelectThisItemIn(pFrontend, 3, 9);
    }
    if (gFrontend_net_options.grid_start) {
        SelectThisItemIn(pFrontend, 4, 11);
    } else {
        SelectThisItemIn(pFrontend, 4, 12);
    }
    switch (gFrontend_net_options.race_sequence_type) {
    case eNet_sequence_sequential:
        SelectThisItemIn(pFrontend, 5, 14);
        break;
    case eNet_sequence_random:
        SelectThisItemIn(pFrontend, 5, 15);
        break;
    }
    if (gFrontend_net_options.random_car_choice) {
        SelectThisItemIn(pFrontend, 6, 17);
    } else {
        SelectThisItemIn(pFrontend, 6, 18);
    }
    switch (gFrontend_net_options.car_choice) {
    case eNet_car_eagle:
        SelectThisItemIn(pFrontend, 7, 20);
        break;
    case eNet_car_novelty:
        SelectThisItemIn(pFrontend, 7, 21);
        break;
    case eNet_car_all:
        SelectThisItemIn(pFrontend, 7, 22);
        break;
    }
    sprintf(pFrontend->items[24].text, "%i", gFrontend_net_options.starting_credits);
    switch (gFrontend_game_type) {
    case eNet_game_type_1:
        pFrontend->items[25].stringId = eInterfaceString_target_kills;
        break;
    case eNet_game_type_5:
        pFrontend->items[25].stringId = eInterfaceString_target_laps;
        break;
    case eNet_game_type_foxy:
        pFrontend->items[25].stringId = eInterfaceString_target_time;
        break;
    case eNet_game_type_fight_to_death:
    case eNet_game_type_2:
    case eNet_game_type_checkpoint:
    case eNet_game_type_4:
    case eNet_game_type_6:
        pFrontend->items[25].stringId = eInterfaceString_target_none;
        break;
    }
    pFrontend->items[25].enabled = kFrontendItemEnabled_enabled;
    pFrontend->items[26].enabled = kFrontendItemEnabled_enabled;
    pFrontend->items[30].enabled = kFrontendItemEnabled_enabled;
    pFrontend->items[29].enabled = kFrontendItemEnabled_enabled;
    switch (gFrontend_game_type) {
    case eNet_game_type_1:
    case eNet_game_type_5:
        sprintf(pFrontend->items[26].text, "%i", gFrontend_net_options.starting_target);
        break;
    case eNet_game_type_foxy:
        {
            int seconds = gFrontend_net_options.starting_target / 1000;
            int hours = seconds / 3600;
            int minutes = (seconds / 60) % 60;

            seconds %= 60;
            if (hours != 0) {
                sprintf(pFrontend->items[26].text, "%02i:%02i:%02i", hours, minutes, seconds);
            } else {
                sprintf(pFrontend->items[26].text, "%02i:%02i", minutes, seconds);
            }
        }
        break;
    case eNet_game_type_fight_to_death:
    case eNet_game_type_2:
    case eNet_game_type_checkpoint:
    case eNet_game_type_4:
    case eNet_game_type_6:
        pFrontend->items[25].enabled = kFrontendItemEnabled_disabled;
        pFrontend->items[26].enabled = kFrontendItemEnabled_disabled;
        pFrontend->items[30].enabled = kFrontendItemEnabled_disabled;
        pFrontend->items[29].enabled = kFrontendItemEnabled_disabled;
        strcpy(pFrontend->items[26].text, "----");
        break;
    }
    FuckWithWidths(pFrontend);
}

void C2_HOOK_FASTCALL BackupNetworkOptions(void) {

    gFrontend_backup_net_options = gFrontend_net_options;
}

inline void C2_HOOK_FASTCALL RestoreNetworkOptions(void) {

    C2_HOOK_BUG_ON(sizeof(tNet_game_options) != 0x30);

    gFrontend_net_options = gFrontend_backup_net_options;
}

// FUNCTION: CARMA2_HW 0x00472ed0
// FUNCTION: CARMA2_SW 0x00472440
// FUNCTION: CARMA2_CHEAT 0x00473270
int C2_HOOK_FASTCALL NetOptions_Infunc(tFrontend_spec* pFrontend) {

    C2_HOOK_BUG_ON(sizeof(tNet_game_options) != 0x30);

    Generic_Infunc(pFrontend);
    DisplayNetworkOptions(pFrontend);
    BackupNetworkOptions();
    gUNK_006886e8.field_0x0 = 24;
    gUNK_006886e8.field_0x4 = 28;
    gUNK_006886e8.field_0x8 = 27;
    gUNK_006883b0.field_0x0 = 26;
    gUNK_006883b0.field_0x4 = 30;
    gUNK_006883b0.field_0x8 = 29;
    gUNK_006886e8.next = &gUNK_006883b0;
    gUNK_006883b0.next = NULL;
    gPTR_00686508 = &gUNK_006886e8;
    return 0;
}

// FUNCTION: CARMA2_HW 0x00473210
// FUNCTION: CARMA2_SW 0x00472780
// FUNCTION: CARMA2_CHEAT 0x004735b0
int C2_HOOK_FASTCALL NetOptions_Outfunc(tFrontend_spec* pFrontend) {
    return 0;
}

// FUNCTION: CARMA2_HW 0x00473220
// FUNCTION: CARMA2_SW 0x00472790
// FUNCTION: CARMA2_CHEAT 0x004735c0
int C2_HOOK_FASTCALL NetOptions_CreditsRoller(tFrontend_spec* pFrontend) {

    gFrontend_net_current_roll = PDGetTotalTime();
    if ((int)(gFrontend_net_current_roll - gFrontend_net_last_roll) >= 300) {
        gFrontend_net_last_roll = gFrontend_net_current_roll;
        if (gFrontend_selected_item_index == 28) {
            gFrontend_net_options.starting_credits += 1000;
        } else if (gFrontend_selected_item_index == 27) {
            gFrontend_net_options.starting_credits -= 1000;
        }
        if (gFrontend_net_options.starting_credits < 0) {
            gFrontend_net_options.starting_credits = 0;
        } else if (gFrontend_net_options.starting_credits > 500000) {
            gFrontend_net_options.starting_credits = 500000;
        }
        sprintf(pFrontend->items[24].text, "%i", gFrontend_net_options.starting_credits);
        FuckWithWidths(pFrontend);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004732b0
// FUNCTION: CARMA2_SW 0x00472820
// FUNCTION: CARMA2_CHEAT 0x00473650
int C2_HOOK_FASTCALL NetOptions_TargetRoller(tFrontend_spec* pFrontend) {
    int increment;
    int minimum;
    int maximum;

    gFrontend_net_current_roll = PDGetTotalTime();
    if ((int)(gFrontend_net_current_roll - gFrontend_net_last_roll) >= 300) {
        gFrontend_net_last_roll = gFrontend_net_current_roll;
        switch (gFrontend_game_type) {
        case eNet_game_type_1:
            increment = 1;
            minimum = 1;
            maximum = 64;
            break;
        case eNet_game_type_5:
            increment = 1;
            minimum = 1;
            maximum = 100;
            break;
        case eNet_game_type_foxy:
            increment = 30 * 1000;
            minimum = 30 * 1000;
            maximum = 2 * 60 * 60 * 1000;
            break;
        default:
            return 0;
        }
        if (gFrontend_selected_item_index == 30) {
            gFrontend_net_options.starting_target += increment;
        } else if (gFrontend_selected_item_index == 29) {
            gFrontend_net_options.starting_target -= increment;
        }
        if (gFrontend_net_options.starting_target < minimum) {
            gFrontend_net_options.starting_target = minimum;
        } else if (gFrontend_net_options.starting_target > maximum) {
            gFrontend_net_options.starting_target = maximum;
        }
        switch (gFrontend_game_type) {
        case eNet_game_type_1:
        case eNet_game_type_5:
            sprintf(pFrontend->items[26].text, "%i", gFrontend_net_options.starting_target);
            break;
        case eNet_game_type_foxy:
            {
                int seconds = gFrontend_net_options.starting_target / 1000;
                int hours = seconds / 3600;
                int minutes = (seconds / 60) % 60;
                int secs = seconds % 60;
                if (hours != 0) {
                    sprintf(pFrontend->items[26].text, "%02i:%02i:%02i", hours, minutes, secs);
                } else {
                    sprintf(pFrontend->items[26].text, "%02i:%02i", minutes, secs);
                }
            }
            break;
        case eNet_game_type_fight_to_death:
        case eNet_game_type_2:
        case eNet_game_type_checkpoint:
        case eNet_game_type_4:
        case eNet_game_type_6:
            strcpy(pFrontend->items[26].text, "----");
            break;
        }
        FuckWithWidths(pFrontend);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00473470
// FUNCTION: CARMA2_SW 0x004729e0
// FUNCTION: CARMA2_CHEAT 0x00473810
int C2_HOOK_FASTCALL NetOptions_Ok(tFrontend_spec* pFrontend) {

    if (WhichItemIsSelectedIn(pFrontend, 1) - 2 == 0) {
        gFrontend_net_options.show_players_on_map = 1;
    } else {
        gFrontend_net_options.show_players_on_map = 0;
    }
    if (WhichItemIsSelectedIn(pFrontend, 2) - 5 == 0) {
        gFrontend_net_options.powerup_respawn = 1;
    } else {
        gFrontend_net_options.powerup_respawn = 0;
    }
    if (WhichItemIsSelectedIn(pFrontend, 3) - 8 == 0) {
        gFrontend_net_options.open_game = 1;
    } else {
        gFrontend_net_options.open_game = 0;
    }
    if (WhichItemIsSelectedIn(pFrontend, 4) - 11 == 0) {
        gFrontend_net_options.grid_start = 1;
    } else {
        gFrontend_net_options.grid_start = 0;
    }
    if (WhichItemIsSelectedIn(pFrontend, 6) - 17 == 0) {
        gFrontend_net_options.random_car_choice = 1;
    } else {
        gFrontend_net_options.random_car_choice = 0;
    }
    gFrontend_net_options.race_sequence_type = WhichItemIsSelectedIn(pFrontend, 5) - 14;
    gFrontend_net_options.car_choice = WhichItemIsSelectedIn(pFrontend, 7) - 20;
    gNet_settings[0] = gFrontend_net_options;
    gNet_settings[gNet_last_game_type + 1] = gFrontend_net_options;
    SaveOptions();
    return 0;
}

// FUNCTION: CARMA2_HW 0x00473550
// FUNCTION: CARMA2_SW 0x00472ac0
// FUNCTION: CARMA2_CHEAT 0x004738f0
int C2_HOOK_FASTCALL NetOptions_Cancel(tFrontend_spec* pFrontend) {

    RestoreNetworkOptions();
    return 0;
}

void C2_HOOK_FASTCALL CheckPlayersAreResponding2(tU32 pDeadline) {
    tU32 now;
    tNet_message* message;
    int i;

    now = PDGetTotalTime();
    for (i = 0; i < gNumber_of_net_players; i++) {
        if (i != gThis_net_player_index && now - gNet_players[i].last_heard_from_him > pDeadline) {
            gNet_players[i].player_status = ePlayer_status_not_responding;
        }
    }
    if (gNet_mode == eNet_mode_client && gLast_host_query == 0) {
        message = NetBuildGuaranteedMessage(eNet_message_chunk_type_netsynch, 0);
        NetGuaranteedSendMessageToHost(gCurrent_net_game, message, NULL);
        gLast_host_query = now;
    }
}

// FUNCTION: CARMA2_HW 0x004e2c30
// FUNCTION: CARMA2_SW 0x004defb0
// FUNCTION: CARMA2_CHEAT 0x004e87c0
void C2_HOOK_FASTCALL CheckPlayersAreResponding(void) {

    CheckPlayersAreResponding2(20000);
}

inline void C2_HOOK_FASTCALL MungePlayers(tFrontend_spec* pFrontend) {
    int i;
    int count_ready;

    count_ready = 0;
    CheckPlayersAreResponding2(60000);
    NetPlayerStatusChanged(ePlayer_status_ready);
    for (i = 0; i < gNumber_of_net_players; i++) {
        pFrontend->items[2 + i].visible = 1;
        pFrontend->items[14 + i].visible = 1;
        pFrontend->items[2 + i].enabled = kFrontendItemEnabled_default;
        pFrontend->items[14 + i].enabled = kFrontendItemEnabled_default;
        if (!gNet_players[i].host) {
            strcpy(pFrontend->items[2 + i].text, gNet_players[i].player_name);
        } else {
            sprintf(pFrontend->items[2 + i].text, "%s (%s)", gNet_players[i].player_name, IString_Get(154));
        }
        if (gNet_players[i].player_status == ePlayer_status_ready) {
            count_ready += 1;
        }
    }
    for (i = gNumber_of_net_players; i < kMax_netplayers; i++) {
        pFrontend->items[2 + i].visible = 0;
        pFrontend->items[14 + i].visible = 0;
        pFrontend->items[2 + i].enabled = kFrontendItemEnabled_default;
        pFrontend->items[14 + i].enabled = kFrontendItemEnabled_default;
    }
    if (gNet_mode == eNet_mode_host
            && count_ready == gNumber_of_net_players
            && gNumber_of_net_players > 1
            && (!gNo_races_yet || gNumber_of_net_players == kMax_netplayers)) {
        SignalToStartRace();
        gStart_race_sent = 1;
    }
}

// FUNCTION: CARMA2_HW 0x00473570
// FUNCTION: CARMA2_SW 0x00472ae0
// FUNCTION: CARMA2_CHEAT 0x00473910
int C2_HOOK_FASTCALL NetSynchRaceStart2(tNet_synch_mode pMode) {
    if (pMode != eNet_synch_client) {
        if (gCurrent_net_game->status.stage == eNet_game_stage0) {
            gCurrent_net_game->status.stage = 1;
        }
        SetUpNetCarPositions();
        gNet_synch_start = PDGetTotalTime();
    }
    return eSO_continue;
}

inline void C2_HOOK_FASTCALL NetSync_Draw(tFrontend_spec* pFrontend) {
    int i;
    char s[128];

    for (i = 0; i < gNumber_of_net_players; i++) {
        DrawThisCarIconNow(gNet_players[i].car_index, 115, 99 + 26 * i);
        SolidPolyFontText(GetMiscString(eMiscString_player_status_start + gNet_players[i].player_status),
            520, 96 + 26 * i, pFrontend->items[2 + i].unlitFont, eJust_right, 1);
    }
    if (gNet_mode != eNet_mode_host) {
        sprintf(s, "...%s...", IString_Get(250));
        SolidPolyFontText(s, 320, 96 + 26 * gNumber_of_net_players, pFrontend->items[2].unlitFont, eJust_centre, 1);
    }
}

// FUNCTION: CARMA2_HW 0x004735a0
// FUNCTION: CARMA2_SW 0x00472b10
// FUNCTION: CARMA2_CHEAT 0x00473940
int C2_HOOK_FASTCALL NetSync_Start(tFrontend_spec* pFrontend) {

    if (gNumber_of_net_players <= 1) {
        return 0;
    }
    SignalToStartRace();
    gStart_race_sent = 1;
    gNo_races_yet = 0;
    return 1;
}

// FUNCTION: CARMA2_HW 0x004735d0
// FUNCTION: CARMA2_SW 0x00472b40
// FUNCTION: CARMA2_CHEAT 0x00473960
int C2_HOOK_FASTCALL NetSync_Abort(tFrontend_spec* pFrontend) {

    if (gProgram_state.racing || gNet_mode != eNet_mode_none) {
        if (gProgram_state.racing) {
            gAbandon_game = 1;
        }
        gProgram_state.prog_status = eProg_idling;
        gNo_current_game = 1;
    }
    return 1;
}

// FUNCTION: CARMA2_HW 0x00473610
// FUNCTION: CARMA2_SW 0x00472b80
// FUNCTION: CARMA2_CHEAT 0x004739a0
int C2_HOOK_FASTCALL NetSync_Infunc(tFrontend_spec* pFrontend) {
    int i;

    Generic_Infunc(pFrontend);
    CheckPlayersAreResponding2(60000);

    if (gFrontend_net_mode == eNet_mode_host) {
        if (gNo_races_yet) {
            NetSynchRaceStart2(eNet_synch_host_first);
        } else {
            NetSynchRaceStart2(eNet_synch_host_subsequent);
        }
    } else {
        NetSynchRaceStart2(eNet_synch_client);
    }
    for (i = 0; i < kMax_netplayers; i++) {
        pFrontend->items[2 + i].x = 160;
    }
    if (gCurrent_net_game->options.open_game) {
        sprintf(pFrontend->items[1].text, "%s: %s (%s)",
            GetMiscString(eMiscString_game_type),
            GetMiscString(eMiscString_network_type_start + gCurrent_net_game->type),
            GetMiscString(eMiscString_open));
    } else {
        sprintf(pFrontend->items[1].text, "%s: %s (%s)",
            GetMiscString(eMiscString_game_type),
            GetMiscString(eMiscString_network_type_start + gCurrent_net_game->type),
            GetMiscString(eMiscString_closed));
    }
    if (gNet_mode == eNet_mode_host) {
        if (gNo_races_yet) {
            pFrontend->items[26].enabled = kFrontendItemEnabled_enabled;
            pFrontend->items[26].visible = 1;
            pFrontend->items[27].enabled = kFrontendItemEnabled_enabled;
            pFrontend->items[27].visible = 1;
            pFrontend->items[26].stringId = eInterfaceString_car_colon;
            pFrontend->items[27].stringId = eInterfaceString_abort_race;
        } else {
            pFrontend->items[26].enabled = kFrontendItemEnabled_disabled;
            pFrontend->items[26].visible = 0;
            pFrontend->items[27].enabled = kFrontendItemEnabled_enabled;
            pFrontend->items[27].visible = 1;
            pFrontend->items[27].stringId = eInterfaceString_abort_race;
        }
    } else {
        pFrontend->items[26].enabled = kFrontendItemEnabled_disabled;
        pFrontend->items[26].visible = 0;
        pFrontend->items[27].enabled = kFrontendItemEnabled_enabled;
        pFrontend->items[27].visible = 1;
        pFrontend->items[27].stringId = eInterfaceString_closed;
    }
    FuckWithWidths(pFrontend);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00473870
// FUNCTION: CARMA2_SW 0x00472de0
// FUNCTION: CARMA2_CHEAT 0x00473c00
int C2_HOOK_FASTCALL NetSync_MenuHandler(tFrontend_spec* pFrontend) {
    int original_selected_index;
    int the_key;
    int mouse_button;
    int item_under_mouse;
    int mouse_x;
    int mouse_y;
    int result;
    int i;

    if (gProgram_state.prog_status == eProg_idling) {
        return 1;
    }
    original_selected_index = gFrontend_selected_item_index;
    gTyping_slot = -1;
    EdgeTriggerModeOn();
    KillSplashScreen();
    PollKeys();
    EdgeTriggerModeOff();
    the_key = PDAnyKeyDown();
    if (the_key != -1 && the_key != 4) {
        gMouse_in_use = 0;
        ResetInterfaceTimeout();
    }
    EdgeTriggerModeOn();
    mouse_button = 0;
    if (gMouse_in_use) {
        ResetInterfaceTimeout();
        GetMousePosition(&mouse_x, &mouse_y);
        mouse_button = EitherMouseButtonDown();
        item_under_mouse = GetItemAtMousePos(gCurrent_frontend_spec, mouse_x, mouse_y);
        if (item_under_mouse != -1) {
            gFrontend_selected_item_index = item_under_mouse;
        } else {
            gFrontend_selected_item_index = 99;
        }
    }
    if (PDKeyDown(72) || PDKeyDown(89)) {
        gFrontend_selected_item_index = FindPrevActiveItem(gCurrent_frontend_spec, gFrontend_selected_item_index);
        if (!gMouse_in_use
                && gFrontend_selected_item_index >= gCurrent_frontend_spec->scrollers[0].indexFirstScrollableItem
                && gFrontend_selected_item_index <= gCurrent_frontend_spec->scrollers[0].indexLastScrollableItem) {
            ToggleSelection(pFrontend);
            if (pFrontend->items[gFrontend_selected_item_index].action != NULL) {
                pFrontend->items[gFrontend_selected_item_index].action(pFrontend);
            }
        }
    }
    if (PDKeyDown(73) || PDKeyDown(83)) {
        if (gFrontend_selected_item_index < pFrontend->count_items - 1) {
            gFrontend_selected_item_index = FindNextActiveItem(gCurrent_frontend_spec, gFrontend_selected_item_index);
        } else {
            gFrontend_selected_item_index = -1;
            gFrontend_selected_item_index = FindNextActiveItem(gCurrent_frontend_spec, gFrontend_selected_item_index);
        }
        if (!gMouse_in_use
                && gFrontend_selected_item_index >= gCurrent_frontend_spec->scrollers[0].indexFirstScrollableItem
                && gFrontend_selected_item_index <= gCurrent_frontend_spec->scrollers[0].indexLastScrollableItem) {
            ToggleSelection(pFrontend);
            if (pFrontend->items[gFrontend_selected_item_index].action != NULL) {
                pFrontend->items[gFrontend_selected_item_index].action(pFrontend);
            }
        }
    }
    if (PDKeyDown(51) || PDKeyDown(52) || (mouse_button == 1 && item_under_mouse != -1)) {
        result = pFrontend->items[original_selected_index].field_0xc;
        ToggleSelection(pFrontend);
        if (pFrontend->items[gFrontend_selected_item_index].field_0xc == 2) {
            return 2;
        }
        if (pFrontend->items[gFrontend_selected_item_index].action != NULL) {
            result = pFrontend->items[gFrontend_selected_item_index].action(pFrontend);
        }
        if (pFrontend->items[gFrontend_selected_item_index].menuInfo != NULL) {
            gCurrent_frontend_spec->default_item = gFrontend_selected_item_index;
            for (i = 0; i < gCurrent_frontend_spec->count_scrollers; i++) {
                gCurrent_frontend_spec->scrollers[i].indexOfItemAtTop = gCurrent_frontend_spec->scrollers[i].indexTopItem;
            }
            FRONTEND_DestroyMenu(pFrontend);
            gCurrent_frontend_spec = pFrontend->items[gFrontend_selected_item_index].menuInfo;
            FRONTEND_CreateMenu(gCurrent_frontend_spec);
            if (gCurrent_frontend_spec != pFrontend->previous) {
                gCurrent_frontend_spec->previous = pFrontend;
            }
#ifdef REC2_HW
            Morph_Initialise(pFrontend, gCurrent_frontend_spec);
#endif
            if (gCurrent_frontend_spec == &gFrontend_QUIT) {
                gFrontend_selected_item_index = 0;
            } else {
                gFrontend_selected_item_index = gCurrent_frontend_spec->default_item;
            }
            for (i = 0; i < gCurrent_frontend_spec->count_scrollers; i++) {
                gCurrent_frontend_spec->scrollers[i].indexTopItem = gCurrent_frontend_spec->scrollers[i].indexOfItemAtTop;
            }
            UpdateScrollPositions(gCurrent_frontend_spec);
        }
        return result;
    }
    ServiceGame();
    MungePlayers(pFrontend);
    NetSync_Draw(pFrontend);
    FuckWithWidths(pFrontend);
    if (gFrontend_leave_current_menu || gStart_race_sent || gProgram_state.prog_status == eProg_game_starting) {
        return 1;
    } else {
        return 0;
    }
}

static void C2_HOOK_FASTCALL NetSummary_Draw(tFrontend_spec* pFrontend) {
    int i;
    int player_index;

    for (i = 0; i < gNumber_of_net_players; i++) {
        player_index = gPlayer_lookup_netsummary[i];
        pFrontend->items[player_index].visible = 1;
        pFrontend->items[12 + player_index].visible = 1;
        pFrontend->items[24 + player_index].visible = 1;
        pFrontend->items[36 + player_index].visible = 1;
        pFrontend->items[48 + player_index].visible = 1;
        pFrontend->items[65 + player_index].visible = 1;
        DrawThisCarIconNow(gNet_players[player_index].car_index, 88, 112 + 24 * i);
    }
    for (i = gNumber_of_net_players; i < kMax_netplayers; i++) {
        pFrontend->items[i].visible = 0;
        pFrontend->items[12 + i].visible = 0;
        pFrontend->items[24 + i].visible = 0;
        pFrontend->items[36 + i].visible = 0;
        pFrontend->items[48 + i].visible = 0;
        pFrontend->items[65 + i].visible = 0;
    }
}

// SortScores

// SortGameScores

// NetworkSummarySetup

// NetSummary_Infunc

// FUNCTION: CARMA2_HW 0x00474400
// FUNCTION: CARMA2_SW 0x00473960
// FUNCTION: CARMA2_CHEAT 0x00474780
int C2_HOOK_FASTCALL NetSummary_MenuHandler(tFrontend_spec* pFrontend) {
    int result;

    if (gFrontend_netsummary_first_iteration) {
        gFrontend_selected_item_index = 79;
        gFrontend_netsummary_first_iteration = 0;
    }
    if (gProgram_state.prog_status == eProg_idling) {
        return 1;
    }
    result = Generic_MenuHandler(pFrontend);
    NetSummary_Draw(pFrontend);
    return result;
}

void C2_HOOK_FASTCALL DisplayVolumeSettings(tFrontend_spec* pFrontend) {

#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'float ', possible loss of data
#endif
    gOptions_sound_slider.value = gProgram_state.effects_volume / 255.0;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
    if (gProgram_state.music_volume >= 128) {
        SelectThisItemIn(pFrontend, 1, 14);
    } else {
        SelectThisItemIn(pFrontend, 1, 15);
    }
}

// FUNCTION: CARMA2_HW 0x00474660
// FUNCTION: CARMA2_CHEAT 0x004749e0
void C2_HOOK_FASTCALL Slider_EffectsProc(tFrontend_slider* pSlider) {

    gProgram_state.effects_volume = (int)(255.0 * pSlider->value);
    SetSoundVolumes(0);
    DRS3StartSound(gEffects_outlet, eSoundId_LeftButton);
}

// FUNCTION: CARMA2_HW 0x00474530
// FUNCTION: CARMA2_CHEAT 0x004748b0
int C2_HOOK_FASTCALL Options_Infunc(tFrontend_spec* pFrontend) {

    Generic_Infunc(pFrontend);
    gOptions_sound_slider.flags = 0;
    gOptions_sound_slider.itemid_left_reference = 10;
    gOptions_sound_slider.itemid_start = 6;
    gOptions_sound_slider.width = 236;
    gOptions_sound_slider.callback = Slider_EffectsProc;
    gOptions_sound_slider.field_0x14 = 0.0f;
    gOptions_sound_slider.field_0x18 = 1.0f;
    gOptions_sound_slider.next = NULL;
    gCurrent_frontend_scrollbars = &gOptions_sound_slider;
    DisplayVolumeSettings(pFrontend);
    if (gProgram_state.racing) {
        pFrontend->items[0].enabled = kFrontendItemEnabled_enabled;
        pFrontend->items[1].enabled = kFrontendItemEnabled_enabled;
    } else {
        pFrontend->items[0].enabled = kFrontendItemEnabled_disabled;
        if (gProgram_state.field_0x2c) {
            pFrontend->items[1].enabled = kFrontendItemEnabled_enabled;
        } else {
            pFrontend->items[1].enabled = kFrontendItemEnabled_disabled;
        }
    }
    if (gNet_mode == eNet_mode_none) {
        pFrontend->items[4].enabled = kFrontendItemEnabled_enabled;
    } else {
        pFrontend->items[4].enabled = kFrontendItemEnabled_disabled;
    }
    return 1;
}

// FUNCTION: CARMA2_HW 0x00474690
// FUNCTION: CARMA2_CHEAT 0x00474a10
int C2_HOOK_FASTCALL Options_Outfunc(tFrontend_spec* pFrontend) {

    Generic_Outfunc(pFrontend);
    SaveOptions();
    return 1;
}

// FUNCTION: CARMA2_HW 0x004746a0
// FUNCTION: CARMA2_CHEAT 0x00474a20
int C2_HOOK_FASTCALL Options_MusicOn(tFrontend_spec* pFrontend) {

    gProgram_state.music_volume = 255;
    DisplayVolumeSettings(pFrontend);
    SetSoundVolumes(1);
    return 0;
}

// FUNCTION: CARMA2_HW 0x004746e0
// FUNCTION: CARMA2_CHEAT 0x00474a60
int C2_HOOK_FASTCALL Options_MusicOff(tFrontend_spec* pFrontend) {

    gProgram_state.music_volume = 0;
    DisplayVolumeSettings(pFrontend);
    SetSoundVolumes(1);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00474720
// FUNCTION: CARMA2_CHEAT 0x00474aa0
int C2_HOOK_FASTCALL Options_Ok(tFrontend_spec* pFrontend) {

    return 0;
}

// FUNCTION: CARMA2_HW 0x00474730
// FUNCTION: CARMA2_CHEAT 0x00474ab0
int C2_HOOK_FASTCALL Options_AbortRace(tFrontend_spec* pFrontend) {

    if (gProgram_state.racing) {
        gAbandon_game = 1;
        if (gNet_mode != eNet_mode_host) {
            gProgram_state.prog_status = eProg_idling;
        }
    }
    return 1;
}

// FUNCTION: CARMA2_HW 0x00474760
// FUNCTION: CARMA2_CHEAT 0x00474ae0
int C2_HOOK_FASTCALL Options_AbortGame(tFrontend_spec* pFrontend) {

    if (gProgram_state.racing || gNet_mode != eNet_mode_none) {
        if (gProgram_state.racing) {
            gAbandon_game = 1;
        }
        gProgram_state.prog_status = eProg_idling;
        gNo_current_game = 1;
        return 1;
    } else {
        gValid_stashed_save_game = gProgram_state.racing;
        ShutdownNetIfRequired();
        LoadRaces(gRace_list, &gNumber_of_races, -1);
        InitGame(gDev_initial_race);
        gFrontend_next_menu = kFrontend_menu_main;
        return 3;
    }
}

// FUNCTION: CARMA2_HW 0x004747d0
// FUNCTION: CARMA2_CHEAT 0x00474b50
int C2_HOOK_FASTCALL Options_Quit(tFrontend_spec* pFrontend) {

    PDInitJoysticks();
    QuitGame();
    return 2;
}

// FUNCTION: CARMA2_HW 0x004747e0
// FUNCTION: CARMA2_SW 0x00473d40
// FUNCTION: CARMA2_CHEAT 0x00474b60
int C2_HOOK_FASTCALL Graphics_Infunc(tFrontend_spec* pFrontend) {

    Generic_Infunc(pFrontend);
    GetGraphicsSettingsData(pFrontend);
    return 1;
}

// FUNCTION: CARMA2_HW 0x00474850
// FUNCTION: CARMA2_SW 0x00473db0
// FUNCTION: CARMA2_CHEAT 0x00474bd0
int C2_HOOK_FASTCALL Graphics_Outfunc(tFrontend_spec* pFrontend) {

    Generic_Outfunc(pFrontend);
    SetGraphicsSettingsData(pFrontend);
    return 1;
}

// FUNCTION: CARMA2_HW 0x00474860
// FUNCTION: CARMA2_CHEAT 0x00474be0
void C2_HOOK_FASTCALL FrontEndShowMouse(void) {

    gFrontend_suppress_mouse = 0;
}

// FUNCTION: CARMA2_HW 0x00474870
// FUNCTION: CARMA2_CHEAT 0x00474bf0
void C2_HOOK_FASTCALL FrontEndHideMouse(void) {

    gFrontend_suppress_mouse = 1;
}
