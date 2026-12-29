/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "../include/s3/internal/3d.h"

#include "audio.h"
#include "../include/s3/internal/sample.h"

#include "platform.h"

#include "rec2_macros.h"

#include "c2_math.h"
#include <stddef.h>
#include "c2_string.h"


// GLOBAL: CARMA2_HW 0x006b2c6c
// GLOBAL: CARMA2_SW 0x006ac3f4
// GLOBAL: CARMA2_CHEAT 0x006ba2fc
float gFLOAT_006b2c6c;

// GLOBAL: CARMA2_HW 0x006b2c4c
// GLOBAL: CARMA2_SW 0x006ac3d4
// GLOBAL: CARMA2_CHEAT 0x006ba2dc
float gFLOAT_006b2c4c;

// GLOBAL: CARMA2_HW 0x006b2c68
// GLOBAL: CARMA2_SW 0x006ac3f0
// GLOBAL: CARMA2_CHEAT 0x006ba2f8
float gFLOAT_006b2c68;

// GLOBAL: CARMA2_HW 0x006b2c20
// GLOBAL: CARMA2_SW 0x006ac3a8
// GLOBAL: CARMA2_CHEAT 0x006ba2b0
br_vector3 gS3_listener_position_now;

// GLOBAL: CARMA2_HW 0x006b2c58
// GLOBAL: CARMA2_SW 0x006ac3e0
// GLOBAL: CARMA2_CHEAT 0x006ba2e8
br_vector3 gS3_listener_vel_now;

// GLOBAL: CARMA2_HW 0x006b2c30
// GLOBAL: CARMA2_SW 0x006ac3b8
// GLOBAL: CARMA2_CHEAT 0x006ba2c0
br_vector3 gS3_listener_left_now;

// GLOBAL: CARMA2_HW 0x006b2c50
// GLOBAL: CARMA2_SW 0x006ac3d8
// GLOBAL: CARMA2_CHEAT 0x006ba2e0
int gS3_listener_pos_is_brender;

// GLOBAL: CARMA2_HW 0x006b2c70
// GLOBAL: CARMA2_SW 0x006ac3f8
// GLOBAL: CARMA2_CHEAT 0x006ba300
br_vector3* gS3_listener_pos_ptr;

// GLOBAL: CARMA2_HW 0x006b2c40
// GLOBAL: CARMA2_SW 0x006ac3c8
// GLOBAL: CARMA2_CHEAT 0x006ba2d0
br_vector3 gS3_listener_position_old;

// GLOBAL: CARMA2_HW 0x006b2c74
// GLOBAL: CARMA2_SW 0x006ac3fc
// GLOBAL: CARMA2_CHEAT 0x006ba304
br_vector3* gS3_listener_vel_ptr;

// GLOBAL: CARMA2_HW 0x006b2c64
// GLOBAL: CARMA2_SW 0x006ac3ec
// GLOBAL: CARMA2_CHEAT 0x006ba2f4
int gS3_listener_vel_is_brender;

// GLOBAL: CARMA2_HW 0x006b2c78
// GLOBAL: CARMA2_SW 0x006ac400
// GLOBAL: CARMA2_CHEAT 0x006ba308
br_vector3* gS3_listener_left_ptr;

// GLOBAL: CARMA2_HW 0x006b2c54
// GLOBAL: CARMA2_SW 0x006ac3dc
// GLOBAL: CARMA2_CHEAT 0x006ba2e4
int gS3_listener_left_is_brender;


// FUNCTION: CARMA2_HW 0x00567ab8
// FUNCTION: CARMA2_SW 0x00563158
// FUNCTION: CARMA2_CHEAT 0x0056d6af
void C2_HOOK_FASTCALL S3StopSoundSource(tS3_sound_source* src) {

    if (gS3_enabled) {
        if (src == NULL) {
            return;
        }
        if (src->channel != NULL && src->tag != 0 && src->channel->tag == src->tag) {
            src->channel->termination_reason = eS3_tr_stopped;
            src->channel->spatial_sound = 0;
            S3StopChannel(src->channel);
            src->channel->sound_source_ptr = NULL;
        }
        src->ambient = 0;
    }
}

