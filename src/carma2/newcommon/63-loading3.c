/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "63-loading3.h"

#include "08-loading1.h"
#include "18-graphics2.h"
#include "18b-graphics2.h"
#include "28-world3.h"
#include "41-utility.h"
#include "69-sound.h"
#include "70-packfile.h"
#include "rec2_types.h"
#include "globvars.h"
#include "platform.h"
#include "loadtif.h"
#include "rec2_macros.h"

#include <string.h>

// GLOBAL: CARMA2_HW 0x0065852c
// GLOBAL: CARMA2_SW 0x00652f0c
// GLOBAL: CARMA2_CHEAT 0x0065edc8
const char* gPedTexturePath = "PIXELMAP";

// FUNCTION: CARMA2_HW 0x0048ea40
// FUNCTION: CARMA2_SW 0x0048bce0
// FUNCTION: CARMA2_CHEAT 0x0048ee20
int C2_HOOK_FASTCALL LoadBunchOfPixies(const char* pathRoot, const char* textureName, br_pixelmap** textureBuffer, size_t bufferCapacity) {
    tPath_name tempPath;
    br_uint_32 nb;

    PathCat(tempPath, pathRoot, textureName);
    // strcat(tempPath, (gPixelFlags & kPixelFlags_16bbp) ? ".P16" : ".P08");
    if (gPixelFlags & kPixelFlags_16bbp) {
        strcat(tempPath, ".P16");
    } else {
        strcat(tempPath, ".P08");
    }
    nb = BrPixelmapLoadMany(tempPath, textureBuffer, (br_uint_16)bufferCapacity);
    if (nb == 0) {
        if (gPixelFlags & kPixelFlags_16bbp) {
            PathCat(tempPath, pathRoot, "PIX16");
        } else {
            PathCat(tempPath, pathRoot, "PIX8");
        }
        PathCat(tempPath, tempPath, textureName);
        strcat(tempPath, ".PIX");
        nb = BrPixelmapLoadMany(tempPath, textureBuffer, (br_uint_16)bufferCapacity);
    }
    if (nb != 0) {
        if (nb == 1 && !gDisableTiffConversion) {
            if (textureBuffer[0]->identifier != NULL) {
                BrResFree(textureBuffer[0]->identifier);
            }
            textureBuffer[0]->identifier = BrResStrDup(textureBuffer[0], textureName);
        }
    }
    return nb;
}

// FUNCTION: CARMA2_HW 0x0048eb80
// FUNCTION: CARMA2_SW 0x0048be20
// FUNCTION: CARMA2_CHEAT 0x0048ef60
br_pixelmap* C2_HOOK_FASTCALL DRLdImg(const char* texturePathDir, const char* textureName, br_pixelmap* pPalette, int flags, int* errorCode) {
    br_pixelmap* textures[1000];
    int nb;

    if (gDisableTiffConversion) {
        nb = LoadBunchOfPixies(texturePathDir, textureName, textures, REC2_ASIZE(textures));
        if (nb != 0) {
            *errorCode = 0;
            return textures[0];
        } else {
            *errorCode = 1;
            return NULL;
        }
    } else {
        return LoadTiffTexture_Ex(texturePathDir, textureName, pPalette, flags | kLoadTextureFlags_SaveTextureCompressed, errorCode);
    }
}

// FUNCTION: CARMA2_HW 0x0048ec20
// FUNCTION: CARMA2_SW 0x0048bec0
// FUNCTION: CARMA2_CHEAT 0x0048efe0
br_pixelmap* C2_HOOK_FASTCALL RealLoadPixelmap(const char* pPath_name) {
    const char* ext;
    tPath_name path;
    char texture_name[256];
    int error;
    br_pixelmap* pm;

    ext = strrchr(pPath_name, '.');
    if (ext == NULL) {
        ext = pPath_name + strlen(pPath_name);
    }
    if (ext - pPath_name == 4) {
        if (memcmp(pPath_name, "none", 4) == 0) {
            return NULL;
        }
    }
    PossibleService();
    PathCat(path, gApplication_path, gGraf_specs[gGraf_spec_index].data_dir_name);
    PathCat(path, path, "PIXELMAP");
    strcpy(texture_name, pPath_name);
    texture_name[strlen(texture_name) - 4] = '\0';
    AllowOpenToFail();
    pm = DRLdImg(path, texture_name, gRender_palette, gPixelFlags, &error);
    DoNotAllowOpenToFail();
    if (pm == NULL) {
        PathCat(path, gApplication_path, gPedTexturePath);
        return DRLdImg(path, texture_name, gRender_palette, gPixelFlags, &error);
    }
    return pm;
}

