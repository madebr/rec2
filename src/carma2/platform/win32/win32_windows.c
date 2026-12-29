/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "win32_windows.h"

#include "win32.h"

#include "40-main.h"
#include "52-errors.h"
#include "70-packfile.h"
#include "platform.h"
#include "win32_ssdx.h"

#include <windows.h>


// FUNCTION: CARMA2_HW 0x0044c830
// FUNCTION: CARMA2_SW 0x0044c5e0
// FUNCTION: CARMA2_CHEAT 0x0044cd80
void C2_HOOK_FASTCALL PDCloseReplayFile(void) {
    if (gAction_replay_buffer_file != NULL) {
        PFfclose(gAction_replay_buffer_file);
        gAction_replay_buffer_file = NULL;
    }
}
