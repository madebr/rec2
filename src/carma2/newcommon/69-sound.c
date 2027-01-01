/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2027 rec2 developers
 */

#include "69-sound.h"

#include "00-car.h"
#include "08-loading1.h"
#include "18-graphics2.h"
#include "23-piping.h"
#include "28-world3.h"
#include "30-opponent.h"
#include "37-brucetrk.h"
#include "41-utility.h"
#include "52-errors.h"
#include "55-volume.h"
#include "70-packfile.h"
#include "globvars.h"
#include "platform.h"
#include "rec2_macros.h"
#include "s3/internal/audio.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// GLOBAL: CARMA2_HW 0x00684550
// GLOBAL: CARMA2_SW 0x0067ec90
// GLOBAL: CARMA2_CHEAT 0x0068bdf8
const char* gPed_sound_path;

// GLOBAL: CARMA2_HW 0x0068b898
// GLOBAL: CARMA2_SW 0x00685df8
// GLOBAL: CARMA2_CHEAT 0x00693140
int gCD_fully_installed;

// GLOBAL: CARMA2_HW 0x00684558
// GLOBAL: CARMA2_SW 0x0067ec98
// GLOBAL: CARMA2_CHEAT 0x0068be00
int gServicing_sound;

// GLOBAL: CARMA2_HW 0x00684560
// GLOBAL: CARMA2_SW 0x0067eca0
// GLOBAL: CARMA2_CHEAT 0x0068be08
int gSound_sources_inited;

// GLOBAL: CARMA2_HW 0x00684544
// GLOBAL: CARMA2_SW 0x0067ec84
// GLOBAL: CARMA2_CHEAT 0x0068bdec
tU32 gLast_sound_service;

// GLOBAL: CARMA2_HW 0x0068454c
// GLOBAL: CARMA2_SW 0x0067ec8c
// GLOBAL: CARMA2_CHEAT 0x0068bdf4
int gCDA_started_playing;

// GLOBAL: CARMA2_HW 0x00684548
// GLOBAL: CARMA2_SW 0x0067ec88
// GLOBAL: CARMA2_CHEAT 0x0068bdf0
tU32 gNext_track_finished_check;

// GLOBAL: CARMA2_HW 0x00684564
// GLOBAL: CARMA2_SW 0x0067eca4
// GLOBAL: CARMA2_CHEAT 0x0068be0c
int gMusic_available;

// GLOBAL: CARMA2_HW 0x00684568
// GLOBAL: CARMA2_SW 0x0067eca8
// GLOBAL: CARMA2_CHEAT 0x0068be10
int gINT_00684568;

// GLOBAL: CARMA2_HW 0x00684554
// GLOBAL: CARMA2_SW 0x0067ec94
// GLOBAL: CARMA2_CHEAT 0x0068bdfc
int gINT_00684554;

// GLOBAL: CARMA2_HW 0x00595c44
// GLOBAL: CARMA2_SW 0x00590ba4
// GLOBAL: CARMA2_CHEAT 0x0059c59c
int gINT_00595c44 = 1;

// GLOBAL: CARMA2_HW 0x00595c20
// GLOBAL: CARMA2_SW 0x00590b80
// GLOBAL: CARMA2_CHEAT 0x0059c578
int gINT_00595c20 = 9998;

// GLOBAL: CARMA2_HW 0x0068455c
// GLOBAL: CARMA2_SW 0x0067ec9c
// GLOBAL: CARMA2_CHEAT 0x0068be04
undefined4 gUNK_0068455c;

// GLOBAL: CARMA2_HW 0x0079e13c
// GLOBAL: CARMA2_SW 0x0079469c
// GLOBAL: CARMA2_CHEAT 0x007a57dc
int gCD_is_disabled;

// GLOBAL: CARMA2_HW 0x00595c78
// GLOBAL: CARMA2_SW 0x00590bd8
// GLOBAL: CARMA2_CHEAT 0x0059c5d0
int gRandom_CDA_tunes[8] = { 9600, 9601, 9602, 9603, 9604, 9605, 9606, 9607 };

// GLOBAL: CARMA2_HW 0x00595c98
// GLOBAL: CARMA2_SW 0x00590bf8
// GLOBAL: CARMA2_CHEAT 0x0059c5f0
int gRandom_CDA_tunes_1[4] = { 9600, 9601, 9602, 9603 };

// GLOBAL: CARMA2_HW 0x00595ca8
// GLOBAL: CARMA2_SW 0x00590c08
// GLOBAL: CARMA2_CHEAT 0x0059c600
int gRandom_CDA_tunes_2[4] = { 9604, 9605, 9606, 9607 };

// GLOBAL: CARMA2_HW 0x00595c50
// GLOBAL: CARMA2_SW 0x00590bb0
// GLOBAL: CARMA2_CHEAT 0x0059c5a8
int gLast_tune = -1;

// GLOBAL: CARMA2_HW 0x00595c28
// GLOBAL: CARMA2_SW 0x00590b88
// GLOBAL: CARMA2_CHEAT 0x0059c580
const char* gSound_periodicity_choices[3] = {
    "RANDOM",
    "PERIODIC",
    "CONTINUOUS",
};

// GLOBAL: CARMA2_HW 0x00595c48
// GLOBAL: CARMA2_SW 0x00590ba8
// GLOBAL: CARMA2_CHEAT 0x0059c5a0
int gSound_detail_level = 1;

// GLOBAL: CARMA2_HW 0x00684570
// GLOBAL: CARMA2_SW 0x0067ecb0
// GLOBAL: CARMA2_CHEAT 0x0068be18
tEnvironment_sound_source gEnvironment_sound_sources[5] = { 0 };

// GLOBAL: CARMA2_HW 0x006845fc
// GLOBAL: CARMA2_SW 0x0067ed3c
// GLOBAL: CARMA2_CHEAT 0x0068bea4
tS3_outlet* gEffects_outlet = NULL;

// GLOBAL: CARMA2_HW 0x00684600
// GLOBAL: CARMA2_SW 0x0067ed40
// GLOBAL: CARMA2_CHEAT 0x0068bea8
tS3_outlet* gCar_outlet = NULL;

// GLOBAL: CARMA2_HW 0x00684604
// GLOBAL: CARMA2_SW 0x0067ed44
// GLOBAL: CARMA2_CHEAT 0x0068beac
tS3_outlet* gEngine_outlet = NULL;

// GLOBAL: CARMA2_HW 0x00684608
// GLOBAL: CARMA2_SW 0x0067ed48
// GLOBAL: CARMA2_CHEAT 0x0068beb0
tS3_outlet* gDriver_outlet = NULL;

// GLOBAL: CARMA2_HW 0x0068460c
// GLOBAL: CARMA2_SW 0x0067ed4c
// GLOBAL: CARMA2_CHEAT 0x0068beb4
tS3_outlet* gPedestrians_outlet = NULL;

// GLOBAL: CARMA2_HW 0x00684610
// GLOBAL: CARMA2_SW 0x0067ed50
// GLOBAL: CARMA2_CHEAT 0x0068beb8
tS3_outlet* gMusic_outlet = NULL;

// GLOBAL: CARMA2_HW 0x00684614
// GLOBAL: CARMA2_SW 0x0067ed54
// GLOBAL: CARMA2_CHEAT 0x0068bebc
tS3_outlet* gXXX_outlet = NULL;

// GLOBAL: CARMA2_HW 0x0079e160
// GLOBAL: CARMA2_SW 0x007946c0
// GLOBAL: CARMA2_CHEAT 0x007a5800
tS3_outlet* gIndexed_outlets[7] = { 0 };

