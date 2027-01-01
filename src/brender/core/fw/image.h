/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2027 rec2 developers
 */

#ifndef REC2_IMAGE_H
#define REC2_IMAGE_H

#include "c2_hooks.h"

#include "brender/br_types.h"

br_boolean C2_HOOK_CDECL BrImageAdd(br_image* img);

br_boolean C2_HOOK_CDECL BrImageRemove(br_image* img);

br_image* C2_HOOK_CDECL BrImageFind(const char* pattern);

br_image* C2_HOOK_STDCALL imageLoadHost(const char* name);

br_image* C2_HOOK_CDECL BrImageReference(const char* name);

void* C2_HOOK_STDCALL imageLookupName(br_image* img, const char* name, br_uint_32 hint);

void* C2_HOOK_CDECL BrImageLookupName(br_image* img, const char* name, br_uint_32 hint);

void* C2_HOOK_CDECL BrImageLookupOrdinal(br_image* img, br_uint_32 ordinal);

void C2_HOOK_CDECL BrImageDereference(br_image* image);

void C2_HOOK_CDECL BrImageFree(br_image* image);

void C2_HOOK_CDECL _BrImageFree(void* res, br_uint_8 res_class, br_size_t size);

#endif // REC2_IMAGE_H
