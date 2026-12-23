/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "audio.h"

#include "../include/s3/internal/3d.h"
#include "resource.h"
#include "../include/s3/internal/s3sound.h"
#include "sample.h"
#include "platform.h"

#include "rec2_macros.h"
#include "rec2_types.h"

#include <ctype.h>
#include "c2_io.h"
#include "c2_math.h"
#include "c2_sys_stat.h"
#include "c2_stdlib.h"
#include "c2_string.h"

#include <fcntl.h>
#include <stddef.h>


// GLOBAL: CARMA2_HW 0x007a06c0
// GLOBAL: CARMA2_SW 0x00796c60
// GLOBAL: CARMA2_CHEAT 0x007a7d60
int gS3_enabled;

// GLOBAL: CARMA2_HW 0x00673504
// GLOBAL: CARMA2_SW 0x0066dc94
// GLOBAL: CARMA2_CHEAT 0x0067adb4
int gS3_CDA_enabled = 1;

// GLOBAL: CARMA2_HW 0x007a0554
// GLOBAL: CARMA2_SW 0x00796af4
// GLOBAL: CARMA2_CHEAT 0x007a7bf4
char gS3_path_separator[2];

// GLOBAL: CARMA2_HW 0x007a0558
// GLOBAL: CARMA2_SW 0x00796af8
// GLOBAL: CARMA2_CHEAT 0x007a7bf8
char gS3_sound_folder_name[6];

// GLOBAL: CARMA2_HW 0x007a0580
// GLOBAL: CARMA2_SW 0x00796b20
// GLOBAL: CARMA2_CHEAT 0x007a7c20
tS3_state gS3_state;

// GLOBAL: CARMA2_HW 0x006b2c80
// GLOBAL: CARMA2_SW 0x006ac408
// GLOBAL: CARMA2_CHEAT 0x006ba310
int gS3_soundbank_buffer_len;

// GLOBAL: CARMA2_HW 0x006b2c84
// GLOBAL: CARMA2_SW 0x006ac40c
// GLOBAL: CARMA2_CHEAT 0x006ba314
char* gS3_soundbank_buffer;

// GLOBAL: CARMA2_HW 0x006b2dc8
// GLOBAL: CARMA2_SW 0x006ac550
// GLOBAL: CARMA2_CHEAT 0x006ba458
tS3_callbacks gS3_callbacks;

// GLOBAL: CARMA2_HW 0x007a0758
// GLOBAL: CARMA2_SW 0x00796cf8
// GLOBAL: CARMA2_CHEAT 0x007a7df8
int gS3_effects_enabled;

// GLOBAL: CARMA2_HW 0x006b2c18
// GLOBAL: CARMA2_SW 0x006ac3a0
// GLOBAL: CARMA2_CHEAT 0x006ba2a8
int gS3_opened_output_devices;

// GLOBAL: CARMA2_HW 0x007a0568
// GLOBAL: CARMA2_SW 0x00796b08
// GLOBAL: CARMA2_CHEAT 0x007a7c08
br_uint_32 gS3_last_service_time;

// GLOBAL: CARMA2_HW 0x007a056c
// GLOBAL: CARMA2_SW 0x00796b0c
// GLOBAL: CARMA2_CHEAT 0x007a7c0c
tS3_channel* gS3_unbound_channels;

// GLOBAL: CARMA2_HW 0x007a059c
// GLOBAL: CARMA2_SW 0x00796b3c
// GLOBAL: CARMA2_CHEAT 0x007a7c3c
tS3_channel* gS3_last_unbound_channel;

// GLOBAL: CARMA2_HW 0x0079feb8
// GLOBAL: CARMA2_SW 0x00796458
// GLOBAL: CARMA2_CHEAT 0x007a7558
int gS3_enable_midi;

// GLOBAL: CARMA2_HW 0x007a0564
// GLOBAL: CARMA2_SW 0x00796b04
// GLOBAL: CARMA2_CHEAT 0x007a7c04
br_uint_32 gS3_tag_seed;

// GLOBAL: CARMA2_HW 0x007a0760
// GLOBAL: CARMA2_SW 0x00796d00
// GLOBAL: CARMA2_CHEAT 0x007a7e00
tS3_sample_filter gS3_sample_filter_func;

// GLOBAL: CARMA2_HW 0x007a0764
// GLOBAL: CARMA2_SW 0x00796d04
// GLOBAL: CARMA2_CHEAT 0x007a7e04
tS3_sample_filter gS3_sample_filter_disable_func;

// GLOBAL: CARMA2_HW 0x007a06e0
// GLOBAL: CARMA2_SW 0x00796c80
// GLOBAL: CARMA2_CHEAT 0x007a7d80
tS3_channel gS3_channel_template;

// GLOBAL: CARMA2_HW 0x007a075c
// GLOBAL: CARMA2_SW 0x00796cfc
// GLOBAL: CARMA2_CHEAT 0x007a7dfc
int gS3_delta_time;

// GLOBAL: CARMA2_HW 0x007a0560
// GLOBAL: CARMA2_SW 0x00796b00
// GLOBAL: CARMA2_CHEAT 0x007a7c00
int gS3_inside_cockpit;

// GLOBAL: CARMA2_HW 0x006b2c14
// GLOBAL: CARMA2_SW 0x006ac39c
// GLOBAL: CARMA2_CHEAT 0x006ba2a4
br_uint_32 gS3_last_service_time_spatial;

// FUNCTION: CARMA2_HW 0x005651d0
// FUNCTION: CARMA2_SW 0x00560870
// FUNCTION: CARMA2_CHEAT 0x0056adc0
int C2_HOOK_FASTCALL S3Init(const char* pPath, int pLow_memory_mode, const char* pSound_dirname) {
    tS3_descriptor* the_descriptor;
    char dir_name[256];

    s3_debug_init();

    C2_HOOK_BUG_ON(sizeof(gS3_state) != 0x1c);
    memset(&gS3_state, 0, sizeof(gS3_state));

    C2_HOOK_BUG_ON(sizeof(gS3_callbacks) != 0x10);
    memset(&gS3_callbacks, 0, sizeof(gS3_callbacks));

    S3Disable();
    S3StopMidi();
    S3StopCDA();
    gS3_effects_enabled = 0;
    gS3_sample_filter_func = NULL;
    gS3_sample_filter_disable_func = NULL;
    if (!PDS3Init()) {
        return eS3_error_digi_init;
    }
    gS3_opened_output_devices = 1;

    C2_HOOK_BUG_ON(sizeof(tS3_descriptor) != 0x4c);

    the_descriptor = S3MemAllocate(sizeof(tS3_descriptor), kMem_S3_sentinel);
    if (the_descriptor == NULL) {
        return eS3_error_memory;
    }
    memset(the_descriptor, 0, sizeof(tS3_descriptor));
    the_descriptor->sample_id = 0x261269;
    gS3_state.root_descriptor = the_descriptor;
    gS3_state.descriptors = gS3_state.root_descriptor;
    gS3_sound_dirname[0] = '\0';
    if (pSound_dirname != NULL) {

        PDExtractDirectory(dir_name, pPath);
        sprintf(gS3_sound_dirname, "%s%s", dir_name, pSound_dirname);
    }
    if (S3LoadSoundbank(pPath, pLow_memory_mode)) {
        return eS3_error_soundbank;
    }
    gS3_last_service_time = PDGetTotalTime();
    gS3_unbound_channels = NULL;
    gS3_last_unbound_channel = NULL;
    return eS3_error_none;
}

// FUNCTION: CARMA2_HW 0x00564ce7
// FUNCTION: CARMA2_SW 0x00560387
// FUNCTION: CARMA2_CHEAT 0x0056a8d7
void C2_HOOK_FASTCALL S3Enable(void) {

    gS3_enabled = 1;
}

// FUNCTION: CARMA2_HW 0x00564cf6
// FUNCTION: CARMA2_SW 0x00560396
// FUNCTION: CARMA2_CHEAT 0x0056a8e6
void C2_HOOK_FASTCALL S3Disable(void) {

    S3StopAllOutletSounds();
    gS3_enabled = 0;
}

// FUNCTION: CARMA2_HW 0x00564d0a
// FUNCTION: CARMA2_SW 0x005603aa
// FUNCTION: CARMA2_CHEAT 0x0056a8fa
void C2_HOOK_FASTCALL S3Toggle(void) {

    if (gS3_enabled) {
        S3StopAllOutletSounds();
        gS3_enabled = 0;
    } else {
        gS3_enabled = 1;
    }
}