// GLOBAL: CARMA2_HW 0x0079e17c
// GLOBAL: CARMA2_SW 0x007946dc
// GLOBAL: CARMA2_CHEAT 0x007a581c
int gEnvironmental_sound_sources_buffer_index = 0;

// GLOBAL: CARMA2_HW 0x00595c38
// GLOBAL: CARMA2_SW 0x00590b98
// GLOBAL: CARMA2_CHEAT 0x0059c590
const char* gSound_generator_type_names[3] = {
    "NONCAR",
    "ACTOR",
    "POINT",
};

// GLOBAL: CARMA2_HW 0x00655dd8
// GLOBAL: CARMA2_SW 0x00650cc0
// GLOBAL: CARMA2_CHEAT 0x0065c658
int gVirgin_pass = 1;

// GLOBAL: CARMA2_HW 0x00595c4c
// GLOBAL: CARMA2_SW 0x00590bac
// GLOBAL: CARMA2_CHEAT 0x0059c5a4
int gOld_sound_detail_level = -1;

// GLOBAL: CARMA2_HW 0x0079e120
// GLOBAL: CARMA2_SW 0x00794680
// GLOBAL: CARMA2_CHEAT 0x007a57c0
br_vector3 gCamera_left;

// GLOBAL: CARMA2_HW 0x0079e130
// GLOBAL: CARMA2_SW 0x00794690
// GLOBAL: CARMA2_CHEAT 0x007a57d0
br_vector3 gCamera_position;

// GLOBAL: CARMA2_HW 0x0079e180
// GLOBAL: CARMA2_SW 0x007946e0
// GLOBAL: CARMA2_CHEAT 0x007a5820
br_vector3 gOld_camera_position;

// GLOBAL: CARMA2_HW 0x0079ea60
// GLOBAL: CARMA2_SW 0x00794fc0
// GLOBAL: CARMA2_CHEAT 0x007a6100
br_vector3 gCamera_velocity;

// GLOBAL: CARMA2_HW 0x00684540
// GLOBAL: CARMA2_SW 0x0067ec80
// GLOBAL: CARMA2_CHEAT 0x0068bde8
tU32 gNext_sound_generator_munging;

// GLOBAL: CARMA2_HW 0x0079e18c
// GLOBAL: CARMA2_SW 0x007946ec
// GLOBAL: CARMA2_CHEAT 0x007a582c
int gCount_environmental_sound_sources;

// GLOBAL: CARMA2_HW 0x0079e140
// GLOBAL: CARMA2_SW 0x007946a0
// GLOBAL: CARMA2_CHEAT 0x007a57e0
undefined4 gDAT_0079e140;

// GLOBAL: CARMA2_HW 0x0079e1a0
// GLOBAL: CARMA2_SW 0x00794700
// GLOBAL: CARMA2_CHEAT 0x007a5840
tEnvironment_sound_generator_info gEnvironmental_sound_sources_buffer[2][20];

// FUNCTION: CARMA2_HW 0x00500060
// FUNCTION: CARMA2_SW 0x004fb940
// FUNCTION: CARMA2_CHEAT 0x00505d10
void C2_HOOK_FASTCALL SplungeSomeData(void* pData, br_size_t size) {

    // empty
}

// FUNCTION: CARMA2_HW 0x00454f40
// FUNCTION: CARMA2_SW 0x00454cd0
// FUNCTION: CARMA2_CHEAT 0x004554a0
void C2_HOOK_FASTCALL UsePathFileToDetermineIfFullInstallation(void) {

    char line1[80];
    char line2[80];
    char line3[80];
    char path_file[80];
    FILE* fp;

    strcpy(path_file, gApplication_path);
    strcat(path_file, (char*)gDir_separator);
    strcat(path_file, "PATHS.TXT");

    if (PDCheckDriveExists(path_file)) {
        fp = PFfopen(path_file, "rt");
        if (fp != NULL) {
            line1[0] = '\0';
            line2[0] = '\0';
            line3[0] = '\0';
            GetALineWithNoPossibleService(fp, line1);
            GetALineWithNoPossibleService(fp, line2);
            GetALineWithNoPossibleService(fp, line3);
            PFfclose(fp);
            if (strcmp(line3, "Full") == 0) {
                gCD_fully_installed = 1;
            }
        }
    } else {
        gCD_fully_installed = 1;
    }
}

// FUNCTION: CARMA2_HW 0x00455080
// FUNCTION: CARMA2_SW 0x00454e10
// FUNCTION: CARMA2_CHEAT 0x004555e0
void C2_HOOK_FASTCALL InitSound(void) {
    tPath_name the_path;
    int engine_channel_count;
    int car_channel_count;
    int ped_channel_count;
    int xxx_channel_count;

    if (gVirgin_pass) {
        PathCat(the_path, gApplication_path, "SOUND");
        PathCat(the_path, the_path, "SOUND.TXT");
        if (gSound_override) {
            gSound_available = gSound_enabled = 0;
        } else {
            gSound_available = gSound_enabled = S3Init(the_path, gAusterity_mode, gPed_sound_path) == 0;
        }
        S3Set3DSoundEnvironment(0.14492753f, -1.0f, -1.0f);
        gVirgin_pass = 0;
        gCD_is_disabled = 0;
        UsePathFileToDetermineIfFullInstallation();
    }
    if (!gSound_available) {
        return;
    }
    if (gSound_detail_level == 0) {
        engine_channel_count = 2;
        ped_channel_count = 3;
        car_channel_count = 2;
        xxx_channel_count = 1;
    } else if (gSound_detail_level == 1) {
        engine_channel_count = 4;
        car_channel_count = 3;
        ped_channel_count = 4;
        xxx_channel_count = 3;
    } else {
        ped_channel_count = 5;
        engine_channel_count = 6;
        car_channel_count = 4;
        xxx_channel_count = 5;
    }
    if (gDriver_outlet == NULL) {
        gIndexed_outlets[0] = gDriver_outlet = S3CreateOutlet(1, 1);
        if (gDriver_outlet == NULL) {
            gSound_available = 0;
            return;
        }
    }
    if (gMusic_outlet == NULL) {
        gIndexed_outlets[2] = gMusic_outlet = S3CreateOutlet(1, 1);
        gMusic_available = gMusic_outlet != NULL;
        DRS3SetOutletVolume(gMusic_outlet, gProgram_state.music_volume);
    }
    if (gOld_sound_detail_level != gSound_detail_level) {
        if (gCar_outlet != NULL) {
            S3ReleaseOutlet(gCar_outlet);
            gCar_outlet = NULL;
        }
        if (gPedestrians_outlet != NULL) {
            S3ReleaseOutlet(gPedestrians_outlet);
            gPedestrians_outlet = NULL;
        }
        if (gEngine_outlet != NULL) {
            S3ReleaseOutlet(gEngine_outlet);
            gEngine_outlet = NULL;
        }
        if (gXXX_outlet != NULL) {
            S3ReleaseOutlet(gXXX_outlet);
            gXXX_outlet = NULL;
        }
        if (gEngine_outlet == NULL) {
            gIndexed_outlets[1] = gEngine_outlet = S3CreateOutlet(engine_channel_count, engine_channel_count);
            if (gEngine_outlet == NULL) {
                gSound_available = 0;
                return;
            }
            DRS3SetOutletVolume(gEngine_outlet, gProgram_state.effects_volume);
        }
        if (gCar_outlet == NULL) {
            gIndexed_outlets[3] = gCar_outlet = S3CreateOutlet(car_channel_count, car_channel_count);
            if (gCar_outlet == NULL) {
                gSound_available = 0;
                return;
            }
            DRS3SetOutletVolume(gCar_outlet, gProgram_state.effects_volume);
        }
        if (gPedestrians_outlet == NULL) {
            gIndexed_outlets[4] = gPedestrians_outlet = S3CreateOutlet(ped_channel_count, ped_channel_count);
            if (gPedestrians_outlet == NULL) {
                gSound_available = 0;
                return;
            }
            DRS3SetOutletVolume(gPedestrians_outlet, gProgram_state.effects_volume);
        }
        if (gXXX_outlet == NULL) {
            gIndexed_outlets[5] = gXXX_outlet = S3CreateOutlet(xxx_channel_count, xxx_channel_count);
            if (gXXX_outlet == NULL) {
                gSound_available = 0;
                return;
            }
            DRS3SetOutletVolume(gXXX_outlet, gProgram_state.effects_volume);
        }
    }
    if (gEffects_outlet == NULL) {
        gIndexed_outlets[5] = gEffects_outlet = S3CreateOutlet(2, 2);
        if (gEffects_outlet == NULL) {
            gSound_available = 0;
            return;
        }
        DRS3SetOutletVolume(gEffects_outlet, gProgram_state.effects_volume);
    }
    gOld_sound_detail_level = gSound_detail_level;
    SetSoundVolumes(0);
}

