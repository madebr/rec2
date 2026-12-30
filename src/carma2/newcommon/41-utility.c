/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "41-utility.h"

#include "01-network.h"
#include "02-init.h"
#include "08-loading1.h"
#include "28-world3.h"
#include "18-graphics2.h"
#include "40-main.h"
#include "42-input.h"
#include "44-mainmenu.h"
#include "52-errors.h"
#include "63-loading3.h"
#include "69-sound.h"
#include "70-packfile.h"
#include "globvars.h"
#include "globvrpb.h"
#include "platform.h"
#include "rec2_macros.h"

#include "s3/internal/resource.h"

#include "c2_string.h"

#include <ctype.h>
#include <float.h>


// GLOBAL: CARMA2_HW 0x006abef8
// GLOBAL: CARMA2_SW 0x006a5448
// GLOBAL: CARMA2_CHEAT 0x006b3588
tU32 last_service;

/* FIXME: name and file unknown */
// GLOBAL: CARMA2_HW 0x00661678
// GLOBAL: CARMA2_SW 0x0065bfd0
// GLOBAL: CARMA2_CHEAT 0x00668eb0
br_vector3 gBR_VECTOR3_00661678 = { { 0.0f, 1.0f, 0.0f } };

// GLOBAL: CARMA2_HW 0x006b5f40
// GLOBAL: CARMA2_SW 0x006acc20
// GLOBAL: CARMA2_CHEAT 0x006bd5e0
char* gMisc_strings[300] = { 0 };

// GLOBAL: CARMA2_HW 0x006b63f0
// GLOBAL: CARMA2_CHEAT 0x006bda90
br_pixelmap* gPalette_source = NULL;

// GLOBAL: CARMA2_HW 0x0074ca04
// GLOBAL: CARMA2_CHEAT 0x007540a4
tMaterial_exception* gMaterial_exceptions;

// GLOBAL: CARMA2_HW 0x006b63f4
// GLOBAL: CARMA2_CHEAT 0x006bda94
br_pixelmap* g16bit_palette;

// GLOBAL: CARMA2_HW 0x006abef4
// GLOBAL: CARMA2_SW 0x006a5444
// GLOBAL: CARMA2_CHEAT 0x006b3584
tU32 gLost_time;

// GLOBAL: CARMA2_HW 0x0079efb0
// GLOBAL: CARMA2_SW 0x00795550
// GLOBAL: CARMA2_CHEAT 0x007a6650
tU32 gLast_tick_count;

// GLOBAL: CARMA2_HW 0x00762180
// GLOBAL: CARMA2_SW 0x007586e0
// GLOBAL: CARMA2_CHEAT 0x00769820
char gCurrent_load_directory[256];

