/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "08-loading1.h"

#include "01-network.h"
#include "09-funks.h"
#include "10-loading2.h"
#include "13-crush1.h"
#include "16-graphics1.h"
#include "19-font.h"
#include "23-piping.h"
#include "27-powerup.h"
#include "28-world3.h"
#include "30-opponent.h"
#include "38-flicplay.h"
#include "43-pratcam.h"
#include "49-physics.h"
#include "51-smash.h"
#include "52-errors.h"
#include "56-aiworld.h"
#include "60-phil.h"
#include "61-pedestrn-phys.h"
#include "67-lighting.h"
#include "69-sound.h"
#include "70-packfile.h"
#include "41-utility.h"
#include "platform.h"
#include "globvars.h"
#include "globvrpb.h"
#include "rec2_macros.h"

#include <ctype.h>
#include <stdarg.h>
#include "c2_string.h"

#ifdef REC2_MATCHING
#include <windows.h>
#endif

// GLOBAL: CARMA2_HW 0x00655e30
// GLOBAL: CARMA2_SW 0x00650d18
// GLOBAL: CARMA2_CHEAT 0x0065c6b8
int gDecode_thing = '@';

// GLOBAL: CARMA2_HW 0x0058f038
// GLOBAL: CARMA2_SW 0x0058a038
// GLOBAL: CARMA2_CHEAT 0x00594038
int gFirst_drone_processing = 1;

// GLOBAL: CARMA2_HW 0x0079efb8
// GLOBAL: CARMA2_SW 0x00795558
// GLOBAL: CARMA2_CHEAT 0x007a6658
tU32 gTime_stamp_for_this_munging;

// GLOBAL: CARMA2_HW 0x0079efbc
// GLOBAL: CARMA2_SW 0x0079555c
// GLOBAL: CARMA2_CHEAT 0x007a665c
float gTrack_drone_min_y;

// GLOBAL: CARMA2_HW 0x0079efc0
// GLOBAL: CARMA2_SW 0x00795560
// GLOBAL: CARMA2_CHEAT 0x007a6660
float gDrone_delta_time;

// GLOBAL: CARMA2_HW 0x0079efc4
// GLOBAL: CARMA2_SW 0x00795564
// GLOBAL: CARMA2_CHEAT 0x007a6664
tU32 gFrame_period_for_this_munging;

// GLOBAL: CARMA2_HW 0x00658610
// GLOBAL: CARMA2_SW 0x00652ff0
// GLOBAL: CARMA2_CHEAT 0x0065eea0
int gAllow_open_to_fail = 1;

// GLOBAL: CARMA2_HW 0x00658614
// GLOBAL: CARMA2_SW 0x00652ff4
// GLOBAL: CARMA2_CHEAT 0x0065eea4
int g_source_exists = 1;

// GLOBAL: CARMA2_HW 0x006585f0
// GLOBAL: CARMA2_SW 0x00652fd0
// GLOBAL: CARMA2_CHEAT 0x0065ee80
const tU8 gLong_key[16] = {
    0x6c, 0x1b, 0x99, 0x5f, 0xb9, 0xcd, 0x5f, 0x13,
    0xcb, 0x04, 0x20, 0x0e, 0x5e, 0x1c, 0xa1, 0x0e,
};

// GLOBAL: CARMA2_HW 0x00658600
// GLOBAL: CARMA2_SW 0x00652fe0
// GLOBAL: CARMA2_CHEAT 0x0065ee90
const tU8 gOther_long_key[16] = {
    0x67, 0xa8, 0xd6, 0x26, 0xb6, 0xdd, 0x45, 0x1b,
    0x32, 0x7e, 0x22, 0x13, 0x15, 0xc2, 0x94, 0x37,
};

// GLOBAL: CARMA2_HW 0x00763540
// GLOBAL: CARMA2_SW 0x00759aa0
// GLOBAL: CARMA2_CHEAT 0x0076abe0
int gFunk_groove_flags[30];

// FUNCTION: CARMA2_HW 0x0048f830
// FUNCTION: CARMA2_SW 0x0048caa0
// FUNCTION: CARMA2_CHEAT 0x0048f8e0
tU32 C2_HOOK_FASTCALL ReadU32(FILE* pF) {
    tU32 raw_long;

    PFfread(&raw_long, sizeof(raw_long), 1, pF);
    // FIXME: byteswap for BE (introduce LittleEndianToNative macro)
    return raw_long;
}

// FUNCTION: CARMA2_HW 0x0048f850
// FUNCTION: CARMA2_SW 0x0048cac0
// FUNCTION: CARMA2_CHEAT 0x0048f900
tU16 C2_HOOK_FASTCALL ReadU16(FILE* pF) {
    tU16 raw_short;

    PFfread(&raw_short, sizeof(raw_short), 1, pF);
    // FIXME: byteswap for BE
    return raw_short;
}

// FUNCTION: CARMA2_HW 0x0048f870
// FUNCTION: CARMA2_SW 0x0048cae0
// FUNCTION: CARMA2_CHEAT 0x0048f920
tU8 C2_HOOK_FASTCALL ReadU8(FILE* pF) {
    tU8 raw_byte;

    PFfread(&raw_byte, sizeof(raw_byte), 1, pF);
    return raw_byte;
}

// FUNCTION: CARMA2_HW 0x0048f890
// FUNCTION: CARMA2_SW 0x0048cb00
// FUNCTION: CARMA2_CHEAT 0x0048f940
float C2_HOOK_FASTCALL ReadF32(FILE* pF) {
    tU32 u32;
    union {
        float f;
        tU32 u;
    } f_u;

    PFfread(&u32, sizeof(u32), 1, pF);
    // FIXME: byteswap for BE
    f_u.u = u32;
    return f_u.f;
}

// FUNCTION: CARMA2_HW 0x0048f8b0
// FUNCTION: CARMA2_SW 0x0048cb20
// FUNCTION: CARMA2_CHEAT 0x0048f960
tS32 C2_HOOK_FASTCALL ReadS32(FILE* pF) {
    tS32 raw_long;

    PFfread(&raw_long, sizeof(raw_long), 1, pF);
    // FIXME: byteswap for BE
    return raw_long;
}

// FUNCTION: CARMA2_HW 0x0048f8d0
// FUNCTION: CARMA2_SW 0x0048cb40
// FUNCTION: CARMA2_CHEAT 0x0048f980
tS16 C2_HOOK_FASTCALL ReadS16(FILE* pF) {
    tS16 raw_short;

    PFfread(&raw_short, sizeof(raw_short), 1, pF);
    // FIXME: byteswap for BE
    return raw_short;
}