// FUNCTION: CARMA2_HW 0x00564bfd
// FUNCTION: CARMA2_SW 0x0056029d
// FUNCTION: CARMA2_CHEAT 0x0056a7ed
int C2_HOOK_FASTCALL S3StopChannel(tS3_channel* pChannel) {

    C2_HOOK_BUG_ON(sizeof(tS3_channel) != 120);

    if (pChannel->tag == 0) {
        return eS3_error_bad_stag;
    }
    pChannel->termination_reason = eS3_tr_stopped;
    if (pChannel->active) {
        pChannel->needs_service = 1;
    }
    if (pChannel->type == 0) {
        if (pChannel->sound_source_ptr != NULL) {
            pChannel->sound_source_ptr->tag = 0;
            pChannel->sound_source_ptr->channel = 0;
            pChannel->sound_source_ptr->volume = 0;
        }
        if (PDS3StopSampleChannel(pChannel) == 0) {
            return eS3_error_function_failed;
        }
    } else if (pChannel->type == 1) {
        if (S3StopMIDIChannel(pChannel) != 0) {
            return eS3_error_function_failed;
        }
    } else if (pChannel->type == 2) {
        if (S3StopCDAChannel(pChannel) != 0) {
            return eS3_error_function_failed;
        }
    }

    if ((pChannel->descriptor->flags & 0x2) != 0) {
        S3ReleaseSound(pChannel->descriptor->sample_id);
    }
    pChannel->repetitions = 1;
    return eS3_error_none;
}

// FUNCTION: CARMA2_HW 0x005698fc
// FUNCTION: CARMA2_SW 0x00564f9c
// FUNCTION: CARMA2_CHEAT 0x0056f4ed
int C2_HOOK_FASTCALL S3GetCountChannels(int pCount_channels_1, int pCount_channels_2) {

    return pCount_channels_2;
}

// FUNCTION: CARMA2_HW 0x005653c7
// FUNCTION: CARMA2_SW 0x00560a67
// FUNCTION: CARMA2_CHEAT 0x0056afb7
tS3_outlet* C2_HOOK_FASTCALL S3CreateOutlet(int pCount_channels_1, int pCount_channels_2) {
    tS3_outlet* prev;
    tS3_outlet* next_outlet;
    int count;
    tS3_outlet* new_outlet;
    int created;

    (void) next_outlet;
    count = S3GetCountChannels(pCount_channels_1, pCount_channels_2);

    if (count == 0) {
        gS3_last_error = eS3_error_channel_alloc;
        return NULL;
    }

    C2_HOOK_BUG_ON(sizeof(tS3_outlet) != 0x20);

    new_outlet = S3MemAllocate(sizeof(tS3_outlet), kMem_S3_outlet);
    if (new_outlet == NULL) {
        gS3_last_error = eS3_error_memory;
        return NULL;
    }
    memset(new_outlet, 0, sizeof(tS3_outlet));
    created = S3CreateOutletChannels(new_outlet, count);
    if (created == count) {
        S3MemFree(new_outlet);
        return NULL;
    }

    prev = gS3_state.outlets;
    if (prev == NULL) {
        gS3_state.outlets = new_outlet;
    } else {
        for (; prev->next != NULL;) {
            prev = prev->next;
        }
        prev->next = new_outlet;
        new_outlet->prev = prev;
    }

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_outlet, volume, 0x8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_outlet, max_channels, 0x4);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_outlet, id, 0x0);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_outlet, independent_pitch, 0xc);

    new_outlet->volume = 0xff;
    new_outlet->max_channels = count - created;
    new_outlet->id = gS3_state.next_outlet_id;
    gS3_state.next_outlet_id += 1;
    new_outlet->independent_pitch = gPD_S3_config.independent_pitch;
    gS3_state.count_outlets += 1;
    return new_outlet;
}

// FUNCTION: CARMA2_HW 0x005654e2
// FUNCTION: CARMA2_SW 0x00560b82
// FUNCTION: CARMA2_CHEAT 0x0056b0d2
tS3_error_codes C2_HOOK_FASTCALL S3ReleaseOutlet(tS3_outlet* pOutlet) {
    tS3_outlet* prev_outlet;
    tS3_outlet* next_outlet;
    int outlet;
    int o;

    (void)outlet;
    (void)o;
    if (pOutlet == NULL) {
        return eS3_error_bad_id;
    }
    S3UnbindChannels(pOutlet);
    prev_outlet = pOutlet->prev;
    next_outlet = pOutlet->next;
    if (prev_outlet != NULL) {
        prev_outlet->next = next_outlet;
    } else {
        gS3_state.outlets = next_outlet;
    }
    if (next_outlet != NULL) {
        next_outlet->prev = prev_outlet;
    }
    if (gS3_state.count_outlets != 0) {
        gS3_state.count_outlets -= 1;
        if (gS3_state.count_outlets == 0) {
            gS3_state.outlets = NULL;
        }
    }
    S3MemFree(pOutlet);
    return eS3_error_none;
}


