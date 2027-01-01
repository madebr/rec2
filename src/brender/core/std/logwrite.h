/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2027 rec2 developers
 */

#ifndef REC2_LOGWRITE_H
#define REC2_LOGWRITE_H

#include "c2_hooks.h"

#include "brender/br_types.h"

int C2_HOOK_CDECL BrLogWrite(void* buffer, br_size_t s, br_size_t n);

#endif