// FUNCTION: CARMA2_HW 0x00513400
// FUNCTION: CARMA2_SW 0x0050e840
// FUNCTION: CARMA2_CHEAT 0x00518df0
br_error C2_HOOK_FASTCALL DRBrEnd(void) {
    br_device *dev;

    if (!gBr_initialized) {
        return 0x1006;
    }

    _BrEndHook();
    gBr_initialized = 0;
    while (BrDevFind(&dev, NULL) == 0) {
        if (dev != NULL) {
            BrDevRemove(dev);
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00513460
// FUNCTION: CARMA2_SW 0x0050e8a0
// FUNCTION: CARMA2_CHEAT 0x00518e50
void C2_HOOK_FASTCALL Uppercaseificate(char* dest, const char* src) {
    int len;
    int i;

    len = (int)strlen(src);
    for (i = 0; i < (int)len; i++) {
        dest[i] = toupper(src[i]);
    }
    dest[len] = '\0';
}

// FUNCTION: CARMA2_HW 0x005134b0
// FUNCTION: CARMA2_SW 0x0050e8f0
// FUNCTION: CARMA2_CHEAT 0x00518ea0
int C2_HOOK_FASTCALL CheckQuit(void) {
    int result;

    // GLOBAL: CARMA2_HW 0x006abee0
    // GLOBAL: CARMA2_SW 0x006a5430
    // GLOBAL: CARMA2_CHEAT 0x006b3570
    static int active;

    result = 0;
    if (!active) {
        if (KeyIsDown(1) && KeyIsDown(7)) {
            active = 1;
            do {
            } while (AnyKeyDown());
            result = 1;
            if (DoVerifyQuit(1)) {
                QuitGame();
            }
            active = 0;
        }
    }
    return result;
}

// FUNCTION: CARMA2_HW 0x00513510
// FUNCTION: CARMA2_SW 0x0050e950
// FUNCTION: CARMA2_CHEAT 0x00518f00
double C2_HOOK_FASTCALL sqr(double pN) {

    return pN * pN;
}

// FUNCTION: CARMA2_HW 0x00513520
// FUNCTION: CARMA2_SW 0x0050e960
// FUNCTION: CARMA2_CHEAT 0x00518f10
int C2_HOOK_FASTCALL IRandomBetween(int pA, int pB) {
    int num;

#if RAND_MAX == 0x7fff
    num = (pB + 1 - pA) * rand() / (RAND_MAX + 1) + pA;
    return num;
#else
    num = (pB + 1 - pA) * (rand() % 0x8000) / (0x7fff + 1) + pA;
    return num;
#endif
}

// FUNCTION: CARMA2_HW 0x00513550
// FUNCTION: CARMA2_SW 0x0050e990
// FUNCTION: CARMA2_CHEAT 0x00518f40
int C2_HOOK_FASTCALL PercentageChance(int pC) {

    if (pC == 0) {
        return 0;
    }
    return IRandomBetween(0, 99) < pC;
}

// FUNCTION: CARMA2_HW 0x00513580
// FUNCTION: CARMA2_SW 0x0050e9c0
// FUNCTION: CARMA2_CHEAT 0x00518f70
int C2_HOOK_FASTCALL IRandomPosNeg(int pN) {

    return IRandomBetween(-pN, pN);
}

// FUNCTION: CARMA2_HW 0x005135b0
// FUNCTION: CARMA2_SW 0x0050e9f0
// FUNCTION: CARMA2_CHEAT 0x00518fa0
float C2_HOOK_STDCALL FRandomBetween(float pA, float pB) {

#if RAND_MAX == 0x7fff
    return (float)rand() * (pB - pA) / (float)(RAND_MAX + 1) + pA;
#else
    return (float)(rand() % 0x8000) * (pB - pA) / (float)(0x7fff + 1) + pA;
#endif
}

// FUNCTION: CARMA2_HW 0x005135e0
// FUNCTION: CARMA2_SW 0x0050ea20
// FUNCTION: CARMA2_CHEAT 0x00518fd0
float C2_HOOK_STDCALL FRandomPosNeg(float pN) {

    return FRandomBetween(-pN, pN);
}

// FUNCTION: CARMA2_HW 0x00513620
// FUNCTION: CARMA2_SW 0x0050ea60
// FUNCTION: CARMA2_CHEAT 0x00519010
br_scalar C2_HOOK_STDCALL SRandomBetween(br_scalar pA, br_scalar pB) {

    return FRandomBetween(pA, pB);
}

// FUNCTION: CARMA2_HW 0x00513650
// FUNCTION: CARMA2_SW 0x0050ea90
// FUNCTION: CARMA2_CHEAT 0x00519040
br_scalar C2_HOOK_STDCALL SRandomPosNeg(br_scalar pN) {

    return SRandomBetween(-pN, pN);
}

// FUNCTION: CARMA2_HW 0x00513690
// FUNCTION: CARMA2_SW 0x0050ead0
// FUNCTION: CARMA2_CHEAT 0x00519080
void C2_HOOK_FASTCALL PathCat(char* pDestn_str, const char* pStr_1, const char* pStr_2) {

#ifdef REC2_FIX_BUGS
    if (pDestn_str != pStr_1) { // Added to avoid strcpy overlap checks
        strcpy(pDestn_str, pStr_1);
    }
#else
    strcpy(pDestn_str, pStr_1);
#endif

    if (strlen(pStr_2) != 0) {
        strcat(pDestn_str, gDir_separator);
        strcat(pDestn_str, pStr_2);
    }
}

// FUNCTION: CARMA2_HW 0x00513770
// FUNCTION: CARMA2_SW 0x0050ebb0
// FUNCTION: CARMA2_CHEAT 0x000519160
float C2_HOOK_STDCALL tandeg(float pAngle) {

    pAngle = (float)DEG_TO_RAD(pAngle);
    return (float)(sin(pAngle) / cos(pAngle));
}

// FUNCTION: CARMA2_SW 0x0050ebd0
// FUNCTION: CARMA2_HW 0x00513790
// FUNCTION: CARMA2_CHEAT 0x00519180
tU32 C2_HOOK_FASTCALL GetFileLength(FILE* pF) {
    tU32 the_size;

    PFfseek(pF, 0, SEEK_END);
    the_size = PFftell(pF);
    PFrewind(pF);
    return the_size;
}

// FUNCTION: CARMA2_HW 0x005137d0
// FUNCTION: CARMA2_SW 0x0050ec10
// FUNCTION: CARMA2_CHEAT 0x005191c0
br_pixelmap* C2_HOOK_FASTCALL DRPixelmapAllocate(br_uint_8 pType, br_uint_16 pW, br_uint_16 pH, void* pPixels, int pFlags) {
    br_pixelmap* pm;

    pm = BrPixelmapAllocate(pType, pW, pH, pPixels, pFlags);
    if (pm != NULL) {
        pm->origin_x = 0;
        pm->origin_y = 0;
    }
    return pm;
}

// FUNCTION: CARMA2_HW 0x00513820
// FUNCTION: CARMA2_SW 0x0050ec60
// FUNCTION: CARMA2_CHEAT 0x00519210
br_pixelmap* C2_HOOK_FASTCALL DRPixelmapAllocateSub(br_pixelmap* pPm, br_uint_16 pX, br_uint_16 pY, br_uint_16 pW, br_uint_16 pH) {
    br_pixelmap* the_map;

    the_map = BrPixelmapAllocateSub(pPm, pX, pY, pW, pH);
    if (the_map != NULL) {
        the_map->origin_x = 0;
        the_map->origin_y = 0;
    }
    return the_map;
}

// FUNCTION: CARMA2_HW 0x00513870
// FUNCTION: CARMA2_SW 0x0050ecb0
// FUNCTION: CARMA2_CHEAT 0x00519260
br_pixelmap* C2_HOOK_FASTCALL DRImageLoad(const char* pPath) {
    tPath_name path_buffer;
    tPath_name directory;
    tPath_name name;
    int error;

    strcpy(path_buffer, pPath);
    SepDirAndFilename(path_buffer, directory, name);
    return DRLdImg(directory, name, gRender_palette, gPixelFlags, &error);
}

// FUNCTION: CARMA2_HW 0x00513970
// FUNCTION: CARMA2_SW 0x0050edb0
// FUNCTION: CARMA2_CHEAT 0x00519360
br_pixelmap* C2_HOOK_FASTCALL DRPixelmapLoad(char* pFile_name) {
    br_pixelmap* the_map;

    C2_HOOK_BUG_ON(sizeof(tS32) != 4);

    the_map = BrPixelmapLoad(pFile_name);
    if (the_map != NULL) {
        the_map->row_bytes = (br_int_16)((the_map->row_bytes + sizeof(tS32) - 1) & ~(sizeof(tS32) - 1));
        the_map->origin_x = 0;
        the_map->origin_y = 0;
    }
    return the_map;
}

// FUNCTION: CARMA2_HW 0x005139a0
// FUNCTION: CARMA2_SW 0x0050ede0
// FUNCTION: CARMA2_CHEAT 0x00519390
inline void C2_HOOK_FASTCALL SepDirAndFilename(const char* path, char* dirPath, char* stemPath) {
    size_t pathLen;
    size_t dirLen;
    size_t i;

    pathLen = strlen(path);
    dirLen = 0;
    for (i = pathLen - 1; ; i--) {
        if (i == 0) {
            break;
        }
        if (path[i] == gDir_separator[0]) {
            dirLen = i;
            break;
        }
    }
    memcpy(dirPath, path, dirLen);
    dirPath[dirLen] = '\0';
    if (*dirPath != '\0') {
        dirLen += 1;
    }
    for (i = 0; path[dirLen + i] != '.' && dirLen + i != pathLen; i++) {
        stemPath[i] = path[dirLen + i];
    }
    stemPath[i] = '\0';
}

// FUNCTION: CARMA2_HW 0x00513a30
// FUNCTION: CARMA2_SW 0x0050ee70
// FUNCTION: CARMA2_CHEAT 0x00519420
int C2_HOOK_FASTCALL DRLoadMultiplePix(char* pName, br_pixelmap** pMaps, int pCapacity) {
    tPath_name path1;
    tPath_name path2;
    tPath_name path3;
    tPath_name path4;
    tName_list list;
    int i;
    int error;
    int not_common;
    int not_interface;

    list.size = 0;
    pName[strlen(pName) - 4] = '\0';

    PathCat(path1, gApplication_path, gCurrent_load_directory);
    not_common = strcmp(gCurrent_load_directory, "COMMON");
    not_interface = strcmp(gCurrent_load_directory, "INTRFACE");
    if (not_common != 0 && not_interface != 0) {
        PathCat(path1, path1, gCurrent_load_name);
    }
    PathCat(path1, path1, gGraf_specs[gGraf_spec_index].data_dir_name);
    PathCat(path1, path1, pName);

    PathCat(path3, gApplication_path, gCurrent_load_directory);
    if (not_common != 0 && not_interface != 0) {
        PathCat(path3, path3, gCurrent_load_name);
    }
    PathCat(path3, path3, pName);

    PathCat(path2, path1, "TIFFX");
    PFForEveryFile2(path2, GetFileName, &list);
    PathCat(path4, path1, "PIX8");
    PFForEveryFile2(path4, GetAdditionalFileName, &list);
    PathCat(path2, path1, "TIFFRGB");
    PFForEveryFile2(path2, GetAdditionalFileName, &list);
    PathCat(path4, path1, "PIX16");
    PFForEveryFile2(path4, GetAdditionalFileName, &list);

    if (list.size != 0) {
        for (i = 0; i < list.size; i++) {
            pMaps[i] = DRLdImg(path1, list.items[i], gRender_palette, gPixelFlags, &error);
        }
        return i;
    }

    PathCat(path2, path3, "TIFFX");
    PFForEveryFile2(path2, GetFileName, &list);
    PathCat(path4, path3, "PIX8");
    PFForEveryFile2(path4, GetAdditionalFileName, &list);
    PathCat(path2, path3, "TIFFRGB");
    PFForEveryFile2(path2, GetAdditionalFileName, &list);
    PathCat(path4, path3, "PIX16");
    PFForEveryFile2(path4, GetAdditionalFileName, &list);

    if (list.size != 0) {
        for (i = 0; i < list.size; i++) {
            pMaps[i] = DRLdImg(path3, list.items[i], gRender_palette, gPixelFlags, &error);
        }
        return i;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x00514570
// FUNCTION: CARMA2_SW 0x0050f9b0
// FUNCTION: CARMA2_CHEAT 0x00519f60
int C2_HOOK_FASTCALL DRPixelmapLoadMany(const char* texturePathNoExt, br_pixelmap** pixelmaps, size_t capacity) {
    tPath_name texturePath;
    tPath_name texturePathDir;
    tPath_name texturePathStem;
    int errorCode;

    strcpy(texturePath, texturePathNoExt);
    strcat(texturePath, ".TIF");
    SepDirAndFilename(texturePath, texturePathDir, texturePathStem);
    pixelmaps[0] = DRLdImg(texturePathDir, texturePathStem, gRender_palette, gPixelFlags, &errorCode);
    if (pixelmaps[0] == NULL || errorCode != 0) {
        return 0;
    }
    return 1;
}

// FUNCTION: CARMA2_HW 0x005146c0
// FUNCTION: CARMA2_SW 0x0050fb00
// FUNCTION: CARMA2_CHEAT 0x0051a0b0
void C2_HOOK_FASTCALL WaitFor(tU32 pDelay) {
    tU32 start_time;

    start_time = PDGetTotalTime();
    while (PDGetTotalTime() < start_time + pDelay && !AnyKeyDown()) {
        SoundService();
    }
}

// FUNCTION: CARMA2_HW 0x005146f0
// FUNCTION: CARMA2_SW 0x0050fb30
// FUNCTION: CARMA2_CHEAT 0x0051a0e0
intptr_t C2_HOOK_FASTCALL DRActorEnumRecurse(br_actor* pActor, br_actor_enum_cbfn* callback, void* pContext) {
    intptr_t result;

    result = callback(pActor, pContext);
    if (result != 0) {
        return result;
    }
    for (pActor = pActor->children; pActor != NULL; pActor = pActor->next) {
        result = DRActorEnumRecurse(pActor, callback, pContext);
        if (result != 0) {
            return result;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x005147b0
// FUNCTION: CARMA2_SW 0x0050fbf0
// FUNCTION: CARMA2_CHEAT 0x0051a1a0
intptr_t C2_HOOK_CDECL CompareActorID(br_actor* pActor, void* pArg) {

    if (pActor->identifier != NULL && strcmp(pActor->identifier, (const char*)pArg) == 0) {
        return (intptr_t)pActor;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x00514730
// FUNCTION: CARMA2_SW 0x0050fb70
// FUNCTION: CARMA2_CHEAT 0x0051a120
br_actor* C2_HOOK_FASTCALL DRActorFindRecurse(br_actor* pSearch_root, const char* pName) {

    return (br_actor*)DRActorEnumRecurse(pSearch_root, CompareActorID, (void*)pName);
}

// FUNCTION: CARMA2_HW 0x00514800
// FUNCTION: CARMA2_SW 0x0050fc40
// FUNCTION: CARMA2_CHEAT 0x0051a1f0
br_uint_32 C2_HOOK_FASTCALL DRActorEnumRecurseWithMat(br_actor* pActor, br_material* pMat, recurse_with_mat_cbfn* pCall_back, void* pArg) {
    br_uint_32 result;

    if (pActor->material != NULL) {
        pMat = pActor->material;
    }
    result = pCall_back(pActor, pMat, pArg);
    if (result != 0) {
        return result;
    }
    for (pActor = pActor->children; pActor != NULL; pActor = pActor->next) {
        result = DRActorEnumRecurseWithMat(pActor, pMat, pCall_back, pArg);
        if (result != 0) {
            return result;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00514850
// FUNCTION: CARMA2_SW 0x0050fc90
// FUNCTION: CARMA2_CHEAT 0x0051a240
br_uint_32 C2_HOOK_FASTCALL DRActorEnumRecurseWithTrans(br_actor* pActor, br_matrix34* pMatrix, recurse_with_trans_cbfn* pCall_back, void* pArg) {
    br_uint_32 result;
    br_matrix34 combined_transform;

    if (pMatrix == NULL) {
        BrMatrix34Copy(&combined_transform, &pActor->t.t.mat);
    } else {
        BrMatrix34Mul(&combined_transform, pMatrix, &pActor->t.t.mat);
    }
    result = pCall_back(pActor, &combined_transform, pArg);
    if (result != 0) {
        return result;
    }
    for (pActor = pActor->children; pActor != NULL; pActor = pActor->next) {
        result = DRActorEnumRecurseWithTrans(pActor, &combined_transform, pCall_back, pArg);
        if (result != 0) {
            return result;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x005148c0
// FUNCTION: CARMA2_SW 0x0050fd00
// FUNCTION: CARMA2_CHEAT 0x0051a2b0
intptr_t C2_HOOK_FASTCALL DRActorEnumRecurseWithSnart(br_actor* pActor, br_matrix34* pMat, tDRActorEnumRecurseWithSnart_cbfn* pCallback, void* pContext) {
    br_actor* child;
    br_matrix34 mat;
    intptr_t result;

    if (pMat != NULL) {
        BrMatrix34Mul(&mat, &pActor->t.t.mat, pMat);
    } else {
        BrMatrix34Identity(&mat);
    }
    result = pCallback(pActor, &mat, pContext);
    if (result != 0) {
        return result;
    }
    for (child = pActor->children; child != NULL; child = child->next) {
        result = DRActorEnumRecurseWithSnart(child, &mat, pCallback, pContext);
        if (result != 0) {
            return result;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00514930
// FUNCTION: CARMA2_SW 0x0050fd70
// FUNCTION: CARMA2_CHEAT 0x0051a320
int C2_HOOK_FASTCALL sign(int pNumber) {

    if (pNumber > 0) {
        return 1;
    } else if (pNumber < 0) {
        return -1;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x00514950
// FUNCTION: CARMA2_SW 0x0050fd90
// FUNCTION: CARMA2_CHEAT 0x0051a340
float C2_HOOK_FASTCALL fsign(float pValue) {
    int result;

    if (pValue > 0.0f) {
        result = 1;
    } else if (pValue < 0.0f) {
        result = -1;
    } else {
        result = 0;
    }
    return (float)result;
}

// FUNCTION: CARMA2_HW 0x005149a0
// FUNCTION: CARMA2_SW 0x0050fde0
// FUNCTION: CARMA2_CHEAT 0x0051a390
FILE* C2_HOOK_FASTCALL OpenUniqueFileB(char* pPrefix, char* pExtension) {
    int index;
    FILE* f;
    tPath_name the_path;

    for (index = 0; index < 10000; index++) {
        PathCat(the_path, gApplication_path, pPrefix);
        sprintf(the_path + strlen(the_path), "%04d.%s", index, pExtension);
        f = DRfopen(the_path, "rt");
        if (f == NULL) {
            return DRfopen(the_path, "wb");
        }
        PFfclose(f);
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x00514ab0
// FUNCTION: CARMA2_SW 0x0050fef0
// FUNCTION: CARMA2_CHEAT 0x0051a4a0
void C2_HOOK_FASTCALL PrintScreenFile(FILE* pF) {
    int i;
    int j;
    int bit_map_size;
    tU8* pixel_ptr;

    bit_map_size = gBack_screen->height * gBack_screen->row_bytes;

    // 1. BMP Header
    //    1. 'BM' Signature
    WriteU8L(pF, 'B');
    WriteU8L(pF, 'M');
    //    2. File size in bytes (header = 0xe bytes; infoHeader = 0x28 bytes; colorTable = 0x400 bytes; pixelData = xxx)
    WriteU32L(pF, bit_map_size + 0x436);
    //    3. unused
    WriteU16L(pF, 0);
    //    4. unused
    WriteU16L(pF, 0);
    //    5. pixelData offset (from beginning of file)
    WriteU32L(pF, 0x436);

    // 2. Info Header
    //    1. InfoHeader Size
    WriteU32L(pF, 0x28);
    //    2. Width of bitmap in pixels
    WriteU32L(pF, gBack_screen->row_bytes);
    //    3. Height of bitmap in pixels
    WriteU32L(pF, gBack_screen->height);
    //    4. Number of planes
    WriteU16L(pF, 1);
    //    5. Bits per pixels / palletization (8 -> 8bit palletized ==> #colors = 256)
    WriteU16L(pF, 8);
    //    6. Compression (0 = BI_RGB -> no compression)
    WriteU32L(pF, 0);
    //    7. Image Size (0 --> no compression)
    WriteU32L(pF, 0);
    //    8. Horizontal Pixels Per Meter
    WriteU32L(pF, 0);
    //    9. Vertical Pixels Per Meter
    WriteU32L(pF, 0);
    //    10. # Actually used colors
    WriteU32L(pF, 0);
    //    11. Number of important colors
    WriteU32L(pF, 256);

    // 3. Color table (=palette)
    for (i = 0; i < 256; i++) {
        // red, green, blue, unused
        WriteU8L(pF, ((tU8*)gCurrent_palette->pixels)[4 * i + 0]);
        WriteU8L(pF, ((tU8*)gCurrent_palette->pixels)[4 * i + 1]);
        WriteU8L(pF, ((tU8*)gCurrent_palette->pixels)[4 * i + 2]);
        WriteU8L(pF, 0);
    }

    // 4. Pixel Data (=LUT)
    pixel_ptr = (tU8*)gBack_screen->pixels + bit_map_size - gBack_screen->row_bytes;
    for (i = 0; i < gBack_screen->height; i++) {
        for (j = 0; j < gBack_screen->row_bytes; j++) {
            WriteU8L(pF, *pixel_ptr++);
        }
        pixel_ptr -= 2 * gBack_screen->row_bytes;
    }
    WriteU16L(pF, 0);
}

#ifdef REC2_HW
inline void C2_HOOK_FASTCALL PrintScreenFile16(FILE* pF) {
    int i;
    int j;
    int bit_map_size;
    tU16* pixel_ptr;
    tU16 pixel;

    if (gBack_screen->pixels == NULL) {
        BrPixelmapDirectLock(gBack_screen, 1);
#ifdef REC2_V101A
        if (gBack_screen->pixels == NULL) {
            PDFatalError("gBack_screen lock failed");
        }
#endif
    }

    bit_map_size = gBack_screen->width * gBack_screen->height * 3;

    // 1. BMP Header
    //    1. 'BM' Signature
    WriteU8L(pF, 'B');
    WriteU8L(pF, 'M');
    //    2. File size in bytes (header = 0xe bytes; infoHeader = 0x28 bytes; colorTable = 0x400 bytes; pixelData = xxx)
    WriteU32L(pF, 0x36 + bit_map_size);
    //    3. unused
    WriteU16L(pF, 0);
    //    4. unused
    WriteU16L(pF, 0);
    //    5. pixelData offset (from beginning of file)
    WriteU32L(pF, 0x36);

    // 2. Info Header
    //    1. InfoHeader Size
    WriteU32L(pF, 0x28);
    //    2. Width of bitmap in pixels
    WriteU32L(pF, gBack_screen->width);
    //    3. Height of bitmap in pixels
    WriteU32L(pF, gBack_screen->height);
    //    4. Number of planes
    WriteU16L(pF, 1);
    //    5. Bits per pixels / palletization (0x18 -> 24bit colours ==> #colors = 2^24)
    WriteU16L(pF, 0x18);
    //    6. Compression (0 = BI_RGB -> no compression)
    WriteU32L(pF, 0);
    //    7. Image Size (0 --> no compression)
    WriteU32L(pF, 0);
    //    8. Horizontal Pixels Per Meter
    WriteU32L(pF, 0);
    //    9. Vertical Pixels Per Meter
    WriteU32L(pF, 0);
    //    10. # Actually used colors
    WriteU32L(pF, 0);
    //    11. Number of important colors
    WriteU32L(pF, 256);

    // 4. Pixel Data (=LUT)
    pixel_ptr = (tU16*)((tU8*)gBack_screen->pixels + gBack_screen->row_bytes * (gBack_screen->height - 1));
    for (i = 0; i < gBack_screen->height; i++) {
        for (j = 0; j < gBack_screen->width; j++, pixel_ptr++) {
            pixel = *pixel_ptr;
#ifdef REC2_V101A
            WriteU8L(pF, pixel << 3);
            WriteU8L(pF, (pixel >> 3) & 0xf8);
            WriteU8L(pF, (pixel >> 8) & 0xf8);
#else
            if (gBack_screen->type == BR_PMT_RGB_565) {
                WriteU8L(pF, pixel << 3);
                WriteU8L(pF, (pixel >> 3) & 0xf8);
                WriteU8L(pF, (pixel >> 8) & 0xf8);
            } else if (gBack_screen->type == BR_PMT_RGB_555) {
                WriteU8L(pF, pixel << 3);
                WriteU8L(pF, (pixel >> 2) & 0xf8);
                WriteU8L(pF, (pixel >> 7) & 0xf8);
            } else {
                WriteU8L(pF, 0);
                WriteU8L(pF, 0);
                WriteU8L(pF, 0);
            }
#endif
        }
        pixel_ptr = (tU16*)((tU8*)pixel_ptr - (gBack_screen->row_bytes + 2 * gBack_screen->width));
    }
    WriteU16L(pF, 0);

    if (gBack_screen->pixels != NULL) {
        BrPixelmapDirectUnlock(gBack_screen);
    }
}
#endif

// FUNCTION: CARMA2_HW 0x00514c30
// FUNCTION: CARMA2_SW 0x00510070
// FUNCTION: CARMA2_CHEAT 0x0051a620
tU32 C2_HOOK_FASTCALL GetTotalTime(void) {

    if (gAction_replay_mode) {
        return gLast_replay_frame_time;
    } else {
        if (gNet_mode == eNet_mode_none) {
            return gLast_tick_count + gFrame_period - gLost_time;
        } else {
            return gLast_tick_count + gFrame_period;
        }
    }
}

// FUNCTION: CARMA2_HW 0x00514c70
// FUNCTION: CARMA2_SW 0x005100b0
// FUNCTION: CARMA2_CHEAT 0x0051a660
tU32 C2_HOOK_FASTCALL GetRaceTime(void) {

    return PDGetTotalTime() - gRace_start;
}

// FUNCTION: CARMA2_HW 0x00514c80
// FUNCTION: CARMA2_SW 0x005100c0
// FUNCTION: CARMA2_CHEAT 0x0051a670
void C2_HOOK_FASTCALL AddLostTime(tU32 pLost_time) {

    gLost_time += pLost_time;
}

// FUNCTION: CARMA2_HW 0x00514c90
// FUNCTION: CARMA2_SW 0x005100d0
// FUNCTION: CARMA2_CHEAT 0x0051a680
void C2_HOOK_FASTCALL AssertThisTimeAsCurrentTime(void) {
    tU32 now;

    now = PDGetTotalTime();
    gLost_time = now - gLast_tick_count;
    gLast_tick_count += gLost_time;
}

// FUNCTION: CARMA2_HW 0x00514cb0
// FUNCTION: CARMA2_SW 0x005100f0
// FUNCTION: CARMA2_CHEAT 0x0051a6a0
void C2_HOOK_FASTCALL TimerString(tU32 pTime, char* pStr, undefined4 pArg3, int pFudge_colon, int pFloat) {
    int seconds;

    seconds = (pTime + 500) / 1000;
    if (pFudge_colon || seconds > 59) {
        if (pArg3) {
#ifdef REC2_SW
            sprintf(pStr, "%d/%02d", seconds / 60, seconds % 60);
#else
            sprintf(pStr, "%d:%02d", seconds / 60, seconds % 60);
#endif
        } else {
            sprintf(pStr, "%d:%02d", seconds / 60, seconds % 60);
        }
    } else {
        if (pFloat) {
            sprintf(pStr, "%.1f", (double)pTime / 1000.0);
        } else {
            sprintf(pStr, "%d", seconds);
        }
    }
}

// FUNCTION: CARMA2_HW 0x00514d70
// FUNCTION: CARMA2_SW 0x005101e0
// FUNCTION: CARMA2_CHEAT 0x0051a760
const char* C2_HOOK_FASTCALL GetMiscString(int pIndex) {

    return gMisc_strings[pIndex];
}

// FUNCTION: CARMA2_HW 0x00514d80
// FUNCTION: CARMA2_SW 0x005101f0
// FUNCTION: CARMA2_CHEAT 0x0051a770
void C2_HOOK_FASTCALL CopyMiscString(int pIndex, char* pDestination) {

    strcpy(pDestination, gMisc_strings[pIndex]);
}

// FUNCTION: CARMA2_HW 0x00514db0
// FUNCTION: CARMA2_SW 0x00510220
// FUNCTION: CARMA2_CHEAT 0x0051a7a0
int C2_HOOK_FASTCALL Flash(tU32 pPeriod, tU32* pLast_change, int* pCurrent_state) {
    tU32 the_time;

    the_time = PDGetTotalTime();
    if (the_time - *pLast_change > pPeriod) {
        *pCurrent_state = !*pCurrent_state;
        *pLast_change = the_time;
    }
    return *pCurrent_state;
}

// FUNCTION: CARMA2_HW 0x00514de0
// FUNCTION: CARMA2_SW 0x00510250
// FUNCTION: CARMA2_CHEAT 0x0051a7d0
void C2_HOOK_FASTCALL MaterialCopy(br_material* pDestination, const br_material* pSource) {
    pDestination->flags = pSource->flags;
    pDestination->ka = pSource->ka;
    pDestination->kd = pSource->kd;
    pDestination->ks = pSource->ks;
    pDestination->power = pSource->power;
    pDestination->colour = pSource->colour;
    pDestination->index_base = pSource->index_base;
    pDestination->index_range = pSource->index_range;
    pDestination->index_shade = pSource->index_shade;
    pDestination->colour_map = pSource->colour_map;
    pDestination->map_transform = pSource->map_transform;
    pDestination->identifier = pSource->identifier;
}

double C2_HOOK_FASTCALL RGBDifferenceSqr(tRGB_colour* pColour_1, tRGB_colour* pColour_2) {

    return REC2_SQR(pColour_1->red - pColour_2->red)
           + REC2_SQR(pColour_1->green - pColour_2->green)
           + REC2_SQR(pColour_1->blue - pColour_2->blue);
}

int C2_HOOK_FASTCALL FindBestMatch(tRGB_colour* pRGB_colour, br_pixelmap* pPalette) {
    int n;
    int near_c;
    double min_d;
    double d;
    tRGB_colour trial_RGB;
    br_colour* dp;

    near_c = 127;
    min_d = DBL_MAX;
    dp = pPalette->pixels;
    for (n = 0; n < 256; n++) {
        trial_RGB.red = (dp[n] >> 16) & 0xff;
        trial_RGB.green = (dp[n] >> 8) & 0xff;
        trial_RGB.blue = (dp[n] >> 0) & 0xff;
        d = RGBDifferenceSqr(pRGB_colour, &trial_RGB);
        if (d < min_d) {
            min_d = d;
            near_c = n;
        }
    }
    return near_c;
}

void C2_HOOK_FASTCALL BuildShadeTablePath(char* pThe_path, int pR, int pG, int pB) {
    char s[32];

    s[0] = 's';
    s[1] = 't';
    s[2] = 'A' + (pR / 16);
    s[3] = 'A' + (pR % 16);
    s[4] = 'A' + (pG / 16);
    s[5] = 'A' + (pG % 16);
    s[6] = 'A' + (pB / 16);
    s[7] = 'A' + (pB % 16);
    s[8] = '\0';
    strcat(s, ".TAB");
    PathCat(pThe_path, gApplication_path, "SHADETAB");
    PathCat(pThe_path, pThe_path, s);
}

br_pixelmap* C2_HOOK_FASTCALL LoadGeneratedShadeTable(int pR, int pG, int pB) {
    char the_path[256];

    BuildShadeTablePath(the_path, pR, pG, pB);
    return BrPixelmapLoad(the_path);
}

void C2_HOOK_FASTCALL SaveGeneratedShadeTable(br_pixelmap* pThe_table, int pR, int pG, int pB) {
    char the_path[256];

    BuildShadeTablePath(the_path, pR, pG, pB);
    BrPixelmapSave(the_path, pThe_table);
}

// FUNCTION: CARMA2_HW 0x00514e40
// FUNCTION: CARMA2_SW 0x005102b0
// FUNCTION: CARMA2_CHEAT 0x0051a830
br_pixelmap* C2_HOOK_FASTCALL GenerateShadeTable(int pHeight, br_pixelmap* pPalette, int pRed_mix, int pGreen_mix, int pBlue_mix, float pQuarter, float pHalf, float pThree_quarter) {

    PossibleService();
    return GenerateDarkenedShadeTable(
        pHeight,
        pPalette,
        pRed_mix,
        pGreen_mix,
        pBlue_mix,
        pQuarter,
        pHalf,
        pThree_quarter,
        1.0f);
}

// FUNCTION: CARMA2_HW 0x00514eb0
// FUNCTION: CARMA2_SW 0x00510320
// FUNCTION: CARMA2_CHEAT 0x0051a8a0
br_pixelmap* C2_HOOK_FASTCALL GenerateDarkenedShadeTable(int pHeight, br_pixelmap* pPalette, int pRed_mix, int pGreen_mix, int pBlue_mix, float pQuarter, float pHalf, float pThree_quarter, br_scalar pDarken) {
    br_pixelmap* the_table;
    tRGB_colour the_RGB;
    tRGB_colour new_RGB;
    tRGB_colour ref_col;
    br_colour* cp;
    char* tab_ptr;
    char* shade_ptr;
    int f_i;
    double f_total_minus_1;
    double ratio1;
    int i;
    int c;

    the_table = LoadGeneratedShadeTable(pRed_mix, pGreen_mix, pBlue_mix);
    if (the_table == NULL) {
        the_table = BrPixelmapAllocate(BR_PMT_INDEX_8, 256, pHeight, NULL, 0);
        if (the_table == NULL) {
            FatalError(kFatalError_CannotLoadAGeneratedShadeTable);
        }
        cp = pPalette->pixels;

        ref_col.red = pRed_mix;
        ref_col.green = pGreen_mix;
        ref_col.blue = pBlue_mix;

        tab_ptr = the_table->pixels;
        for (c = 0; c < 256; c++) {
            the_RGB.red = (int)(((cp[c] >> 16) & 0xff) * pDarken);
            the_RGB.green = (int)(((cp[c] >> 8) & 0xff) * pDarken);
            the_RGB.blue = (int)(((cp[c] >> 0) & 0xff) * pDarken);

            if (pHeight == 1) {
                f_total_minus_1 = 1.0;
            } else {
                f_total_minus_1 = (double)(pHeight - 1);
            }
            shade_ptr = tab_ptr++;
            for (i = 0; i < pHeight; i++, shade_ptr += 0x100) {
                if (pHeight == 1) {
                    f_i = 1;
                } else {
                    f_i = i;
                }
                ratio1 = (double)f_i / f_total_minus_1;
                if (ratio1 < 0.5) {
                    if (ratio1 < 0.25) {
                        ratio1 = pQuarter * ratio1 * 4.0;
                    } else {
                        ratio1 = pQuarter + (ratio1 - 0.25f) * (pHalf - pQuarter) * 4.0;
                    }
                } else {
                    if (ratio1 < 0.75) {
                        ratio1 = pHalf + (ratio1 - 0.5) * (pThree_quarter - pHalf) * 4.0;
                    } else {
                        ratio1 = 1.0 - (1.0f - pThree_quarter) * (1.0 - ratio1) * 4.0;
                    }
                }
                new_RGB.red = (int)(ref_col.red * ratio1 + the_RGB.red * (1.0 - ratio1));
                new_RGB.green = (int)(ref_col.green * ratio1 + the_RGB.green * (1.0 - ratio1));
                new_RGB.blue = (int)(ref_col.blue * ratio1 + the_RGB.blue * (1.0 - ratio1));
                *shade_ptr = FindBestMatch(&new_RGB, pPalette);
            }
        }
        SaveGeneratedShadeTable(the_table, pRed_mix, pGreen_mix, pBlue_mix);
    }
    BrTableAdd(the_table);
    return the_table;
}

// FUNCTION: CARMA2_HW 0x005155d0
// FUNCTION: CARMA2_SW 0x00510a40
// FUNCTION: CARMA2_CHEAT 0x0051afc0
void C2_HOOK_FASTCALL PossibleService(void) {
    tU32 time;

    time = PDGetTotalTime();
    if (time - last_service > 200 && !gProgram_state.racing) {
        SoundService();
        NetService(gProgram_state.racing);
        last_service = time;
    }
}

// FUNCTION: CARMA2_HW 0x00515610
// FUNCTION: CARMA2_SW 0x00510a80
// FUNCTION: CARMA2_CHEAT 0x0051b000
void C2_HOOK_FASTCALL DRMatrix34TApplyP(br_vector3* pA, const br_vector3* pB, const br_matrix34* pC) {
    br_vector3 tv;

    BrVector3Sub(&tv, pB, (const br_vector3*)pC->m[3]);
    pA->v[0] = BrVector3Dot(&tv, (const br_vector3*)pC->m[0]);
    pA->v[1] = BrVector3Dot(&tv, (const br_vector3*)pC->m[1]);
    pA->v[2] = BrVector3Dot(&tv, (const br_vector3*)pC->m[2]);
}

// FUNCTION: CARMA2_HW 0x00515690
// FUNCTION: CARMA2_SW 0x00510b00
// FUNCTION: CARMA2_CHEAT 0x0051b080
void C2_HOOK_FASTCALL DRPixelmapRectangleCopy(br_pixelmap* dst, br_int_16 dx, br_int_16 dy, br_pixelmap* src, br_int_16 sx, br_int_16 sy, br_uint_16 w, br_uint_16 h) {

    BrPixelmapRectangleCopy(dst, dx, dy, src, sx, sy, w, h);
}

// FUNCTION: CARMA2_HW 0x005156d0
// FUNCTION: CARMA2_SW 0x00510b40
// FUNCTION: CARMA2_CHEAT 0x0051b0c0
void C2_HOOK_FASTCALL DRPixelmapRectangleFill(br_pixelmap* dst, br_int_16 x, br_int_16 y, br_uint_16 w, br_uint_16 h, br_uint_32 colour) {

    BrPixelmapRectangleFill(dst, x, y, w, h, colour);
}

// FUNCTION: CARMA2_HW 0x00515700
// FUNCTION: CARMA2_SW 0x00510b70
// FUNCTION: CARMA2_CHEAT 0x0051b0f0
int C2_HOOK_FASTCALL NormalSideOfPlane(br_vector3* pPoint, br_vector3* pNormal, br_scalar pD) {

    return DistanceFromFaceND(pPoint, pNormal, pD) * BrVector3LengthSquared(pNormal) >= 0.0f;
}

// FUNCTION: CARMA2_HW 0x00515780
// FUNCTION: CARMA2_SW 0x00510bf0
// FUNCTION: CARMA2_CHEAT 0x0051b170
br_material* C2_HOOK_FASTCALL DRMaterialClone(br_material* pMaterial, int pSet_identifier) {
    br_material* the_material;
    char s[256];
    int version;

    // GLOBAL: CARMA2_HW 0x006abefc
    // GLOBAL: CARMA2_SW 0x006a544c
    // GLOBAL: CARMA2_CHEAT 0x006b358c
    static int gVersion_suffix;

    the_material = BrMaterialAllocate(NULL);
    the_material->flags = pMaterial->flags;
    the_material->ka = pMaterial->ka;
    the_material->kd = pMaterial->kd;
    the_material->ks = pMaterial->ks;
    the_material->power = pMaterial->power;
    the_material->colour = pMaterial->colour;
    the_material->index_base = pMaterial->index_base;
    the_material->index_range = pMaterial->index_range;
    the_material->index_shade = pMaterial->index_shade;
    the_material->index_blend = pMaterial->index_blend;
    the_material->colour_map = pMaterial->colour_map;
    memcpy(&the_material->map_transform, &pMaterial->map_transform, sizeof(the_material->map_transform));
    if (pSet_identifier) {
        version = gVersion_suffix++;
        sprintf(s, "%s(%d)", pMaterial->identifier, version);
        the_material->identifier = BrResAllocate(the_material, strlen(s) + 1, BR_MEMORY_STRING);
        strcpy(the_material->identifier, s);
    }
    BrMaterialAdd(the_material);
    return the_material;
}

// FUNCTION: CARMA2_HW 0x00515870
// FUNCTION: CARMA2_SW 0x00510ce0
// FUNCTION: CARMA2_CHEAT 0x0051b260
int C2_HOOK_FASTCALL DRStricmp(const char* p1, const char* p2) {
    int val;

    val = tolower(*p1);
    val -= tolower(*p2);
    while (val == 0) {
        if (*p1++ == '\0') {
            break;
        }
        if (*p2++ == '\0') {
            break;
        }
        val = tolower(*p1);
        val -= tolower(*p2);
    }
    return val;
}

// FUNCTION: CARMA2_HW 0x005158d0
// FUNCTION: CARMA2_SW 0x00510d40
// FUNCTION: CARMA2_CHEAT 0x0051b2c0
void C2_HOOK_FASTCALL DRstrupr(char* s) {
    int l = (int)strlen(s);
    int i;

    for (i = 0; i < l; i++) {
        s[i] = toupper(s[i]);
    }
}

// FUNCTION: CARMA2_HW 0x00515910
// FUNCTION: CARMA2_SW 0x00510d80
// FUNCTION: CARMA2_CHEAT 0x0051b300
void C2_HOOK_FASTCALL DRstrlwr(char* s) {
    int i;
    int length;

    length = (int)strlen(s);
    for (i = 0; i < length; i++) {
        s[i] = (char)tolower(s[i]);
    }
}

// FUNCTION: CARMA2_HW 0x00515950
// FUNCTION: CARMA2_SW 0x00510dc0
// FUNCTION: CARMA2_CHEAT 0x0051b340
int C2_HOOK_FASTCALL PDCheckDriveExists(const char* pThe_path) {

    return PDCheckDriveExists2(pThe_path, NULL, 0);
}

// FUNCTION: CARMA2_HW 0x00515b00
// FUNCTION: CARMA2_SW 0x00510f70
// FUNCTION: CARMA2_CHEAT 0x0051b4f0
br_actor* C2_HOOK_FASTCALL CloneActor(br_actor* pActor) {
    br_actor *clone;
    br_actor *child;

    clone = BrActorAllocate(pActor->type, pActor->type_data);
    clone->model = pActor->model;
    clone->material = pActor->material;
    if (pActor->identifier != NULL) {
        if (clone->identifier != NULL) {
            BrResFree(clone->identifier);
        }
        clone->identifier = BrResStrDup(clone, pActor->identifier);;
    }
    clone->t = pActor->t;
    for (child = pActor->children; child != NULL; child = child->next) {
        BrActorAdd(clone, CloneActor(child));
    }
    return clone;
}

// FUNCTION: CARMA2_HW 0x00515b80
// FUNCTION: CARMA2_SW 0x00510ff0
// FUNCTION: CARMA2_CHEAT 0x0051b570
void C2_HOOK_FASTCALL CalcActorGlobalPos(br_vector3* pResult, br_actor* pActor) {
    br_vector3 tv;

    BrVector3Set(pResult, 0.0f, 0.0f, 0.0f);
    for (;pActor != NULL && pActor != gNon_track_actor; pActor = pActor->parent) {
        if (pActor->t.t.mat.m[0][0] == 1.0f) {
            BrVector3Accumulate(pResult, &pActor->t.t.translate.t);
        } else {
            BrMatrix34ApplyP(&tv, pResult, &pActor->t.t.mat);
            BrVector3Accumulate(pResult, &tv);
        }
    }
}

// FUNCTION: CARMA2_HW 0x00515c20
// FUNCTION: CARMA2_SW 0x00511090
// FUNCTION: CARMA2_CHEAT 0x0051b610
float C2_HOOK_STDCALL frac(float pN) {

    return pN - (float)(int)pN;
}

// FUNCTION: CARMA2_HW 0x00515d90
// FUNCTION: CARMA2_SW 0x00511200
// FUNCTION: CARMA2_CHEAT 0x0051b780
intptr_t C2_HOOK_CDECL FindMaterialCB(br_actor* pActor, void* data) {
    const char* name = data;
    br_model* model = pActor->model;
    br_face *face;
    int face_i;

    if (model != NULL) {

        face = model->faces;
        for (face_i = 0; face_i < model->nfaces; face_i++, face++) {

            if (face->material != NULL
                    && face->material->identifier != NULL
                    && strcmp(face->material->identifier, name) == 0) {
                return (intptr_t)face->material;
            }
        }
    }
    return (intptr_t)NULL;
}

// FUNCTION: CARMA2_HW 0x00515c40
// FUNCTION: CARMA2_SW 0x005110b0
// FUNCTION: CARMA2_CHEAT 0x0051b630
br_material* C2_HOOK_FASTCALL FindMaterial(const char* pName, br_actor* pActor, int pRecursive) {

    if (pRecursive) {
        return (br_material*)DRActorEnumRecurse(pActor, FindMaterialCB, (void*)pName);
    } else {
        return (br_material*)FindMaterialCB(pActor, (void*)pName);
    }
}

// FUNCTION: CARMA2_HW 0x00515e10
// FUNCTION: CARMA2_SW 0x00511280
// FUNCTION: CARMA2_CHEAT 0x0051b800
void C2_HOOK_FASTCALL GetBlendTableName(int pPercent, char* pDest) {

    sprintf(pDest, "BLEND%d.TAB", 100 - pPercent);
}

void C2_HOOK_FASTCALL BlendifyMaterialTablishly(br_material* pMaterial, int pPercent) {
    char* s;

    if (pPercent != 0 && pPercent != 100) {
        switch (pPercent) {
        case 25:
            s = "BLEND75.TAB";
            break;
        case 50:
            s = "BLEND50.TAB";
            break;
        case 75:
            s = "BLEND25.TAB";
            break;
        default:
#ifdef REC2_CHEAT
            PDFatalError("Invalid alpha");
#else
            return;
#endif
        }
        pMaterial->index_blend = BrTableFind(s);
        if (pMaterial->index_blend == NULL) {
            pMaterial->index_blend = LoadSingleShadeTable(&gTrack_storage_space, s);
        }
    } else {
        pMaterial->index_blend = NULL;
    }
}

void C2_HOOK_FASTCALL BlendifyMaterialPrimitively(br_material* pMaterial, int pPercent) {

    // GLOBAL: CARMA2_HW 0x00661688
    // GLOBAL: CARMA2_SW 0x0065bfe0
    // GLOBAL: CARMA2_CHEAT 0x00668ec0
    static br_token_value alpha25[] = {
        { BRT_BLEND_B, { /*.b = */ 1 } },
        { BRT_OPACITY_X, { /*.x = */ BR_FIXED_INT(0x40) } },
        { 0 },
    };
    // GLOBAL: CARMA2_HW 0x006616a0
    // GLOBAL: CARMA2_SW 0x0065bff8
    // GLOBAL: CARMA2_CHEAT 0x00668ed8
    static br_token_value alpha50[] = {
        { BRT_BLEND_B, { /*.b = */ 1 } },
        { BRT_OPACITY_X, { /*.x = */ BR_FIXED_INT(0x80) } },
        { 0 },
    };
    // GLOBAL: CARMA2_HW 0x006616b8
    // GLOBAL: CARMA2_SW 0x0065c010
    // GLOBAL: CARMA2_CHEAT 0x00668ef0
    static br_token_value alpha75[] = {
        { BRT_BLEND_B, { /*.b = */ 1 } },
        { BRT_OPACITY_X, { /*.x = */ BR_FIXED_INT(0xc0) } },
        { 0 },
    };

    switch (pPercent) {
    case 0:
        pMaterial->extra_prim = NULL;
        break;
    case 25:
        pMaterial->extra_prim = alpha25;
        break;
    case 50:
        pMaterial->extra_prim = alpha50;
        break;
    case 75:
        pMaterial->extra_prim = alpha75;
        break;
    case 100:
        pMaterial->extra_prim = NULL;
        break;
#ifdef REC2_CHEAT
#ifdef REC2_CHEAT
    default:
        PDFatalError("Invalid alpha");
#endif
#endif
    }
}

// FUNCTION: CARMA2_HW 0x00515e70
// FUNCTION: CARMA2_SW 0x005112e0
// FUNCTION: CARMA2_CHEAT 0x0051b860
void C2_HOOK_FASTCALL BlendifyMaterial(br_material* pMaterial, int pPercent) {
    br_uint_8 pixel_format = gScreen->type;

    if (pixel_format == BR_PMT_INDEX_8) {
        BlendifyMaterialTablishly(pMaterial, pPercent);
    } else {
        BlendifyMaterialPrimitively(pMaterial, pPercent);
    }
}

// FUNCTION: CARMA2_HW 0x00515fa0
// FUNCTION: CARMA2_SW 0x00511410
// FUNCTION: CARMA2_CHEAT 0x0051b9c0
void C2_HOOK_FASTCALL DRModelUpdateAndKevificateMaterials(br_model* pModel, br_uint_16 pFlags) {
    int i;
    v11group* v11g;

    C2_HOOK_BUG_ON(sizeof(v11group) != 0x24);

    if (pModel->nvertices != 0 && pModel->nfaces != 0) {

        BrModelUpdate(pModel, pFlags);
        for (i = 0; i < V11MODEL(pModel)->ngroups; i++) {

            v11g = &V11MODEL(pModel)->groups[i];
            *v11g->face_colours.materials = pModel->faces[*v11g->face_user].material;
        }
    }
}

// FUNCTION: CARMA2_HW 0x00516010
// FUNCTION: CARMA2_SW 0x00511480
// FUNCTION: CARMA2_CHEAT 0x0051ba30
int C2_HOOK_FASTCALL DRModelUpdateDeluxTurbo(br_actor* pActor, br_model* pModel, br_uint_16 pFlags) {

    if (pModel->nfaces == 0 || pModel->nvertices == 0) {

        pActor->type = BR_ACTOR_NONE;
        pActor->model = NULL;
        return 0;
    } else {

        DRModelUpdateAndKevificateMaterials(pModel,pFlags);
        return 1;
    }
}

// FUNCTION: CARMA2_HW 0x00516090
// FUNCTION: CARMA2_SW 0x00511500
// FUNCTION: CARMA2_CHEAT 0x0051bab0
br_scalar C2_HOOK_FASTCALL DistanceFromFace(const br_vector3* pPoint, const tFace_ref* pFace) {

    return BrVector3Dot(pPoint, &pFace->normal) - pFace->d;
}

// FUNCTION: CARMA2_HW 0x005160c0
// FUNCTION: CARMA2_SW 0x00511530
// FUNCTION: CARMA2_CHEAT 0x0051bae0
void C2_HOOK_FASTCALL DRBoundsCopy(br_bounds3* pDest, const br_bounds3* pSrc) {

    pDest->min.v[0] = pSrc->min.v[0];
    pDest->min.v[1] = pSrc->min.v[1];
    pDest->min.v[2] = pSrc->min.v[2];
    pDest->max.v[0] = pSrc->max.v[0];
    pDest->max.v[1] = pSrc->max.v[1];
    pDest->max.v[2] = pSrc->max.v[2];
}

// FUNCTION: CARMA2_HW 0x005160f0
// FUNCTION: CARMA2_SW 0x00511560
// FUNCTION: CARMA2_CHEAT 0x0051bb10
int C2_HOOK_FASTCALL TestForNan(const float* f) {

    if (f != NULL) {
        return ((~*(tU32*)f) & 0x7f800000) == 0;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x00516110
// FUNCTION: CARMA2_SW 0x00511580
// FUNCTION: CARMA2_CHEAT 0x0051bb30
int C2_HOOK_FASTCALL DRVector2TestForNan(const br_vector2* pVector) {

    if (pVector != NULL) {
        return TestForNan(&pVector->v[0]) || TestForNan(&pVector->v[1]);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00516160
// FUNCTION: CARMA2_SW 0x005115d0
// FUNCTION: CARMA2_CHEAT 0x0051bb80
int C2_HOOK_FASTCALL DRVector3TestForNan(const br_vector3* pV) {

    if (pV != NULL) {
        return TestForNan(&pV->v[0]) || TestForNan(&pV->v[1]) || TestForNan(&pV->v[2]);
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x005161c0
// FUNCTION: CARMA2_SW 0x00511630
// FUNCTION: CARMA2_CHEAT 0x0051bbe0
int C2_HOOK_FASTCALL DRVector4TestForNan(const float* pV) {

    if (pV != NULL) {
        return TestForNan(&pV[0]) || TestForNan(&pV[1]) || TestForNan(&pV[2]) || TestForNan(&pV[3]);
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x00516240
// FUNCTION: CARMA2_SW 0x005116b0
// FUNCTION: CARMA2_CHEAT 0x0051bc60
void C2_HOOK_FASTCALL DRScaleModel(br_model* pModel, float pScale) {
    int i;
    br_vertex *vertex;

    if (pModel->nvertices != 0) {
        vertex = pModel->vertices;
        for (i = 0; i < pModel->nvertices; i++, vertex++) {

            BrVector3Scale(&vertex->p, &vertex->p, pScale);
        }
        BrModelUpdate(pModel, BR_MODU_ALL);
    }
}

// FUNCTION: CARMA2_HW 0x005162a0
// FUNCTION: CARMA2_SW 0x00511710
// FUNCTION: CARMA2_CHEAT 0x0051bcc0
float C2_HOOK_FASTCALL DistanceFromFaceND(const br_vector3* pP, const br_vector3* pN, br_scalar pF) {

    return BrVector3Dot(pP, pN) - pF;
}

// FUNCTION: CARMA2_HW 0x005162d0
// FUNCTION: CARMA2_SW 0x00511740
// FUNCTION: CARMA2_CHEAT 0x0051bcf0
void C2_HOOK_FASTCALL DRVector4Negate(br_vector4* pDst, const br_vector4* pSrc) {
    pDst->v[0] = -pSrc->v[0];
    pDst->v[1] = -pSrc->v[1];
    pDst->v[2] = -pSrc->v[2];
    pDst->v[3] = -pSrc->v[3];
}

// FUNCTION: CARMA2_HW 0x005162f0
// FUNCTION: CARMA2_SW 0x00511760
// FUNCTION: CARMA2_CHEAT 0x0051bd10
void C2_HOOK_FASTCALL DRVector4Set(br_vector4* pDst, float pX, float pY, float pZ, float pU) {
    pDst->v[0] = pX;
    pDst->v[1] = pY;
    pDst->v[2] = pZ;
    pDst->v[3] = pU;
}

// FUNCTION: CARMA2_HW 0x00516310
// FUNCTION: CARMA2_SW 0x00511780
// FUNCTION: CARMA2_CHEAT 0x0051bd30
void C2_HOOK_FASTCALL DRPlaneEquation(br_vector4* pDst, const br_vector3* pN, const br_vector3* pP) {
    pDst->v[0] = pN->v[0];
    pDst->v[1] = pN->v[1];
    pDst->v[2] = pN->v[2];
    /* FIXME: this should be negative... */
    pDst->v[3] = BrVector3Dot(pP, pN);
}

// FUNCTION: CARMA2_HW 0x00516350
// FUNCTION: CARMA2_SW 0x005117c0
// FUNCTION: CARMA2_CHEAT 0x0051bd70
int C2_HOOK_FASTCALL DRVector3NonZero(const br_vector3* pV) {
    if (pV->v[0] == 0.0f && pV->v[1] == 0.0f && pV->v[2] == 0.0f) {
        return 0;
    } else {
        return 1;
    }
}

// FUNCTION: CARMA2_HW 0x00516390
// FUNCTION: CARMA2_SW 0x00511800
// FUNCTION: CARMA2_CHEAT 0x0051bdb0
void C2_HOOK_FASTCALL DRVector3Diminish(br_vector3* pV1, const br_vector3* pV2) {
    br_vector3 v1 = *pV1;

    BrVector3Sub(pV1, pV1, pV2);
    if (v1.v[0] * pV1->v[0] <= 0.0f) {
        pV1->v[0] = 0.0f;
    }
    if (v1.v[1] * pV1->v[1] <= 0.0f) {
        pV1->v[1] = 0.0f;
    }
    if (v1.v[2] * pV1->v[2] <= 0.0f) {
        pV1->v[2] = 0.0f;
    }
}

// FUNCTION: CARMA2_HW 0x00516410
// FUNCTION: CARMA2_SW 0x00511880
// FUNCTION: CARMA2_CHEAT 0x0051be30
tU16 C2_HOOK_FASTCALL DRScalarToU16(float pValue, float pMin, float pMax) {
    float scaled;

    if (pValue < pMin) {
        pValue = pMin;
    } else if (pValue > pMax) {
        pValue = pMax;
    }
    scaled = (pValue - pMin) * 65535.0f / (pMax - pMin);
    return (tU16)(scaled + 0.5f);
}

// FUNCTION: CARMA2_HW 0x00516460
// FUNCTION: CARMA2_SW 0x005118d0
// FUNCTION: CARMA2_CHEAT 0x0051be80
br_scalar C2_HOOK_FASTCALL DRU16ToScalar(tU16 pValue, float pMin, float pMax) {

    return ((float)pValue * (pMax - pMin) / 65535.0f) + pMin;
}

// FUNCTION: CARMA2_HW 0x00516490
// FUNCTION: CARMA2_SW 0x00511900
// FUNCTION: CARMA2_CHEAT 0x0051beb0
void C2_HOOK_FASTCALL CompressVector3(tCompressed_vector3* pDest, const br_vector3* pSrc, float pMin, float pMax) {

    pDest->v[0] = DRScalarToU16(pSrc->v[0], pMin, pMax);
    pDest->v[1] = DRScalarToU16(pSrc->v[1], pMin, pMax);
    pDest->v[2] = DRScalarToU16(pSrc->v[2], pMin, pMax);
}

// FUNCTION: CARMA2_HW 0x00516570
// FUNCTION: CARMA2_SW 0x005119e0
// FUNCTION: CARMA2_CHEAT 0x0051bf90
void C2_HOOK_FASTCALL ExpandVector3(br_vector3* pDest, const tCompressed_vector3 *pSrc, float pMin, float pMax) {

    pDest->v[0] = DRU16ToScalar(pSrc->v[0], pMin, pMax);
    pDest->v[1] = DRU16ToScalar(pSrc->v[1], pMin, pMax);
    pDest->v[2] = DRU16ToScalar(pSrc->v[2], pMin, pMax);
}

// FUNCTION: CARMA2_HW 0x005165e0
// FUNCTION: CARMA2_SW 0x00511a50
// FUNCTION: CARMA2_CHEAT 0x0051c000
void C2_HOOK_FASTCALL CompressMatrix34(tCompressed_matrix3* pCompressed_matrix3, int* pInactive, const br_matrix34* pMatrix) {
    br_vector3 pos;

    if (pMatrix->m[3][0] >= 500.0f) {
        *pInactive = 1;
        BrVector3Set(&pos,
            pMatrix->m[3][0] - 1000.0f,
            pMatrix->m[3][1] - 1000.0f,
            pMatrix->m[3][2] - 1000.0f);
    } else {
        *pInactive = 0;
        BrVector3Copy(&pos, (const br_vector3*)pMatrix->m[3]);
    }
    CompressVector3(&pCompressed_matrix3->m0, (const br_vector3*)pMatrix->m[0], -1.1f, 1.1f);
    CompressVector3(&pCompressed_matrix3->m1, (const br_vector3*)pMatrix->m[1], -1.1f, 1.1f);
    CompressVector3(&pCompressed_matrix3->p, &pos, -300.0f, 300.0f);
}

// FUNCTION: CARMA2_HW 0x00516910
// FUNCTION: CARMA2_SW 0x00511d80
// FUNCTION: CARMA2_CHEAT 0x0051c330
void C2_HOOK_FASTCALL ExpandMatrix34(br_matrix34* pMatrix, const tCompressed_matrix3* pCompressed, int pInactive) {

    ExpandVector3((br_vector3*)pMatrix->m[0], &pCompressed->m0, -1.1f, 1.1f);
    BrVector3Normalise((br_vector3*)pMatrix->m[0], (br_vector3*)pMatrix->m[0]);
    ExpandVector3((br_vector3*)pMatrix->m[1], &pCompressed->m1, -1.1f, 1.1f);
    BrVector3Normalise((br_vector3*)pMatrix->m[1], (br_vector3*)pMatrix->m[1]);
    BrVector3Cross((br_vector3*)pMatrix->m[2], (br_vector3*)pMatrix->m[0], (br_vector3*)pMatrix->m[1]);
    BrVector3Normalise((br_vector3*)pMatrix->m[2], (br_vector3*)pMatrix->m[2]);
    ExpandVector3((br_vector3*)pMatrix->m[3], &pCompressed->p, -300.0f, 300.0f);
    if (pInactive) {
        BrVector3Set((br_vector3*)pMatrix->m[3],
            pMatrix->m[3][0] + 1000.0f,
            pMatrix->m[3][1] + 1000.0f,
            pMatrix->m[3][2] + 1000.0f);
    }
}

#ifdef REC2_HW
// FUNCTION: CARMA2_HW 0x00516c10
// FUNCTION: CARMA2_CHEAT 0x0051c630
void C2_HOOK_FASTCALL PossibleLock(int pValue) {

    if (gBack_screen->pixels == NULL) {
        BrPixelmapDirectLock(gBack_screen, 1);
#ifdef REC2_CHEAT
        if (gBack_screen->pixels == NULL) {
            PDFatalError("gBack_screen lock failed");
        }
#endif
    }
}

// FUNCTION: CARMA2_HW 0x00516c30
// FUNCTION: CARMA2_CHEAT 0x0051c660
int C2_HOOK_FASTCALL PossibleUnlock(int pValue) {

    if (gBack_screen->pixels != NULL) {
        BrPixelmapDirectUnlock(gBack_screen);
        return 1;
    }
    return 0;
}
#endif

// FUNCTION: CARMA2_HW 0x00516fd0
// FUNCTION: CARMA2_CHEAT 0x0051ca00
tU16 C2_HOOK_FASTCALL PaletteEntry16Bit(br_pixelmap* pPal, int pEntry) {
    tU32* src_entry;

    src_entry = pPal->pixels;
    switch (gBack_screen->type) {
    default:
        BrFailure("Unsupported back buffer type.");
        return 0;
    case BR_PMT_RGB_565:
        return ((src_entry[pEntry] >> 8) & 0xf800) | ((src_entry[pEntry] >> 5) & 0x7e0) | ((src_entry[pEntry] >> 3) & 0x1f);
    case BR_PMT_RGB_555:
        return ((src_entry[pEntry] >> 9) & 0x7c00) | ((src_entry[pEntry] >> 6) & 0x3e0) | ((src_entry[pEntry] >> 3) & 0x1f);
    }
}

// FUNCTION: CARMA2_HW 0x00517050
// FUNCTION: CARMA2_CHEAT 0x0051ca80
tU16 C2_HOOK_FASTCALL Colour24BitTo16Bit(br_colour pColour) {

    switch (gBack_screen->type) {
    default:
        BrFailure("Unsupported back buffer type.");
        break;
    case BR_PMT_RGB_565:
        return (((((pColour >> 3) & 0x1f0000) | (pColour & 0xfc00)) >> 2) | (pColour & 0xf8)) >> 3;
    case BR_PMT_RGB_555:
        return (((((pColour >> 3) & 0x1f0000) | (pColour & 0xf800)) >> 3) | (pColour & 0xf8)) >> 3;
    }
}

// FUNCTION: CARMA2_HW 0x005170c0
// FUNCTION: CARMA2_CHEAT 0x0051caf0
br_pixelmap* C2_HOOK_FASTCALL PaletteOf16Bits(br_pixelmap* pSrc) {
#ifdef REC2_HW
    tU16* dst_entry;
    int i;

    if (g16bit_palette == NULL) {
        g16bit_palette = BrPixelmapAllocate(BR_PMT_RGB_565, 1, 256, NULL, 0);
        if (g16bit_palette == NULL) {
            FatalError(kFatalError_OOM_S, "16-bit palette");
        }
    }
    if (!gPalette_changed || gPalette_source != pSrc) {
        dst_entry = g16bit_palette->pixels;
        for (i = 0; i < 256; i++) {
            dst_entry[i] = PaletteEntry16Bit(pSrc, i);
        }
        gPalette_changed = 1;
        gPalette_source = pSrc;
    }
    return g16bit_palette;
#endif
#ifdef REC2_SW
    NOT_IMPLEMENTED();
#endif
}

void C2_HOOK_FASTCALL Copy8BitTo16Bit(br_pixelmap* pDst, br_pixelmap* pSrc, br_pixelmap* pPalette) {
    int x;
    int y;
    tU8* src_start;
    tU16* dst_start;
    tU16* palette_entry;

    palette_entry = PaletteOf16Bits(pPalette)->pixels;
    for (y = 0; y < pDst->height; y++) {
        src_start = (tU8*)pSrc->pixels + pSrc->row_bytes * y;
        dst_start = (tU16*)((tU8*)pDst->pixels + pDst->row_bytes * y);
        for (x = 0; x < pDst->width; x++) {
            dst_start[x] = palette_entry[src_start[x]];
        }
    }
}

// FUNCTION: CARMA2_HW 0x00517d90
// FUNCTION: CARMA2_CHEAT 0x0051d7c0
void C2_HOOK_FASTCALL DRPixelmapCopy(br_pixelmap* dst, br_pixelmap* src) {

    if (dst->type != src->type) {
        if (dst->type != BR_PMT_INDEX_8 && src->type == BR_PMT_INDEX_8) {
            Copy8BitTo16Bit(dst, src, gCurrent_palette);
        }
    } else {
        BrPixelmapCopy(dst, src);
    }
}

#ifdef REC2_HW
inline tMaterial_exception* C2_HOOK_FASTCALL FindExceptionInList(const char* pIdentifier, tMaterial_exception* pList) {

    for (; pList != NULL; pList = pList->next) {
        if (DRStricmp(pIdentifier, pList->texture_name) == 0) {
            break;
        }
    }
    return pList;
}
#endif

// FUNCTION: CARMA2_HW 0x00517fa0
// FUNCTION: CARMA2_CHEAT 0x0051d9d0
void C2_HOOK_FASTCALL NobbleNonzeroBlacks(br_pixelmap* pPalette) {
    int modified;
    int i;
    br_colour *pixels;
    br_colour c;
    int r;
    int g;
    int b;

    pixels = pPalette->pixels;
    modified = 0;
    if (pixels[0] != BR_COLOUR_RGBA(0, 0, 0, 0)) {
        pixels[0] = BR_COLOUR_RGBA(0, 0, 0, 0);
        modified = 1;
    }
    for (i = 1; i < 256; i++) {
        c = pixels[i];
        r = BR_COLOUR_RED(c);
        g = BR_COLOUR_GRN(c);
        b = BR_COLOUR_BLU(c);
        if (r == 0 && g == 0 && b == 0) {
            pixels[i] = BR_COLOUR_RGB(1, 1, 1);
            modified = 1;
        }
    }
    if (modified) {
        BrMapUpdate(pPalette, BR_MAPU_ALL);
    }
}

// FUNCTION: CARMA2_HW 0x005182f0
// FUNCTION: CARMA2_SW 0x00512080
// FUNCTION: CARMA2_CHEAT 0x0051dd20
void C2_HOOK_FASTCALL GlorifyMaterial(br_material** pMaterials, int pCount, tRendererShadingType pShading) {
    int i;
#ifdef REC2_SW
    tRGB_colour rgb;

    for (i = 0; i < pCount; i++) {
        if (pMaterials[i]->colour_map == NULL) {
            rgb.red = BR_RED(pMaterials[i]->colour);
            rgb.blue = BR_BLU(pMaterials[i]->colour);
            rgb.green = BR_GRN(pMaterials[i]->colour);
            pMaterials[i]->index_base = FindBestMatch(&rgb, gRender_palette);
            pMaterials[i]->index_range = 0;
        }
    }
#else
    tMaterial_exception *material_exception;

    for (i = 0; i < pCount; i++) {

        if (pMaterials[i]->colour_map != NULL) {
            material_exception = FindExceptionInList(pMaterials[i]->colour_map->identifier, gMaterial_exceptions);
            if (gEnable_texture_interpolation && (material_exception == NULL || !(material_exception->flags & 0x1))) {
                pMaterials[i]->flags |= BR_MATF_MAP_INTERPOLATION;
            }
            if (gEnable_texture_interpolation && material_exception != NULL && material_exception->flags & 0x8) {
                pMaterials[i]->map_transform.m[2][0] = 0.02f;
                pMaterials[i]->map_transform.m[2][1] = 0.02f;
            }
            if (gEnable_texture_antialiasing) {
                pMaterials[i]->flags |= BR_MATF_MAP_ANTIALIASING;
            }
            if (gEnable_perspective_maps) {
                pMaterials[i]->flags |= BR_MATF_PERSPECTIVE;
            }
        }
        switch (pShading) {
        case kRendererShadingType_AmbientOnly:
            pMaterials[i]->ka = 1.0f;
            pMaterials[i]->kd = 0.0f;
            pMaterials[i]->ks = 0.0f;
            pMaterials[i]->flags &= ~BR_MATF_PRELIT;
            pMaterials[i]->flags |= BR_MATF_LIGHT;
            pMaterials[i]->flags |= BR_MATF_SMOOTH;
            break;
        case kRendererShadingType_Diffuse1:
            pMaterials[i]->ka = 0.4f;
            pMaterials[i]->kd = 0.8f;
            pMaterials[i]->ks = 0.0f;
            pMaterials[i]->flags &= ~BR_MATF_PRELIT;
            pMaterials[i]->flags |= BR_MATF_LIGHT;
            pMaterials[i]->flags |= BR_MATF_SMOOTH;
            break;
        case kRendererShadingType_Specular:
            pMaterials[i]->ka = 0.6f;
            pMaterials[i]->kd = 0.2f;
            pMaterials[i]->ks = 0.8f;
            pMaterials[i]->flags &= ~BR_MATF_PRELIT;
            pMaterials[i]->flags |= BR_MATF_LIGHT;
            pMaterials[i]->flags |= BR_MATF_SMOOTH;
            break;
        case kRendererShadingType_Default:
            pMaterials[i]->ka = 0.2f;
            pMaterials[i]->kd = 0.8f;
            pMaterials[i]->ks = 0.0f;
            pMaterials[i]->flags &= ~BR_MATF_PRELIT;
            pMaterials[i]->flags |= BR_MATF_LIGHT;
            pMaterials[i]->flags |= BR_MATF_SMOOTH;
            break;
        default:
            pMaterials[i]->ka = 1.0f;
            pMaterials[i]->kd = 0.0f;
            pMaterials[i]->ks = 0.0f;
            break;
        }
    }
#endif
}

// FUNCTION: CARMA2_HW 0x005184c0
// FUNCTION: CARMA2_SW 0x005121a0
// FUNCTION: CARMA2_CHEAT 0x0051def0
int C2_HOOK_FASTCALL FindBestColourMatch(br_colour pColour) {
    tRGB_colour rgb;

    rgb.red = BR_RED(pColour);
    rgb.green = BR_GRN(pColour);
    rgb.blue = BR_BLU(pColour);
    return FindBestMatch(&rgb, gRender_palette);
}

// FUNCTION: CARMA2_HW 0x00518590
// FUNCTION: CARMA2_SW 0x00512270
// FUNCTION: CARMA2_CHEAT 0x0051dfc0
br_actor* C2_HOOK_FASTCALL CreateBoundsActor(br_actor* pParent, const br_bounds* pBounds) {
    br_actor* actor;

    actor = BrActorAllocate(1, NULL);
    actor->model = BrModelAllocate("Bounds", 3, 1);
    actor->model->faces->vertices[0] = 0;
    actor->model->faces->vertices[1] = 1;
    actor->model->faces->vertices[2] = 2;
    actor->model->vertices[0].p.v[0] = 0.0f;
    actor->model->vertices[0].p.v[1] = 0.0f;
    actor->model->vertices[0].p.v[2] = 1.0f;
    actor->model->vertices[1].p.v[0] = 0.0f;
    actor->model->vertices[1].p.v[1] = 1.0f;
    actor->model->vertices[1].p.v[2] = 1.0f;
    actor->model->vertices[2].p.v[0] = 1.0f;
    actor->model->vertices[2].p.v[1] = 0.0f;
    actor->model->vertices[2].p.v[2] = 1.0f;
    BrModelAdd(actor->model);
    actor->model->bounds = *pBounds;
    actor->render_style = BR_RSTYLE_BOUNDING_EDGES;
    BrActorAdd(pParent, actor);
    return actor;
}

// FUNCTION: CARMA2_HW 0x00518660
// FUNCTION: CARMA2_SW 0x00512340
// FUNCTION: CARMA2_CHEAT 0x0051e090
void C2_HOOK_FASTCALL DisposeActorAndModel(br_actor* pActor) {

    BrModelRemove(pActor->model);
    BrModelFree(pActor->model);
    BrActorRemove(pActor);
    BrActorFree(pActor);
}

// FUNCTION: CARMA2_HW 0x00518690
// FUNCTION: CARMA2_SW 0x00512370
// FUNCTION: CARMA2_CHEAT 0x0051e0c0
void C2_HOOK_FASTCALL WhitenVertexRGB(br_model** pModels, int pCount) {
    int i;
    br_vertex* vertex;

    if (gScreen == NULL) {
        return;
    }
    if (gScreen->type == BR_PMT_INDEX_8) {
        return;
    }
    for (i = 0; i < pCount; i++) {
        int j;

        for (j = 0; j < pModels[i]->nvertices; j++) {
            vertex = &pModels[i]->vertices[j];

            vertex->red = 0xff;
            vertex->grn = 0xff;
            vertex->blu = 0xff;
        }
    }
}

#ifdef REC2_V101A
// FUNCTION: CARMA2_CHEAT 0x0051e120
FILE* C2_HOOK_FASTCALL S3_low_memory_fopen(const char* pPath) {
    return NULL;
}
#endif
#ifdef REC2_V102A
// FUNCTION: CARMA2_HW 0x005186f0
// FUNCTION: CARMA2_SW 0x005123d0
FILE* C2_HOOK_FASTCALL S3_low_memory_fopen(const char* pPath, const char* pMode) {
    return NULL;
}
#endif

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x00518700
// FUNCTION: CARMA2_SW 0x005123e0
// FUNCTION: CARMA2_CHEAT 0x0051e130
void C2_HOOK_FASTCALL BRPM_convert(br_pixelmap* pMap, int pPixel_type) {
    void* pixel;
    int row_bytes;
    int width;
    int height;

    if (pMap != NULL && pPixel_type == BR_PMT_RGB_555 && pMap->type == BR_PMT_RGB_565 && pMap->pixels != NULL) {
        pixel = pMap->pixels;
        row_bytes = pMap->row_bytes;
        width = pMap->width;
        height = pMap->height;

        __asm {
            mov        ecx, dword ptr [height]
            mov        esi, dword ptr [pixel]
            mov        edx, dword ptr [row_bytes]
            mov        edi, dword ptr [width]
        next_row:
            push       ecx
            mov        ecx, edi
            push       esi
        next_pixel:
            mov        eax, dword ptr [esi]
            mov        ebx, eax
            and        eax, 0xffc0
            and        ebx, 0x1f
            shr        eax, 0x1
            or         eax, ebx
            mov        word ptr [esi], ax
            add        esi, 0x2
            loop       next_pixel
            pop        esi
            add        esi, edx
            pop        ecx
            loop       next_row
        }
        pMap->type = BR_PMT_RGB_555;
    }
}
#else
void C2_HOOK_FASTCALL BRPM_convert(br_pixelmap* pMap, int pPixel_type) {
    br_uint_8* row_pointer;
    br_uint_16* pixel;
    br_uint_16 row_stride;
    br_uint_32 original_w;
    br_uint_32 w;
    br_uint_32 h;

    if (pMap != NULL && pPixel_type == BR_PMT_RGB_555 && pMap->type == BR_PMT_RGB_565 && pMap->pixels != NULL) {
        row_pointer = pMap->pixels;
        pixel = pMap->pixels;
        row_stride = pMap->row_bytes;
        original_w = pMap->width;
        h = pMap->height;
        w = pMap->width;

        while (h-- != 0) {
            w = original_w;
            pixel = (br_uint_16*)row_pointer;
            while (w-- != 0) {
                // RGB565 -> XRGB1555: remove least significant bit of green (6 bits -> 5 bits)
                *pixel = ((*pixel & 0xffc0)>>1) | (*pixel & 0x001f);
                pixel++;
            }
            row_pointer += row_stride;
        }
        pMap->type = BR_PMT_RGB_555;
    }
}
#endif

// FUNCTION: CARMA2_HW 0x00518780
// FUNCTION: CARMA2_SW 0x00512460
// FUNCTION: CARMA2_CHEAT 0x0051e1b0
void C2_HOOK_FASTCALL PrintScreen(void) {
    FILE* f;

    f = OpenUniqueFileB("DUMP", "BMP");
    if (f != NULL) {
#ifdef REC2_HW
        if (gBack_screen->type != BR_PMT_INDEX_8) {
            PrintScreenFile16(f);
        } else {
            PrintScreenFile(f);
        }
#endif
#ifdef REC2_SW
        PrintScreenFile(f);
#endif
        PFfclose(f);
    }
}

// FUNCTION: CARMA2_HW 0x00518b00
// FUNCTION: CARMA2_SW 0x005125c0
// FUNCTION: CARMA2_CHEAT 0x0051e4f0
intptr_t C2_HOOK_CDECL DumpVisibleActorsCB(br_actor* pActor, void* pData) {

    if (pActor->render_style != BR_RSTYLE_NONE) {
        const char* str;

        switch (pActor->type) {
        case BR_ACTOR_NONE:
            printf("DUMMY ACTOR\n");
            break;
        case BR_ACTOR_MODEL:
            printf("MODEL ACTOR\n");
            break;
        case BR_ACTOR_LIGHT:
            printf("LIGHT ACTOR\n");
            break;
        case BR_ACTOR_CAMERA:
            printf("CAMERA ACTOR\n");
            break;
        case BR_ACTOR_BOUNDS:
            printf("BOUNDS ACTOR\n");
            break;
        case BR_ACTOR_BOUNDS_CORRECT:
            printf("BOUNDS-CORRECT ACTOR\n");
            break;
        case BR_ACTOR_CLIP_PLANE:
            printf("CLIP-PLANE ACTOR\n");
            break;
        default:
            printf("******** UNKNOWN ********\n");
            break;
        }
        str = pActor->identifier;
        if (str == NULL) {
            str = "No Identifier";
        }
        printf("\tName:\t\t\"%s\"\n", str);
        printf("\tAddress:\t%08x\n", (unsigned int)(uintptr_t)pActor);
        printf("\tParent:\t\t%08x\n", (unsigned int)(uintptr_t)pActor->parent);
        printf("\tDepth:\t\t%i\n", pActor->depth);
        printf("\tModelPtr:\t0x%08x", (unsigned int)(uintptr_t)pActor->model);
        if (pActor->model != NULL) {
            str = pActor->model->identifier;
            if (str == NULL) {
                str = "No Identifier";
            }
            printf(" (\"%s\")\n", str);
        } else {
            printf("\n");
        }
        printf("\tMaterialPtr:\t0x%08x", (unsigned int)(uintptr_t)pActor->material);
        if (pActor->material != NULL) {
            str = pActor->material->identifier;
            if (str == NULL) {
                str = "No Identifier";
            }
            printf(" (\"%s\")\n", str);
        } else {
            printf("\n");
        }
        printf("\tRenderStyle:\t%s\n", GetActorRenderStyleString(pActor));
        printf("\n");
    }
    return BrActorEnum(pActor, DumpVisibleActorsCB, pData);
}

// FUNCTION: CARMA2_HW 0x00518cf0
// FUNCTION: CARMA2_SW 0x005127b0
// FUNCTION: CARMA2_CHEAT 0x0051e6e0
const char* C2_HOOK_FASTCALL GetActorRenderStyleString(br_actor* pActor) {

    switch (pActor->render_style) {
    case BR_RSTYLE_DEFAULT:
        return "BR_RSTYLE_DEFAULT";
        break;
    case BR_RSTYLE_NONE:
        return "BR_RSTYLE_NONE";
        break;
    case BR_RSTYLE_POINTS:
        return "BR_RSTYLE_POINTS";
        break;
    case BR_RSTYLE_EDGES:
        return "BR_RSTYLE_EDGES";
        break;
    case BR_RSTYLE_FACES:
        return "BR_RSTYLE_FACES";
        break;
    case BR_RSTYLE_BOUNDING_POINTS:
        return "BR_RSTYLE_BOUNDING_POINTS";
        break;
    case BR_RSTYLE_BOUNDING_EDGES:
        return "BR_RSTYLE_BOUNDING_EDGES";
        break;
    case BR_RSTYLE_BOUNDING_FACES:
        return "BR_RSTYLE_BOUNDING_FACES";
        break;
    default:
        return "******** UNKNOWN ********";
        break;
    }
}

// FUNCTION: CARMA2_HW 0x00518d60
// FUNCTION: CARMA2_SW 0x00512820
// FUNCTION: CARMA2_CHEAT 0x0051e750
tU32 C2_HOOK_FASTCALL FudgeBRenderIntoTheNinetiesWithSomeProperFuckingColourSupport(br_pixelmap* pm, tU32 red, tU32 grn, tU32 blu, tU32 alp) {

    switch (pm->type) {
    case BR_PMT_RGB_555:
        return (((red >> 3) & 0x1f) << 10) | (((grn >> 3) & 0x1f) << 5) | ((blu >> 3) & 0x1f);
    case BR_PMT_RGB_565:
        return (((red >> 3) & 0x1f) << 11) | (((grn >> 2) & 0x3f) << 5) | ((blu >> 3) & 0x1f);
    case BR_PMT_RGB_888:
        return (red << 16) | (grn << 8) | (blu << 0);
    case BR_PMT_RGBX_888:
        return (red << 16) | (grn << 8) | (blu << 0);
    case BR_PMT_RGBA_8888:
        return (alp << 24) | (red << 16) | (grn << 8) | (blu << 0);
    case BR_PMT_RGBA_4444:
        return ((alp >> 4) << 12) | ((red >> 4) << 8) | ((grn >> 4) << 4) | (blu >> 4);
    case BR_PMT_ARGB_1555:
        return ((alp >> 7) << 15) | (((red >> 3) & 0x1f) << 10) | (((grn >> 3) & 0x1f) << 5) | ((blu >> 3) & 0x1f);
    default:
        return (red << 16) | (grn << 8) | (blu << 0);
    }
}

// GetBlenficatiousnessOfMaterialTablishly

// GetBlenficatiousnessOfMaterialPrimitively

// FUNCTION: CARMA2_HW 0x00518e70
// FUNCTION: CARMA2_SW 0x00512950
// FUNCTION: CARMA2_CHEAT 0x0051e880
int C2_HOOK_FASTCALL GetBlenficatiousnessOfMaterial(br_material* pMaterial) {
    br_token_value* prims;

    if (gScreen->type == BR_PMT_INDEX_8) {
        if (pMaterial->index_blend == BrTableFind("BLEND75.TAB")) {
            return 25;
        }
        if (pMaterial->index_blend == BrTableFind("BLEND50.TAB")) {
            return 50;
        }
        if (pMaterial->index_blend == BrTableFind("BLEND25.TAB")) {
            return 75;
        }
        return 100;
    }
    prims = pMaterial->extra_prim;
    if (prims != NULL && prims[0].t == BRT_BLEND_B && prims[0].v.b == 1 && prims[1].t == BRT_OPACITY_X) {
        return (100 * (prims[1].v.x >> 16)) / 256;
    }
    return 100;
}

// FUNCTION: CARMA2_HW 0x00518f20
// FUNCTION: CARMA2_SW 0x00512a00
// FUNCTION: CARMA2_CHEAT 0x0051e930
char* C2_HOOK_FASTCALL MungeCommas(int pValue) {
    // GLOBAL: CARMA2_HW 0x006b5f20
    // GLOBAL: CARMA2_SW 0x006acc00
    // GLOBAL: CARMA2_CHEAT 0x006bd5c0
    static char result_buffer[32];
    char buffer[32];
    int len;
    int get_pos;
    int put_pos;

    sprintf(buffer, "%i", pValue);
    len = (int)strlen(buffer);
    for (get_pos = 0, put_pos = 0; get_pos < len; get_pos++, put_pos++) {

        if ((len - get_pos) % 3 == 0 && get_pos != 0) {
            result_buffer[put_pos] = gMisc_strings[294][0];
            put_pos++;
        }
        result_buffer[put_pos] = buffer[get_pos];
    }
    result_buffer[put_pos] = '\0';
    return result_buffer;
}

// FUNCTION: CARMA2_HW 0x00518fa0
// FUNCTION: CARMA2_SW 0x00512a80
// FUNCTION: CARMA2_CHEAT 0x0051e9b0
void C2_HOOK_FASTCALL MungeMetaCharacters(char* pText, char pMeta, const char* pRepl) {
    int i;
    int len_text;
    int len_repl;

    len_text = strlen(pText);
    len_repl = strlen(pRepl);

    for (i = 0; i < len_text; i++) {
        if (pText[i] == '@' && pText[i + 1] == pMeta) {
            memmove(&pText[i + len_repl], &pText[i + 2], len_text - i - 1);
            memcpy(&pText[i], pRepl, len_repl);
            i += len_repl;
            len_text += len_repl - 2;
        }
    }
}

// FUNCTION: CARMA2_HW 0x00519040
// FUNCTION: CARMA2_SW 0x00512b20
// FUNCTION: CARMA2_CHEAT 0x0051ea50
void C2_HOOK_FASTCALL MungeMetaCharactersChar(char* pText, char pMeta, char pChar) {
    char repl[2];

    repl[0] = pChar;
    repl[1] = '\0';
    MungeMetaCharacters(pText, pMeta, repl);
}

// FUNCTION: CARMA2_HW 0x005190f0
// FUNCTION: CARMA2_SW 0x00512bd0
// FUNCTION: CARMA2_CHEAT 0x0051eb00
void C2_HOOK_FASTCALL MungeMetaCharactersNum(char* pText, char pMeta, int pNum) {
    char text[16];

    sprintf(text, "%d", pNum);
    MungeMetaCharacters(pText, pMeta, text);
}

// FUNCTION: CARMA2_HW 0x005191b0
// FUNCTION: CARMA2_SW 0x00512c90
// FUNCTION: CARMA2_CHEAT 0x0051ebc0
void C2_HOOK_FASTCALL DrPixelmapRectangleCopyPossibleLock(br_pixelmap* dst, br_int_16 dx, br_int_16 dy, br_pixelmap* src, br_int_16 sx, br_int_16 sy, br_int_16 w, br_int_16 h) {

    BrPixelmapRectangleCopy(dst, dx, dy, src, sx, sy, w, h);
}

// FUNCTION: CARMA2_HW 0x005191f0
// FUNCTION: CARMA2_SW 0x00512cd0
// FUNCTION: CARMA2_CHEAT 0x0051ec00
void C2_HOOK_FASTCALL PixelmapSwapByteOrder(br_pixelmap* pMap) {

#if 0 // FIXME: introduce endian.h-like rec2_endian.h header
    br_uint_16 y;
    br_uint_8* row_ptr;
    br_colour* ptr;
    int w;

    row_ptr = pMap->pixels;
    for (y = 0; y < pMap->height; y++) {
        w = (pMap->width * 2) / sizeof(br_colour);
        ptr = (br_colour*) row_ptr;
        while (w) {
            *ptr = (*ptr >> 0x18) + (*ptr << 0x18) + ((*ptr >> 0x8) & 0xff00) + ((*ptr & 0xff00) <<0x8);
            ptr++;
        }
        row_ptr += pMap->row_bytes;
    }
#endif
}

// FUNCTION: CARMA2_HW 0x005192a0
// FUNCTION: CARMA2_SW 0x00512d80
void C2_HOOK_FASTCALL ConvertRGB565ToARGB1555(br_uint_16* pPixel) {

    *pPixel = ((*pPixel >> 1) & 0x7fe0) + (*pPixel & 0x1f);
}

// FUNCTION: CARMA2_HW 0x005192c0
// FUNCTION: CARMA2_SW 0x00512da0
void C2_HOOK_FASTCALL ConvertARGB4444ToARGB1555(br_uint_16* pPixel) {
    br_uint_16 v;
    br_uint_16 r, g, b;

    v = *pPixel;
    r = v & 0xf00;
    g = v & 0x0f0;
    b = v & 0x00f;
    *pPixel = (r << 3) + (g << 2) + (b << 1);
    if (v & 0xf000) {
        *pPixel += 0x8000;
    }
}

// FUNCTION: CARMA2_HW 0x005193f0
// FUNCTION: CARMA2_SW 0x00512ed0
void C2_HOOK_FASTCALL EnsurePixelmapAllowed(br_pixelmap* pMap, undefined4 pArg2) {

}