#ifdef REC2_V102A
// FUNCTION: CARMA2_HW 0x0048ec00
// FUNCTION: CARMA2_SW 0x0048bea0
br_pixelmap* C2_HOOK_FASTCALL LoadPixelmap(const char* pPath_name) {
    br_pixelmap *pm;

    pm = RealLoadPixelmap(pPath_name);
    EnsurePixelmapAllowed(pm, 0);
    return pm;
}

// FUNCTION: CARMA2_HW 0x0048ee00
// FUNCTION: CARMA2_SW 0x0048c0a0
br_pixelmap* C2_HOOK_FASTCALL LoadPixelmap2(const char* pPath_name) {
    br_pixelmap *pm;

    pm = RealLoadPixelmap(pPath_name);
    EnsurePixelmapAllowed(pm, 1);
    return pm;
}
#endif

// FUNCTION: CARMA2_HW 0x0048ee20
// FUNCTION: CARMA2_SW 0x0048c0c0
br_pixelmap* C2_HOOK_FASTCALL LoadPixelmapForcedSize(const char* pName, int pWidth, int pHeight) {
    br_pixelmap* src;
    br_pixelmap* dst;

    src = LoadPixelmap(pName);
    if (src == NULL) {
        return NULL;
    }
    if (src->width > pWidth || src->height > pHeight) {
        PDFatalError("Bugger - LoadPixelmapForcedSize() needs size to be bigger than original\n");
    }
    dst = BrPixelmapAllocate(src->type, pWidth, pHeight, NULL, 0);
    if (dst == NULL) {
        PDFatalError("Bugger - LoadPixelmapForcedSize() could not clone pixelmap\n");
    }
    BrPixelmapRectangleCopy(dst, 0, 0, src, 0, 0, src->width, src->height);
    BrPixelmapFree(src);
    return dst;
}

// FUNCTION: CARMA2_HW 0x0048eec0
// FUNCTION: CARMA2_SW 0x0048c160
int C2_HOOK_FASTCALL LoadInterfacePixelmaps(const char *pPath_name, br_pixelmap** pMaps, int pCapacity) {
    tPath_name path;
    size_t count;

    strcpy(path, pPath_name);
    strcpy(gCurrent_load_directory, "INTRFACE");
    count = DRLoadMultiplePix(path, pMaps, pCapacity);
    DoNotAllowOpenToFail();
    return count;
}

// FUNCTION: CARMA2_HW 0x0048ef40
// FUNCTION: CARMA2_SW 0x0048c1e0
// FUNCTION: CARMA2_CHEAT 0x0048f2d0
br_pixelmap* C2_HOOK_FASTCALL LoadShadeTable(const char* pName) {
    tPath_name the_path;

    PathCat(the_path, gApplication_path, "SHADETAB");
    PathCat(the_path, the_path, pName);
    return BrPixelmapLoad(the_path);
}

// FUNCTION: CARMA2_HW 0x0048ef80
// FUNCTION: CARMA2_SW 0x0048c220
// FUNCTION: CARMA2_CHEAT 0x0048f310
br_material* C2_HOOK_FASTCALL LoadMaterial(const char* pThe_path) {
    tPath_name the_path;

    PossibleService();
    PathCat(the_path, gApplication_path, "MATERIAL");
    PathCat(the_path, the_path, pThe_path);
    return BrMaterialLoad(the_path);
}

// FUNCTION: CARMA2_HW 0x0048efd0
// FUNCTION: CARMA2_SW 0x0048c270
// FUNCTION: CARMA2_CHEAT 0x0048f360
br_model* C2_HOOK_FASTCALL LoadModel(const char* pName) {
    tPath_name the_path;

    PossibleService();
    PathCat(the_path, gApplication_path, "MODELS");
    PathCat(the_path, the_path, pName);
    return BrModelLoad(the_path);
}