// FUNCTION: CARMA2_HW 0x00567875
// FUNCTION: CARMA2_SW 0x00562f15
// FUNCTION: CARMA2_CHEAT 0x0056d46c
void C2_HOOK_FASTCALL S3UpdateSoundSource(tS3_outlet* outlet, tS3_sound_tag tag, tS3_sound_source* src, float pMax_distance_squared, int pPeriod, tS3_repeats pAmbient_repeats, tS3_volume pVolume, int pPitch, tS3_speed pSpeed) {
    tS3_channel* channel;
    int sample;
    tS3_descriptor* desc;

    sample = 0;
    if (gS3_enabled) {
        if (src == NULL) {
            return;
        }
        channel = src->channel;
        if (tag != -1 && src->sound_id != tag) {
            desc = S3GetDescriptorByID(tag);
            if (desc == NULL) {
                return;
            }
            if (desc->type == 0) {
                src->sound_id = tag;
                if (desc->buffer_description == NULL || (desc->flags & 0x2)) {
                    if (S3LoadSample(tag) == eS3_error_none) {
                        return;
                    }
                }
                sample = 1;
            }
        }
        if (pSpeed != -1) {
            if (pSpeed < 1) {
                pSpeed = 0x10000;
            }
            src->speed = pSpeed;
        }
        if (pPitch != -1) {
            if (pPitch < 1) {
                pPitch = 0x10000;
            }
            src->pitch = pPitch;
            if (channel != NULL && channel->descriptor != NULL && channel->descriptor->type == 0) {
                C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_channel, source_rate, 0x54);

                channel->source_rate = S3IRandomBetweenLog(channel->descriptor->min_pitch, channel->descriptor->max_pitch, channel->descriptor->buffer_description->sample_rate);
                channel->source_rate = (int)(channel->source_rate * ldexp(src->pitch, -16));
            }
        }
        if (pAmbient_repeats != -1) {
            src->ambient_repeats = pAmbient_repeats <= 0 ? 0 : pAmbient_repeats;
            if (channel != NULL) {
                channel->repetitions = src->ambient_repeats;
            }
        }

        if (pMax_distance_squared != -1.0f) {
            src->max_distance_sq = pMax_distance_squared;
            if (channel != NULL) {
                C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_channel, max_distance_squared, 0x58);

                channel->max_distance_squared = pMax_distance_squared;
            }
        }
        if (pPeriod != -1) {
            src->period = pPeriod;
        }
        if (pVolume != -1) {
            if (pVolume > 255) {
                pVolume = 255;
            }
            if (pVolume < 0) {
                pVolume = 0;
            }
            if (src->volume != pVolume) {
                src->volume = pVolume;
            }
            if (channel != NULL) {
#ifdef REC2_CHEAT
                channel->source_volume = pVolume;
#else
                channel->volume_multiplier = pVolume;
#endif
            }
        }
        if (channel != NULL) {
            if (channel->sound_source_ptr != src) {
                S3StopChannel(channel);
            }
            if (pVolume == 0 || sample) {
                channel->spatial_sound = 0;
                channel->needs_service = 1;
                S3StopChannel(channel);
                src->channel = NULL;
                src->tag = 0;
            }
        }
    }
}

#define S3_FUN_00565e39_MACRO(A1, A2, A3) \
    if (A1 == -1.f) { \
        A1 = .25f; \
    } \
    if (A2 == -1.f) { \
        A2 = 1.2f; \
    } \
    if (A3 == -1.f) { \
        A3 = 130000.f; \
    } \
    gFLOAT_006b2c6c = A1; \
    gFLOAT_006b2c4c = (float)sqrt(A3 / A2); \
    gFLOAT_006b2c68 = gFLOAT_006b2c4c * gFLOAT_006b2c6c;