// FUNCTION: CARMA2_HW 0x0048f8f0
// FUNCTION: CARMA2_SW 0x0048cb60
// FUNCTION: CARMA2_CHEAT 0x0048f9a0
tS8 C2_HOOK_FASTCALL ReadS8(FILE* pF) {
    tS8 raw_byte;

    PFfread(&raw_byte, sizeof(raw_byte), 1, pF);
    return raw_byte;
}

// FUNCTION: CARMA2_HW 0x0048f910
// FUNCTION: CARMA2_SW 0x0048cb80
// FUNCTION: CARMA2_CHEAT 0x0048f9c0
void C2_HOOK_FASTCALL WriteU32L(FILE* pF, tU32 pNumber) {
    tU32 raw_long;

    raw_long = pNumber;
    PFfwrite(&raw_long, sizeof(raw_long), 1, pF);
    // FIXME: byteswap for BE
}

// FUNCTION: CARMA2_HW 0x0048f930
// FUNCTION: CARMA2_SW 0x0048cba0
// FUNCTION: CARMA2_CHEAT 0x0048f9e0
void C2_HOOK_FASTCALL WriteU16L(FILE* pF, tU16 pNumber) {
    tU16 raw_short;

    raw_short = pNumber;
    PFfwrite(&raw_short, sizeof(raw_short), 1, pF);
    // FIXME: byteswap for BE
}

// FUNCTION: CARMA2_HW 0x0048f960
// FUNCTION: CARMA2_SW 0x0048cbd0
// FUNCTION: CARMA2_CHEAT 0x0048fa10
void C2_HOOK_FASTCALL WriteU8L(FILE* pF, tU8 pNumber) {
    tU8 raw_byte;

    raw_byte = pNumber;
    PFfwrite(&raw_byte, sizeof(raw_byte), 1, pF);
}

// FUNCTION: CARMA2_HW 0x0048f980
// FUNCTION: CARMA2_SW 0x0048cbf0
// FUNCTION: CARMA2_CHEAT 0x0048fa30
void C2_HOOK_FASTCALL WriteS32L(FILE* pF, tS32 pNumber) {
    tS32 raw_long;

    raw_long = pNumber;
    PFfwrite(&raw_long, sizeof(raw_long), 1, pF);
    // FIXME: byteswap for BE
}

// FUNCTION: CARMA2_HW 0x0048f9a0
// FUNCTION: CARMA2_SW 0x0048cc10
// FUNCTION: CARMA2_CHEAT 0x0048fa50
void C2_HOOK_FASTCALL WriteS16L(FILE* pF, tS16 pNumber) {
    tS16 raw_short;

    raw_short = pNumber;
    PFfwrite(&raw_short, sizeof(raw_short), 1, pF);
    // FIXME: byteswap for BE
}

// FUNCTION: CARMA2_HW 0x0048f9d0
// FUNCTION: CARMA2_SW 0x0048cc40
// FUNCTION: CARMA2_CHEAT 0x0048fa80
void C2_HOOK_FASTCALL WriteS8L(FILE* pF, tS8 pNumber) {
    tS8 raw_byte;

    raw_byte = pNumber;
    PFfwrite(&raw_byte, sizeof(raw_byte), 1, pF);
}

// FUNCTION: CARMA2_HW 0x0048f9f0
// FUNCTION: CARMA2_SW 0x0048cc60
// FUNCTION: CARMA2_CHEAT 0x0048faa0
void C2_HOOK_FASTCALL SkipBytes(FILE* pF, int pBytes_to_skip) {

    PFfseek(pF, pBytes_to_skip, SEEK_CUR);
}

// FUNCTION: CARMA2_HW 0x0048fa00
// FUNCTION: CARMA2_SW 0x0048cc70
// FUNCTION: CARMA2_CHEAT 0x0048fab0
tU32 C2_HOOK_FASTCALL MemReadU32(char** pPtr) {
    tU32 raw_long;

    memcpy(&raw_long, *pPtr, sizeof(raw_long));
    *pPtr += sizeof(raw_long);
    // FIXME: byteswap for BE
    return raw_long;
}

// FUNCTION: CARMA2_HW 0x0048fa10
// FUNCTION: CARMA2_SW 0x0048cc80
// FUNCTION: CARMA2_CHEAT 0x0048fac0
tU16 C2_HOOK_FASTCALL MemReadU16(char** pPtr) {
    tU16 raw_short;

    memcpy(&raw_short, *pPtr, sizeof(raw_short));
    *pPtr += sizeof(raw_short);
    // FIXME: byteswap for BE
    return raw_short;
}

// FUNCTION: CARMA2_HW 0x0048fa20
// FUNCTION: CARMA2_SW 0x0048cc90
// FUNCTION: CARMA2_CHEAT 0x0048fad0
tU8 C2_HOOK_FASTCALL MemReadU8(char** pPtr) {
    tU8 raw_byte;

    memcpy(&raw_byte, *pPtr, sizeof(raw_byte));
    *pPtr += sizeof(raw_byte);
    return raw_byte;
}

// FUNCTION: CARMA2_HW 0x0048fa30
// FUNCTION: CARMA2_SW 0x0048cca0
// FUNCTION: CARMA2_CHEAT 0x0048fae0
tS32 C2_HOOK_FASTCALL MemReadS32(char** pPtr) {
    tS32 raw_long;

    memcpy(&raw_long, *pPtr, sizeof(raw_long));
    *pPtr += sizeof(raw_long);
    // FIXME: byteswap for BE
    return raw_long;
}

// FUNCTION: CARMA2_HW 0x0048fa40
// FUNCTION: CARMA2_SW 0x0048ccb0
// FUNCTION: CARMA2_CHEAT 0x0048faf0
tS16 C2_HOOK_FASTCALL MemReadS16(char** pPtr) {
    tS16 raw_short;

    memcpy(&raw_short, *pPtr, sizeof(raw_short));
    *pPtr += sizeof(raw_short);
    // FIXME: byteswap for BE
    return raw_short;
}

// FUNCTION: CARMA2_HW 0x0048fa50
// FUNCTION: CARMA2_SW 0x0048ccc0
// FUNCTION: CARMA2_CHEAT 0x0048fb00
tS8 C2_HOOK_FASTCALL MemReadS8(char** pPtr) {
    tS8 raw_byte;

    memcpy(&raw_byte, *pPtr, sizeof(raw_byte));
    *pPtr += sizeof(raw_byte);
    return raw_byte;
}

