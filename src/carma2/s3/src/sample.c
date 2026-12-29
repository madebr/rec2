/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "../include/s3/internal/sample.h"

#include "../include/s3/internal/audio.h"
#include "resource.h"

#include "platform.h"

#include <brender/brender.h>
#include "rec2_types.h"

#include "c2_string.h"


// GLOBAL: CARMA2_HW 0x006b2c88
// GLOBAL: CARMA2_SW 0x006ac410
// GLOBAL: CARMA2_CHEAT 0x006ba318
int gS3_low_memory_mode;

// GLOBAL: CARMA2_HW 0x007a05a0
// GLOBAL: CARMA2_SW 0x00796b40
// GLOBAL: CARMA2_CHEAT 0x007a7c40
tS3_error_codes gS3_last_error;

// GLOBAL: CARMA2_HW 0x007a05c0
// GLOBAL: CARMA2_SW 0x00796b60
// GLOBAL: CARMA2_CHEAT 0x007a7c60
char gS3_sound_dirname[256];

// FUNCTION: CARMA2_HW 0x005687ff
// FUNCTION: CARMA2_SW 0x00563e9f
// FUNCTION: CARMA2_CHEAT 0x0056e3ef
tS3_buffer_desc* C2_HOOK_FASTCALL S3GetBufferDescription(int pSample_id) {
    tS3_descriptor* descriptor;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_descriptor, buffer_description, 0x40);

    if (!gS3_enabled || (descriptor = S3GetDescriptorByID(pSample_id)) == NULL) {
        return NULL;
    }
    return descriptor->buffer_description;
}

// FUNCTION: CARMA2_HW 0x00568830
// FUNCTION: CARMA2_SW 0x00563ed0
// FUNCTION: CARMA2_CHEAT 0x0056e420
tS3_error_codes C2_HOOK_FASTCALL S3LoadSample(int pSample_id) {
    tS3_descriptor* sd;
    char name[512];
    tS3_buffer_desc* bd;
    int n;
    int res;

    if (gS3_enabled) {
        sd = S3GetDescriptorByID(pSample_id);
        if (sd == NULL) {
            return eS3_error_bad_id;
        }
        if (sd->type == 0) {
            if (sd->buffer_description != NULL) {
                return eS3_error_none;
            }
            name[0] = '\0';
            strcpy(name, sd->path);

            C2_HOOK_BUG_ON(sizeof(tS3_buffer_desc) != 0x18);

            bd = S3MemAllocate(sizeof(tS3_buffer_desc), kMem_S3_sound_header);
            if (bd == NULL) {
                return eS3_error_memory;
            }
            memset(bd, 0, sizeof(*bd));
            sd->pd_handle = PDS3BufferWav(name, bd);
            if (sd->pd_handle == NULL) {
                BrFailure("Could not load sample:%s", name);
                S3MemFree(bd);
                return gS3_last_error;
            }
            sd->effects_enabled = 0;
            sd->buffer_description = bd;
        }
    }
    (void)n;
    (void)res;
    return eS3_error_none;
}

// FUNCTION: CARMA2_HW 0x00565a3d
// FUNCTION: CARMA2_SW 0x005610dd
// FUNCTION: CARMA2_CHEAT 0x0056b62d
tS3_descriptor* C2_HOOK_FASTCALL S3GetDescriptorByID(int pSample_id) {
    tS3_descriptor *desc;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_descriptor, sample_id, 0x0);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_descriptor, next, 0x2c);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_descriptor, low_memory_alternative, 0x3c);

    desc = gS3_state.descriptors;
    while (desc != NULL) {
        if (desc->sample_id == pSample_id) {
            if (desc->low_memory_alternative >= 0) {
                return S3GetDescriptorByID(desc->low_memory_alternative);
            }
            return desc;
        }
        desc = desc->next;
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x00565b34
// FUNCTION: CARMA2_SW 0x005611d4
// FUNCTION: CARMA2_CHEAT 0x0056b724
void C2_HOOK_CDECL s3_debug_disable_sound(void) {

}

// FUNCTION: CARMA2_HW 0x00565b39
// FUNCTION: CARMA2_SW 0x005611d9
// FUNCTION: CARMA2_CHEAT 0x0056b729
void C2_HOOK_CDECL s3_debug_init(void) {
    tPath_name path;
    int result;

    (void) path;
    (void) result;

}

// FUNCTION: CARMA2_HW 0x00565b46
// FUNCTION: CARMA2_SW 0x005611e6
// FUNCTION: CARMA2_CHEAT 0x0056b736
void C2_HOOK_CDECL s3_dprintf(const char* pFormat, ...) {
    (void) pFormat;

}

// FUNCTION: CARMA2_HW 0x00568ee0
// FUNCTION: CARMA2_SW 0x00564580
// FUNCTION: CARMA2_CHEAT 0x0056ead0
int C2_HOOK_FASTCALL S3CheckWavHeader(tS3_wav_file* pWav_buffer, tS3_wav_chunk_info_header** pWav_format_info_header, void** pSamples, int* pSample_size) {
    tU32* pdw;
    tU32* pdwEnd;
    tU32 dwRiff;
    tU32 dwType;
    tU32 dwLength;

    if (pWav_format_info_header != NULL) {
        *pWav_format_info_header = NULL;
    }
    if (pSamples != NULL) {
        *pSamples = NULL;
    }
    if (pSample_size != NULL) {
        *pSample_size = 0;
    }
    pdw = (tU32*)pWav_buffer;
    dwRiff = *pdw++;
    dwLength = *pdw++;
    dwType = *pdw++;
    // FIXME: big endian incompatible
    /* "RIFF" */
    if (dwRiff != 0x46464952) {
        return 0;
    }
    /* "WAVE" */
    if (dwType != 0x45564157) {
        return 0;
    }
    pdwEnd = (tU32*)((tU8*)pdw + dwLength - 4);
    while (pdw < pdwEnd) {
        dwType = *pdw++;
        dwLength = *pdw++;
        switch (dwType) {
        case 0x20746d66:
            /* "fmt " */
            if (pWav_format_info_header != NULL && *pWav_format_info_header == NULL) {
                if (dwLength < 14) {
                    return 0;
                }
                *pWav_format_info_header = (tS3_wav_chunk_info_header*)pdw;
                if ((pSamples == NULL || *pSamples != NULL) && (pSample_size == NULL || *pSample_size != 0)) {
                    return 1;
                }
            }
            break;
        case 0x61746164:
            /* "data" */
            if ((pSamples != NULL && *pSamples == NULL) || (pSample_size != NULL && *pSample_size == 0)) {
                if (pSamples != NULL) {
                    *pSamples = pdw;
                }
                if (pSample_size != NULL) {
                    *pSample_size = dwLength;
                }
                if (pWav_format_info_header == NULL || *pWav_format_info_header != NULL) {
                    return 1;
                }
            }
            break;
        }
        pdw = (tU32*)((tU8*)pdw + ((dwLength + 1) & ~1));
    }
    return 0;
}
