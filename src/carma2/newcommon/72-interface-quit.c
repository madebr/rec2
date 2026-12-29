/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "72-interface-quit.h"

#include "72-interface.h"
#include "72-interface-main.h"

// GLOBAL: CARMA2_HW 0x00649df0
// GLOBAL: CARMA2_SW 0x00644d20
// GLOBAL: CARMA2_CHEAT 0x00650670
tFrontend_spec gFrontend_QUIT = {
    "Quit",
    0,
    3,
    Generic_Infunc,
    Generic_Outfunc,
    Generic_MenuHandler,
    &gFrontend_MAIN,
    0,
    0,
    0,
    12,
    0,
    0,
    {
        { 0x101,    temp,           NULL,       0, 17, 18, 0, 0, 0, 0, 0, 1, },
        { 0xf1,     Options_Quit,   NULL,       2, 17, 18, 0, 0, 0, 0, 1, 1, },
        { 0xf2,     temp,           (void*)1,   0, 17, 18, 0, 0, 0, 0, 1, 1, },
    }
};