// FUNCTION: CARMA2_HW 0x0048fa60
// FUNCTION: CARMA2_SW 0x0048ccd0
// FUNCTION: CARMA2_CHEAT 0x0048fb10
void C2_HOOK_FASTCALL MemSkipBytes(char** pPtr, int pBytes_to_skip) {

    *pPtr += pBytes_to_skip;
}

// FUNCTION: CARMA2_HW 0x0048fa70
// FUNCTION: CARMA2_SW 0x0048cce0
// FUNCTION: CARMA2_CHEAT 0x0048fb20
int C2_HOOK_FASTCALL GetALineAndInterpretCommand(FILE* pF, const char** pString_list, int pCount) {
    int i;
    char s[256];
    char* str;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    for (i = 0; i < pCount; i++) {
        if (DRStricmp(str, pString_list[i]) == 0) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: CARMA2_HW 0x0048fb00
// FUNCTION: CARMA2_SW 0x0048cd70
// FUNCTION: CARMA2_CHEAT 0x0048fbb0
int C2_HOOK_FASTCALL GetAnInt(FILE* pF) {
    char s[256];
    int value;
    char* str;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%d", &value);
    return value;
}

// FUNCTION: CARMA2_HW 0x0048fb50
// FUNCTION: CARMA2_SW 0x0048cdc0
// FUNCTION: CARMA2_CHEAT 0x0048fc00
unsigned int C2_HOOK_FASTCALL BinIntegerToInteger(unsigned int pValue) {
    int result;

    result = 0;
    for (; pValue != 0; pValue /= 10) {
        result = (pValue % 10) | (result << 1);
    }
    return result;
}

// FUNCTION: CARMA2_HW 0x004900e0
// FUNCTION: CARMA2_SW 0x0048d350
// FUNCTION: CARMA2_CHEAT 0x00490190
float C2_HOOK_FASTCALL GetAFloat(FILE* pF) {
    char s[256];
    char *str;
    float f;

    PossibleService();
    GetALineWithNoPossibleService(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%f", &f);
    return f;
}

// FUNCTION: CARMA2_HW 0x0048fc20
// FUNCTION: CARMA2_SW 0x0048ce90
// FUNCTION: CARMA2_CHEAT 0x0048fcd0
void C2_HOOK_FASTCALL GetPairOfFloats(FILE* pF, float* pF1, float* pF2) {
    char s[256];
    char* str;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%f", pF1);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%f", pF2);
}

// FUNCTION: CARMA2_HW 0x0048fc90
// FUNCTION: CARMA2_SW 0x0048cf00
// FUNCTION: CARMA2_CHEAT 0x0048fd40
void C2_HOOK_FASTCALL GetThreeFloats(FILE * pF, float* pF1, float* pF2, float* pF3) {
    char s[256];
    char* str;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%f", pF1);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%f", pF2);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%f", pF3);
}

// FUNCTION: CARMA2_HW 0x0048fd30
// FUNCTION: CARMA2_SW 0x0048cfa0
// FUNCTION: CARMA2_CHEAT 0x0048fde0
void C2_HOOK_FASTCALL GetAVector3(FILE* pF, br_vector3* pV) {

    GetThreeFloats(pF, &pV->v[0], &pV->v[1], &pV->v[2]);
}

// FUNCTION: CARMA2_HW 0x0048fdc0
// FUNCTION: CARMA2_SW 0x0048d030
// FUNCTION: CARMA2_CHEAT 0x0048fe70
void C2_HOOK_FASTCALL GetPairOfInts(FILE* pF, int* pF1, int* pF2) {
    char s[256];
    char* str;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%d", pF1);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%d", pF2);
}

// FUNCTION: CARMA2_HW 0x0048fe30
// FUNCTION: CARMA2_SW 0x0048d0a0
// FUNCTION: CARMA2_CHEAT 0x0048fee0
void C2_HOOK_FASTCALL GetThreeInts(FILE* pF, int* pF1, int* pF2, int* pF3) {
    char s[256];
    char* str;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%d", pF1);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%d", pF2);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%d", pF3);
}

// FUNCTION: CARMA2_HW 0x0048fed0
// FUNCTION: CARMA2_SW 0x0048d140
// FUNCTION: CARMA2_CHEAT 0x0048ff80
void C2_HOOK_FASTCALL GetThreeIntsAndAString(FILE* pF, int* pF1, int* pF2, int* pF3, char* pS) {
    char s[256];
    char* str;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%d", pF1);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%d", pF2);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%d", pF3);
    str = strtok(NULL, "\t ,/");
    strcpy(pS, str);
}

// FUNCTION: CARMA2_HW 0x0048ffa0
// FUNCTION: CARMA2_SW 0x0048d210
// FUNCTION: CARMA2_CHEAT 0x00490050
void C2_HOOK_FASTCALL GetIntAndAString(FILE* pF, int* pF1, char* pS) {
    char s[256];
    char* str;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%d", pF1);
    str = strtok(NULL, "\t ,/");
    strcpy(pS, str);
}

// FUNCTION: CARMA2_HW 0x00490020
// FUNCTION: CARMA2_SW 0x0048d290
// FUNCTION: CARMA2_CHEAT 0x004900d0
void C2_HOOK_FASTCALL GetFourInts(FILE* pF, int* pF1, int* pF2, int* pF3, int* pF4) {
    char s[256];
    char* str;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%d", pF1);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%d", pF2);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%d", pF3);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%d", pF4);
}

// FUNCTION: CARMA2_HW 0x0048fb80
// FUNCTION: CARMA2_SW 0x0048cdf0
// FUNCTION: CARMA2_CHEAT 0x0048fc30
br_scalar C2_HOOK_FASTCALL GetAScalar(FILE* pF) {

    return GetAFloat(pF);
}

// FUNCTION: CARMA2_HW 0x00490130
// FUNCTION: CARMA2_SW 0x0048d3a0
// FUNCTION: CARMA2_CHEAT 0x004901e0
void GetPairOfScalars(FILE* pF, br_scalar* pS1, br_scalar* pS2) {
    float f1;
    float f2;

    GetPairOfFloats(pF, &f1, &f2);
    *pS1 = f1;
    *pS2 = f2;
}

// FUNCTION: CARMA2_HW 0x004901c0
// FUNCTION: CARMA2_SW 0x0048d430
// FUNCTION: CARMA2_CHEAT 0x00490270
void C2_HOOK_FASTCALL GetThreeScalars(FILE* pF, br_scalar* pS1, br_scalar* pS2, br_scalar* pS3) {
    float f1;
    float f2;
    float f3;

    GetThreeFloats(pF, &f1, &f2, &f3);
    *pS1 = f1;
    *pS2 = f2;
    *pS3 = f3;
}