// FUNCTION: CARMA2_HW 0x0048f020
// FUNCTION: CARMA2_SW 0x0048c2c0
// FUNCTION: CARMA2_CHEAT 0x0048f3b0
br_actor* C2_HOOK_FASTCALL LoadActor(const char* pName) {
    tPath_name the_path;
    br_actor* actor;

    PossibleService();
    PathCat(the_path, gApplication_path, "ACTORS");
    PathCat(the_path, the_path, pName);
    actor = BrActorLoad(the_path);
    if (actor == NULL) {
        PathCat(the_path, gRace_path, pName);
        actor = BrActorLoad(the_path);
    }
    return actor;
}

// FUNCTION: CARMA2_HW 0x0048f090
// FUNCTION: CARMA2_SW 0x0048c330
// FUNCTION: CARMA2_CHEAT 0x0048f420
void C2_HOOK_FASTCALL DRLoadPalette(const char* pPath_name) {
    br_pixelmap* palette_array[100];
    int number_of_palettes;
    int i;

    number_of_palettes = BrPixelmapLoadMany(pPath_name, palette_array, REC2_ASIZE(palette_array));
    for (i = 0; i < number_of_palettes; i++) {
        palette_array[i]->row_bytes = (palette_array[i]->row_bytes + 3) & ~0x3;
        palette_array[i]->base_x = 0;
        palette_array[i]->base_y = 0;
    }
    BrTableAddMany(palette_array, number_of_palettes);
}

// FUNCTION: CARMA2_HW 0x0048f100
// FUNCTION: CARMA2_SW 0x0048c3a0
// FUNCTION: CARMA2_CHEAT 0x0048f490
void C2_HOOK_FASTCALL DRLoadShadeTable(const char* pPath_name) {
    br_pixelmap* table_array[100];
    int number_of_tables;
    int i;

    number_of_tables = BrPixelmapLoadMany(pPath_name, table_array, REC2_ASIZE(table_array));
    for (i = 0; i < number_of_tables; i++) {
        table_array[i]->row_bytes = (table_array[i]->row_bytes + 3) & ~0x3;
        table_array[i]->base_x = 0;
        table_array[i]->base_y = 0;
    }
    BrTableAddMany(table_array, number_of_tables);
}

void C2_HOOK_FASTCALL RezeroPixelmaps(br_pixelmap** pPixelmap_array, int pCount) {
    int i;

    for (i = pCount - 1; i >= 0; i--) {
        pPixelmap_array[i]->origin_x = 0;
        pPixelmap_array[i]->origin_y = 0;
    }
}

// FUNCTION: CARMA2_HW 0x0048f170
// FUNCTION: CARMA2_SW 0x0048c410
// FUNCTION: CARMA2_CHEAT 0x0048f500
void C2_HOOK_FASTCALL DRLoadPixelmaps(const char* pPath_name) {
    br_pixelmap* pixelmaps[100];
    int number_of_pixelmaps;

    PossibleService();
    number_of_pixelmaps = DRPixelmapLoadMany(pPath_name, pixelmaps, REC2_ASIZE(pixelmaps));
    RezeroPixelmaps(pixelmaps, number_of_pixelmaps);
    BrMapAddMany(pixelmaps, number_of_pixelmaps);
}

// FUNCTION: CARMA2_HW 0x0048f1d0
// FUNCTION: CARMA2_SW 0x0048c470
// FUNCTION: CARMA2_CHEAT 0x0048f560
void C2_HOOK_FASTCALL DRLoadMaterials(const char* pPath_name) {
    br_material* material_array[100];
    int i;
    int number_of_materials;

    PossibleService();
    number_of_materials = BrMaterialLoadMany(pPath_name, material_array, REC2_ASIZE(material_array));
    for (i = 0; i < number_of_materials; i++) {
        material_array[i]->flags &= ~BR_MATF_LIGHT;
    }
    BrMaterialAddMany(material_array, number_of_materials);
}

// FUNCTION: CARMA2_HW 0x0048f230
// FUNCTION: CARMA2_SW 0x0048c4d0
// FUNCTION: CARMA2_CHEAT 0x0048f5c0
void C2_HOOK_FASTCALL DRLoadModels(const char* pPath_name) {
    int i;
    br_model* model_array[100];
    int number_of_models;

    PossibleService();
    number_of_models = BrModelLoadMany(pPath_name, model_array, REC2_ASIZE(model_array));
#ifdef REC2_HW
    WhitenVertexRGB(model_array, number_of_models);
#endif
    for (i = 0; i < number_of_models; i++) {
        model_array[i]->flags = BR_MODF_UPDATEABLE;
    }
    BrModelAddMany(model_array, number_of_models);
}

