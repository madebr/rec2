/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "72-interface-newgame.h"

#include "72-interface-main.h"
#include "72-interface.h"


// GLOBAL: CARMA2_HW 0x005bf280
// GLOBAL: CARMA2_SW 0x005ba1b0
// GLOBAL: CARMA2_CHEAT 0x005c5b00
tFrontend_spec gFrontend_NEWGAME = {
    "newgame",
    0,
    6,
    NewGameInfunc,
    NewGameOutfunc,
    FRONTEND_NewGameMenuHandler,
    &gFrontend_MAIN,
    0,
    0,
    0,
    10,
    0,
    0,
    {
        { 0, temp,          NULL, 0, 17, 18, 0, 0, 0, 0, 0, 1, },
        { 1, temp,          NULL, 0, 17, 18, 0, 0, 0, 0, 0, 1, },
        { 4, ChooseSkill,   NULL, 0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 3, ChooseSkill,   NULL, 0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 2, ChooseSkill,   NULL, 0, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 7, temp,          NULL, 1, 17, 18, 0, 0, 0, 0, 1, 1, },
    }
};

// GLOBAL: CARMA2_HW 0x005cab48
// GLOBAL: CARMA2_SW 0x005c5a78
// GLOBAL: CARMA2_CHEAT 0x005d13c8
tFrontend_spec gFrontend_CREDITS = {
    "Credits",
    0,
    1,
    CreditsScreenInfunc,
    CreditsScreenOutfunc,
    NULL,
    &gFrontend_MAIN,
    0,
    0,
    0,
    11,
    0,
    0,
    {
        { 0x401, temp, &gFrontend_MAIN, 0, 17, 18, 0, 0, 0, 0, 1, 1 },
    },
};
