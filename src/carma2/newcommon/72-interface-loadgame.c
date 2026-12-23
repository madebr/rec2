/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "72-interface-loadgame.h"

#include "72-interface.h"
#include "72-interface-main.h"
#include "72-interface-options.h"

// GLOBAL: CARMA2_HW 0x005ed5a0
// GLOBAL: CARMA2_SW 0x005e84d0
// GLOBAL: CARMA2_CHEAT 0x005f3e20
tFrontend_spec gFrontend_LOAD_GAME = {
    "LoadGame",
    0,
    19,
    LoadGameInFunc,
    LoadGameOutFunc,
    LoadGameUpdateFunc,
    &gFrontend_MAIN,
    0,
    0,
    0,
    0,
    9,
    0,
    {
        { 0x18,    temp,               NULL,                0, 0, 0, 0, 0, 0, 0, 1, 1, },
        { 0x401,   LoadSlot1,          (void*)1,            0, 0, 0, 0, 0, 0, 0, 1, 1, },
        { 0x401,   LoadSlot2,          (void*)1,            0, 0, 0, 0, 0, 0, 0, 1, 1, },
        { 0x401,   LoadSlot3,          (void*)1,            0, 0, 0, 0, 0, 0, 0, 1, 1, },
        { 0x401,   LoadSlot4,          (void*)1,            0, 0, 0, 0, 0, 0, 0, 1, 1, },
        { 0x401,   LoadSlot5,          (void*)1,            0, 0, 0, 0, 0, 0, 0, 1, 1, },
        { 0x401,   LoadSlot6,          (void*)1,            0, 0, 0, 0, 0, 0, 0, 1, 1, },
        { 0x401,   LoadSlot7,          (void*)1,            0, 0, 0, 0, 0, 0, 0, 1, 1, },
        { 0x401,   LoadSlot8,          (void*)1,            0, 0, 0, 0, 0, 0, 0, 1, 1, },
        { 0x4b,    temp,               NULL,                0, 0, 0, 0, 0, 0, 0, 1, 1, },
        { 0xff,    temp,               NULL,                0, 0, 0, 0, 0, 0, 0, 1, 1, },
        { 0x4e,    temp,               NULL,                0, 0, 0, 0, 0, 0, 0, 1, 1, },
        { 0x4f,    temp,               NULL,                0, 0, 0, 0, 0, 0, 0, 1, 1, },
        { 0x100,   temp,               NULL,                0, 0, 0, 0, 0, 0, 0, 1, 1, },
        { 0xfe,    temp,               NULL,                0, 0, 0, 0, 0, 0, 0, 1, 1, },
        { 0x401,   temp,               NULL,                0, 0, 0, 0, 0, 0, 0, 1, 1, },
        { 0x8,     temp,               &gFrontend_OPTIONS,  0, 0, 0, 0, 0, 0, 0, 1, 1, },
        { 0x401,   LoadGameScrollUp,   NULL,                0, 0, 0, 0, 0, 0, 0, 1, 1, },
        { 0x401,   LoadGameScrollDown, NULL,                0, 0, 0, 0, 0, 0, 0, 1, 1, },
    }
};
