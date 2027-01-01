/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2027 rec2 developers
 */

#ifndef REC2_MATSUPT_H
#define REC2_MATSUPT_H

#include "c2_hooks.h"

#include "brender/br_types.h"

br_material* C2_HOOK_CDECL BrMaterialAllocate(const char* name);

void C2_HOOK_CDECL BrMaterialFree(br_material* m);

#endif // REC2_MATSUPT_H