// FUNCTION: CARMA2_HW 0x00455690
// FUNCTION: CARMA2_SW 0x00455420
// FUNCTION: CARMA2_CHEAT 0x00455bd0
tS3_sound_tag C2_HOOK_FASTCALL DRS3StartSound(tS3_outlet* pOutlet, tS3_sound_id pSound) {

    if (gSound_enabled) {
        if (pSound != eSoundId_pratcam_whirr_noise && !(pSound >= 3000 && pSound <= 3007) && !(pSound >= 5300 && pSound <= 5320)) {
            PipeSingleSound(pOutlet, pSound, 0, 0, -1, NULL);
        }
        return S3StartSound(pOutlet, pSound);
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x004556f0
// FUNCTION: CARMA2_SW 0x00455480
int C2_HOOK_FASTCALL DRS3StartSoundNoPiping(tS3_outlet* pOutlet, tS3_sound_id pSound) {

    if (gSound_enabled) {
        return S3StartSound(pOutlet, pSound);
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x00455710
// FUNCTION: CARMA2_SW 0x004554a0
// FUNCTION: CARMA2_CHEAT 0x00455c50
int C2_HOOK_FASTCALL DRS3StartSound2(tS3_outlet *pOutlet, tS3_sound_id pSound, int pRepeats, int pLeft_volume, int pRight_volume, int pLeft_pitch, int pRight_pitch) {

    if (gSound_enabled) {
        if (pOutlet != gMusic_outlet
                && pSound != 1000
                && !(pSound >= 3000 && pSound <= 3007)
                && !(pSound >= 5300 && pSound <= 5320)
                && (pLeft_volume != 0 || pRight_volume != 0)) {
            PipeSingleSound(pOutlet, pSound, pLeft_volume, pRight_volume, pLeft_pitch, NULL);
        }
        return S3StartSound2(pOutlet, pSound, pRepeats, pLeft_volume, pRight_volume, pLeft_pitch, pRight_pitch);
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x004557a0
// FUNCTION: CARMA2_SW 0x00455530
// FUNCTION: CARMA2_CHEAT 0x00455ce0
int C2_HOOK_FASTCALL DRS3ChangeVolume(int pChannel_id, int pVolume) {

    if (gSound_enabled) {
        return S3SetChannelVolume(pChannel_id, pVolume);
    } else {
        return 0;
    }
}

// DRS3ChangeLRVolume

// FUNCTION: CARMA2_HW 0x004557e0
// FUNCTION: CARMA2_SW 0x00455570
// FUNCTION: CARMA2_CHEAT 0x00455d20
int C2_HOOK_FASTCALL DRS3ChangePitch(tS3_sound_tag pTag, int pNew_pitch) {

    if (gSound_enabled) {
        return S3SetChannelPitch(pTag, pNew_pitch);
    } else {
        return 0;
    }
}

// DRS3ChangeSpeed

// FUNCTION: CARMA2_HW 0x00455820
// FUNCTION: CARMA2_SW 0x004555b0
// FUNCTION: CARMA2_CHEAT 0x00455d60
int C2_HOOK_FASTCALL DRS3ChangePitchSpeed(tS3_sound_tag pTag, int pNew_pitch) {

    if (gSound_enabled) {
        return S3UpdateFrequencySampleChannel(pTag, pNew_pitch);
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x00455840
// FUNCTION: CARMA2_SW 0x004555d0
// FUNCTION: CARMA2_CHEAT 0x00455d80
int C2_HOOK_FASTCALL DRS3StopSound(tS3_sound_tag pSound_tag) {

    if (gSound_enabled) {
        return S3StopSound(pSound_tag);
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x00455860
// FUNCTION: CARMA2_SW 0x004555f0
// FUNCTION: CARMA2_CHEAT 0x00455da0
tS3_error_codes C2_HOOK_FASTCALL DRS3LoadSound(tS3_sound_id pThe_sound) {

    if (gSound_enabled) {
        return S3LoadSample(pThe_sound);
    } else {
        return eS3_error_none;
    }
}

// FUNCTION: CARMA2_HW 0x004558a0
// FUNCTION: CARMA2_SW 0x00455630
void C2_HOOK_FASTCALL DRS3Service(void) {

    if (gSound_enabled) {
        S3Service(gProgram_state.cockpit_on && gProgram_state.cockpit_image_index >= 0, 1);
    }
}

// FUNCTION: CARMA2_HW 0x00455880
// FUNCTION: CARMA2_SW 0x00455610
// FUNCTION: CARMA2_CHEAT 0x00455dc0
int C2_HOOK_FASTCALL DRS3ReleaseSound(tS3_sound_id pThe_sound) {

    if (gSound_enabled) {
        return S3ReleaseSound(pThe_sound);
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x004558f0
// FUNCTION: CARMA2_SW 0x00455680
// FUNCTION: CARMA2_CHEAT 0x00455e30
int C2_HOOK_FASTCALL DRS3SoundStillPlaying(int pTag) {

    if (gSound_enabled) {
        return S3SoundStillPlaying(pTag);
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x00455910
// FUNCTION: CARMA2_SW 0x004556a0
// FUNCTION: CARMA2_CHEAT 0x00455e50
void C2_HOOK_FASTCALL DRS3ShutDown(void) {

    if (gSound_enabled) {
        gSound_enabled = 0;
        S3DisableSound();
    }
}

// FUNCTION: CARMA2_HW 0x00455930
int C2_HOOK_FASTCALL DRS3SetOutletVolume(tS3_outlet* pOutlet, int pVolume) {

    if (gSound_enabled) {
        return S3SetOutletVolume(pOutlet, pVolume);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00455950
// FUNCTION: CARMA2_SW 0x004556e0
int C2_HOOK_FASTCALL DRS3SetVolume(int pVolume) {

    if (gSound_enabled) {
        return S3SetVolume(pVolume);
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x00455970
// FUNCTION: CARMA2_SW 0x00455700
// FUNCTION: CARMA2_CHEAT 0x00455eb0
int C2_HOOK_FASTCALL DRS3StopOutletSound(tS3_outlet* pOutlet) {

    if (gSound_enabled) {
        return S3StopOutletSound(pOutlet);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004559e0
// FUNCTION: CARMA2_SW 0x00455770
// FUNCTION: CARMA2_CHEAT 0x00455f20
int C2_HOOK_FASTCALL DRS3StopAllOutletSoundsExceptCDA(void) {

    if (gSound_enabled) {
        DRS3StopOutletSound(gCar_outlet);
        DRS3StopOutletSound(gEngine_outlet);
        DRS3StopOutletSound(gXXX_outlet);
        DRS3StopOutletSound(gEffects_outlet);
        DRS3StopOutletSound(gPedestrians_outlet);
        return 1;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x00455a50
// FUNCTION: CARMA2_SW 0x004557e0
// FUNCTION: CARMA2_CHEAT 0x00455f90
void C2_HOOK_FASTCALL ToggleSoundEnable(void) {

    if (gSound_enabled) {
        S3StopAllOutletSounds();
        S3Disable();
        gSound_enabled = 0;
    } else {
        S3Enable();
        gSound_enabled = 1;
    }
}

// FUNCTION: CARMA2_HW 0x00455a80
// FUNCTION: CARMA2_SW 0x00455810
// FUNCTION: CARMA2_CHEAT 0x00455fc0
void C2_HOOK_FASTCALL SoundService(void) {

    if (!gSound_enabled) {
        return;
    }
    if (gServicing_sound) {
        return;
    }
    gServicing_sound = 1;
    gLast_sound_service = PDGetTotalTime();
    if (gCDA_started_playing) {
        tU32 now = PDGetTotalTime();
        if (now > gNext_track_finished_check && !S3IsCDAPlaying()) {
#ifdef REC2_V101A
            dr_dprintf("CD: Stopping and starting for no apparent reason, playing? %d",0);
#endif
#ifdef REC2_V102A
            dr_dprintf("CDINFO: SoundService(): Stopping & starting CD, time %d, gNext_track_finished_check %d",
                now, gNext_track_finished_check);
#endif
            StopMusic();
            StartMusic();
        }
    }
    DRS3Service();
    gServicing_sound = 0;
}

// FUNCTION: CARMA2_HW 0x00455bb0
// FUNCTION: CARMA2_SW 0x00455940
// FUNCTION: CARMA2_CHEAT 0x004560c0
void C2_HOOK_FASTCALL InitSoundSources(void) {
    int toggle;
    int cat;
    int car_count;
    tCar_spec* car;
    int i;

    toggle = 0;
    if (!gSound_available) {
        return;
    }

    if (!gSound_enabled) {
        ToggleSoundEnable();
        toggle = 1;
    }
    BrVector3Copy(&gCamera_position, (br_vector3*)gCamera_to_world.m[3]);
    BrVector3Scale(&gCamera_left, (br_vector3*)gCamera_to_world.m[0], -1.0f);
    S3BindListenerPositionBRender(&gCamera_position);
    S3BindListenerVelocityBRender(&gCamera_velocity);
    S3BindListenerLeftBRender(&gCamera_left);
    if (!gSound_sources_inited) {

        for (cat = eVehicle_rozzer; cat >= eVehicle_self; cat -= 1) {

            if (cat == eVehicle_self) {
                car_count = 1;
            } else {
                car_count = GetCarCount(cat);
            }
            for (i = 0; i < car_count; i++) {

                PossibleService();
                if (cat == eVehicle_self) {
                    car = &gProgram_state.current_car;
                } else {
                    car = GetCarSpec(cat, i);
                }

                if ((car != NULL && car->driver == eDriver_local_human) || gSound_detail_level >= 3 || cat == eVehicle_rozzer) {

                    car->sound_source = S3CreateSoundSourceBR(&car->pos, &car->vel, gEngine_outlet);
                    if (car->sound_source != NULL) {
                        S3BindAmbientSoundToOutlet(gEngine_outlet, cat != eVehicle_rozzer ? car->engine_noises[0] : eSoundId_Cop_Siren, car->sound_source, 250.0f, 0, 0, 0, BR_FIXED_INT(1), BR_FIXED_INT(1));
                    }
                }
            }
        }

        for (i = 0; i < (int)REC2_ASIZE(gEnvironment_sound_sources); i++) {

            gEnvironment_sound_sources[i].field_0x10 = 0;
            if (gEnvironment_sound_sources[i].source == NULL) {
                gEnvironment_sound_sources[i].source = S3CreateSoundSourceBR(&gEnvironment_sound_sources[i].position, &gZero_v__car, gXXX_outlet);
                if (gEnvironment_sound_sources[i].source != NULL) {
                    S3BindAmbientSoundToOutlet(gXXX_outlet, eSoundId_Cop_Siren, gEnvironment_sound_sources[i].source, 100.0f, 0, 0, 0, S3_FIXED_INT(1), S3_FIXED_INT(1));
                }
            }
        }
        gSound_sources_inited = 1;
    }
    if (toggle) {
        ToggleSoundEnable();
    }

    gCount_environmental_sound_sources = 0;
    gEnvironmental_sound_sources_buffer_index = 0;
    gNext_sound_generator_munging = 0;
}

// FUNCTION: CARMA2_HW 0x00455de0
// FUNCTION: CARMA2_SW 0x00455b70
// FUNCTION: CARMA2_CHEAT 0x004562f0
void C2_HOOK_FASTCALL DisposeSoundSources(void) {
    int cat;
    int car_count;
    int i;
    int toggle;
    tCar_spec* the_car;

    toggle = 0;
    if (gSound_available) {
        if (!gSound_enabled) {
            ToggleSoundEnable();
            toggle = 1;
        }
        if (gSound_sources_inited) {
            DRS3StopOutletSound(gEngine_outlet);
            S3Service(gProgram_state.cockpit_on && gProgram_state.cockpit_image_index >= 0, 0);

            for (cat = eVehicle_rozzer; cat >= eVehicle_self; cat--) {
                if (cat == eVehicle_self) {
                    car_count = 1;
                } else {
                    car_count = GetCarCount(cat);
                }
                for (i = 0; i < car_count; i++) {
                    if (cat == eVehicle_self) {
                        the_car = &gProgram_state.current_car;
                    } else {
                        the_car = GetCarSpec(cat, i);
                    }
                    if ((the_car != NULL && the_car->driver == eDriver_local_human) || gSound_detail_level == 3 || cat == eVehicle_rozzer) {
                        if (the_car->sound_source != NULL) {
                            S3UpdateSoundSource(gEngine_outlet, -1, the_car->sound_source, 0.0f, 0, 0, 0, 0x10000, 0x10000);
                            S3ReleaseSoundSource(the_car->sound_source);
                        }
                        the_car->sound_source = NULL;
                    }
                }
                // FIXME: move outside of car category loop?
                for (i = 0; i < (int)REC2_ASIZE(gEnvironment_sound_sources); i++) {
                    if (gEnvironment_sound_sources[i].source != NULL) {
                        S3BindAmbientSoundToOutlet(gXXX_outlet, -1, gEnvironment_sound_sources[i].source, 100.0f, 0, 0, 0, BR_FIXED_INT(1), BR_FIXED_INT(1));
                    }
                }
            }
            gSound_sources_inited = 0;
        }
        if (toggle) {
            ToggleSoundEnable();
        }
    }
}

// FUNCTION: CARMA2_HW 0x00455f80
// FUNCTION: CARMA2_SW 0x00455d10
// FUNCTION: CARMA2_CHEAT 0x00456490
int C2_HOOK_FASTCALL DRS3StartSound3D(tS3_outlet* pOutlet, int pSound_id, const br_vector3* pInitial_position, const br_vector3* pInitial_velocity, int pRepeats, int pVolume, int pPitch, int pSpeed) {

    if (gSound_enabled) {
        if (pVolume != 0
                && pSound_id != eSoundId_pratcam_whirr_noise
                && !(pSound_id >= 3000 && pSound_id <= 3007)
                && !(pSound_id >= 5300 && pSound_id <= 5320)) {
            PipeSingleSound(pOutlet, pSound_id, pVolume, 0, pPitch, pInitial_position);
                }
        return S3StartSound3D(pOutlet, pSound_id, pInitial_position, pInitial_velocity, pRepeats, pVolume, pPitch, pSpeed);
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x00456070
// FUNCTION: CARMA2_SW 0x00455e00
// FUNCTION: CARMA2_CHEAT 0x00456580
void C2_HOOK_FASTCALL MungeEngineNoise(void) {
    int cat;
    int car_count;
    tCar_spec* the_car;
    float pitch;
    float vol;
    int type_of_engine_noise;
    int i;
    tPhysics_object* collision_info;
    float dx;
    float dy;
    float dz;

    if (!gSound_available || !gProgram_state.racing) {
        return;
    }
    BrVector3Copy(&gCamera_position, (br_vector3*)gCamera_to_world.m[3]);
    gCamera_left.v[0] = gCamera_to_world.m[0][0] * -1.0f;
    gCamera_left.v[1] = gCamera_to_world.m[0][1] * -1.0f;
    gCamera_left.v[2] = gCamera_to_world.m[0][2] * -1.0f;
    dx = gCamera_to_world.m[3][0] - gOld_camera_position.v[0];
    dy = gCamera_to_world.m[3][1] - gOld_camera_position.v[1];
    dz = gCamera_to_world.m[3][2] - gOld_camera_position.v[2];
    if (gFrame_period != 0) {
        gCamera_velocity.v[0] = (br_scalar)((double)dx / ((double)gFrame_period / 1000.0));
        gCamera_velocity.v[1] = (br_scalar)((double)dy / ((double)gFrame_period / 1000.0));
        gCamera_velocity.v[2] = (br_scalar)((double)dz / ((double)gFrame_period / 1000.0));
    } else {
        BrVector3Set(&gCamera_velocity, 0.0f, 0.0f, 0.0f);
    }
    BrVector3Copy(&gOld_camera_position, &gCamera_position);
    if (gAction_replay_mode && fabs(ARGetReplayRate()) <= 1.0) {
        ARGetReplayRate();
    }
    for (cat = eVehicle_rozzer; cat >= 0; cat--) {

        if (cat == eVehicle_self) {
            car_count = 1;
        } else {
            car_count = GetCarCount(cat);
        }
        for (i = 0; i < car_count; i++) {

            if (cat == eVehicle_self) {
                the_car = &gProgram_state.current_car;
            } else {
                the_car = GetCarSpec(cat, i);
            }
            if ((the_car != NULL && the_car->driver == eDriver_local_human)
                    || gSound_detail_level >= 3 || cat == eVehicle_rozzer) {

                collision_info = the_car->collision_info;
                BrVector3Copy(&the_car->vel, &collision_info->v);
                if (cat == eVehicle_rozzer) {
                    vol = 255.0f;
                    pitch = (float)S3_FIXED_INT(1);
                } else {
                    if (collision_info->last_special_volume != NULL) {
                        type_of_engine_noise = collision_info->last_special_volume->engine_noise_index;
                    } else {
                        type_of_engine_noise = 0;
                    }
                    pitch = (float)(40960.0 + 10.0 * the_car->revs);
                    if (gAction_replay_mode) {
                        pitch = (float)(int)(fabs((double)ARGetReplayRate()) * pitch);
                    }
                    if (type_of_engine_noise == 1) {
                        pitch = (float)(pitch * 0.75);
                    } else if (type_of_engine_noise == 2) {
                        pitch = (float)(pitch * 0.55);
                    }

                    if (pitch < 4096.0f) {
                        pitch = 4096.0f;
                    }
                    if (pitch > 131072.0f) {
                        pitch = 131072.0f;
                    }

                    vol = (float)(96.0 + (double)the_car->revs * 0.0015);
                    if (type_of_engine_noise == 1) {
                        vol = (float)(vol * 5.0);
                    } else if (type_of_engine_noise == 2) {
                        vol = (float)(vol * 2.0);
                    } else {
                        vol *= 2.5;
                    }
                    vol = MIN(vol, 255);
                }
                if (the_car->field_0x4d4 > 1.0) {
                    vol = (float)(vol * (1.0 + (the_car->field_0x4d4 - 1.0f) / 12.0f));
                }
                S3UpdateSoundSource(gEngine_outlet, -1, the_car->sound_source, (float)(gAction_replay_mode ? 300 : 250), 0, 0, (int)vol, (int)pitch, S3_FIXED_INT(1));
            }
        }
    }
    SoundService();
}

// FUNCTION: CARMA2_HW 0x00456530
// FUNCTION: CARMA2_SW 0x004562c0
// FUNCTION: CARMA2_CHEAT 0x00456a10
void C2_HOOK_FASTCALL SetSoundVolumes(int pCD_audio) {

    if (!gSound_enabled) {
        return;
    }
    if (gEffects_outlet != NULL) {
        DRS3SetOutletVolume(gEffects_outlet, gProgram_state.effects_volume);
    }
    DRS3SetOutletVolume(gCar_outlet, gProgram_state.effects_volume);
    DRS3SetOutletVolume(gEngine_outlet, gProgram_state.effects_volume);
    DRS3SetOutletVolume(gDriver_outlet, gProgram_state.effects_volume);
    DRS3SetOutletVolume(gPedestrians_outlet, gProgram_state.effects_volume);
    if (gINT_00595c44) {
        dr_dprintf("CD: Setting volume to %d", gProgram_state.music_volume);
        if (!gCDA_started_playing && !pCD_audio) {
            dr_dprintf("CD: Hasn't played yet, so not stopping/starting it");
        } else {
            if (gProgram_state.music_volume < 128) {
                StopMusic();
            } else {
                StartMusic();
            }
        }
    } else {
        DRS3SetOutletVolume(gMusic_outlet, gProgram_state.music_volume);
    }
}

// FUNCTION: CARMA2_HW 0x004566a0
// FUNCTION: CARMA2_SW 0x00456430
// FUNCTION: CARMA2_CHEAT 0x00456b60
tS3_outlet* C2_HOOK_FASTCALL GetOutletFromIndex(int pIndex) {

    return gIndexed_outlets[pIndex];
}

// FUNCTION: CARMA2_HW 0x004566b0
// FUNCTION: CARMA2_SW 0x00456440
// FUNCTION: CARMA2_CHEAT 0x00456b70
int C2_HOOK_FASTCALL GetIndexFromOutlet(tS3_outlet* pOutlet) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gIndexed_outlets); i++) {
        if (gIndexed_outlets[i] == pOutlet) {
            return i;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x004566d0
// FUNCTION: CARMA2_SW 0x00456460
// FUNCTION: CARMA2_CHEAT 0x00456b90
int C2_HOOK_FASTCALL DRS3StartCDA(int pSound) {

    if (pSound == 9999 || pSound == 9998 || pSound == 9997) {
        gINT_00595c20 = pSound;
    }
    if (!gCD_is_disabled && gMusic_available && !gINT_00684554 && !gINT_00684568 && S3IsCDAEnabled()) {
#ifdef REC2_V101A
        dr_dprintf("CD: Starting track id %d", pSound);
#else
        dr_dprintf("CDINFO: DRS3StartCDA(): Requested track id %d", pSound);
#endif
        gCDA_started_playing = 1;
        S3StopOutletSound(gMusic_outlet);
        if (gSound_enabled) {
            S3Service(gProgram_state.cockpit_on != 0 && gProgram_state.cockpit_image_index >= 0, 0);
            /* Random CDA track */
            if (pSound == 9999 || pSound == 9998 || pSound == 9997) {
                do {
                    switch (pSound) {
                        case 9997:
                            pSound = gRandom_CDA_tunes_2[IRandomBetween(0, REC2_ASIZE(gRandom_CDA_tunes_2) - 1)];
                            break;
                        case 9998:
                            pSound = gRandom_CDA_tunes_1[IRandomBetween(0, REC2_ASIZE(gRandom_CDA_tunes_1) - 1)];
                            break;
                        default:
                            pSound = gRandom_CDA_tunes[IRandomBetween(0, REC2_ASIZE(gRandom_CDA_tunes) - 1)];
                    }
                } while (pSound == gLast_tune);
            }
            gLast_tune = pSound;
            gINT_00684554 = DRS3StartSoundNoPiping(gMusic_outlet, pSound);
            gINT_00684568 = gINT_00684554;
#ifdef REC2_V102A
            if (!gINT_00684554) {
                dr_dprintf("CDINFO: DRS3StartCDA(): Chosen actual CD track %d", pSound);
            }
#endif
            gUNK_0068455c = 0;
        }
    }
    return gINT_00684568;
}

void C2_HOOK_FASTCALL DRS3StopCDA(void) {

    if (gCD_fully_installed && gMusic_available && gINT_00684568 != 0) {
        S3StopSound(gINT_00684568);
        gINT_00684554 = 0;
        gINT_00684568 = 0;
    }
}

// FUNCTION: CARMA2_HW 0x00456840
// FUNCTION: CARMA2_SW 0x004565d0
// FUNCTION: CARMA2_CHEAT 0x00456cf0
void C2_HOOK_FASTCALL StartMusicTrack(int pMusic_track) {

    StopMusic();
    if (!gINT_00595c44 || gProgram_state.music_volume >= 128) {
        gNext_track_finished_check = PDGetTotalTime() + 10000;
#ifdef REC2_V102A
        dr_dprintf("CDINFO: StartMusicTrack(): New gNext_track_finished_check %d", (int)gNext_track_finished_check);
#endif
        gINT_00684568 = DRS3StartCDA(pMusic_track);
    }
}

// FUNCTION: CARMA2_HW 0x004568c0
void C2_HOOK_FASTCALL StartMusic(void) {

    if (!gINT_00595c44 || gProgram_state.music_volume >= 128) {
        if (!S3IsCDAPlaying()) {
#ifdef REC2_V102A
            gNext_track_finished_check = PDGetTotalTime() + 10000;
            dr_dprintf("CDINFO: StartMusic(): New gNext_track_finished_check %d", gNext_track_finished_check);
#endif
            gINT_00684568 = DRS3StartCDA(gINT_00595c20);
        }
    }
}

// FUNCTION: CARMA2_HW 0x00456910
// FUNCTION: CARMA2_SW 0x004566a0
// FUNCTION: CARMA2_CHEAT 0x00456d90
void C2_HOOK_FASTCALL StopMusic(void) {

    if (gCD_fully_installed) {
        DRS3StopCDA();
    }
}

// FUNCTION: CARMA2_HW 0x00456950
// FUNCTION: CARMA2_SW 0x004566e0
// FUNCTION: CARMA2_CHEAT 0x00456dd0
void C2_HOOK_FASTCALL SetSoundDetailLevel(int pLevel) {

    gSound_detail_level = pLevel;
}

// FUNCTION: CARMA2_HW 0x00456960
// FUNCTION: CARMA2_SW 0x004566f0
// FUNCTION: CARMA2_CHEAT 0x00456de0
void C2_HOOK_FASTCALL ReallySetSoundDetailLevel(int pLevel) {

    DRS3StopAllOutletSoundsExceptCDA();
    DisposeSoundSources();
    gSound_detail_level = pLevel;
    InitSound();
    InitSoundSources();
}

// FUNCTION: CARMA2_HW 0x004569e0
// FUNCTION: CARMA2_SW 0x00456770
// FUNCTION: CARMA2_CHEAT 0x00456e60
int C2_HOOK_FASTCALL GetSoundDetailLevel(void) {

    return gSound_detail_level;
}

// FUNCTION: CARMA2_HW 0x004569f0
// FUNCTION: CARMA2_SW 0x00456780
// FUNCTION: CARMA2_CHEAT 0x00456e70
void C2_HOOK_FASTCALL ReadSoundSpec(FILE* pF, tSpecial_volume_soundfx_data* pSpec) {
    int i;
    float f1, f2;

    pSpec->periodicity = GetALineAndInterpretCommand(pF, gSound_periodicity_choices, REC2_ASIZE(gSound_periodicity_choices));
    if (pSpec->periodicity != kSoundFxPeriodicity_None) {
        switch (pSpec->periodicity) {
        case kSoundFxPeriodicity_Periodic:
            f1 = GetAScalar(pF);
            pSpec->period = (int)(1000.0f * f1);
            break;
        case kSoundFxPeriodicity_Random:
            GetPairOfFloats(pF, &f1, &f2);
            pSpec->random.min_gap = (int)(1000.0f * f1);
            pSpec->random.max_gap = (int)(1000.0f * f2);
            break;
#ifdef REC2_FIX_BUGS
        default:
            break;
#endif
        }
        pSpec->max_deviation = S3_FIXED_INT(GetAnInt(pF)) / 100;
        pSpec->count_sound_alternatives = GetAnInt(pF);

        C2_HOOK_BUG_ON(REC2_ASIZE(pSpec->sound_alternatives) != 5);
        if (pSpec->count_sound_alternatives > (int)REC2_ASIZE(pSpec->sound_alternatives)) {
            FatalError(kFatalError_TooManyEnvironmentalSoundAlternatives);
        }
        for (i = 0; i < pSpec->count_sound_alternatives; i++) {

            pSpec->sound_alternatives[i] = LoadSingleSound(&gTrack_storage_space, GetAnInt(pF));
        }
        pSpec->field_0xc = 0;
    }
}

inline void C2_HOOK_FASTCALL TryToSetEnvironmentalSound(const br_vector3* pPos, int pArg2, void* pSrc_object, tSpecial_volume_soundfx_data* pEnv_info, int pVolume) {
    int i;
    int free_index;
    tEnvironment_sound_source* source;

    free_index = -1;
    for (i = 0, source = gEnvironment_sound_sources; i < (int)REC2_ASIZE(gEnvironment_sound_sources); i++, source++) {
        if (source->field_0x10 == pArg2 && source->field_0x14 == pSrc_object) {
            break;
        }
        if (source->field_0x10 == 0) {
            free_index = i;
        }
    }
    if (i == REC2_ASIZE(gEnvironment_sound_sources)) {
        if (free_index >= 0) {
            source = &gEnvironment_sound_sources[free_index];
            source->field_0x10 = pArg2;
            source->field_0x14 = pSrc_object;
        } else {
            source = NULL;
        }
    }
    if (source != NULL) {
        source->position = *pPos;
        source->field_0x18 = 1;
        S3UpdateSoundSource(gXXX_outlet,
            (tU16)pEnv_info->sound_alternatives[IRandomBetween(0, pEnv_info->count_sound_alternatives - 1)],
            source->source, -1.0f, -1, -1, pVolume,
            IRandomPosNeg(pEnv_info->max_deviation) + S3_FIXED_INT(1), -1);
    }
}

// FUNCTION: CARMA2_HW 0x00456c60
// FUNCTION: CARMA2_SW 0x004569f0
// FUNCTION: CARMA2_CHEAT 0x004570e0
void C2_HOOK_FASTCALL DoAnEnvironmentalSound(void* pSrc_object, tSpecial_volume_soundfx_data* pEnv_info, int pVolume, br_vector3* pPos) {
    tU32 the_time;
    int start_sound;

    the_time = GetTotalTime();
    start_sound = 0;
    switch (pEnv_info->periodicity) {
    case kSoundFxPeriodicity_Random:
        if (the_time >= pEnv_info->field_0xc) {
            start_sound = 1;
            pEnv_info->field_0xc = IRandomBetween(pEnv_info->random.min_gap, pEnv_info->random.max_gap) + the_time;
        }
        break;
    case kSoundFxPeriodicity_Periodic:
        if (the_time >= pEnv_info->field_0xc) {
            start_sound = 1;
            if (the_time - pEnv_info->field_0xc > (tU32)pEnv_info->period) {
                pEnv_info->field_0xc = the_time + pEnv_info->period;
            } else {
                pEnv_info->field_0xc += pEnv_info->period;
            }
        }
        break;
    case kSoundFxPeriodicity_Continuous:
        TryToSetEnvironmentalSound(pPos, 1, pSrc_object, pEnv_info, pVolume);
        gDAT_0079e140 = 1;
        break;
    default:
        break;
    }
    if (start_sound) {
        DRS3StartSound3D(gXXX_outlet,
            (tU16)pEnv_info->sound_alternatives[IRandomBetween(0, pEnv_info->count_sound_alternatives - 1)],
            pPos,
            &gZero_v__car,
            1,
            pVolume,
            IRandomPosNeg(pEnv_info->max_deviation) + S3_FIXED_INT(1),
            S3_FIXED_INT(1));
    }
}

// FUNCTION: CARMA2_HW 0x00456af0
// FUNCTION: CARMA2_SW 0x00456880
// FUNCTION: CARMA2_CHEAT 0x00456f70
void C2_HOOK_FASTCALL DoEnvSound(tSpecial_volume* pVolume, br_vector3* pP, tSpecial_volume_soundfx_type pType, tSpecial_volume_soundfx_data* pSound_data, float pSound_dist, br_vector3* pSound_dir) {
    br_vector3 pos;
    br_vector3 dir;

    if (gAmbient_sound && pType != kSoundFx_None) {
        if (pType == kSoundFx_Saturated) {
            if (pSound_dist != 0.0f) {
                BrVector3Normalise(&dir, pSound_dir);
                BrVector3Scale(&dir, &dir, -pSound_dist);
                BrVector3Add(&pos, pP, &dir);
            } else {
                BrVector3Copy(&pos, pP);
            }
        } else {
            pos.v[0] = SRandomPosNeg(10.0f) + pP->v[0];
            pos.v[1] = SRandomPosNeg(10.0f) + pP->v[1];
            pos.v[2] = SRandomPosNeg(10.0f) + pP->v[2];
        }
        DoAnEnvironmentalSound(pVolume, pSound_data, (int)((float)((10.0f - pSound_dist) * 255.0f) / 10.0f), &pos);
    }
}

// FUNCTION: CARMA2_HW 0x00457260
// FUNCTION: CARMA2_SW 0x00456ff0
// FUNCTION: CARMA2_CHEAT 0x004576e0
intptr_t C2_HOOK_FASTCALL FoundSoundSource(br_actor* pActor, void* pContext) {
    tEnvironment_sound_generator_vector* vector;
    tEnvironment_sound_generator_info* info;

    vector = pContext;
    if (vector->count < 20) {
        info = &vector->sources[vector->count];
        vector->count++;
        info->actor = pActor;
        info->generator = &gProgram_state.track_sound_generators[10 * (pActor->model->identifier[1] - '0') + pActor->model->identifier[2] - '0'];
        if (info->generator->type == kSoundGeneratorType_noncar && pActor->identifier[3] == '!') {
            info->soundfx = info->generator->fx2_noncar;
        } else {
            info->soundfx = info->generator->fx;
        }
        BrVector3Copy(&info->pos, &pActor->t.t.translate.t);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00456ea0
// FUNCTION: CARMA2_SW 0x00456c30
// FUNCTION: CARMA2_CHEAT 0x00457320
void C2_HOOK_FASTCALL MungeSoundGenerators(void) {
    int i;
    int j;
    int src_count;
    tU32 the_time;
    tEnvironment_sound_generator_vector found_sources;
    tTrackSoundGenerator* generator;
    tEnvironment_sound_generator_info* src;
    tEnvironment_sound_generator_info* src_prev;
    tNon_car_spec* non_car;
    br_actor* actor;
    void* src_obj;
    float distance;

    the_time = GetTotalTime();
    if (gAmbient_sound) {
        if (the_time - gNext_sound_generator_munging >= 200) {
            gNext_sound_generator_munging += 200;
            found_sources.count = 0;
            found_sources.sources = gEnvironmental_sound_sources_buffer[gEnvironmental_sound_sources_buffer_index ^ 1];
            ProcessNearbyActors(&gProgram_state.track_spec, (br_vector3*)gCamera_to_world.m[3], 10.0f, 1, ')', 0, 0x1003, FoundSoundSource, &found_sources);
            generator = gProgram_state.track_sound_generators;
            for (i = 0; i < gProgram_state.count_track_sound_generators; i++, generator++) {
                if (generator->type == kSoundGeneratorType_point && (float)sqrt(Vector3DistanceSquared(&generator->point, (br_vector3*)gCamera_to_world.m[3])) < 100.0f) {
                    src = &found_sources.sources[found_sources.count];
                    found_sources.count++;
                    src->generator = generator;
                    src->soundfx = generator->fx;
                    src->pos = generator->point;
                    src->actor = NULL;
                }
            }
            for (i = 0; i < gNum_active_non_cars; i++) {
                non_car = gActive_non_car_list[i];
                actor = non_car->collision_info->actor;
                if (actor != NULL && actor->model != NULL
                        && actor->model->identifier != NULL && actor->model->identifier[0] == ')'
                        && Vector3DistanceSquared(&actor->t.t.translate.t, (br_vector3*)gCamera_to_world.m[3]) < 100.0f) {
                    src_count = found_sources.count;
                    FoundSoundSource(actor, &found_sources);
                    if (found_sources.count > src_count && !Vector3IsZero(&non_car->collision_info->v)) {
                        found_sources.sources[src_count].soundfx = found_sources.sources[src_count].generator->fx1_noncar;
                    }
                }
            }
            src = found_sources.sources;
            for (i = 0; i < found_sources.count; i++, src++) {
                src_prev = gEnvironmental_sound_sources_buffer[gEnvironmental_sound_sources_buffer_index];
                for (j = 0; j < gCount_environmental_sound_sources; j++, src_prev++) {
                    if (src_prev->generator == src->generator && src_prev->actor == src->actor) {
                        src->soundfx.field_0xc = src_prev->soundfx.field_0xc;
                        break;
                    }
                }
            }
            gEnvironmental_sound_sources_buffer_index ^= 1;
            gCount_environmental_sound_sources = found_sources.count;
        }
        src = gEnvironmental_sound_sources_buffer[gEnvironmental_sound_sources_buffer_index];
        for (i = 0; i < gCount_environmental_sound_sources; i++, src++) {
            distance = (float)sqrt(Vector3DistanceSquared(&src->pos, (br_vector3*)gCamera_to_world.m[3]));
            if (src->actor != NULL) {
                src_obj = src->actor;
            } else {
                src_obj = src->generator;
            }
            DoAnEnvironmentalSound(src_obj, &src->soundfx, (int)(((10.0f - distance) * 255.0f) / 10.0f), &src->pos);
        }
    }
}

// FUNCTION: CARMA2_HW 0x00456e20
// FUNCTION: CARMA2_SW 0x00456bb0
// FUNCTION: CARMA2_CHEAT 0x004572a0
void C2_HOOK_FASTCALL MungeEnvironmentalSound(void) {
    int i;

    if (gAmbient_sound) {
        for (i = 0; i < (int)REC2_ASIZE(gEnvironment_sound_sources); i++) {
            gEnvironment_sound_sources[i].field_0x18 = 0;
        }
        if (!gFaded_palette) {
            FindSpecialVolume((br_vector3*)gCamera_to_world.m[3], NULL, 1);
            MungeSoundGenerators();
        }
        for (i = 0; i < (int)REC2_ASIZE(gEnvironment_sound_sources); i++) {
            if (gEnvironment_sound_sources[i].field_0x18 == 0 && gEnvironment_sound_sources[i].field_0x10 != 0) {
                S3UpdateSoundSource(gXXX_outlet, -1, gEnvironment_sound_sources[i].source, -1.0f, -1, -1, 0, -1, -1);
                gEnvironment_sound_sources[i].field_0x10 = 0;
            }
        }
    }
}

void C2_HOOK_FASTCALL BuggerModelName(tTrack_spec* pTrack_spec, const char* pName, int pIndex) {
    br_model* model;
    char identifier[4];

    sprintf(identifier, "%c%02d", ')', pIndex);
    model = BrModelFind(pName);
    if (model == NULL || model->identifier == NULL) {
#ifdef REC2_FIX_BUGS
        FatalError(kFatalError_CannotFindModelReferencedInSoundGeneratorList_S, identifier);
#else
        FatalError(kFatalError_CannotFindModelReferencedInSoundGeneratorList_S);
#endif
    } else {
        memcpy(model->identifier, identifier, sizeof(identifier));
    }
}

// FUNCTION: CARMA2_HW 0x004572f0
// FUNCTION: CARMA2_SW 0x00457080
// FUNCTION: CARMA2_CHEAT 0x00457770
void C2_HOOK_FASTCALL ReadSoundGenerators(tTrack_spec* pTrack_spec, FILE* pF) {
    char name[32];
    tTrackSoundGenerator* generator;
    int i;

    gProgram_state.count_track_sound_generators = GetAnInt(pF);
    if (gProgram_state.count_track_sound_generators != 0) {

        gProgram_state.track_sound_generators = BrMemAllocate(gProgram_state.count_track_sound_generators * sizeof(tTrackSoundGenerator), kMem_sound_generator);
        for (i = 0, generator = gProgram_state.track_sound_generators; i < gProgram_state.count_track_sound_generators; i++, generator++) {

            generator->type = GetALineAndInterpretCommand(pF, gSound_generator_type_names, REC2_ASIZE(gSound_generator_type_names));
            switch (generator->type) {
            case kSoundGeneratorType_point: {
                float x;
                float y;
                float z;

                GetThreeFloats(pF, &x, &y, &z);
                BrVector3Set(&generator->point, x, y, z);
                break;
            }
            case kSoundGeneratorType_actor:
                GetAString(pF, name);
                BuggerModelName(pTrack_spec, name, i);
                break;
            case kSoundGeneratorType_noncar:
                GetAString(pF, name);
                BuggerModelName(pTrack_spec, name, i);
                break;
            }
            ReadSoundSpec(pF, &generator->fx);
            if (generator->type == kSoundGeneratorType_noncar) {
                ReadSoundSpec(pF, &generator->fx1_noncar);
                ReadSoundSpec(pF, &generator->fx2_noncar);
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x00457450
// FUNCTION: CARMA2_SW 0x004571e0
// FUNCTION: CARMA2_CHEAT 0x004578d0
void C2_HOOK_FASTCALL WriteOutSoundSpec(FILE* pF, tSpecial_volume_soundfx_data* pSpec) {
    int i;

    if (pSpec->periodicity == kSoundFxPeriodicity_None) {
        fprintf(pF, "NONE\t\t\t\t\t// sound time type\n");
        return;
    }

    fprintf(pF, "%s\t\t\t\t\t// sound time type\n", gSound_periodicity_choices[pSpec->periodicity]);
    switch (pSpec->periodicity) {
    case kSoundFxPeriodicity_Periodic:
        fprintf(pF,"%.2f\t\t\t\t\t// period\n",
            (double)(tU32)pSpec->period / 1000.0);
        break;
    case kSoundFxPeriodicity_Random:
        fprintf(pF, "%.2f,%.2f\t\t\t\t\t// min,max gap\n",
           (double)(tU32)pSpec->random.min_gap / 1000.0,
           (double)(tU32)pSpec->random.max_gap / 1000.0);
        break;
#ifdef REC2_FIX_BUGS
    default:
        break;
#endif
    }
    fprintf(pF, "%d\t\t\t\t\t// max deviation\n", (int)((100.0 * (double)pSpec->max_deviation) / 65536.0));
    fprintf(pF, "%d\t\t\t\t\t// num sounds\n", pSpec->count_sound_alternatives);
    for (i = 0; i < pSpec->count_sound_alternatives; i++) {

        fprintf(pF, "%d\t\t\t\t\t// sound ID\n", (tU16)pSpec->sound_alternatives[i]);
    }
}

// FUNCTION: CARMA2_HW 0x00457570
// FUNCTION: CARMA2_SW 0x00457300
// FUNCTION: CARMA2_CHEAT 0x004579f0
void C2_HOOK_FASTCALL SetDefaultSoundFolderName(void) {

    gPed_sound_path = NULL;
}

// FUNCTION: CARMA2_HW 0x00457580
// FUNCTION: CARMA2_SW 0x00457310
// FUNCTION: CARMA2_CHEAT 0x00457a00
void C2_HOOK_FASTCALL ConfigureBloodPedSoundPath(void) {
    gPed_sound_path = NULL;
}

// FUNCTION: CARMA2_HW 0x00457590
// FUNCTION: CARMA2_SW 0x00457320
// FUNCTION: CARMA2_CHEAT 0x00457a10
void C2_HOOK_FASTCALL ConfigureZombiePedSoundPath(void) {
    gPed_sound_path = "ZOMSOUND";
}

// FUNCTION: CARMA2_HW 0x004575a0
// FUNCTION: CARMA2_SW 0x00457330
// FUNCTION: CARMA2_CHEAT 0x00457a20
void C2_HOOK_FASTCALL ConfigureAlienPedSoundPath(void) {
    gPed_sound_path = "ALSOUND";
}
