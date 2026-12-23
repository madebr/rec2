/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "72-interface-startgame.h"

#include "72-interface.h"


// GLOBAL: CARMA2_HW 0x0059c7e8
// GLOBAL: CARMA2_SW 0x00597718
// GLOBAL: CARMA2_CHEAT 0x005a3068
int gNet_grid_starts[10] = {
    1, 0, 0, 0, 1, 1, 1, 0, 0, 0,
};

// GLOBAL: CARMA2_HW 0x0059c828
// GLOBAL: CARMA2_SW 0x00597758
// GLOBAL: CARMA2_CHEAT 0x005a30a8
tFrontend_spec gFrontend_START_GAME = {
    "StartGame",
    0,
    0,
    StartGameInfunc,
    NULL,
    FRONTEND_StartGameMenuHandler,
    NULL,
    0,
    0,
    0,
    0,
    0,
    0,
{ { 0 } }
};