// FUNCTION: CARMA2_HW 0x00490270
// FUNCTION: CARMA2_SW 0x0048d4e0
// FUNCTION: CARMA2_CHEAT 0x00490320
void C2_HOOK_FASTCALL GetFourScalars(FILE* pF, br_scalar* pS1, br_scalar* pS2, br_scalar* pS3, br_scalar* pS4) {
    char s[256];
    char* str;
    float f1;
    float f2;
    float f3;
    float f4;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%f", &f1);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%f", &f2);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%f", &f3);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%f", &f4);
    *pS1 = f1;
    *pS2 = f2;
    *pS3 = f3;
    *pS4 = f4;
}

// FUNCTION: CARMA2_HW 0x00490350
// FUNCTION: CARMA2_SW 0x0048d5c0
// FUNCTION: CARMA2_CHEAT 0x00490400
void C2_HOOK_FASTCALL GetFiveScalars(FILE* pF, br_scalar* pS1, br_scalar* pS2, br_scalar* pS3, br_scalar* pS4, br_scalar* pS5) {
    char s[256];
    char* str;
    float f1;
    float f2;
    float f3;
    float f4;
    float f5;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%f", &f1);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%f", &f2);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%f", &f3);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%f", &f4);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%f", &f5);
    *pS1 = f1;
    *pS2 = f2;
    *pS3 = f3;
    *pS4 = f4;
    *pS5 = f5;
}

// FUNCTION: CARMA2_HW 0x00490460
// FUNCTION: CARMA2_SW 0x0048d6d0
// FUNCTION: CARMA2_CHEAT 0x00490510
void C2_HOOK_FASTCALL GetNScalars(FILE* pF, int n, br_scalar* pS) {
    char s[256];
    char* str;
    float f;
    int i;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    for (i = 0; i < n; i++) {
        sscanf(str, "%f", &f);
        pS[i] = f;
        str = strtok(NULL, "\t ,/");
    }
}

// FUNCTION: CARMA2_HW 0x004904e0
// FUNCTION: CARMA2_SW 0x0048d750
// FUNCTION: CARMA2_CHEAT 0x00490590
void C2_HOOK_FASTCALL GetPairOfFloatPercents(FILE* pF, float* pF1, float* pF2) {
    char s[256];
    char* str;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%f", pF1);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%f", pF2);
    *pF1 = *pF1 / 100.0f;
    *pF2 = *pF2 / 100.0f;
}

// FUNCTION: CARMA2_HW 0x00490570
// FUNCTION: CARMA2_SW 0x0048d7e0
// FUNCTION: CARMA2_CHEAT 0x00490620
void C2_HOOK_FASTCALL GetThreeFloatPercents(FILE* pF, float* pF1, float* pF2, float* pF3) {
    char s[256];
    char* str;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%f", pF1);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%f", pF2);
    str = strtok(NULL, "\t ,/");
    sscanf(str, "%f", pF3);
    *pF1 = *pF1 / 100.0f;
    *pF2 = *pF2 / 100.0f;
    *pF3 = *pF3 / 100.0f;
}

// FUNCTION: CARMA2_HW 0x00490630
// FUNCTION: CARMA2_SW 0x0048d8a0
// FUNCTION: CARMA2_CHEAT 0x004906e0
void C2_HOOK_FASTCALL GetAString(FILE* pF, char* pString) {
    char s[256];
    char* str;

    PossibleService();
    GetALineWithNoPossibleService(pF, s);
    str = strtok(s, "\t ,/");
    strcpy(pString, str);
}

// FUNCTION: CARMA2_HW 0x00490690
// FUNCTION: CARMA2_SW 0x0048d900
// FUNCTION: CARMA2_CHEAT 0x00490740
void C2_HOOK_FASTCALL StripCRNL(char* line) {
    char* loc;

    loc = strchr(line, '\n');
    if (loc != NULL) {
        *loc = '\0';
    }

    loc = strchr(line, '\r');
    if (loc != NULL) {
        *loc = '\0';
    }
}

// FUNCTION: CARMA2_HW 0x004906c0
// FUNCTION: CARMA2_SW 0x0048d930
// FUNCTION: CARMA2_CHEAT 0x00490770
void C2_HOOK_CDECL SubsStringJob(char *pFormat, ...) {
    char *str;
    char temp[256];
    va_list ap;

    va_start(ap, pFormat);
    while ((str = strchr(pFormat, '%')) != NULL) {
        char *arg = va_arg(ap, char*);
        StripCRNL(arg);
        strcpy(temp, str + 1);
        strcpy(str, arg);
        strcat(pFormat, temp);
    }
    va_end(ap);
}

static void StripCRNLPrefix(char *line) {

    while (line[0] == ' ' || line[0] == '\t') {
        memmove(line, &line[1], strlen(line));
    }
}

static void C2_HOOK_FASTCALL DecodeLine2(char* pS) {
    int len;
    int seed;
    int i;
    const tU8* key;

    len = strlen(pS);
    key = gLong_key;
    while (len != 0 && (pS[len - 1] == '\r' || pS[len - 1] == '\n')) {
        pS[len - 1] = '\0';
        len--;
    }
    seed = len % 16;
    for (i = 0; i < len; i++) {
        if (i > 2 && pS[i - 1] == '/' && pS[i - 2] == '/') {
            key = gOther_long_key;
        }
        if (pS[i] == '\t') {
            pS[i] = (char)0x9f;
        }
        pS[i] = ((key[seed] ^ (pS[i] - 0x20)) & 0x7f) + 0x20;
        seed = (seed + 7) % 16;
        if (pS[i] == (char)0x9f) {
            pS[i] = '\t';
        }
    }
}

static void C2_HOOK_FASTCALL EncodeLine2(char* pS) {
    int len;
    int seed;
    int i;
    int comment_count;
    const tU8* key;

    len = strlen(pS);
    comment_count = 0;
    key = gLong_key;
    while (len != 0 && (pS[len - 1] == '\r' || pS[len - 1] == '\n')) {
        pS[len - 1] = '\0';
        len--;
    }

    seed = len % 16;

    for (i = 0; i < len; i++) {
        if (comment_count == 2) {
            key = gOther_long_key;
        }
        if (pS[i] == '/') {
            comment_count++;
        } else {
            comment_count = 0;
        }
        if (pS[i] == '\t') {
            pS[i] = (char)0x9f;
        }
        pS[i] = ((key[seed] ^ (pS[i] - 0x20)) & 0x7f) + 0x20;
        seed = (seed + 7) % 16;
        if (pS[i] == (char)0x9f) {
            pS[i] = '\t';
        }
    }
}