// FUNCTION: CARMA2_HW 0x0048f290
// FUNCTION: CARMA2_SW 0x0048c530
// FUNCTION: CARMA2_CHEAT 0x0048f620
void C2_HOOK_FASTCALL DRLoadActors(const char* pPath_name) {
    int i;
    br_actor* actor_array[100];
    int number_of_actors;

    PossibleService();
    number_of_actors = BrActorLoadMany(pPath_name, actor_array, REC2_ASIZE(actor_array));
    for (i = 0; i < number_of_actors; i++) {
        gActor_array[gNumber_of_actors] = actor_array[i];
        gNumber_of_actors++;
    }
}

// FUNCTION: CARMA2_HW 0x0048f2e0
// FUNCTION: CARMA2_SW 0x0048c580
// FUNCTION: CARMA2_CHEAT 0x0048f670
void C2_HOOK_FASTCALL DRLoadLights(const char* pPath_name) {
#ifdef REC2_HW
    br_actor* actor;
    br_light* light;

    actor = BrActorAllocate(BR_ACTOR_LIGHT, NULL);
    light = actor->type_data;
    light->type = BR_LIGHT_DIRECT;
    light->colour = BR_COLOUR_RGB(gLighting_data.directional.red, gLighting_data.directional.green, gLighting_data.directional.blue);
    light->attenuation_c = 1.0f;
    BrMatrix34RotateX(&actor->t.t.mat, BR_ANGLE_DEG(-60));
    BrMatrix34PostRotateY(&actor->t.t.mat, BR_ANGLE_DEG(30));
    gLight_array[gNumber_of_lights] = actor;
    gNumber_of_lights++;
    EnableLights();
#endif
#ifdef REC2_SW
    int count;
    br_actor* lights[100];

    PossibleService();
    count = BrActorLoadMany(pPath_name, lights, BR_ASIZE(lights));
    if (count > 0) {
        memcpy(gLight_array + gNumber_of_lights, lights, count * sizeof(br_actor*));
        gNumber_of_lights += count;
    }
#endif
}

// FUNCTION: CARMA2_HW 0x0048f360
// FUNCTION: CARMA2_SW 0x0048c5d0
// FUNCTION: CARMA2_CHEAT 0x0048f6f0
void C2_HOOK_FASTCALL LoadInFiles(const char* pThe_path, const char* pArchive_name, tPDForEveryFileRecurse_cbfn pAction_routine) {
    tPath_name the_path;
    tTWTVFS twt;

    PathCat(the_path, pThe_path, pArchive_name);
    twt = OpenPackFileAndSetTiffLoading(the_path);
    PFForEveryFile(the_path, pAction_routine);
    ClosePackFileAndSetTiffLoading(twt);
}