// FUNCTION: CARMA2_HW 0x00565e39
// FUNCTION: CARMA2_SW 0x005614d9
// FUNCTION: CARMA2_CHEAT 0x0056ba29
int C2_HOOK_STDCALL FUN_00565e39(float a1, float a2, float a3) {

    S3_FUN_00565e39_MACRO(a1, a2, a3);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00565ea0
// FUNCTION: CARMA2_SW 0x00561540
// FUNCTION: CARMA2_CHEAT 0x0056ba90
void C2_HOOK_FASTCALL S3SetVector3(tS3_vector3* pVec, float pX, float pY, float pZ) {

    pVec->x = pX;
    pVec->y = pY;
    pVec->z = pZ;
}

// FUNCTION: CARMA2_HW 0x00565d70
// FUNCTION: CARMA2_SW 0x00561410
// FUNCTION: CARMA2_CHEAT 0x0056b960
int C2_HOOK_STDCALL S3Set3DSoundEnvironment(float a1, float a2, float a3) {

    S3_FUN_00565e39_MACRO(a1, a2, a3);
    gS3_listener_position_now.v[0] = gS3_listener_position_now.v[1] = gS3_listener_position_now.v[2] = 0.0f;
    gS3_listener_vel_now.v[0] =  gS3_listener_vel_now.v[1] = gS3_listener_vel_now.v[2] = 0.0f;
    gS3_listener_left_now.v[0] = gS3_listener_left_now.v[1] = gS3_listener_left_now.v[2] = 0.0f;
    return 0;
}

// FUNCTION: CARMA2_HW 0x00565ec7
// FUNCTION: CARMA2_SW 0x00561567
// FUNCTION: CARMA2_CHEAT 0x0056bab7
void C2_HOOK_FASTCALL S3CopyBrVector3(br_vector3* pDest, const br_vector3* pSrc) {

    pDest->v[0] = pSrc->v[0];
    pDest->v[1] = pSrc->v[1];
    pDest->v[2] = pSrc->v[2];
}

// FUNCTION: CARMA2_HW 0x00565ef9
// FUNCTION: CARMA2_SW 0x00561599
// FUNCTION: CARMA2_CHEAT 0x0056bae9
void C2_HOOK_FASTCALL S3SetListenerPositionNow(const br_vector3* pPos) {

    gS3_listener_position_now.v[0] = pPos->v[0];
    gS3_listener_position_now.v[1] = pPos->v[1];
    gS3_listener_position_now.v[2] = pPos->v[2];
}

// FUNCTION: CARMA2_HW 0x00565f26
// FUNCTION: CARMA2_SW 0x005615c6
// FUNCTION: CARMA2_CHEAT 0x0056bb16
void C2_HOOK_FASTCALL S3SetListenerVelocityNow(const br_vector3* pSrc) {

    gS3_listener_vel_now.v[0] = pSrc->v[0];
    gS3_listener_vel_now.v[1] = pSrc->v[1];
    gS3_listener_vel_now.v[2] = pSrc->v[2];
}

// FUNCTION: CARMA2_HW 0x00565f53
// FUNCTION: CARMA2_SW 0x005615f3
// FUNCTION: CARMA2_CHEAT 0x0056bb43
void C2_HOOK_FASTCALL S3SetListenerLeftNow(const br_vector3* pLeft) {

    gS3_listener_left_now.v[0] = pLeft->v[0];
    gS3_listener_left_now.v[1] = pLeft->v[1];
    gS3_listener_left_now.v[2] = pLeft->v[2];
}

// FUNCTION: CARMA2_HW 0x00565f80
// FUNCTION: CARMA2_SW 0x00561620
// FUNCTION: CARMA2_CHEAT 0x0056bb70
void C2_HOOK_FASTCALL S3BindListenerPosition(tS3_vector3* pos) {

    gS3_listener_pos_ptr = (br_vector3*)pos;
    gS3_listener_pos_is_brender = 0;
    S3CopyS3Vector3((tS3_vector3*)&gS3_listener_position_old, pos);
}

// FUNCTION: CARMA2_HW 0x0056770a
// FUNCTION: CARMA2_SW 0x00562daa
// FUNCTION: CARMA2_CHEAT 0x0056d301
void C2_HOOK_FASTCALL S3CopyS3Vector3(tS3_vector3* pDest, tS3_vector3* pSrc) {

    pDest->x = pSrc->x;
    pDest->y = pSrc->y;
    pDest->z = pSrc->z;
}

// FUNCTION: CARMA2_HW 0x00565faa
// FUNCTION: CARMA2_SW 0x0056164a
// FUNCTION: CARMA2_CHEAT 0x0056bb9a
void C2_HOOK_FASTCALL S3BindListenerPositionBRender(br_vector3* pPos) {

    gS3_listener_pos_ptr = pPos;
    gS3_listener_pos_is_brender = 1;
    S3CopyBrVector3(&gS3_listener_position_old, pPos);
}

// FUNCTION: CARMA2_HW 0x00565fd4
// FUNCTION: CARMA2_SW 0x00561674
// FUNCTION: CARMA2_CHEAT 0x0056bbc4
void C2_HOOK_FASTCALL S3BindListenerVelocity(br_vector3* vel) {

    gS3_listener_vel_ptr = vel;
    gS3_listener_vel_is_brender = 0;
}

// FUNCTION: CARMA2_HW 0x00565ff1
// FUNCTION: CARMA2_SW 0x00561691
// FUNCTION: CARMA2_CHEAT 0x0056bbe1
void C2_HOOK_FASTCALL S3BindListenerVelocityBRender(br_vector3* vel) {

    gS3_listener_vel_ptr = vel;
    gS3_listener_vel_is_brender = 1;
}

// FUNCTION: CARMA2_HW 0x0056600e
// FUNCTION: CARMA2_SW 0x005616ae
// FUNCTION: CARMA2_CHEAT 0x0056bbfe
void C2_HOOK_FASTCALL S3BindListenerLeft(br_vector3* left) {

    gS3_listener_left_ptr = left;
    gS3_listener_left_is_brender = 0;
}

// FUNCTION: CARMA2_HW 0x0056602b
// FUNCTION: CARMA2_SW 0x005616cb
// FUNCTION: CARMA2_CHEAT 0x0056bc1b
void C2_HOOK_FASTCALL S3BindListenerLeftBRender(br_vector3* left) {

    gS3_listener_left_ptr = left;
    gS3_listener_left_is_brender = 1;
}

// FUNCTION: CARMA2_HW 0x00566048
// FUNCTION: CARMA2_SW 0x005616e8
// FUNCTION: CARMA2_CHEAT 0x0056bc38
int C2_HOOK_FASTCALL S3StartSound3D(tS3_outlet *pOutlet, int pSound, const br_vector3* pInitial_position, const br_vector3* pInitial_velocity, int pRepeats, int pVolume, int pPitch, int pSpeed) {
    tS3_descriptor* desc;
    tS3_channel* channel;
    int prio;

    if (gS3_enabled) {
        desc = S3GetDescriptorByID(pSound);
        if (desc == NULL) {
            gS3_last_error = eS3_error_bad_id;
            return 0;
        }
        if (desc->type != 0) {
            return 0;
        }
        if (desc->buffer_description == NULL || (desc->flags & 0x2)) {
            if (!S3LoadSample(pSound)) {
                gS3_last_error = eS3_error_load_sound;
                return 0;
            }
        }
        if (pVolume > 255) {
            pVolume = 255;
        }
        if (pVolume < 0) {
            pVolume = S3IRandomBetween__dup(desc->min_volume, desc->max_volume, 128);
        }
        memset(&gS3_channel_template, 0, sizeof(gS3_channel_template));
        gS3_channel_template.sound_source_ptr = NULL;
        gS3_channel_template.max_distance_squared = 150.0f;
        gS3_channel_template.volume_multiplier = pVolume;
        gS3_channel_template.source_volume = pVolume;
        gS3_channel_template.rate = S3IRandomBetweenLog(desc->min_pitch,desc->max_pitch,
        desc->buffer_description->sample_rate);
        if (pPitch == -1) {
            pPitch = BR_FIXED_INT(1);
        }
        if (pSpeed == -1) {
            pSpeed = BR_FIXED_INT(1);
        }
        gS3_channel_template.rate = (int)((float)gS3_channel_template.rate * (float)ldexp((double)pPitch, -16));
        if (!pOutlet->independent_pitch) {
            gS3_channel_template.rate = (int)((float)gS3_channel_template.rate * (float)ldexp((double)pSpeed, -16));
        }
        gS3_channel_template.field_0x28 = 0.0f;
        gS3_channel_template.source_rate = gS3_channel_template.rate;
        gS3_channel_template.position.x = pInitial_position->v[0];
        gS3_channel_template.position.y = pInitial_position->v[1];
        gS3_channel_template.position.z = pInitial_position->v[2];
        gS3_channel_template.velocity.x = pInitial_velocity->v[0];
        gS3_channel_template.velocity.y = pInitial_velocity->v[1];
        gS3_channel_template.velocity.z = pInitial_velocity->v[2];
        if (S3Calculate3D(&gS3_channel_template, 0)) {
            prio = S3CalculatePriority(gS3_channel_template.volume_multiplier, desc->priority);
            channel = S3AllocateChannel(pOutlet, prio);
            if (channel == NULL) {
                gS3_last_error = eS3_error_channel_alloc;
                return 0;
            }
            channel->volume_multiplier = gS3_channel_template.volume_multiplier;
            channel->field_0x28 = gS3_channel_template.field_0x28;
            channel->rate = gS3_channel_template.rate;
            channel->spatial_sound = 1;
            channel->sound_source_ptr = NULL;
            channel->descriptor = desc;
            channel->needs_service = 0;
            channel->termination_reason = 0;
            channel->position = gS3_channel_template.position;
            channel->prev_position = gS3_channel_template.prev_position;
            channel->velocity = gS3_channel_template.velocity;
            channel->repetitions = (pRepeats <= 0) ? 0 : pRepeats;
            channel->tag = S3GenerateTag(pOutlet);
            channel->source_volume = gS3_channel_template.source_volume;
            channel->source_rate = gS3_channel_template.source_rate;
            channel->max_distance_squared = gS3_channel_template.max_distance_squared;
            S3ExecuteSampleFilterFuncs(channel);
            if (!S3PlaySample(channel, desc)) {
                channel->needs_service = 1;
                gS3_last_error = eS3_error_start_sound;
                return 0;
            }
            return channel->tag;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0056773c
// FUNCTION: CARMA2_SW 0x00562ddc
// FUNCTION: CARMA2_CHEAT 0x0056d333
int C2_HOOK_FASTCALL S3BindAmbientSoundToOutlet(tS3_outlet* pOutlet, int pSound, tS3_sound_source* source, float pMax_distance, int pPeriod, int pRepeats, int pVolume, int pPitch, int pSpeed) {
    tS3_descriptor* desc;

    if (gS3_enabled) {
        if (source == NULL) {
            return eS3_error_nonexistant_source;
        }
        desc = S3GetDescriptorByID(pSound);
        if (desc == NULL) {
            return eS3_error_bad_id;
        }
        if (desc->type == 0) {
            if ((desc->buffer_description == NULL || (desc->flags & 2) != 0) && S3LoadSample(pSound) == eS3_error_none) {
                return eS3_error_load_sound;
            }
        } else {
            return eS3_error_none;
        }
        if (pVolume > 255) {
            pVolume = 255;
        }
        if (pVolume < 0) {
            pVolume = 128;
        }
        if (pPitch < 0) {
            pPitch = BR_FIXED_INT(1);
        }
        if (pSpeed < 0) {
            pSpeed = BR_FIXED_INT(1);
        }
        source->bound_outlet = pOutlet;
        source->sound_id = pSound;
        source->volume = pVolume;
        source->max_distance_sq = pMax_distance;
        source->period = pPeriod;
        source->pitch = pPitch;
        source->speed = pSpeed;
        source->ambient = 1;

        source->ambient_repeats = pRepeats <= 0 ? 0 : pRepeats;
        source->time_since_last_played = pPeriod;
        source->channel = NULL;
        source->tag = 0;
    }
    return eS3_error_none;
}

// FUNCTION: CARMA2_HW 0x005676da
// FUNCTION: CARMA2_SW 0x00562d7a
// FUNCTION: CARMA2_CHEAT 0x0056d2d1
void C2_HOOK_FASTCALL S3CopyVector3(void* pDest, void* pSrc, int pIs_BRender) {

    if (pIs_BRender) {
        S3CopyBrVector3(pDest, pSrc);
    } else {
        S3CopyS3Vector3(pDest, pSrc);
    }
}

// FUNCTION: CARMA2_HW 0x005675ce
// FUNCTION: CARMA2_SW 0x00562c6e
// FUNCTION: CARMA2_CHEAT 0x0056d1c5
void C2_HOOK_FASTCALL S3UpdateListenerVectors(void) {

    if (gS3_listener_pos_ptr != NULL) {
        S3CopyVector3(&gS3_listener_position_now, gS3_listener_pos_ptr, gS3_listener_pos_is_brender);
    }
    if (gS3_listener_vel_ptr != NULL) {
        S3CopyVector3(&gS3_listener_vel_now, gS3_listener_vel_ptr, gS3_listener_vel_is_brender);
    } else {
#ifdef REC2_V101A
        gS3_listener_vel_now.v[0] = (gS3_listener_position_now.v[0] - gS3_listener_position_old.v[0]) / 1000.0f * (float)gS3_delta_time;
        gS3_listener_vel_now.v[1] = (gS3_listener_position_now.v[1] - gS3_listener_position_old.v[1]) / 1000.0f * (float)gS3_delta_time;
        gS3_listener_vel_now.v[2] = (gS3_listener_position_now.v[2] - gS3_listener_position_old.v[2]) / 1000.0f * (float)gS3_delta_time;
#else
        gS3_listener_vel_now.v[0] = (gS3_listener_position_now.v[0] - gS3_listener_position_old.v[0]) * (float)gS3_delta_time / 1000.f;
        gS3_listener_vel_now.v[1] = (gS3_listener_position_now.v[1] - gS3_listener_position_old.v[1]) * (float)gS3_delta_time / 1000.f;
        gS3_listener_vel_now.v[2] = (gS3_listener_position_now.v[2] - gS3_listener_position_old.v[2]) * (float)gS3_delta_time / 1000.f;
#endif
        gS3_listener_position_old.v[0] = gS3_listener_position_now.v[0];
        gS3_listener_position_old.v[1] = gS3_listener_position_now.v[1];
        gS3_listener_position_old.v[2] = gS3_listener_position_now.v[2];
    }
    if (gS3_listener_left_ptr != NULL) {
        S3CopyVector3(&gS3_listener_left_now, gS3_listener_left_ptr, gS3_listener_left_is_brender);
    } else {
        gS3_listener_left_now.v[0] = gS3_listener_position_now.v[0] - 1.f;
        gS3_listener_left_now.v[1] = gS3_listener_position_now.v[1];
        gS3_listener_left_now.v[2] = gS3_listener_position_now.v[2];
    }
}

// FUNCTION: CARMA2_HW 0x00567b2d
// FUNCTION: CARMA2_SW 0x005631cd
// FUNCTION: CARMA2_CHEAT 0x0056d724
int C2_HOOK_FASTCALL S3UpdateSourcePosition(tS3_sound_source *pSource) {
    tS3_outlet* outlet;
    tS3_descriptor* descriptor;
    tS3_channel* channel;
    int prio;

    if (pSource == NULL) {
        return 0;
    }
    if (gS3_enabled && pSource->ambient) {
        outlet = pSource->bound_outlet;
        descriptor = S3GetDescriptorByID(pSource->sound_id);
        if (descriptor == NULL) {
            gS3_last_error = eS3_error_bad_id;
            return eS3_error_none;
        }
        if (descriptor->buffer_description == NULL) {
            return eS3_error_nonexistant_source;
        }
        if (descriptor->type != 0) {
            return eS3_error_none;
        }
        memset(&gS3_channel_template, 0, sizeof(tS3_channel));
        gS3_channel_template.source_volume = pSource->volume;
        gS3_channel_template.rate = S3IRandomBetweenLog(descriptor->min_pitch,
                descriptor->max_pitch,
                descriptor->buffer_description->sample_rate);
        if (pSource->pitch < 0) {
            pSource->pitch = BR_FIXED_INT(1);
        }
        if (pSource->speed < 0) {
            pSource->speed = BR_FIXED_INT(1);
        }
        gS3_channel_template.rate = (int)(gS3_channel_template.rate * ldexp(pSource->pitch, -16));
        if (!outlet->independent_pitch) {
            gS3_channel_template.rate = (int)(gS3_channel_template.rate * ldexp(pSource->speed, -16));
        }
        gS3_channel_template.source_rate = gS3_channel_template.rate;
        gS3_channel_template.sound_source_ptr = pSource;
        if (pSource->velocity_ptr == NULL) {
            S3CopyVector3(&gS3_channel_template.prev_position, pSource->position_ptr, pSource->brender_vector);
        }
        gS3_channel_template.max_distance_squared = pSource->max_distance_sq;
        if (S3Calculate3D(&gS3_channel_template, 1) != 0) {
            prio = S3CalculatePriority(gS3_channel_template.volume_multiplier, descriptor->priority);
            channel = S3AllocateChannel(outlet, prio);
            if (channel == NULL) {
                gS3_last_error = eS3_error_channel_alloc;
                pSource->tag = 0;
                pSource->channel = NULL;
                return eS3_error_none;
            }
            if ((descriptor->buffer_description == NULL || (descriptor->flags & 0x2)) && S3LoadSample(pSource->sound_id) == 0) {
                gS3_last_error = eS3_error_load_sound;
                channel->needs_service = 1;
                return eS3_error_none;
            }
            channel->volume_multiplier = gS3_channel_template.volume_multiplier;
            channel->field_0x28 = gS3_channel_template.field_0x28;
            channel->rate = gS3_channel_template.rate;
            channel->position = gS3_channel_template.position;
            channel->velocity = gS3_channel_template.velocity;
            channel->prev_position = gS3_channel_template.prev_position;
            channel->source_volume = gS3_channel_template.source_volume;
            channel->source_rate = gS3_channel_template.source_rate;
            channel->max_distance_squared = gS3_channel_template.max_distance_squared;
            channel->spatial_sound = 2;
            channel->sound_source_ptr = pSource;
            channel->descriptor = descriptor;
            channel->tag = S3GenerateTag(outlet);
            channel->repetitions = pSource->ambient_repeats;
            channel->needs_service = 0;
            channel->termination_reason = 0;
            S3ExecuteSampleFilterFuncs(channel);
            if (S3PlaySample(channel, descriptor) == 0) {
                channel->needs_service = 1;
                gS3_last_error = eS3_error_start_sound;
                return 0;
            }
            pSource->tag = channel->tag;
            pSource->channel = channel;
            return channel->tag;
        }
    }
    pSource->tag = 0;
    pSource->channel = NULL;
    return eS3_error_none;
}

// FUNCTION: CARMA2_HW 0x00567ea5
// FUNCTION: CARMA2_SW 0x00563545
// FUNCTION: CARMA2_CHEAT 0x0056da9c
int C2_HOOK_FASTCALL S3UpdateSourceVectors(void) {
    tS3_sound_source* source;

    source = gS3_state.sources;
    while (source != NULL) {
        if (source->ambient) {
            if (source->period > 0) {
                source->time_since_last_played += gS3_delta_time;
            }
            if (source->channel != NULL && source->tag != source->channel->tag) {
                S3StopChannel(source->channel);
                source->channel = NULL;
                source->tag = 0;
            }
            if (source->channel == NULL) {
                if (source->time_since_last_played > source->period && source->period != 0 && source->tag == 0) {
                    if (source->volume > 0) {
                        if (S3UpdateSourcePosition(source) == 0) {
                            source->channel = NULL;
                            source->tag = 0;
                        }
                    }
                    source->time_since_last_played = 0;
                } else if ((!source->ambient_repeats || source->period == 0) && source->tag == 0) {
                    if (source->volume > 0) {
                        if (S3UpdateSourcePosition(source) == 0) {
                            source->channel = NULL;
                            source->tag = 0;
                        }
                    }
                    source->time_since_last_played = 0;
                }
            }
        }
        source = source->next;
    }
    return 0;
}


// FUNCTION: CARMA2_HW 0x0056711c
// FUNCTION: CARMA2_SW 0x005627bc
// FUNCTION: CARMA2_CHEAT 0x0056cd0c
int C2_HOOK_FASTCALL S3Calculate3D(tS3_channel* pChannel, int pAmbient) {
    float pitch = 1.0f;
    float dist_squared;
    float attenuation; // amplification really
    float the_pan_value;
    br_vector3 dir_to_listener;
    br_vector3 ear_v;
    tS3_sound_source* src;
    float sqr_dist;
    float len;
    br_vector3 up = { { 0.0f, -1.0f, 0.0f } };

    src = pChannel->sound_source_ptr;
    if (src != NULL) {
        if (src->position_ptr != NULL) {
            S3CopyVector3(&pChannel->position, src->position_ptr, src->brender_vector);
        }
        if (src->velocity_ptr != NULL) {
            S3CopyVector3(&pChannel->velocity, src->velocity_ptr, src->brender_vector);
        } else {
#ifdef REC2_V101A
            pChannel->velocity.x = (pChannel->position.x - pChannel->prev_position.x) / 1000.0f * gS3_delta_time;
            pChannel->velocity.y = (pChannel->position.y - pChannel->prev_position.y) / 1000.0f * gS3_delta_time;
            pChannel->velocity.z = (pChannel->position.z - pChannel->prev_position.z) / 1000.0f * gS3_delta_time;
#else
            pChannel->velocity.x = (pChannel->position.x - pChannel->prev_position.x) * gS3_delta_time / 1000.0f;
            pChannel->velocity.y = (pChannel->position.y - pChannel->prev_position.y) * gS3_delta_time / 1000.0f;
            pChannel->velocity.z = (pChannel->position.z - pChannel->prev_position.z) * gS3_delta_time / 1000.0f;
#endif
            pChannel->prev_position.x = pChannel->position.x;
            pChannel->prev_position.y = pChannel->position.y;
            pChannel->prev_position.z = pChannel->position.z;
        }
    }
    sqr_dist = (pChannel->position.x - gS3_listener_position_now.v[0]) * (pChannel->position.x - gS3_listener_position_now.v[0])
            + (pChannel->position.y - gS3_listener_position_now.v[1]) * (pChannel->position.y - gS3_listener_position_now.v[1])
            + (pChannel->position.z - gS3_listener_position_now.v[2]) * (pChannel->position.z - gS3_listener_position_now.v[2]);
    if (sqr_dist < 0.0f) {
        sqr_dist = -sqr_dist;
    }
    if (sqr_dist > pChannel->max_distance_squared) {
        return 0;
    }
    if (sqr_dist != 0.0) {
        len = (float)sqrt(sqr_dist);
    } else {
        len = 0.0f;
    }
    if (pAmbient && len != 0.0f) {
        dist_squared = (pChannel->position.x - gS3_listener_position_now.v[0]) * (pChannel->velocity.x - gS3_listener_vel_now.v[0])
            + (pChannel->position.y - gS3_listener_position_now.v[1]) * (pChannel->velocity.y - gS3_listener_vel_now.v[1])
            + (pChannel->position.z - gS3_listener_position_now.v[2]) * (pChannel->velocity.z - gS3_listener_vel_now.v[2]);
        pitch = (float)(1.0 - (dist_squared / len) / gFLOAT_006b2c68);
        if (pitch > 2.0f) {
            pitch = 2.0f;
        } else if (pitch < 0.5) {
            pitch = 0.5f;
        }
        pChannel->rate = (int)(pChannel->source_rate * pitch);
    } else {
        pChannel->rate = pChannel->source_rate;
    }
    attenuation = 1.0f / (len / 6.0f + 1.0f);
    if (!gS3_inside_cockpit) {
        attenuation *= 1.3f;
    }
    dir_to_listener.v[0] = pChannel->position.x - gS3_listener_position_now.v[0];
    dir_to_listener.v[1] = pChannel->position.y - gS3_listener_position_now.v[1];
    dir_to_listener.v[2] = pChannel->position.z - gS3_listener_position_now.v[2];
    ear_v.v[0] = gS3_listener_left_now.v[0];
    ear_v.v[1] = gS3_listener_left_now.v[1];
    ear_v.v[2] = gS3_listener_left_now.v[2];
    BrVector3Normalise(&ear_v, &ear_v);
    BrVector3Normalise(&dir_to_listener, &dir_to_listener);
    the_pan_value = -BrVector3Dot(&ear_v, &dir_to_listener);
    pChannel->field_0x28 = the_pan_value;
    pChannel->volume_multiplier = (int)(pChannel->source_volume * attenuation);
    if (pChannel->volume_multiplier < 0) {
        pChannel->volume_multiplier = 0;
    }
    if (pChannel->volume_multiplier > 255) {
        pChannel->volume_multiplier = 255;
    }
    (void)up;
    return 1;
}


// FUNCTION: CARMA2_HW 0x00567575
// FUNCTION: CARMA2_SW 0x00562c15
// FUNCTION: CARMA2_CHEAT 0x0056d165
int C2_HOOK_FASTCALL S3Service3D(tS3_channel* pChannel) {
    int updated;

#ifdef REC2_V101A
    updated = 0;
#endif
    updated = S3Calculate3D(pChannel, pChannel->sound_source_ptr != NULL && !!pChannel->sound_source_ptr->ambient);
    if (updated) {
        PDS3UpdateChannelVolume(pChannel);
        PDS3UpdateChannelFrequency(pChannel);
    }
    return updated;
}