// FUNCTION: CARMA2_HW 0x004907b0
// FUNCTION: CARMA2_SW 0x0048da20
// FUNCTION: CARMA2_CHEAT 0x00490860
void C2_HOOK_FASTCALL EncodeLine_DEMO(char* pS) {
    int len;
    int seed;
    int i;

    C2_HOOK_BUG_ON(REC2_ASIZE(gLong_key) != 16);

    len = strlen(pS);
    while (len != 0 && (pS[len - 1] == '\r' || pS[len - 1] == '\n')) {
        pS[len - 1] = '\0';
        len--;
    }
    seed = len % (int)REC2_ASIZE(gLong_key);
    for (i = 0; i < len; i++) {
        if (pS[i] == '\t') {
            pS[i] = (char)0x9f;
        }
        pS[i] = ((gLong_key[seed] ^ (pS[i] - 0x20)) & 0x7f) + 0x20;

        seed = (seed + 7) % (int)REC2_ASIZE(gLong_key);
        if (pS[i] == (char)0x9f) {
            pS[i] = '\t';
        }
    }
}

// FUNCTION: CARMA2_HW 0x00490840
// FUNCTION: CARMA2_SW 0x0048dab0
// FUNCTION: CARMA2_CHEAT 0x004908f0
void C2_HOOK_FASTCALL EncodeFile(char* pThe_path) {
    FILE* f;
    FILE* d;
    char line[257];
    char new_file[256];
    char* result;
    int ch;
    int decode;
    int len;
    int count;

    len = strlen(pThe_path);
    strcpy(new_file, pThe_path);
    memcpy(&new_file[len - 3], "ENC", 4);

    f = PFfopen(pThe_path, "rt");
    if (f == NULL) {
        FatalError(kFatalError_CantOpen_S, pThe_path);
    }

    ch = PFfgetc(f);
    PFungetc(ch, f);

    if (gDecode_thing == '@' && ch == '@') {
        PFfclose(f);
        return;
    }

    d = PFfopen(new_file, "wb");
    if (d == NULL) {
        FatalError(kFatalError_CantOpen_S, new_file);
    }

    result = &line[1];

    for (;;) {
        if (PFfgets(result, 256, f) != NULL) {
            if (result[0] == '@') {
                decode = 1;
            } else {
                decode = 0;
                StripCRNLPrefix(result);
            }

            if (decode) {
                DecodeLine2(&result[decode]);
            } else {
                EncodeLine2(&result[decode]);
            }

            line[0] = '@';
            fputs(&line[decode * 2], d);
            count = -1;
            while (1) {
                count++;
                ch = PFfgetc(f);
                if (ch != '\r' && ch != '\n') {
                    break;
                }
            }
            if (count > 2) {
                fputc('\r', d);
                fputc('\n', d);
            }
            fputc('\r', d);
            fputc('\n', d);

            if (ch != EOF) {
                PFungetc(ch, f);
            }
        }
        if (PFfeof(f)) {
            break;
        }
    }
    PFfclose(f);
    PFfclose(d);

    PDFileUnlock(pThe_path);
    remove(pThe_path);
    rename(new_file, pThe_path);
}

// FUNCTION: CARMA2_HW 0x00490bc0
// FUNCTION: CARMA2_SW 0x0048de30
// FUNCTION: CARMA2_CHEAT 0x00490c70
void C2_HOOK_FASTCALL EncodeFileWrapper(char* pThe_path) {
    int len;

    len = strlen(pThe_path);
    if (strcmp(pThe_path + len - 4, ".TXT") == 0
            && strcmp(pThe_path + len - 12, "DKEYMAP0.TXT") != 0
            && strcmp(pThe_path + len - 12, "DKEYMAP1.TXT") != 0
            && strcmp(pThe_path + len - 12, "DKEYMAP2.TXT") != 0
            && strcmp(pThe_path + len - 12, "DKEYMAP3.TXT") != 0
            && strcmp(pThe_path + len - 12, "KEYMAP_0.TXT") != 0
            && strcmp(pThe_path + len - 12, "KEYMAP_1.TXT") != 0
            && strcmp(pThe_path + len - 12, "KEYMAP_2.TXT") != 0
            && strcmp(pThe_path + len - 12, "KEYMAP_3.TXT") != 0
            && strcmp(pThe_path + len - 11, "OPTIONS.TXT") != 0
            && strcmp(pThe_path + len - 12, "KEYNAMES.TXT") != 0
            && strcmp(pThe_path + len - 10, "KEYMAP.TXT") != 0
            && strcmp(pThe_path + len - 9, "PATHS.TXT") != 0) {
        EncodeFile(pThe_path);
    }
}

// FUNCTION: CARMA2_HW 0x00490ec0
// FUNCTION: CARMA2_SW 0x0048e130
// FUNCTION: CARMA2_CHEAT 0x00490f70
void C2_HOOK_FASTCALL SkipNLines(FILE* pF) {
    int i;
    int count;
    char s[256];

    count = GetAnInt(pF);
    for (i = 0; i < count; i++) {
        GetALineAndDontArgue(pF, s);
    }
}

// FUNCTION: CARMA2_HW 0x00490f30
// FUNCTION: CARMA2_SW 0x0048e1a0
// FUNCTION: CARMA2_CHEAT 0x00490fe0
char * C2_HOOK_FASTCALL GetALineWithNoPossibleService(FILE* pF, char* pS) {
    char* result;
    size_t len;
    char s[256];
    int ch;

    do {
        result = PFfgets(s, sizeof(s), pF);
        if (result == NULL) {
            break;
        }
        while (*result == ' ' || *result == '\t') {
            result++;
        }

        while (1) {
            ch = PFfgetc(pF);
            if (ch != '\r' && ch != '\n') {
                break;
            }
        }
        if (ch != -1) {
            PFungetc(ch, pF);
        }
    } while (!isalnum((unsigned char)*result)
             && *result != '*'
             && *result != '-'
             && *result != '+'
             && *result != '.'
             && *result != '!'
             && *result != '&'
             && *result != '}'
             && *result != '{'
             && *result != '~'
             && *result != '('
             && *result != '\''
             && *result != '\"'
             && (unsigned char)*result < 0x80);

    if (result != NULL) {
        len = strlen(result);
        /* the original's && binds first, so it also tests result[len - 1] when len is 0 */
        if ((len != 0 && result[len - 1] == '\n') || result[len - 1] == '\r') {
            result[len - 1] = '\0';
            len--;
        }
        /* the original's && binds first, so it also tests result[len - 1] when len is 0 */
        if ((len != 0 && result[len - 1] == '\n') || result[len - 1] == '\r') {
            result[len - 1] = '\0';
            len--;
        }
        memcpy(pS, result, len + 1);
#ifdef REC2_FIX_BUGS
        result = pS;
#endif
    } else {
        pS[0] = '\0';
    }
    return result;

}