// FUNCTION: CARMA2_HW 0x0056494f
// FUNCTION: CARMA2_SW 0x0055ffef
// FUNCTION: CARMA2_CHEAT 0x0056a53f
int C2_HOOK_FASTCALL S3SetOutletVolume(tS3_outlet* pOutlet, int pVolume) {
    tS3_channel* channel;

    if (gS3_enabled) {
        if (pVolume > 255) {
            pVolume = 255;
        }
        if (pVolume < 10) {
            pVolume = 10;
        }
        if (pOutlet == NULL) {
            return 0;
        }
        pOutlet->volume = pVolume;
        channel = pOutlet->channel_list;
        for (; channel != NULL; ) {
            if (channel->active) {
                PDS3UpdateChannelVolume(channel);
            }
            channel = channel->next;
        }
        return 0;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0056575b
// FUNCTION: CARMA2_SW 0x00560dfb
// FUNCTION: CARMA2_CHEAT 0x0056b34b
int C2_HOOK_FASTCALL S3StopOutletSound(tS3_outlet* pOutlet) {
    tS3_channel* c;

    if (gS3_enabled) {
        c = pOutlet->channel_list;
        while (c != NULL) {
            S3ServiceSpatialSound(c);
            if (c->active) {
                c->spatial_sound = 0;
                S3StopChannel(c);
                c->needs_service = 1;
            }
            c = c->next;
        }
        return 0;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0056671e
// FUNCTION: CARMA2_SW 0x00561dbe
// FUNCTION: CARMA2_CHEAT 0x0056c30e
int C2_HOOK_FASTCALL S3ReleaseSoundSource(tS3_sound_source* src) {
    tS3_sound_source* prev;
    tS3_sound_source* next_src;

    C2_HOOK_BUG_ON(sizeof(tS3_sound_source) != 68);

    if (gS3_enabled && src != NULL) {
        prev = src->prev;
        next_src = src->next;
        if (prev != NULL) {
            prev->next = next_src;
        } else {
            gS3_state.sources = next_src;
        }
        if (next_src != NULL) {
            next_src->prev = prev;
        }
        if (gS3_state.count_sources != 0) {
            gS3_state.count_sources--;
            if (gS3_state.count_sources == 0) {
                gS3_state.sources = NULL;
            }
        }
        S3StopSoundSource(src);
        S3MemFree(src);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x005657bd
// FUNCTION: CARMA2_SW 0x00560e5d
// FUNCTION: CARMA2_CHEAT 0x0056b3ad
int C2_HOOK_FASTCALL S3StopAllOutletSounds(void) {
    tS3_outlet* o;

    if (gS3_enabled) {
        o = gS3_state.outlets;
        while (o != NULL) {
            S3StopOutletSound(o);
            o = o->next;
        }
        return 0;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00564ae2
// FUNCTION: CARMA2_SW 0x00560182
// FUNCTION: CARMA2_CHEAT 0x0056a6d2
tS3_error_codes C2_HOOK_FASTCALL S3StopSound(int pTag) {
    tS3_channel* channel;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_channel, source_volume, 0x50);

    if (gS3_enabled) {
        if (pTag == 0) {
            return eS3_error_bad_stag;
        }
        channel = S3GetChannelForTag(pTag);
        if (channel == NULL) {
            return eS3_error_bad_stag;
        }
        channel->termination_reason = 1;
        channel->source_volume = 0;
        if (channel->active) {
            channel->needs_service = 1;
        }
        if (channel->type == 0) {
            if (channel->sound_source_ptr != NULL) {
                channel->sound_source_ptr->tag = 0;
                channel->sound_source_ptr->channel = NULL;
                channel->sound_source_ptr->volume = 0;
            }
            if (PDS3StopSampleChannel(channel) == 0) {
                return eS3_error_function_failed;
            }
        } else if (channel->type == 1) {
            if (S3StopMIDIChannel(channel) != 0) {
                return eS3_error_function_failed;
            }
        } else if (channel->type == 2) {
            if (S3StopCDAChannel(channel) != 0) {
                return eS3_error_function_failed;
            }
        }
        if (channel->descriptor->flags & 0x2) {
            S3ReleaseSound(channel->descriptor->sample_id);
        }
        channel->repetitions = 1;
    }
    return eS3_error_none;
}

// FUNCTION: CARMA2_HW 0x00564358
// FUNCTION: CARMA2_SW 0x0055f9f8
// FUNCTION: CARMA2_CHEAT 0x00569f48
void C2_HOOK_FASTCALL S3Service(int pInside_cockpit, int pThings_moved) {
    tU32 now;
    int spatial_serviced = 0;
    tS3_outlet* outlet;
    tS3_channel* channel;

    gS3_inside_cockpit = pInside_cockpit;
    if (gS3_enabled) {
        now = PDGetTotalTime();
        gS3_delta_time = now - gS3_last_service_time;
        gS3_last_service_time = now;
        PDS3ServiceCDA(gS3_delta_time);
        if (pThings_moved == 1) {
            S3UpdateListenerVectors();
            S3UpdateSourceVectors();
        }
        for (outlet = gS3_state.outlets; outlet != NULL; outlet = outlet->next) {
            for (channel = outlet->channel_list; channel != NULL; channel = channel->next) {
                if (channel->needs_service) {
                    channel->needs_service = 0;
                    if (channel->descriptor != NULL && channel->descriptor->flags == 2) {
                        S3ReleaseSound(channel->descriptor->sample_id);
                    }
                    channel->active = 0;
                    if (channel->type != 1) {
                        channel->tag = 0;
                    }
                } else {
                    if (channel->spatial_sound && channel->active) {
                        if (S3Service3D(channel) == 0) {
                            if (channel->sound_source_ptr != NULL) {
                                if (channel->sound_source_ptr->ambient) {
                                    S3UpdateSoundSource(NULL, -1, channel->sound_source_ptr, -1.0f, -1, -1, 0, -1, -1);
                                }
                            } else {
                                S3StopChannel(channel);
                            }
                        }
                        else if (channel->sound_source_ptr != NULL && channel->sound_source_ptr->ambient && !S3SoundStillPlaying(channel->tag)) {
                            S3UpdateSoundSource(NULL, -1, channel->sound_source_ptr, -1.0f, -1, -1, 0, -1, -1);
                        }
                    } else if (channel->type == 1 && channel->active) {
                        S3ServiceMIDIChannel(channel);
                    }
                }
                if (pThings_moved < 2 && gS3_last_service_time_spatial < gS3_last_service_time)  {
                    spatial_serviced = 1;
                    if (!channel->active && channel->spatial_sound == 2) {
                        S3ServiceSpatialSound(channel);
                    }
                }
            }
        }
        if (spatial_serviced) {
            gS3_last_service_time_spatial = gS3_last_service_time;
        }
    }
}

// FUNCTION: CARMA2_HW 0x0056532d
// FUNCTION: CARMA2_SW 0x005609cd
// FUNCTION: CARMA2_CHEAT 0x0056af1d
int C2_HOOK_FASTCALL S3DisableSound(void) {
    tS3_descriptor* descriptor;
    tS3_outlet* outlet;
    tS3_descriptor* next_descriptor;
    tS3_outlet* next_outlet;
    int status;

    (void)status;
    S3StopAllOutletSounds();
    S3StopMidi();
    S3StopCDA();
    if (gS3_enabled) {

        S3Disable();

        descriptor = gS3_state.descriptors;
        while (descriptor != NULL) {
            next_descriptor = descriptor->next;
            S3ReleaseSound(descriptor->sample_id);
            S3MemFree(descriptor);
            descriptor = next_descriptor;
        }

        outlet = gS3_state.outlets;
        while (outlet != NULL) {
            next_outlet = outlet->next;
            S3ReleaseOutlet(outlet);
            outlet = next_outlet;
        }

        S3FreeUnboundChannels();
    }
    if (gS3_opened_output_devices) {
        PDS3Stop();
    }
    s3_debug_disable_sound();
    return 0;
}

// FUNCTION: CARMA2_HW 0x00565b70
// FUNCTION: CARMA2_SW 0x00561210
// FUNCTION: CARMA2_CHEAT 0x0056b760
void C2_HOOK_FASTCALL S3EnableCDA(void) {

    gS3_CDA_enabled = 1;
}

// FUNCTION: CARMA2_HW 0x00565571
// FUNCTION: CARMA2_SW 0x00560c11
// FUNCTION: CARMA2_CHEAT 0x0056b161
int C2_HOOK_FASTCALL S3CreateOutletChannels(tS3_outlet* outlet, int pChannel_count) {
    tS3_channel* chan;
    tS3_channel* last_chan;

    last_chan = NULL;
    while (pChannel_count != 0) {
        C2_HOOK_BUG_ON(sizeof(tS3_channel) != 0x78);

        chan = S3MemAllocate(sizeof(tS3_channel), kMem_S3_channel_00593a58);
        if (chan == NULL) {
            return pChannel_count;
        }
        memset(chan, 0, sizeof(tS3_channel));
        chan->owner_outlet = outlet;

        if (!S3CreateTypeStructs(chan)) {
            S3MemFree(chan);
            return pChannel_count;
        }

        C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_channel, next, 0x64);
        C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_outlet, channel_list, 0x10);

        if (last_chan == NULL) {
            outlet->channel_list = chan;
        } else {
            last_chan->next = chan;
        }
        last_chan = chan;
        pChannel_count--;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00568c2c
// FUNCTION: CARMA2_SW 0x005642cc
// FUNCTION: CARMA2_CHEAT 0x0056e81c
void* C2_HOOK_FASTCALL S3LoadSoundBankFile(const char* pPath) {
    char file_name[512];
    char full_path[512];
    char line[512];
    char* data;
    int sz;
    FILE* file;
    struct_c2_stat32 stat_buf;
    int file_handle;

    if (gS3_low_memory_mode) {

        gS3_last_error = eS3_error_readfile;
        sprintf(line, "DATA%sSOUNDS%s%s", gS3_path_separator, gS3_path_separator, pPath);
#ifdef REC2_V101A
        file = S3_low_memory_fopen(line);
#endif
#ifdef REC2_V102A
        file = S3_low_memory_fopen(line, "rb");
#endif
        if (file == NULL) {
            return NULL;
        }
        sz = S3GetFileSize(file);
        data = S3MemAllocate(sz + 1, kMem_S3_sample);
        if (data == NULL) {
            fclose(file);
            gS3_last_error = eS3_error_memory;
            return NULL;
        }
        data[sz] = '\0';
        if (fread(data, 1, sz, file) != sz) {
#ifdef REC2_FIX_BUGS
            fclose(file);
#endif
            gS3_last_error = eS3_error_readfile;
            return NULL;
        }
        gS3_soundbank_buffer = data;
        gS3_soundbank_buffer_len = sz;
        fclose(file);
    } else {
        C2_HOOK_BUG_ON(_O_BINARY != 0x8000);
        if (gS3_sound_dirname[0] != '\0') {

            PDExtractFilename(file_name, pPath);
            sprintf(full_path, "%s%s%s", gS3_sound_dirname, gS3_path_separator, file_name);
            file_handle = c2_open(full_path, _O_BINARY);
        } else {
            file_handle = c2_open(pPath, _O_BINARY);
        }
        if (file_handle == -1) {
            gS3_last_error = eS3_error_readfile;
            return NULL;
        }
        if (c2_fstat32(file_handle, &stat_buf) != 0) {
#ifdef REC2_FIX_BUGS
            c2_close(file_handle);
#endif
            gS3_last_error = eS3_error_readfile;
            return NULL;
        }
        data = S3MemAllocate(stat_buf.st_size + 1, kMem_S3_sample);
        if (data == NULL) {
            c2_close(file_handle);
            gS3_last_error = eS3_error_memory;
            return NULL;
        }
        data[stat_buf.st_size] = '\0';
        if (c2_read(file_handle, data, stat_buf.st_size) != stat_buf.st_size) {
#ifdef REC2_FIX_BUGS
            c2_close(file_handle);
#endif
            gS3_last_error = eS3_error_readfile;
            return NULL;
        }
        gS3_soundbank_buffer = data;
        gS3_soundbank_buffer_len = stat_buf.st_size;
        c2_close(file_handle);
    }
    return data;
}

// FUNCTION: CARMA2_HW 0x00567fe0
// FUNCTION: CARMA2_SW 0x00563680
// FUNCTION: CARMA2_CHEAT 0x0056dbd0
int C2_HOOK_FASTCALL S3LoadSoundbank(const char* pPath, int pLow_memory_mode) {
    tS3_soundbank_read_ctx read_context;
    char sb_filename[512];
    void *file_data;
    char dir_path[512];
    const char* wd;

    if (gS3_enabled) {
        if (pLow_memory_mode == 0x123456) {
            gS3_low_memory_mode = 1;
            pLow_memory_mode = 0;
            strcpy(sb_filename, pPath);
            dir_path[0] = '\0';
            file_data = S3LoadSoundBankFile(sb_filename);
            if (file_data == NULL) {
                return gS3_last_error;
            }
        } else {
            dir_path[0] = '\0';
            sb_filename[0] = '\0';
            wd = PDS3GetWorkingDirectory(0);
            strcpy(dir_path, wd);
            strcat(dir_path, gS3_path_separator);
            strcat(dir_path, "DATA");
            strcat(dir_path, gS3_path_separator);
            strcat(dir_path, gS3_sound_folder_name);
            strcat(dir_path, gS3_path_separator);
            strcpy(sb_filename, pPath);
            file_data = S3LoadSoundBankFile(sb_filename);
            if (file_data == NULL) {
                return gS3_last_error;
        }
    }
    read_context.data = file_data;
    read_context.data_len = gS3_soundbank_buffer_len;
    read_context.nlines = 0;
    S3SoundBankReaderSkipWhitespace(&read_context);
    while (S3SoundBankReadEntry(&read_context, dir_path, pLow_memory_mode) != 0) {
    }
    S3MemFree(file_data);
}
return 0;
}

// FUNCTION: CARMA2_HW 0x0056818f
// FUNCTION: CARMA2_SW 0x0056382f
// FUNCTION: CARMA2_CHEAT 0x0056dd7f
void C2_HOOK_FASTCALL S3SoundBankReaderSkipWhitespace(tS3_soundbank_read_ctx* pContext) {

while (pContext->data_len != 0) {
    if (!isalnum(*pContext->data) && *pContext->data != '-') {
        S3SoundBankReaderSkipToNewline(pContext);
        continue;
    }
    return;
}
}

// FUNCTION: CARMA2_HW 0x0056828c
// FUNCTION: CARMA2_SW 0x0056392c
// FUNCTION: CARMA2_CHEAT 0x0056de7c
int C2_HOOK_FASTCALL S3SoundBankReadEntry(tS3_soundbank_read_ctx *pContext, char* pDir_name, int pLow_memory_mode) {
    tS3_descriptor* sd;
    unsigned int k;
    int used;
    double lo;
    double fmax;
    unsigned int howmany;
    int alternative;

    // GLOBAL: CARMA2_HW 0x006b2c8c
    // GLOBAL: CARMA2_SW 0x006ac414
    // GLOBAL: CARMA2_CHEAT 0x006ba31c
    static char cda_dir_name[4];

    sd = S3CreateDescriptor();
    if (sd == NULL) {
        return gS3_last_error;
    }

    /* Sound ID */
    if (sscanf(pContext->data, "%i%n", &sd->sample_id, &used) != 1) {
        return 0;
    }
    S3SoundBankReaderAdvance(pContext, used);
    S3SoundBankReaderNextLine(pContext);

    /* Type, Flags */
    if (sscanf(pContext->data, "%i,%i%n", &sd->type, &sd->flags, &used) != 2) {
        return 0;
    }
    S3SoundBankReaderAdvance(pContext, used);
    S3SoundBankReaderNextLine(pContext);

    /* File name */
    if (sd->type == 2) {
        pDir_name = cda_dir_name;
        pDir_name[0] = '\0';
    }
    if (S3SoundBankReaderReadFilename(&sd->path, pContext, pDir_name) == 0) {
        return 0;
    }
    S3SoundBankReaderNextLine(pContext);

    /* Priority */
    if (sscanf(pContext->data, "%i%n", &sd->priority, &used) != 1) {
        return 0;
    }
    S3SoundBankReaderAdvance(pContext, used);
    S3SoundBankReaderNextLine(pContext);

    /* Repeat rate */
    if (sscanf(pContext->data, "%i%n", &sd->repeat_rate, &used) != 1) {
        return 0;
    }
    S3SoundBankReaderAdvance(pContext, used);
    S3SoundBankReaderNextLine(pContext);

    /* MinVol, MaxVol */
    if (sscanf(pContext->data, "%i,%i%n", &sd->min_volume, &sd->max_volume, &used) != 2) {
        return 0;
    }
    S3SoundBankReaderAdvance(pContext, used);
    S3SoundBankReaderNextLine(pContext);

    /* MinPitch, MaxPitch */
    if (sscanf(pContext->data, "%lf,%lf%n", &lo, &fmax, &used) != 2) {
        return 0;
    }
    S3SoundBankReaderAdvance(pContext, used);
    S3SoundBankReaderNextLine(pContext);
    if (lo == 0.0) {
        lo = 1.0;
    }
    if (fmax == 0.0) {
        fmax = 1.0;
    }
    sd->min_pitch = (int)ldexp(lo, 16);
    sd->max_pitch = (int)ldexp(fmax, 16);

    /* MinSpeed, MaxSpeed */
    if (sscanf(pContext->data, "%lf,%lf%n", &lo, &fmax, &used) != 2) {
        return 0;
    }
    S3SoundBankReaderAdvance(pContext, used);
    S3SoundBankReaderNextLine(pContext);
    if (lo == 0.0) {
        lo = 1.0;
    }
    if (fmax == 0.0) {
        fmax = 1.0;
    }
    sd->min_speed = (int)ldexp(lo, 16);
    sd->max_speed = (int)ldexp(fmax, 16);

    /* Special FX index */
    if (sscanf(pContext->data, "%i%n", &sd->effects_enabled, &used) != 1) {
        return 0;
    }
    S3SoundBankReaderAdvance(pContext, used);
    S3SoundBankReaderNextLine(pContext);

    /* Number of low memory alternatives */
    if (sscanf(pContext->data, "%d%n", (int*)&howmany, &used) != 1) {
        return 0;
    }
    S3SoundBankReaderAdvance(pContext, used);
    S3SoundBankReaderNextLine(pContext);
    sd->low_memory_alternative = -1;
    for (k = 0; k < howmany; k++) {

        if (sscanf(pContext->data, "%d%n", &alternative, &used) != 1) {
            return 0;
        }
        if (k + 1 == pLow_memory_mode) {
            sd->low_memory_alternative = alternative;
        }
        S3SoundBankReaderAdvance(pContext, used);
        S3SoundBankReaderNextLine(pContext);
    }

    if ((sd->flags & 0x1) && sd->low_memory_alternative == -1) {
        if (sd->type == 1) {
            sd->buffer_description = NULL;
        } else {
            if (S3LoadSample(sd->sample_id) != eS3_error_none) {
                printf("\nSound bank file: couldn't load '%s'\n", sd->path);
                pContext->data_len = 1;
                return 0;
            }
        }
    }
    return 1;
}

// FUNCTION: CARMA2_HW 0x005686e9
// FUNCTION: CARMA2_SW 0x00563d89
// FUNCTION: CARMA2_CHEAT 0x0056e2d9
void C2_HOOK_FASTCALL S3SoundBankReaderNextLine(tS3_soundbank_read_ctx* pContext) {

    S3SoundBankReaderSkipToNewline(pContext);
    S3SoundBankReaderSkipWhitespace(pContext);
}

// FUNCTION: CARMA2_HW 0x00568205
// FUNCTION: CARMA2_SW 0x005638a5
// FUNCTION: CARMA2_CHEAT 0x0056ddf5
void C2_HOOK_FASTCALL S3SoundBankReaderSkipToNewline(tS3_soundbank_read_ctx* pContext) {
    char* newline_ptr;

    newline_ptr = memchr(pContext->data, '\n', pContext->data_len);
    if (newline_ptr != NULL) {
        S3SoundBankReaderAdvance(pContext, newline_ptr + 1 - pContext->data);
        pContext->nlines += 1;
    } else {
        pContext->data_len = 0;
    }
}

// FUNCTION: CARMA2_HW 0x00568260
// FUNCTION: CARMA2_SW 0x00563900
// FUNCTION: CARMA2_CHEAT 0x0056de50
void C2_HOOK_FASTCALL S3SoundBankReaderAdvance(tS3_soundbank_read_ctx* pContext, int pAmount) {

    pContext->data += pAmount;
    pContext->data_len -= pAmount;
}

// FUNCTION: CARMA2_HW 0x00565a8a
// FUNCTION: CARMA2_SW 0x0056112a
// FUNCTION: CARMA2_CHEAT 0x0056b67a
tS3_descriptor* C2_HOOK_FASTCALL S3CreateDescriptor(void) {
    tS3_descriptor* previous;
    tS3_descriptor* descriptor;

    C2_HOOK_BUG_ON(sizeof(tS3_descriptor) != 0x4c);

    descriptor = S3MemAllocate(sizeof(tS3_descriptor), kMem_S3_descriptor);
    if (descriptor == NULL) {
        gS3_last_error = eS3_error_memory;
        return NULL;
    }

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_descriptor, prev, 0x28);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_descriptor, next, 0x2c);

    memset(descriptor, 0, sizeof(tS3_descriptor));
    previous = gS3_state.root_descriptor;
    previous->next = descriptor;
    descriptor->prev = previous;
    gS3_state.root_descriptor = descriptor;
    return descriptor;
}

// FUNCTION: CARMA2_HW 0x00568704
// FUNCTION: CARMA2_SW 0x00563da4
// FUNCTION: CARMA2_CHEAT 0x0056e2f4
int C2_HOOK_FASTCALL S3SoundBankReaderReadFilename(char** pPath, tS3_soundbank_read_ctx* pContext, const char* pDir_name) {
    unsigned int dir_len;
    char* data_start;
    unsigned int read;

    data_start = pContext->data;
    dir_len = strlen(pDir_name);
    while (pContext->data_len != 0) {
        if (!isspace(*pContext->data)) {
            S3SoundBankReaderAdvance(pContext, 1);
            continue;
        }
        break;
    }
    read = pContext->data - data_start;
    if (read == 0) {
        return 0;
    }
    *pPath = S3MemAllocate(dir_len + read + 1, kMem_S3_scan_name);
    if (*pPath == NULL) {
        return 0;
    }
    strcpy(*pPath, pDir_name);
    memcpy(&(*pPath)[dir_len], data_start, read);
    (*pPath)[dir_len + read] = '\0';
    return 1;
}

// FUNCTION: CARMA2_HW 0x0056a41f
// FUNCTION: CARMA2_SW 0x00565abf
// FUNCTION: CARMA2_CHEAT 0x0057000f
void C2_HOOK_FASTCALL S3StopMidi(void) {

    S3StopMidiInternal();
    gS3_enable_midi = 0;
}

// FUNCTION: CARMA2_HW 0x0056a433
// FUNCTION: CARMA2_SW 0x00565ad3
// FUNCTION: CARMA2_CHEAT 0x00570023
void C2_HOOK_FASTCALL S3ToggleMidi(void) {

    if (gS3_enable_midi) {
        S3StopMidiInternal();
        gS3_enable_midi = 0;
    } else {
        gS3_enable_midi = 1;
    }
}

// FUNCTION: CARMA2_HW 0x0056a45c
// FUNCTION: CARMA2_SW 0x00565afc
// FUNCTION: CARMA2_CHEAT 0x0057004c
int C2_HOOK_FASTCALL S3IsMidiEnabled(void) {

    if (gS3_enable_midi) {
        return 1;
    }
    return 0;
}


// FUNCTION: CARMA2_HW 0x00565b7f
// FUNCTION: CARMA2_SW 0x0056121f
// FUNCTION: CARMA2_CHEAT 0x0056b76f
void C2_HOOK_FASTCALL S3StopCDA(void) {

    S3StopCDAInternal();
    gS3_CDA_enabled = 0;
}

// FUNCTION: CARMA2_HW 0x0056a7bd
// FUNCTION: CARMA2_SW 0x00565e5d
// FUNCTION: CARMA2_CHEAT 0x005703ad
void C2_HOOK_FASTCALL S3StopMidiInternal(void) {

    if (gS3_enable_midi) {
        tS3_outlet* outlet;
        for (outlet = gS3_state.outlets; outlet != NULL; outlet = outlet->next) {
            tS3_channel *channel;

            for (channel = outlet->channel_list; channel != NULL; channel = channel->next) {
                if (channel->type == 1) {
                    S3StopMIDIChannel(channel);
                }
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x0056a4cd
// FUNCTION: CARMA2_SW 0x00565b6d
// FUNCTION: CARMA2_CHEAT 0x005700bd
int C2_HOOK_FASTCALL S3StopMIDIChannel(tS3_channel* pChannel) {

    if (gS3_enable_midi && pChannel->active && pChannel->type == 1) {
        PDS3StopMidiChannel(pChannel);
        pChannel->active = 0;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00565c22
// FUNCTION: CARMA2_SW 0x005612c2
// FUNCTION: CARMA2_CHEAT 0x0056b812
int C2_HOOK_FASTCALL S3StopCDAInternal(void) {

    if (gS3_CDA_enabled) {
        tS3_outlet* outlet;

        for (outlet = gS3_state.outlets; outlet != NULL; outlet = outlet->next) {
            tS3_channel* channel;
            for (channel = outlet->channel_list; channel != NULL; channel = channel->next) {
                if (channel->type == 2) {
                    PDS3StopCDAChannel(channel);
                }
            }
        }
    }
    return 1;
}

// FUNCTION: CARMA2_HW 0x00565bfe
// FUNCTION: CARMA2_SW 0x0056129e
// FUNCTION: CARMA2_CHEAT 0x0056b7ee
int C2_HOOK_FASTCALL S3StopCDAChannel(tS3_channel* pChannel) {
    int result;

    if (gS3_CDA_enabled) {
        result = PDS3StopCDAChannel(pChannel);
    }
    return result;
}

// FUNCTION: CARMA2_HW 0x0056991f
// FUNCTION: CARMA2_SW 0x00564fbf
// FUNCTION: CARMA2_CHEAT 0x0056f510
int C2_HOOK_FASTCALL S3NotifyUnbindChannel(tS3_channel* pChannel) {

    return 1;
}

// FUNCTION: CARMA2_HW 0x00565607
// FUNCTION: CARMA2_SW 0x00560ca7
// FUNCTION: CARMA2_CHEAT 0x0056b1f7
int C2_HOOK_FASTCALL S3UnbindChannels(tS3_outlet* pOutlet) {
    tS3_channel* next_channel;
    tS3_channel* channel;

    channel = pOutlet->channel_list;
    for (; channel != NULL;) {
        if (channel->active) {
            channel->termination_reason = 1;
            S3StopChannel(channel);
            channel->needs_service = 1;
        }
        next_channel = channel->next;
        S3NotifyUnbindChannel(channel);
        if (gS3_unbound_channels == NULL) {
            gS3_unbound_channels = channel;
            gS3_last_unbound_channel = channel;
        } else {
            gS3_last_unbound_channel->next = channel;
            gS3_last_unbound_channel = channel;
        }

        C2_HOOK_BUG_ON(sizeof(*channel) != 0x78);
        memset(channel, 0, sizeof(*channel));
        channel = next_channel;
    }
    pOutlet->channel_list = NULL;
    return 1;
}

// FUNCTION: CARMA2_HW 0x00565888
// FUNCTION: CARMA2_SW 0x00560f28
// FUNCTION: CARMA2_CHEAT 0x0056b478
tS3_channel* C2_HOOK_FASTCALL S3GetChannelForTag(int pTag) {
    tS3_channel* channel;
    tS3_outlet* out;
    int tag;

    if (pTag == 0) {
        return NULL;
    }
    tag = pTag & 0xff;
    out = gS3_state.outlets;
    for (; out != NULL && out->id != tag; ) {
        out = out->next;
    }
    if (out == NULL) {
        return NULL;
    }
    channel = out->channel_list;
    for (; channel != NULL; ) {
        if (channel->tag == pTag) {
            return channel;
        }
        channel = channel->next;
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x0056a818
// FUNCTION: CARMA2_SW 0x00565eb8
// FUNCTION: CARMA2_CHEAT 0x00570408
tS3_error_codes C2_HOOK_FASTCALL S3ClearBufferOfMidiChannel(int pTag) {

    if (gS3_enable_midi) {
        tS3_channel* channel;

        channel = S3GetChannelForTag(pTag);
        if (channel == NULL) {
            return eS3_error_bad_stag;
        }
        if (channel->type == 1) {
            FUN_00569f85(channel);
            channel->descriptor->buffer_description = NULL;
        }
    }
    return eS3_error_none;
}

// FUNCTION: CARMA2_HW 0x00568929
// FUNCTION: CARMA2_SW 0x00563fc9
// FUNCTION: CARMA2_CHEAT 0x0056e519
int C2_HOOK_FASTCALL S3ReleaseSound(int pSound_id) {
    tS3_buffer_desc *description;
    tS3_outlet *the_outlet;
    tS3_channel *channel;
    tS3_descriptor* sound_descriptor;

    if (gS3_enabled) {
        sound_descriptor = S3GetDescriptorByID(pSound_id);
        if (sound_descriptor == NULL) {
            return eS3_error_bad_id;
        }
        if (sound_descriptor->type == 1) {

            for (the_outlet = gS3_state.outlets; the_outlet != NULL; the_outlet = the_outlet->next) {

                for (channel = the_outlet->channel_list; channel != NULL; channel = channel->next) {
                    if (channel->descriptor != NULL && channel->descriptor->sample_id == pSound_id) {
                        S3ClearBufferOfMidiChannel(channel->tag);
                    }
                }
            }
        } else if (sound_descriptor->type == 0) {


            if (sound_descriptor->buffer_description == NULL) {
                return 0;
            }
            description = sound_descriptor->buffer_description;
            PDS3ReleaseSound(sound_descriptor);
            if (description->field_0x14 != NULL) {
                S3MemFree(description->field_0x14);
            }
            S3MemFree(description);
            sound_descriptor->buffer_description = NULL;
        }
    }
    return eS3_error_none;
}

// FUNCTION: CARMA2_HW 0x00566454
// FUNCTION: CARMA2_SW 0x00561af4
// FUNCTION: CARMA2_CHEAT 0x0056c044
double C2_HOOK_STDCALL S3FRandomBetween(double pMin, double pMax) {

    return (pMax - pMin) * (double)rand() / 32767.0 + pMin;
}

// FUNCTION: CARMA2_HW 0x00564278
// FUNCTION: CARMA2_SW 0x0055f918
// FUNCTION: CARMA2_CHEAT 0x00569e68
int C2_HOOK_FASTCALL S3IRandomBetween(int pMin, int pMax, int pDefault) {

    if (pMin == -1) {
        return pDefault;
    }
    if (pMin < pMax) {
        return pMin + rand() % (pMax - pMin);
    } else {
        return pMin;
    }
}

// FUNCTION: CARMA2_HW 0x005642b5
// FUNCTION: CARMA2_SW 0x0055f955
// FUNCTION: CARMA2_CHEAT 0x00569ea5
int C2_HOOK_FASTCALL S3IRandomBetweenLog__dup(int pMin, int pMax, int pDefault) {
    double dbl;

    if (pMin == -1 || pMin >= pMax) {
        return pDefault;
    } else {
        dbl = exp(S3FRandomBetween2(log(pMin), log(pMax)));
        return (int)(ldexp(dbl, -16) * pDefault);
    }
}

// FUNCTION: CARMA2_HW 0x0056432c
// FUNCTION: CARMA2_SW 0x0055f9cc
// FUNCTION: CARMA2_CHEAT 0x00569f1c
double C2_HOOK_FASTCALL S3FRandomBetween2(double pMin, double pMax) {

    return (pMax - pMin) * (double)rand() / 32767.0 + pMin;
}

// FUNCTION: CARMA2_HW 0x005663a0
// FUNCTION: CARMA2_SW 0x00561a40
// FUNCTION: CARMA2_CHEAT 0x0056bf90
int C2_HOOK_FASTCALL S3IRandomBetween__dup(int pMin, int pMax, int pDefault) {

    if (pMin == -1) {
        return pDefault;
    }
    if (pMin < pMax) {
        return pMin + rand() % (pMax - pMin);
    } else {
        return pMin;
    }
}

// FUNCTION: CARMA2_HW 0x005663dd
// FUNCTION: CARMA2_SW 0x00561a7d
// FUNCTION: CARMA2_CHEAT 0x0056bfcd
int C2_HOOK_FASTCALL S3IRandomBetweenLog(int pMin, int pMax, int pDefault) {
    double dbl;

    if (pMin == -1 || pMin >= pMax) {
        return pDefault;
    } else {
        dbl = exp(S3FRandomBetween(log(pMin), log(pMax)));
        return (int)(ldexp(dbl, -16) * pDefault);
    }
}

// FUNCTION: CARMA2_HW 0x005656b7
// FUNCTION: CARMA2_SW 0x00560d57
// FUNCTION: CARMA2_CHEAT 0x0056b2a7
int C2_HOOK_FASTCALL S3FreeUnboundChannels(void) {
    tS3_channel* channel;
    tS3_channel* next_channel;

    channel = gS3_unbound_channels;
    while (channel != NULL) {
        next_channel = channel->next;
        S3MemFree(channel);
        channel = next_channel;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x005656ea
// FUNCTION: CARMA2_SW 0x00560d8a
// FUNCTION: CARMA2_CHEAT 0x0056b2da
int C2_HOOK_FASTCALL S3GetTerminationReason(tS3_channel* pChannel) {

    return pChannel->termination_reason;
}

// FUNCTION: CARMA2_HW 0x005656fb
// FUNCTION: CARMA2_SW 0x00560d9b
// FUNCTION: CARMA2_CHEAT 0x0056b2eb
int C2_HOOK_FASTCALL S3GetRepetitions(tS3_channel* pChannel) {

    return pChannel->repetitions;
}

// FUNCTION: CARMA2_HW 0x0056570c
// FUNCTION: CARMA2_SW 0x00560dac
// FUNCTION: CARMA2_CHEAT 0x0056b2fc
int C2_HOOK_FASTCALL S3CountActiveChannels(tS3_outlet* pOutlet) {
    int count;
    tS3_channel* channel;

    count = 0;
    if (gS3_enabled != 0) {
        channel = pOutlet->channel_list;
        while (channel != NULL) {
            if (channel->active != 0) {
                count += 1;
            }
            channel = channel->next;
        }
        return count;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x005657f5
// FUNCTION: CARMA2_SW 0x00560e95
// FUNCTION: CARMA2_CHEAT 0x0056b3e5
int C2_HOOK_FASTCALL S3SoundStillPlaying(int pTag) {
    tS3_channel *channel;

    if (gS3_enabled) {
        if (pTag == 0) {
            return 0;
        }

        channel = S3GetChannelForTag(pTag);
        if (channel == NULL) {
            return 0;
        }

        if (S3ServiceChannel(channel) != 0) {
            return 1;
        }
    }

    return 0;
}

// FUNCTION: CARMA2_HW 0x0056583f
// FUNCTION: CARMA2_SW 0x00560edf
// FUNCTION: CARMA2_CHEAT 0x0056b42f
int C2_HOOK_FASTCALL S3GetLastError(void) {

    return gS3_last_error;
}

// FUNCTION: CARMA2_HW 0x005649c8
// FUNCTION: CARMA2_SW 0x00560068
// FUNCTION: CARMA2_CHEAT 0x0056a5b8
int C2_HOOK_FASTCALL S3SetVolume(int pVolume) {
    tS3_outlet* outlet;

    if (gS3_enabled) {
        if (pVolume > 255) {
            pVolume = 255;
        }
        if (pVolume < 0) {
            pVolume = 0;
        }
        outlet = gS3_state.outlets;
        for (; outlet != NULL; ) {
            S3SetOutletVolume(outlet, pVolume);
            outlet = outlet->next;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00564a56
// FUNCTION: CARMA2_SW 0x005600f6
// FUNCTION: CARMA2_CHEAT 0x0056a646
tS3_error_codes C2_HOOK_FASTCALL S3UpdateFrequencySampleChannel(tS3_sound_tag pChannel_tag, int pPitch) {
    tS3_channel* channel;

    if (gS3_enabled) {
        if (pPitch == -1) {
            pPitch = 0x10000;
        }
        channel = S3GetChannelForTag(pChannel_tag);
        if (channel == NULL) {
            return eS3_error_bad_stag;
        }
        if (channel->type == 0) {
            channel->rate = (int)((double)channel->descriptor->buffer_description->sample_rate
                    * ldexp((double)pPitch, -16));
            if (!PDS3UpdateChannelFrequency(channel)) {
                return eS3_error_function_failed;
            }
        }
    }
    return eS3_error_none;
}

// FUNCTION: CARMA2_HW 0x0056a280
// FUNCTION: CARMA2_SW 0x00565920
// FUNCTION: CARMA2_CHEAT 0x0056fe68
int C2_HOOK_FASTCALL S3ServiceSpatialSound(tS3_channel* pChannel) {

    (void) pChannel;
    return 0;
}

// FUNCTION: CARMA2_HW 0x0056a410
// FUNCTION: CARMA2_SW 0x00565ab0
// FUNCTION: CARMA2_CHEAT 0x00570000
void C2_HOOK_FASTCALL S3EnableMidi(void) {

    gS3_enable_midi = 1;
}

// FUNCTION: CARMA2_HW 0x005665d4
// FUNCTION: CARMA2_SW 0x00561c74
// FUNCTION: CARMA2_CHEAT 0x0056c1c4
tS3_sound_source* C2_HOOK_FASTCALL S3CreateSoundSource(void* pPosition, void* pVelocity, tS3_outlet* pBound_outlet) {
    tS3_sound_source* src;
    tS3_sound_source* tail;

    C2_HOOK_BUG_ON(sizeof(tS3_sound_source) != 0x44);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_sound_source, next, 0x18);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_sound_source, prev, 0x14);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_sound_source, bound_outlet, 0x10);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_sound_source, position_ptr, 0x8);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tS3_sound_source, velocity_ptr, 0xc);

    src = S3MemAllocate(sizeof(tS3_sound_source), kMem_S3_source);
    if (src == NULL) {
        gS3_last_error = eS3_error_memory;
        return NULL;
    }
    memset(src, 0, sizeof(tS3_sound_source));
    src->bound_outlet = pBound_outlet;
    src->position_ptr = pPosition;
    src->velocity_ptr = pVelocity;
    tail = gS3_state.sources;
    if (tail == NULL) {
        gS3_state.sources = src;
    } else {
        while (tail->next != NULL) {
            tail = tail->next;
        }
        tail->next = src;
        src->prev = tail;
    }
    gS3_state.count_sources += 1;
    return src;
}

// FUNCTION: CARMA2_HW 0x00566590
// FUNCTION: CARMA2_SW 0x00561c30
// FUNCTION: CARMA2_CHEAT 0x0056c180
tS3_sound_source* C2_HOOK_FASTCALL S3CreateSoundSourceBR(br_vector3* pPosition, br_vector3* pVelocity, tS3_outlet* pBound_outlet) {
    tS3_sound_source* source;

    if (gS3_enabled) {
        source = S3CreateSoundSource(pPosition, pVelocity, pBound_outlet);
        if (source != NULL) {
            source->brender_vector = 1;
        }
        return source;
    } else {
        return NULL;
    }
}

// FUNCTION: CARMA2_HW 0x00565bbc
// FUNCTION: CARMA2_SW 0x0056125c
// FUNCTION: CARMA2_CHEAT 0x0056b7ac
int C2_HOOK_FASTCALL S3IsCDAEnabled(void) {

    if (gS3_CDA_enabled) {
        return 1;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x00564200
// FUNCTION: CARMA2_SW 0x0055f8a0
// FUNCTION: CARMA2_CHEAT 0x00569df0
void C2_HOOK_FASTCALL S3CalculateRandomizedFields(tS3_channel* chan, tS3_descriptor* desc) {
    int vol;

    vol = S3IRandomBetween(desc->min_volume, desc->max_volume, 128);
    chan->source_volume = vol;
    chan->volume_multiplier = vol;
    chan->field_0x28 = 0.0f;
    if (desc->type == 0 && desc->buffer_description != NULL) {
        chan->rate = S3IRandomBetweenLog__dup(desc->min_pitch, desc->max_pitch, desc->buffer_description->sample_rate);
    }
}

// FUNCTION: CARMA2_HW 0x00565b4b
// FUNCTION: CARMA2_SW 0x005611eb
// FUNCTION: CARMA2_CHEAT 0x0056b73b
int C2_HOOK_FASTCALL S3CalculatePriority(int pPriority, int pVolumeFactor) {

    return pVolumeFactor / 40 + pPriority;
}

// FUNCTION: CARMA2_HW 0x00565864
// FUNCTION: CARMA2_SW 0x00560f04
// FUNCTION: CARMA2_CHEAT 0x0056b454
int C2_HOOK_FASTCALL S3GenerateTag(tS3_outlet* outlet) {
    gS3_tag_seed += 256;
    return gS3_tag_seed | outlet->id;
}

// FUNCTION: CARMA2_HW 0x00565904
// FUNCTION: CARMA2_SW 0x00560fa4
// FUNCTION: CARMA2_CHEAT 0x0056b4f4
tS3_channel* C2_HOOK_FASTCALL S3AllocateChannel(tS3_outlet* pOutlet, int pPriority) {
    tS3_channel* channel;
    int lowest_priority;
    int prio;
    tS3_channel* lowest_priority_chan;

    channel = pOutlet->channel_list;
    lowest_priority_chan = channel;
    if (channel != NULL) {
        while (channel != NULL) {
            if (channel->active && !channel->needs_service) {
                if (lowest_priority_chan->descriptor != NULL) {
                    lowest_priority = S3CalculatePriority(lowest_priority_chan->descriptor->priority, lowest_priority_chan->volume_multiplier);
                } else {
                    lowest_priority = 0;
                }
                if (channel->descriptor != NULL) {
                    prio = S3CalculatePriority(channel->descriptor->priority, channel->volume_multiplier);
                } else {
                    prio = 0;
                }
                lowest_priority_chan = lowest_priority < prio ? lowest_priority_chan : channel;
            } else if (!channel->needs_service) {
                channel->active = 1;
                return channel;
            }
            channel = channel->next;
        }
        if (lowest_priority_chan->descriptor != NULL && !lowest_priority_chan->needs_service) {
            lowest_priority = S3CalculatePriority(lowest_priority_chan->descriptor->priority, lowest_priority_chan->volume_multiplier);
        } else {
            lowest_priority = 0;
        }
        if (pPriority > lowest_priority && !lowest_priority_chan->needs_service) {
            lowest_priority_chan->termination_reason = 2;
            S3StopChannel(lowest_priority_chan);
            lowest_priority_chan->active = 1;
        }
    }
    return NULL;
}


// FUNCTION: CARMA2_HW 0x00569b86
// FUNCTION: CARMA2_SW 0x00565226
// FUNCTION: CARMA2_CHEAT 0x0056f777
int C2_HOOK_FASTCALL S3MIDILoadSong2(tS3_channel* pChannel) {
    return 0;
}

// FUNCTION: CARMA2_HW 0x0056a473
// FUNCTION: CARMA2_SW 0x00565b13
// FUNCTION: CARMA2_CHEAT 0x00570063
tS3_error_codes C2_HOOK_FASTCALL S3MIDILoadSong(tS3_channel* pChannel) {
    if (S3MIDILoadSong2(pChannel) != 0) {
        return eS3_error_load_song;
    }
    return eS3_error_none;
}

// FUNCTION: CARMA2_HW 0x00564d4a
// FUNCTION: CARMA2_SW 0x005603ea
// FUNCTION: CARMA2_CHEAT 0x0056a93a
void C2_HOOK_FASTCALL S3ReverseSample(tS3_effect_tag pEffect, tS3_sound_tag pTag) {
    tS3_channel* channel = S3GetChannelForTag(pTag);
    if (channel != NULL) {
        PDReverseAudio(channel);
    }
}

// FUNCTION: CARMA2_HW 0x00564d75
// FUNCTION: CARMA2_SW 0x00560415
// FUNCTION: CARMA2_CHEAT 0x0056a965
int C2_HOOK_FASTCALL S3SetSampleFilterCallbacks(tS3_sample_filter pEnable, tS3_sample_filter pDisable) {

    if (pEnable != NULL) {
        gS3_sample_filter_func = pEnable;
    }
    if (pDisable != NULL) {
        gS3_sample_filter_disable_func = pDisable;
    } else if (pDisable == NULL) {
        gS3_sample_filter_disable_func = gS3_sample_filter_func;
    }
    if (pEnable == NULL || (pEnable == NULL && pDisable == NULL)) {
        gS3_effects_enabled = 0;
    } else {
        gS3_effects_enabled = 1;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00564de0
// FUNCTION: CARMA2_SW 0x00560480
// FUNCTION: CARMA2_CHEAT 0x0056a9d0
int C2_HOOK_FASTCALL S3ExecuteSampleFilterFuncs(tS3_channel* pChannel) {

    if (gS3_effects_enabled & (!pChannel->descriptor->effects_enabled)) {
        gS3_sample_filter_func(1, pChannel->tag);
        pChannel->descriptor->effects_enabled = 1;
    } else if ((!gS3_effects_enabled) & pChannel->descriptor->effects_enabled) {
        gS3_sample_filter_disable_func(1, pChannel->tag);
        pChannel->descriptor->effects_enabled = 0;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0056a493
// FUNCTION: CARMA2_SW 0x00565b33
// FUNCTION: CARMA2_CHEAT 0x00570083
tS3_error_codes C2_HOOK_FASTCALL S3PlayMIDI(tS3_channel* pChannel) {

    if (gS3_enable_midi && pChannel->type == 1) {
        PDS3StopMidiChannel(pChannel);
        pChannel->active = 1;
        return PDS3StartMidiChannel(pChannel);
    } else {
        return eS3_error_none;
    }
}

// FUNCTION: CARMA2_HW 0x00569d3f
// FUNCTION: CARMA2_SW 0x005653df
// FUNCTION: CARMA2_CHEAT 0x0056f930
int C2_HOOK_FASTCALL S3SetMIDIVolume2(tS3_channel* pChannel, int pVolume) {
    uintptr_t mciDevice;

    mciDevice = pChannel->mciDevice;
    (void) mciDevice;

    return 0;
}

// FUNCTION: CARMA2_HW 0x0056a505
// FUNCTION: CARMA2_SW 0x00565ba5
// FUNCTION: CARMA2_CHEAT 0x005700f5
int C2_HOOK_FASTCALL S3SetMIDIVolume(tS3_channel* pChannel, int pVolume) {

    if (pVolume < 0) {
        pVolume = 0;
    }
    if (pVolume > 255) {
        pVolume = 255;
    }
    if (gS3_enable_midi) {
        S3SetMIDIVolume2(pChannel, pVolume);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00565bd3
// FUNCTION: CARMA2_SW 0x00561273
// FUNCTION: CARMA2_CHEAT 0x0056b7c3
tS3_error_codes C2_HOOK_FASTCALL S3PlayCDA(tS3_channel* pChannel) {
    tS3_error_codes result;

    result = eS3_error_none;
    if (gS3_CDA_enabled) {
        result = PDS3PlayCDAChannel(pChannel);
    }
    return result;
}

// FUNCTION: CARMA2_HW 0x00564565
// FUNCTION: CARMA2_SW 0x0055fc05
// FUNCTION: CARMA2_CHEAT 0x0056a155
int C2_HOOK_FASTCALL S3StartSound(tS3_outlet* pOutlet, tS3_sound_id pSound) {
    tS3_channel* channel;
    tS3_descriptor* desc;
    int priority;

    if (gS3_enabled) {
        if (pOutlet == NULL) {
            gS3_last_error = eS3_error_bad_id;
            return 0;
        }
        desc = S3GetDescriptorByID(pSound);
        if (desc == NULL) {
            gS3_last_error = eS3_error_bad_id;
            return 0;
        }

        C2_HOOK_BUG_ON(sizeof(gS3_channel_template) != 0x78);

        memset(&gS3_channel_template, 0, sizeof(gS3_channel_template));
        S3CalculateRandomizedFields(&gS3_channel_template, desc);
        priority = S3CalculatePriority(gS3_channel_template.volume_multiplier, desc->priority);
        channel = S3AllocateChannel(pOutlet, priority);
        if (channel == NULL) {
            gS3_last_error = eS3_error_channel_alloc;
            return 0;
        }
        channel->source_volume = gS3_channel_template.source_volume;
        channel->volume_multiplier = gS3_channel_template.volume_multiplier;
        channel->field_0x28 = gS3_channel_template.field_0x28;
        channel->rate = gS3_channel_template.rate;

        if (desc->type == 2) {
        } else if (desc->type == 0 && !(desc->buffer_description != NULL && desc->flags != 2)) {
            if (!S3LoadSample(pSound)) {
                channel->needs_service = 1;
                gS3_last_error = eS3_error_load_sound;
                return 0;
            }
        }
        if (channel->descriptor != NULL && channel->descriptor->type == 1 && channel->descriptor->sample_id != pSound) {
            S3ClearBufferOfMidiChannel(channel->tag);
        }
        channel->spatial_sound = 0;
        channel->sound_source_ptr = NULL;
        channel->descriptor = desc;
        channel->type = desc->type;
        channel->repetitions = desc->repeat_rate <= 0 ? 0 : desc->repeat_rate;
        channel->needs_service = 0;
        channel->termination_reason = eS3_tr_natural;
        channel->tag = S3GenerateTag(pOutlet);
        if (desc->type == 1 && desc->buffer_description == NULL && S3MIDILoadSong(channel) != 0) {
            channel->needs_service = 1;
            return 0;
        } else if (channel->type == 0) {
            S3ExecuteSampleFilterFuncs(channel);
            if (S3PlaySample(channel, desc) == 0) {
                gS3_last_error = eS3_error_start_sound;
                channel->needs_service = 1;
                return 0;
            }
        } else if (channel->type == 1) {
            if (S3PlayMIDI(channel) != 0) {
                channel->needs_service = 1;
                gS3_last_error = eS3_error_start_song;
                return 0;
            }
            S3SetMIDIVolume(channel, channel->volume_multiplier);
        } else if (channel->type == 2 && S3PlayCDA(channel) != 0) {
            channel->needs_service = 1;
            gS3_last_error = eS3_error_start_cda;
            return 0;
        }
        return channel->tag;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00564807
// FUNCTION: CARMA2_SW 0x0055fea7
// FUNCTION: CARMA2_CHEAT 0x0056a3f7
int C2_HOOK_FASTCALL S3SetChannelVolume(int pChannel_tag, int pVolume) {
    tS3_channel* channel;
    if (gS3_enabled) {

        channel = S3GetChannelForTag(pChannel_tag);
        if (channel == NULL) {
            return eS3_error_bad_stag;
        }
        if (pVolume < 0) {
            pVolume = 0x80;
        }
        if (pVolume > 255) {
            pVolume = 255;
        }
        if (channel->type == 0) {
            channel->volume_multiplier = pVolume;
            if (!PDS3UpdateChannelVolume(channel)) {
                return eS3_error_function_failed;
            }
        } else if (channel->type == 1) {
            S3SetMIDIVolume(channel, pVolume);
        } else if (channel->type == 2) {
            S3UpdateCDAVolume(channel, pVolume);
        }
    }
    return eS3_error_none;
}

// FUNCTION: CARMA2_HW 0x005648c3
// FUNCTION: CARMA2_SW 0x0055ff63
// FUNCTION: CARMA2_CHEAT 0x0056a4b3
tS3_error_codes C2_HOOK_FASTCALL S3SetChannelPitch(tS3_sound_tag pChannel_tag, int pPitch) {
    tS3_channel* channel;

    if (gS3_enabled) {
        if (pPitch == -1) {
            pPitch = 0x10000;
        }
        channel = S3GetChannelForTag(pChannel_tag);
        if (channel == NULL) {
            return eS3_error_bad_stag;
        }
        if (channel->type == 0) {
            channel->rate = (int)((double)channel->descriptor->buffer_description->sample_rate
                    * ldexp((double)pPitch, -16));
            if (!PDS3UpdateChannelFrequency(channel)) {
                return eS3_error_function_failed;
            }
        }
    }
    return eS3_error_none;
}

// FUNCTION: CARMA2_HW 0x00564e9b
// FUNCTION: CARMA2_SW 0x0056053b
// FUNCTION: CARMA2_CHEAT 0x0056aa8b
int C2_HOOK_FASTCALL S3StartSound2(tS3_outlet* pOutlet, tS3_sound_id pSound, int pRepeats, int pLeft_volume, int pRight_volume,  tS32 pLeft_pitch, tS32 pRight_pitch) {
    tS3_descriptor* desc;
    tS3_channel *channel;
    float normalized_delta_volume;
    int prio;

    if (gS3_enabled) {
        desc = S3GetDescriptorByID(pSound);
        if (desc == NULL) {
            gS3_last_error = eS3_error_bad_id;
            return 0;
        }
        if (pLeft_volume < 0) {
            pLeft_volume = 0x80;
        }
        if (pRight_volume < 0) {
            pRight_volume = 0x80;
        }
        if (0xff < pLeft_volume) {
            pLeft_volume = 0xff;
        }
        if (0xff < pRight_volume) {
            pRight_volume = 0xff;
        }
        normalized_delta_volume = (float)(pRight_volume - pLeft_volume) / 255.0f;

        prio = S3CalculatePriority((pLeft_volume + pRight_volume) / 2, desc->priority);
        channel = S3AllocateChannel(pOutlet, prio);
        if (channel == NULL) {
            gS3_last_error = eS3_error_channel_alloc;
            return 0;
        }
        if (desc->type == 2) {
        } else {
            if (desc->type == 0) {
                if (desc->buffer_description == NULL) {
                    if (!S3LoadSample(pSound) || (desc->flags & 0x2)) {
                        channel->needs_service = 1;
                        gS3_last_error = eS3_error_load_sound;
                        return 0;
                    }
                }
            }
        }
        if (channel->descriptor != NULL && channel->descriptor->type == 1 && channel->descriptor->sample_id != pSound) {
            S3ClearBufferOfMidiChannel(channel->tag);
        }
        channel->spatial_sound = 0;
        channel->descriptor = desc;
        channel->needs_service = 0;
        channel->termination_reason = 0;
        channel->type = desc->type;
        channel->sound_source_ptr = NULL;
        channel->repetitions = pRepeats <= 0 ? 0 : pRepeats;
        S3CalculateRandomizedFields(channel, desc);
        channel->volume_multiplier = (pLeft_volume + pRight_volume) / 2;
        channel->field_0x28 = normalized_delta_volume;
        channel->tag = S3GenerateTag(pOutlet);
        if (pLeft_pitch == -1) {
            pLeft_pitch = 0x10000;
        }
        if (pRight_pitch == -1) {
            pRight_pitch = 0x10000;
        }
        channel->rate = (int)((double)channel->rate * ldexp((double)pLeft_pitch, -16));
        if (!pOutlet->independent_pitch) {
            channel->rate = (int)((double)channel->rate * ldexp((double)pRight_pitch, -16));
        }
        if (desc->type == 1 && desc->buffer_description == NULL && S3MIDILoadSong(channel) != eS3_error_none) {
            channel->needs_service = 1;
            return 0;
        } else if (channel->type == 0) {
            S3ExecuteSampleFilterFuncs(channel);
            if (!S3PlaySample(channel, desc)) {
                channel->needs_service = 1;
                gS3_last_error = eS3_error_start_sound;
                return 0;
            }
        } else if (channel->type == 1) {
            if (S3PlayMIDI(channel)) {
                channel->needs_service = 1;
                gS3_last_error = eS3_error_start_song;
                return 0;
            }
            S3SetMIDIVolume(channel, channel->volume_multiplier);
        } else if (channel->type == 2 && S3PlayCDA(channel)) {
            channel->needs_service = 1;
            gS3_last_error = eS3_error_start_cda;
            return 0;
        }
        return channel->tag;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x0056a687
// FUNCTION: CARMA2_SW 0x00565d27
// FUNCTION: CARMA2_CHEAT 0x00570277
tS3_error_codes C2_HOOK_FASTCALL S3MIDITagHasStoppedPlaying(int pTag) {
    tS3_channel* channel;

    if (gS3_enable_midi) {
        channel = S3GetChannelForTag(pTag);
        if (channel == NULL) {
            return eS3_error_bad_stag;
        }
        if (channel->type == 1) {
            return PDS3IsMIDIStopped(channel);
        }
    }
    return eS3_error_digi_init;
}

// FUNCTION: CARMA2_HW 0x0056a866
// FUNCTION: CARMA2_SW 0x00565f06
// FUNCTION: CARMA2_CHEAT 0x00570456
int C2_HOOK_FASTCALL S3ServiceMIDIChannel(tS3_channel* pChannel) {

    if (gS3_enable_midi && pChannel->type == 1) {
        if (S3MIDITagHasStoppedPlaying(pChannel->tag)) {
            S3PlayMIDI(pChannel);
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00565d1a
// FUNCTION: CARMA2_SW 0x005613ba
// FUNCTION: CARMA2_CHEAT 0x0056b90a
int C2_HOOK_FASTCALL S3IsCDAPlaying(void) {

    return PDS3IsCDAPlaying();
}

// FUNCTION: CARMA2_HW 0x00565d24
// FUNCTION: CARMA2_SW 0x005613c4
// FUNCTION: CARMA2_CHEAT 0x0056b914
int C2_HOOK_FASTCALL S3UpdateCDAVolume(tS3_channel* pChannel, int pVolume) {

    if (pVolume < 0) {
        pVolume = 0;
    }
    if (pVolume > 255) {
        pVolume = 255;
    }
    if (gS3_CDA_enabled) {
        PDS3UpdateCDAVolume(pChannel, pVolume);
    }
    return 0;
}
