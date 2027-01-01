/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2027 rec2 developers
 */

#ifndef FRONTEND_GRAPHICS_H
#define FRONTEND_GRAPHICS_H

#include "c2_hooks.h"

#include "rec2_types.h"

extern tFrontend_spec gFrontend_GRAPHICS;


void C2_HOOK_FASTCALL GetGraphicsSettingsData(tFrontend_spec* pFrontend);

int C2_HOOK_FASTCALL Graphics_Infunc(tFrontend_spec* pFrontend);

void C2_HOOK_FASTCALL SetGraphicsSettingsData(tFrontend_spec* pFrontend);

int C2_HOOK_FASTCALL Graphics_Outfunc(tFrontend_spec* pFrontend);

#endif /* FRONTEND_GRAPHICS_H */