// FUNCTION: CARMA2_HW 0x00491090
// FUNCTION: CARMA2_SW 0x0048e300
// FUNCTION: CARMA2_CHEAT 0x00491140
char * C2_HOOK_FASTCALL GetALineAndDontArgue(FILE* pF, char* pS) {

    PossibleService();
    return GetALineWithNoPossibleService(pF, pS);
}

inline FILE* OldDRfopen(const char* pFilename, const char* pMode) {
    FILE* fp;

    fp = PFfopen(pFilename, pMode);
    if (fp == NULL) {
        const char* data_pos;
        char source_check[256];

        if (gCD_fully_installed) {
            return NULL;
        }
        if (g_source_exists == 1) {
            char general_file[256];
            char paths_file[256];
            FILE* paths_fp;

            strcpy(general_file, "DATA");
            strcat(general_file, gDir_separator);
            strcat(general_file, "GENERAL.TXT");
            paths_file[0] = '\0';
            strcpy(paths_file, gApplication_path);
            strcat(paths_file, gDir_separator);
            strcat(paths_file, "PATHS.TXT");
            if (!PDCheckDriveExists(paths_file)) {
                g_source_exists = 0;
                return NULL;
            }
            paths_fp = PFfopen(paths_file, "rt");
            if (paths_fp == NULL) {
                g_source_exists = 0;
                return NULL;
            }
            source_check[0] = '\0';
            PossibleService();
            GetALineWithNoPossibleService(paths_fp, source_check);
            if (strchr(gDir_separator, source_check[strlen(source_check) - 1]) == NULL) {
                strcat(source_check, gDir_separator);
            }
            strcat(source_check, general_file);
            PFfclose(paths_fp);
            if (!PDCheckDriveExists(source_check)) {
                PDFatalError("Carmageddon CD not in drive.");
                if (gCD_fully_installed) {
                    g_source_exists = 0;
                }
            } else {
                g_source_exists += 1;
            }
        }
        if (g_source_exists != 0) {
            data_pos = strstr(pFilename, "DATA");
            if (data_pos == NULL) {
                return NULL;
            }
            if (!GetRegisterSourceLocation(source_check)) {
                return NULL;
            }
            if (strchr(gDir_separator, source_check[strlen(source_check) - 1]) == NULL) {
                strcat(source_check, gDir_separator);
            }
            strcat(source_check, data_pos);
            if (!PDCheckDriveExists(source_check)) {
                return NULL;
            }
            fp = PFfopen(source_check, pMode);
        }
    } else {
        int len;
        char ch;

        len = strlen(pFilename);
        if (gDecode_thing
                && strcmp(&pFilename[len - 4], ".TXT") == 0
                && strcmp(&pFilename[len - 12], "DKEYMAP0.TXT") != 0
                && strcmp(&pFilename[len - 12], "DKEYMAP1.TXT") != 0
                && strcmp(&pFilename[len - 12], "DKEYMAP2.TXT") != 0
                && strcmp(&pFilename[len - 12], "DKEYMAP3.TXT") != 0
                && strcmp(&pFilename[len - 12], "KEYMAP_0.TXT") != 0
                && strcmp(&pFilename[len - 12], "KEYMAP_1.TXT") != 0
                && strcmp(&pFilename[len - 12], "KEYMAP_2.TXT") != 0
                && strcmp(&pFilename[len - 12], "KEYMAP_3.TXT") != 0
                && strcmp(&pFilename[len - 11], "OPTIONS.TXT") != 0
                && strcmp(&pFilename[len - 12], "KEYNAMES.TXT") != 0
                && strcmp(&pFilename[len - 10], "KEYMAP.TXT") != 0
                && strcmp(&pFilename[len - 9], "PATHS.TXT") != 0
                && strcmp(&pFilename[len - 11], "PRATCAM.TXT") != 0) {
            ch = PFgetc(fp);
            if (ch != gDecode_thing) {
                PFfclose(fp);
                return NULL;
            }
            PFungetc(ch, fp);
        }
    }
    return fp;
}

// FUNCTION: CARMA2_HW 0x004910b0
// FUNCTION: CARMA2_SW 0x0048e320
// FUNCTION: CARMA2_CHEAT 0x00491160
void C2_HOOK_FASTCALL AllowOpenToFail(void) {

    gAllow_open_to_fail = 1;
}

// FUNCTION: CARMA2_HW 0x004910c0
// FUNCTION: CARMA2_SW 0x0048e330
// FUNCTION: CARMA2_CHEAT 0x00491170
void C2_HOOK_FASTCALL DoNotAllowOpenToFail(void) {

}

// GetCDPathFromPathsTxtFile

// FUNCTION: CARMA2_HW 0x00491170
// FUNCTION: CARMA2_SW 0x0048e3e0
// FUNCTION: CARMA2_CHEAT 0x00491220
FILE* C2_HOOK_FASTCALL DRfopen(const char* pFilename, const char* pMode) {
    FILE *result;
    char source_location[256];
    char buffer[256];

    result = OldDRfopen(pFilename, pMode);
    if (result == NULL && !gAllow_open_to_fail) {
        if (GetRegisterSourceLocation(source_location)) {
            if (!PDCheckDriveExists(source_location)) {
                if (gMisc_strings[0] != NULL) {
                    PDFatalError(GetMiscString(eMiscString_could_not_find_carmageddon_cd));
                } else {
                    PDFatalError("Could not find the Carmageddon CD");
                }
            }
        }
        sprintf(buffer, "DRfopen( \"%s\", \"%s\" ) failed", pFilename, pMode);
        PDFatalError(buffer);
    }
    return result;
}