// FUNCTION: CARMA2_HW 0x0048f3b0
// FUNCTION: CARMA2_SW 0x0048c620
// FUNCTION: CARMA2_CHEAT 0x0048f740
int C2_HOOK_FASTCALL TestForOriginalCarmaCDinDrive(void) {
#ifdef REC2_CHEAT
    return 1;
#else
    struct {
        tPath_name path_txt;
        tPath_name cd_data;
        tPath_name cd_cutscene;
        tPath_name cd;
    } paths;
    FILE* f;
    char paths_txt_first_char;

    paths.path_txt[0] = '\0';
    strcpy(paths.path_txt, gApplication_path);
    strcat(paths.path_txt, gDir_separator);
    strcat(paths.path_txt, "PATHS.TXT");
    if (PDCheckDriveExists(paths.path_txt)) {
        f = PFfopen(paths.path_txt, "rt");
        if (f != NULL) {

            paths_txt_first_char = PFfgetc(f);
            PFungetc(paths_txt_first_char, f);

            paths.cd[0] = '\0';
            GetALineAndDontArgue(f, paths.cd);
            PFfclose(f);
            strcpy(paths.cd_data, paths.cd);
            if (strchr(gDir_separator, paths.cd_data[strlen(paths.cd_data) - 1]) == NULL) {
                strcat(paths.cd_data, gDir_separator);
            }
            strcat(paths.cd_data, "DATA");

            if (DRStricmp(paths.cd, gApplication_path) != 0) {
                strcpy(paths.cd_cutscene, paths.cd_data);
                if (strchr(gDir_separator, paths.cd_cutscene[strlen(paths.cd_cutscene) - 1]) == NULL) {
                    strcat(paths.cd_cutscene, gDir_separator);
                }
                strcat(paths.cd_cutscene, "CUTSCENE");

                if (PDCheckDriveExists2(paths.cd_data, "GENERAL.TXT", 100)
                        && PDCheckDriveExists2(paths.cd, "CARMA.EXE", 1000000)
                        && PDCheckDriveExists2(paths.cd_cutscene, "MIX_INTR.SMK", 10000000)) {
                    if (paths_txt_first_char != '@') {
                        EncodeFile(paths.path_txt);
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
#endif
}

// FUNCTION: CARMA2_HW 0x0048f6a0
// FUNCTION: CARMA2_SW 0x0048c910
// FUNCTION: CARMA2_CHEAT 0x0048f750
int C2_HOOK_FASTCALL OriginalCarmaCDinDrive(void) {

    return gCD_is_in_drive;
}

// FUNCTION: CARMA2_HW 0x0048f6b0
// FUNCTION: CARMA2_SW 0x0048c920
// FUNCTION: CARMA2_CHEAT 0x0048f760
int C2_HOOK_FASTCALL CarmaCDinDriveOrFullGameInstalled(void) {

    if (gCD_fully_installed) {
        return 1;
    }
    return OriginalCarmaCDinDrive();
}

// FUNCTION: CARMA2_HW 0x0048f6d0
// FUNCTION: CARMA2_SW 0x0048c940
// FUNCTION: CARMA2_CHEAT 0x0048f780
void C2_HOOK_FASTCALL LoadSomePixelmaps(tBrender_storage* pStorage_space, FILE* pF) {
    char s[256];
    char* str;
    int count;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%d", &count);
    LoadNPixelmaps(pStorage_space, pF, count);
}

// FUNCTION: CARMA2_HW 0x0048f730
// FUNCTION: CARMA2_SW 0x0048c9a0
// FUNCTION: CARMA2_CHEAT 0x0048f7e0
void C2_HOOK_FASTCALL LoadSomeShadeTables(tBrender_storage* pStorage_space, FILE* pF) {
    char s[256];
    char* str;
    int count;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "\t ,/");
    sscanf(str, "%d", &count);
    LoadNShadeTables(pStorage_space, pF, count);
}

// FUNCTION: CARMA2_HW 0x0048f790
// FUNCTION: CARMA2_SW 0x0048ca00
// FUNCTION: CARMA2_CHEAT 0x0048f840
void C2_HOOK_FASTCALL LoadSomeTrackModels(tBrender_storage* pStorage_space, FILE* pF) {
    char s[256];
    char* str;
    int count;

    GetALineAndDontArgue(pF, s);
    str = strtok(s, "	 ,/");
    sscanf(str, "%d", &count);
    LoadNTrackModels(pStorage_space, pF, count);
}

// FUNCTION: CARMA2_HW 0x0048f7f0
// FUNCTION: CARMA2_SW 0x0048ca60
// FUNCTION: CARMA2_CHEAT 0x0048f8a0
void C2_HOOK_FASTCALL SetDefaultPixelmapFolderName(void) {

    gPedTexturePath = "PIXELMAP";
}

// FUNCTION: CARMA2_HW 0x0048f800
// FUNCTION: CARMA2_SW 0x0048ca70
// FUNCTION: CARMA2_CHEAT 0x0048f8b0
void C2_HOOK_FASTCALL ConfigureBloodPedTexturePath(void) {
    gPedTexturePath = "PIXELMAP";
}

// FUNCTION: CARMA2_HW 0x0048f810
// FUNCTION: CARMA2_SW 0x0048ca80
// FUNCTION: CARMA2_CHEAT 0x0048f8c0
void C2_HOOK_FASTCALL ConfigureZombiePedTexturePath(void) {
    gPedTexturePath = "ZOMPIXELMAP";
}

// FUNCTION: CARMA2_HW 0x0048f820
// FUNCTION: CARMA2_SW 0x0048ca90
// FUNCTION: CARMA2_CHEAT 0x0048f8d0
void C2_HOOK_FASTCALL ConfigureAlienPedTexturePath(void) {
    gPedTexturePath = "ALPIXELMAP";
}