// FUNCTION: CARMA2_HW 0x0044bb80
// FUNCTION: CARMA2_SW 0x0044b8e0
// FUNCTION: CARMA2_CHEAT 0x0044c0d0
void C2_HOOK_FASTCALL UnlockInterfaceStuff(void) {
#ifdef REC2_SW
  int i;
  for (i = 0; i < 4; i++) {
    if (gCursors[i]) {
      BrPixelmapFree(gCursors[i]);
      gCursors[i] = NULL;
    }
  }
  PossibleService();
  for (i = 0; i < 4; i++) {
    if (gCursors[i + 4]) {
      BrPixelmapFree(gCursors[i + 4]);
      gCursors[i + 4] = NULL;
    }
  }
#endif
}

// FUNCTION: CARMA2_HW 0x0044bb90
// FUNCTION: CARMA2_SW 0x0044b940
// FUNCTION: CARMA2_CHEAT 0x0044c0e0
void C2_HOOK_FASTCALL DisposePhysicsObject(tPhysics_object* pObject) {

    if (pObject != NULL) {
        PHILRemoveObject(pObject);
        if (pObject->shape != (tPhysics_shape *)0x0) {
            FreeShapeList(pObject->shape);
        }
        if (pObject->physics_joint1 != (tPhysics_joint *)0x0) {
            FreePhysicsJoint(pObject->physics_joint1);
        }
        if (pObject->physics_joint2 != (tPhysics_joint *)0x0) {
            FreePhysicsJoint(pObject->physics_joint2);
        }
    }
    BrMemFree(pObject);
}

// FUNCTION: CARMA2_HW 0x0044be80
// FUNCTION: CARMA2_SW 0x0044bc30
// FUNCTION: CARMA2_CHEAT 0x0044c3d0
intptr_t C2_HOOK_CDECL DisposeCarActModDataCB(br_actor* pActor, void* pContext) {
    tUser_crush_data* crush_data = pActor->user;
    tCar_spec* car = pContext;
    int i;

    if (crush_data == NULL) {
        return 0;
    }
    for (i = 0; i < car->count_detail_levels; i++) {
        br_model* model = crush_data->models[i];

        if (model != NULL && model->user != NULL) {
            tUser_detail_level_model* model_data = model->user;

            if (model_data->field_0x4 != NULL) {
                DisposeVertexData(model_data->field_0x4);
                model_data->field_0x4 = NULL;
            }
            BrMemFree(model_data);
            model->user = NULL;
        }
    }
    if (crush_data->crush_data != NULL) {
        DisposeCrushData(crush_data->crush_data);
        crush_data->crush_data = NULL;
    }
    BrMemFree(crush_data);
    pActor->user = NULL;
    return 0;
}

// FUNCTION: CARMA2_HW 0x0044bbe0
// FUNCTION: CARMA2_SW 0x0044b990
// FUNCTION: CARMA2_CHEAT 0x0044c130
void C2_HOOK_FASTCALL DisposeCar(tCar_spec* pCar_spec, int pOwner) {
    int i;
    tCar_crush_spec* car_crush_spec;

    if (pCar_spec != NULL && pCar_spec->driver_name[0] != '\0') {
        gFunk_groove_flags[pCar_spec->fg_index] = 0;
        pCar_spec->driver_name[0] = '\0';
        if (pCar_spec->driver == eDriver_local_human) {
            for (i = 0; i < (int)REC2_ASIZE(pCar_spec->cockpit_images); i++) {
                if (pCar_spec->cockpit_images[i] != NULL) {
                    BrMemFree(pCar_spec->cockpit_images[i]);
                }
            }
            if (pCar_spec->speedo_image[0] != NULL) {
                BrPixelmapFree(pCar_spec->speedo_image[0]);
            }
            if (pCar_spec->speedo_image[1] != NULL) {
                BrPixelmapFree(pCar_spec->speedo_image[1]);
            }
            if (pCar_spec->tacho_image[0] != NULL) {
                BrPixelmapFree(pCar_spec->tacho_image[0]);
            }
            if (pCar_spec->tacho_image[1] != NULL) {
                BrPixelmapFree(pCar_spec->tacho_image[1]);
            }
            if (pCar_spec->gears_image != NULL) {
                BrPixelmapFree(pCar_spec->gears_image);
            }
            for (i = 0; i < pCar_spec->number_of_hands_images; i++) {
            if (pCar_spec->lhands_images[i] != NULL) {
                BrPixelmapFree(pCar_spec->lhands_images[i]);
            }
            if (pCar_spec->rhands_images[i] != NULL) {
                BrPixelmapFree(pCar_spec->rhands_images[i]);
            }
            }
            if (pCar_spec->prat_cam_left != NULL) {
                BrPixelmapFree(pCar_spec->prat_cam_left);
            }
            if (pCar_spec->prat_cam_top != NULL) {
                BrPixelmapFree(pCar_spec->prat_cam_top);
            }
            if (pCar_spec->prat_cam_right != NULL) {
                BrPixelmapFree(pCar_spec->prat_cam_right);
            }
            if (pCar_spec->prat_cam_bottom != NULL) {
                BrPixelmapFree(pCar_spec->prat_cam_bottom);
            }
            for (i = 0; i < (int)REC2_ASIZE(pCar_spec->damage_units); i++) {
                if (pCar_spec->damage_units[i].images != NULL) {
                    BrPixelmapFree(pCar_spec->damage_units[i].images);
                }
            }
            if (pCar_spec->damage_background != NULL) {
                BrPixelmapFree(pCar_spec->damage_background);
            }
            gProgram_state.car_name[0] = '\0';
        }
        for (i = 0; i < (int)REC2_ASIZE(pCar_spec->damage_programs); i++) {
            BrMemFree(pCar_spec->damage_programs[i].clauses);
        }
        car_crush_spec = pCar_spec->car_crush_spec;
        if (car_crush_spec != NULL) {
            TotallyRepairACar(pCar_spec);
            DisposeMasterCrushData(car_crush_spec, pCar_spec);
            pCar_spec->car_crush_spec = NULL;
        }
        DRActorEnumRecurse(pCar_spec->car_model_actor, DisposeCarActModDataCB, &pCar_spec->index);
        BrActorFree(pCar_spec->car_actor);
        pCar_spec->car_actor = NULL;
        if (pCar_spec->car_master_actor->parent != NULL) {
            BrActorRemove(pCar_spec->car_master_actor);
        }
        BrActorFree(pCar_spec->car_master_actor);
        pCar_spec->car_master_actor = NULL;
        pCar_spec->car_model_actor = NULL;
        DisposeFunkotronics(pOwner);
        DisposeGroovidelics(pOwner);
        DisposePhysicsObject(pCar_spec->collision_info);
        if (gNet_mode != eNet_mode_none) {
            ClearMatertrialSetFromStorageSpace(&gNet_cars_storage_space,
                pCar_spec->old_material_count, pCar_spec->new_material_count);
        }
        if (gProgram_state.racing && gNet_mode == eNet_mode_none) {
            ForceRebuildActiveCarList();
        }
    }
}

// FUNCTION: CARMA2_HW 0x0044bf70
// FUNCTION: CARMA2_SW 0x0044bd20
// FUNCTION: CARMA2_CHEAT 0x0044c4c0
void C2_HOOK_FASTCALL DisposeRaceInfo(tRace_info* pRace_info) {

    // empty
}

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x0044bf80
// FUNCTION: CARMA2_SW 0x0044bd30
void C2_HOOK_FASTCALL FUN_0044bf80(void) {
    /* Unused */
}

// FUNCTION: CARMA2_HW 0x0044bf90
// FUNCTION: CARMA2_SW 0x0044bd40
void C2_HOOK_FASTCALL FUN_0044bf90(br_pixelmap* pMap) {
    /* Unused */
    BrPixelmapFree(pMap);
}
#endif

// FUNCTION: CARMA2_HW 0x0044bfa0
// FUNCTION: CARMA2_SW 0x0044bd50
// FUNCTION: CARMA2_CHEAT 0x0044c4f0
void C2_HOOK_FASTCALL DisposeOpponentsCars(tRace_info* pRace_info) {
    int i;

    gCurrent_APO_potential_levels[0] = gProgram_state.current_car.power_up_slots[0];
    gCurrent_APO_potential_levels[1] = gProgram_state.current_car.power_up_slots[1];
    gCurrent_APO_potential_levels[2] = gProgram_state.current_car.power_up_slots[2];
    gCurrent_APO_levels[0] = gProgram_state.current_car.power_up_levels[0];
    gCurrent_APO_levels[1] = gProgram_state.current_car.power_up_levels[1];
    gCurrent_APO_levels[2] = gProgram_state.current_car.power_up_levels[2];
    DisposeCar(&gProgram_state.current_car, gProgram_state.current_car.index);
    for (i = 0; i < pRace_info->number_of_racers; i++) {
        PossibleService();
        if (pRace_info->opponent_list[i].index >= 0) {
            if (pRace_info->opponent_list[i].car_spec != NULL) {
                DisposeCar(pRace_info->opponent_list[i].car_spec, pRace_info->opponent_list[i].index);
                BrMemFree(pRace_info->opponent_list[i].car_spec);
            }
        }
    }
    ClearOutStorageSpace(&gOur_car_storage_space);
    ClearOutStorageSpace(&gTheir_cars_storage_space);
    gCurrent_race.number_of_racers = 0;
    gProgram_state.AI_vehicles.number_of_opponents = 0;
}

// FUNCTION: CARMA2_HW 0x0044c070
// FUNCTION: CARMA2_SW 0x0044be20
// FUNCTION: CARMA2_CHEAT 0x0044c5c0
void C2_HOOK_FASTCALL DisposeRace(void) {

    RemoveTail();
    PossibleService();
    CleanUpSmashStuff();
    DisposeActionReplay();
    PossibleService();
    CloseDownPowerUps();
    PossibleService();
    if (!TranslationMode()) {
        DisposeFont(1);
        DisposeFont(2);
    }
    PossibleService();
    DisposeFont(6);
    DisposeFont(7);
    DisposeFont(8);
    DisposeFont(3);
    DisposeFont(4);
    DisposeFont(5);
    PossibleService();
    DisposeSavedShadeTables();
    PossibleService();
    DisposeSoundSources();
    PossibleService();
    KillLightingEffects();
    DisposeAIWorldRaceStuff();
    PossibleService();
    DisposePedStuff();
    PossibleService();
    DisposePratcam();
    PossibleService();
}

// FUNCTION: CARMA2_HW 0x0044c130
// FUNCTION: CARMA2_SW 0x0044bee0
// FUNCTION: CARMA2_CHEAT 0x0044c680
void C2_HOOK_FASTCALL DisposeGameIfNecessary(void) {
    int i;

    dr_dprintf("DisposeGameIfNecessary() - START");
    if (gNet_mode != eNet_mode_none) {
        NetLeaveGame(gCurrent_net_game);
    }
    dr_dprintf("DisposeGameIfNecessary() - Point 1");
    if (gGame_initialized) {
        gGame_initialized = 0;
        dr_dprintf("DisposeGameIfNecessary() - Point 2");
        if (gNet_mode_of_last_game != eNet_mode_none) {
            for (i = 0; i < gNumber_of_net_players; i++) {
                DisposeCar(gNet_players[i].car, gNet_players[i].car_index);
            }
            dr_dprintf("DisposeGameIfNecessary() - Point 3");
            PossibleService();
            LoadRaces(gRace_list, &gNumber_of_races, -1);
            DisposeStorageSpace(&gNet_cars_storage_space);
            gNo_current_game = 1;
            dr_dprintf("DisposeGameIfNecessary() - Point 4");
        }
        dr_dprintf("DisposeGameIfNecessary() - Point 5");
    }
    ShutdownNetIfRequired();
    dr_dprintf("DisposeGameIfNecessary() - END");
}

// FUNCTION: CARMA2_HW 0x0044c220
// FUNCTION: CARMA2_SW 0x0044bfd0
// FUNCTION: CARMA2_CHEAT 0x0044c770
void C2_HOOK_FASTCALL DisposeTrack(void) {

    FreeTrack(&gProgram_state.track_spec);
}

// FUNCTION: CARMA2_HW 0x004910d0
// FUNCTION: CARMA2_SW 0x0048e340
// FUNCTION: CARMA2_CHEAT 0x00491180
int GetRegisterSourceLocation(char* pSource_location) {
#ifdef REC2_MATCHING
    HKEY hKey;
    LONG status;
    char message[256];

    DWORD size = 255;
    status = RegOpenKeyExA(HKEY_LOCAL_MACHINE, "SOFTWARE\\SCI\\CARMAGEDDON2", 0, KEY_ALL_ACCESS, &hKey);
    if (status == ERROR_SUCCESS) {
        status = RegQueryValueExA(hKey, "SourceLocation", NULL, NULL, (LPBYTE)pSource_location, &size);
        if (status == ERROR_SUCCESS) {
            RegCloseKey(hKey);
            return 1;
        } else {
            FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM, NULL, status, 0, message, size, NULL);
            RegCloseKey(hKey);
        }
    }
    return 0;
#else
    strcpy(pSource_location, "DATA");
    return 1;
#endif
}
