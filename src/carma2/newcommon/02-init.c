/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "02-init.h"

#include "00-car.h"
#include "01-network.h"
#include "04-netgame.h"
#include "05-drmem.h"
#include "07-structur.h"
#include "08-loading1.h"
#include "09-funks.h"
#include "10-loading2.h"
#include "13-crush1.h"
#include "14-drfile.h"
#include "15-displays.h"
#include "16-graphics1.h"
#include "17-world2.h"
#include "18-graphics2.h"
#include "18b-graphics2.h"
#include "19-font.h"
#include "20-skidmark.h"
#include "25-grafdata.h"
#include "27-powerup.h"
#include "28-world3.h"
#include "29-raycast.h"
#include "32-spark.h"
#include "33-depth.h"
#include "36-trig.h"
#include "37-brucetrk.h"
#include "38-flicplay.h"
#include "39-oil.h"
#include "41-utility.h"
#include "43-pratcam.h"
#include "49-physics.h"
#include "64-movie.h"
#include "69-sound.h"
#include "70-packfile.h"
#include "51-smash.h"
#include "52-errors.h"
#include "53-controls.h"
#include "54-runtime.h"
#include "56-aiworld.h"
#include "59-camera.h"
#include "60-phil.h"
#include "61-pedestrn-phys.h"
#include "62-graphics3.h"
#include "63-loading3.h"
#include "66-tintedpoly.h"
#include "67-lighting.h"
#include "72-interface.h"
#include "globvars.h"
#include "globvrkm.h"
#include "globvrbm.h"
#include "globvrpb.h"
#include "platform.h"

#include "rec2_macros.h"

#include <math.h>
#include <string.h>
#include <time.h>

// GLOBAL: CARMA2_HW 0x0068be2c
// GLOBAL: CARMA2_SW 0x00685e70
// GLOBAL: CARMA2_CHEAT 0x006936cc
int gBr_initialized;

// GLOBAL: CARMA2_HW 0x0068be34
// GLOBAL: CARMA2_SW 0x00685e78
// GLOBAL: CARMA2_CHEAT 0x006936d4
int gInitialisation_finished;

// GLOBAL: CARMA2_HW 0x0068be24
// GLOBAL: CARMA2_SW 0x00685e68
// GLOBAL: CARMA2_CHEAT 0x006936c4
tU32 gAustere_time;

// GLOBAL: CARMA2_HW 0x0074b760
// GLOBAL: CARMA2_SW 0x00741e20
// GLOBAL: CARMA2_CHEAT 0x00752e00
int gCredits_per_rank[3];

// GLOBAL: CARMA2_HW 0x0074b76c
// GLOBAL: CARMA2_SW 0x00741e2c
// GLOBAL: CARMA2_CHEAT 0x00752e0c
int gInitial_rank;

// GLOBAL: CARMA2_HW 0x00762110
// GLOBAL: CARMA2_SW 0x00758670
// GLOBAL: CARMA2_CHEAT 0x007697b0
int gStarting_money[3];

// GLOBAL: CARMA2_HW 0x00762160
// GLOBAL: CARMA2_SW 0x007586c0
int gNet_starting_money[8];

// GLOBAL: CARMA2_HW 0x0074d4c0
// GLOBAL: CARMA2_SW 0x00743a20
// GLOBAL: CARMA2_CHEAT 0x00754b60
tSlot_info gInitial_APO[3];

// GLOBAL: CARMA2_HW 0x007622a0
// GLOBAL: CARMA2_SW 0x00758800
// GLOBAL: CARMA2_CHEAT 0x00769940
tSlot_info gInitial_APO_potential[3];

// GLOBAL: CARMA2_HW 0x0074cfa0
// GLOBAL: CARMA2_SW 0x00743500
// GLOBAL: CARMA2_CHEAT 0x00754640
tSlot_info gMax_APO[3];

// GLOBAL: CARMA2_HW 0x0068d8e0
// GLOBAL: CARMA2_SW 0x00687938
// GLOBAL: CARMA2_CHEAT 0x00695180
br_pixelmap* gLit_op_stat_bloc;

// GLOBAL: CARMA2_HW 0x0074c6d0
// GLOBAL: CARMA2_SW 0x00742d90
// GLOBAL: CARMA2_CHEAT 0x00753d70
undefined4 gDAT_0074c6d0;

// GLOBAL: CARMA2_HW 0x00655e58
// GLOBAL: CARMA2_SW 0x00650d40
float gForce_feedback_upper_limit = 2.7f;

// GLOBAL: CARMA2_HW 0x00655e5c
// GLOBAL: CARMA2_SW 0x00650d44
float gForce_feedback_lower_limit = 1.5f;

// FUNCTION: CARMA2_HW 0x0047d880
// FUNCTION: CARMA2_SW 0x0047da40
// FUNCTION: CARMA2_CHEAT 0x0047dc00
void C2_HOOK_FASTCALL Modify2DCopyPixelmaps(void) {
    int i;
    int pixel_type;

    pixel_type = gBack_screen->type;
#ifdef REC2_SW
    for (i = 0; i < (int)REC2_ASIZE(gCursors); i++) {
        BRPM_convert(gCursors[i], pixel_type);
    }
#endif
    for (i = 0; i < (int)REC2_ASIZE(gFonts); i++) {
        BRPM_convert(gFonts[i].images, pixel_type);
    }
    BRPM_convert(gIcons_pix, pixel_type);
#ifdef REC2_SW
    BRPM_convert(gIcons_low_pix, pixel_type);
#endif
    BRPM_convert(gLit_op_stat_bloc, pixel_type);
}

inline void C2_HOOK_FASTCALL SetupFFBValues(void) {
    tPath_name the_path;
    FILE* f;
    char s[256];

    PathCat(the_path, gApplication_path, "FFB.TXT");
    f = DRfopen(the_path, "rt");
    GetALineAndDontArgue(f, s);
    sscanf(strtok(s, "\t ,/"), "%f", &gForce_feedback_upper_limit);
    GetALineAndDontArgue(f, s);
    sscanf(strtok(s, "\t ,/"), "%f", &gForce_feedback_lower_limit);
    PFfclose(f);
}

// AllocateActors (see 02b-init.c)

// AllocateCamera (see 02b-init.c)

// FUNCTION: CARMA2_HW 0x0047d8d0
// FUNCTION: CARMA2_SW 0x0047dab0
// FUNCTION: CARMA2_CHEAT 0x0047dc50
void C2_HOOK_FASTCALL ReinitialiseForwardCamera(void) {
    br_camera* camera_ptr;
    float the_angle;
    float d;
    float w;
    float height;

    camera_ptr = gCamera->type_data;
    if (gProgram_state.cockpit_on) {
        the_angle = gCamera_angle / 2.0f;
        d = (float)(atan(tandeg(the_angle) * gRender_screen->height
            / (gProgram_state.current_car.render_bottom[0] - gProgram_state.current_car.render_top[0]))
            * (2.0 * 180.0 / REC2_PI));
        camera_ptr->field_of_view = BrDegreeToAngle(d);
        BrMatrix34Identity(&gCamera->t.t.mat);
        BrVector3Set(&gCamera->t.t.translate.t,
            gProgram_state.current_car.driver_x_offset,
            gProgram_state.current_car.driver_y_offset,
            gProgram_state.current_car.driver_z_offset);
        w = (float)(gRender_screen->base_y + gRender_screen->height / 2 - (gProgram_state.current_car.render_bottom[0] + gProgram_state.current_car.render_top[0]) / 2);
        height = (float)gRender_screen->height;
        gCamera->t.t.mat.m[2][1] = tandeg(d / 2.0f) * w * 2.0f / height;
        d = (float)gWidth;
        height = (float)gHeight;
        camera_ptr->aspect = d / height;
        camera_ptr->yon_z = gCamera_yon * gYon_multiplier;
        switch (gProgram_state.which_view) {
        case eView_left:
            DRMatrix34PostRotateY(&gCamera->t.t.mat, BrDegreeToAngle(gProgram_state.current_car.head_left_angle));
            break;
        case eView_right:
            DRMatrix34PostRotateY(&gCamera->t.t.mat, BrDegreeToAngle(gProgram_state.current_car.head_right_angle));
            break;
        default:
            break;
        }
        BrVector3Set(&gCamera->t.t.translate.t,
            gProgram_state.current_car.driver_x_offset,
            gProgram_state.current_car.driver_y_offset,
            gProgram_state.current_car.driver_z_offset);
        SetSightDistance(camera_ptr->yon_z);
        MungeForwardSky();
    }
    AssertYons();
}

// FUNCTION: CARMA2_HW 0x0047dab0
// FUNCTION: CARMA2_SW 0x0047dc90
// FUNCTION: CARMA2_CHEAT 0x0047de30
void C2_HOOK_FASTCALL AllocateRearviewPixelmap(void) {
    if (gRearview_screen != NULL) {
#ifdef REC2_SW
        BrMemFree(gRearview_screen->pixels);
#endif
        BrPixelmapFree(gRearview_screen);
#ifdef REC2_SW
        BrPixelmapFree(gRearview_depth_buffer);
#endif
        gRearview_screen = NULL;
    }
    if (gProgram_state.mirror_on) {
#ifdef REC2_HW
        gRearview_screen = BrPixelmapAllocateSub(
            gBack_screen,
            gProgram_state.current_car.mirror_left,
            gProgram_state.current_car.mirror_top,
            gProgram_state.current_car.mirror_right - gProgram_state.current_car.mirror_left,
            gProgram_state.current_car.mirror_bottom - gProgram_state.current_car.mirror_top);
        gRearview_depth_buffer = gDepth_buffer;
#endif
#ifdef REC2_SW
        void *mirror_pixels = BrMemAllocate(
            (gProgram_state.current_car.mirror_bottom - gProgram_state.current_car.mirror_top + 1)
            * (gProgram_state.current_car.mirror_right - gProgram_state.current_car.mirror_left + 4)
            * gGraf_specs[gGraf_spec_index].depth_bytes, kMem_back_pixels);
        if (gScreen->row_bytes < 0) {
            BrFatal("C:\\Carma2\\Source\\Common\\Init.c", 412,
                "Bruce bug at line %d, file C:\\Carma2\\Source\\Common\\Init.c", 412);
        }
        gRearview_screen = DRPixelmapAllocate(gScreen->type,
            gProgram_state.current_car.mirror_right - gProgram_state.current_car.mirror_left,
            gProgram_state.current_car.mirror_bottom - gProgram_state.current_car.mirror_top,
            mirror_pixels,
            0);
#endif
        gRearview_screen->origin_x = (br_int_16)(gRearview_screen->width / 2);
        gRearview_screen->origin_y = (br_int_16)(gRearview_screen->height / 2);
#ifdef REC2_SW
        gRearview_depth_buffer = BrPixelmapMatch(gRearview_screen, BR_PMMATCH_DEPTH_16);
#endif
    }
}

// FUNCTION: CARMA2_HW 0x0047db30
// FUNCTION: CARMA2_SW 0x0047ddb0
// FUNCTION: CARMA2_CHEAT 0x0047deb0
void C2_HOOK_FASTCALL ReinitialiseRearviewCamera(void) {
    br_camera* camera_ptr;
    float width;
    float height;

    camera_ptr = gRearview_camera->type_data;
    camera_ptr->field_of_view = BrDegreeToAngle(gProgram_state.current_car.rearview_camera_angle);
    width = (float)(gProgram_state.current_car.mirror_right - gProgram_state.current_car.mirror_left);
    height = (float)(gProgram_state.current_car.mirror_bottom - gProgram_state.current_car.mirror_top);
    camera_ptr->aspect = width / height;
    BrVector3Set(&gRearview_camera->t.t.translate.t,
        gProgram_state.current_car.mirror_x_offset,
        gProgram_state.current_car.mirror_y_offset,
        gProgram_state.current_car.mirror_z_offset);
    AllocateRearviewPixelmap();
    MungeRearviewSky();
}

// FUNCTION: CARMA2_HW 0x0047dc30
// FUNCTION: CARMA2_SW 0x0047de40
// FUNCTION: CARMA2_CHEAT 0x0047dfb0
void C2_HOOK_FASTCALL ReinitialiseRenderStuff(void) {
    int index;
    int x_diff;
    int y_diff;
    int width;
    int height;

    if (gProgram_state.cockpit_on) {
        index = gProgram_state.cockpit_image_index;
        gProgram_state.current_render_left = gProgram_state.current_car.render_left[index];
        gProgram_state.current_render_top = gProgram_state.current_car.render_top[index];
        gProgram_state.current_render_right = gProgram_state.current_car.render_right[index];
        gProgram_state.current_render_bottom = gProgram_state.current_car.render_bottom[index];
    } else {
        width = gGraf_specs[gGraf_spec_index].total_width;
        x_diff = width / 18 & ~0x3;
        height = gGraf_specs[gGraf_spec_index].total_height;
        y_diff = height / 18 & ~0x1;
#ifdef REC2_HW
        if (gNo_render_indent) {
            gProgram_state.current_render_left = 0;
            gProgram_state.current_render_top = 0;
            gProgram_state.current_render_right = width;
            gProgram_state.current_render_bottom = height;
        } else {
            gProgram_state.current_render_left = gRender_indent * x_diff;
            gProgram_state.current_render_right = width - gRender_indent * x_diff;
            gProgram_state.current_render_top = gRender_indent * y_diff;
            gProgram_state.current_render_bottom = height - gRender_indent * y_diff;
        }
#endif
#ifdef REC2_SW
        gProgram_state.current_render_left = gRender_indent * x_diff;
        gProgram_state.current_render_top = gRender_indent * y_diff;
        gProgram_state.current_render_right = width - gRender_indent * x_diff;
        gProgram_state.current_render_bottom = height - gRender_indent * y_diff;
#endif
    }
}

void C2_HOOK_FASTCALL InstallFindFailedHooks(void) {

}

// AllocateStandardLamp

#define InitializeBRenderEnvironment() \
    do { \
        gBr_initialized = 1; \
        SetBRenderScreenAndBuffers(0, 0, 0, 0); \
        gUniverse_actor = BrActorAllocate(BR_ACTOR_NONE, NULL); \
        if (gUniverse_actor == NULL) { \
            FatalError(kFatalError_CouldNotAllocateRootActor); \
        } \
        gUniverse_actor->identifier = BrResStrDup(gUniverse_actor, "Root"); \
        BrEnvironmentSet(gUniverse_actor); \
        gNon_track_actor = BrActorAllocate(BR_ACTOR_NONE, NULL); \
        if (gNon_track_actor == NULL) { \
            FatalError(kFatalError_CouldNotAllocateRootActor); \
        } \
        BrActorAdd(gUniverse_actor, gNon_track_actor); \
        gDont_render_actor = BrActorAllocate(BR_ACTOR_NONE, NULL); \
        if (gDont_render_actor == NULL) { \
            FatalError(kFatalError_CouldNotAllocateRootActor); \
        } \
        gDont_render_actor->render_style = BR_RSTYLE_NONE; \
        BrActorAdd(gUniverse_actor, gDont_render_actor); \
        AllocateActors(); \
        AllocateCamera(); \
    } while (0)

// InitBRFonts

// Init2DStuffForPolyFonts

#ifdef REC2_HW
// FUNCTION: CARMA2_HW 0x0047e610
// FUNCTION: CARMA2_CHEAT 0x0047e9a0
void C2_HOOK_FASTCALL InitLineStuff(void) {

    gLine_model = BrModelAllocate("gLine_model", 2, 1);
    gLine_material = BrMaterialAllocate("gLine_material");
    gLine_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    if (gLine_model == NULL || gLine_material == NULL || gLine_actor == NULL) {
        FatalError(kFatalError_OOM_S);
    }
    gLine_actor->identifier = "gLine_actor";
    gLine_actor->model = gLine_model;
    gLine_actor->material = gLine_material;
    gLine_actor->render_style = BR_RSTYLE_EDGES;
    gLine_model->flags = BR_MODF_KEEP_ORIGINAL | BR_MODF_QUICK_UPDATE;
    gLine_model->faces->vertices[0] = 0;
    gLine_model->faces->vertices[1] = 0;
    gLine_model->faces->vertices[2] = 1;
    gLine_material->flags = BR_MATF_LIGHT | BR_MATF_PRELIT | BR_MATF_SMOOTH | BR_MATF_TWO_SIDED;
    gLine_model->faces->flags = 5;
    BrModelAdd(gLine_model);
    BrMaterialAdd(gLine_material);
    BrActorAdd(gDont_render_actor, gLine_actor);
}

#define Prepare2DModelAndMaterial(pModel, pMaterial, pConfigure_vertices, pColour) \
    do { \
        if (pConfigure_vertices) { \
            (pModel)->faces[0].vertices[0] = 0; \
            (pModel)->faces[0].vertices[1] = 1; \
            (pModel)->faces[0].vertices[2] = 2; \
            (pModel)->faces[1].vertices[0] = 2; \
            (pModel)->faces[1].vertices[1] = 3; \
            (pModel)->faces[1].vertices[2] = 0; \
            BrVector3Set(&(pModel)->vertices[0].p, 150.0f, -20.0f, -2.0f); \
            BrVector3Set(&(pModel)->vertices[1].p, 150.0f, -100.0f, -2.0f); \
            BrVector3Set(&(pModel)->vertices[2].p, 200.0f, -100.0f, -2.0f); \
            BrVector3Set(&(pModel)->vertices[3].p, 200.0f, -20.0f, -2.0f); \
        } \
        (pMaterial)->colour = pColour; \
        (pMaterial)->flags = BR_MATF_ALWAYS_VISIBLE | BR_MATF_FORCE_FRONT; \
        (pModel)->flags |= BR_MODF_KEEP_ORIGINAL; \
    } while (0)

#define Prepare2DModelToDim(pModel, pX, pY, pW, pH) \
    do { \
        (pModel)->vertices[0].p.v[0] = (pModel)->vertices[1].p.v[0] = (float)(pX); \
        (pModel)->vertices[0].p.v[1] = (pModel)->vertices[3].p.v[1] = -(float)(pY); \
        (pModel)->vertices[2].p.v[0] = (pModel)->vertices[3].p.v[0] = (pModel)->vertices[1].p.v[0] + (pW); \
        (pModel)->vertices[1].p.v[1] = (pModel)->vertices[2].p.v[1] = (pModel)->vertices[3].p.v[1] - (pH); \
    } while (0)

// FUNCTION: CARMA2_HW 0x0047e720
// FUNCTION: CARMA2_CHEAT 0x0047eab0
void C2_HOOK_FASTCALL Init2DStuff(void) {
    // GLOBAL: CARMA2_HW 0x006569c8
    // GLOBAL: CARMA2_CHEAT 0x0065d248
    static br_token_value fadealpha_opacity0x80[3] = {
        { BRT_BLEND_B , {1}},
        { BRT_OPACITY_X, {BR_FIXED_INT(0x80)} },
        { 0 },
    };
    // GLOBAL: CARMA2_HW 0x006569e0
    // GLOBAL: CARMA2_CHEAT 0x0065d260
    static br_token_value fadealpha_opacity0x70[3] = {
        { BRT_BLEND_B , {1}},
        { BRT_OPACITY_X, {BR_FIXED_INT(0x70)} },
        { 0 },
    };
    tPath_name the_path;
    br_camera* camera_data;
    float u, v;

    gHUD_root_actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    BrMatrix34Translate(&gHUD_root_actor->t.t.mat, 0.0f, 0.0f, 2.0f);
    g2d_camera = BrActorAllocate(BR_ACTOR_CAMERA, NULL);
    gDim_model = BrModelAllocate("gDim_model", 4, 2);
    gDim_material = BrMaterialAllocate("gDim_material");
    gDim_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    gPrat_model = BrModelAllocate("gPrat_model", 4, 2);
    gPrat_material = BrMaterialAllocate("gPrat_material");
    gPrat_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    PathCat(the_path, gApplication_path, "INTRFACE");
    PathCat(the_path, the_path, "BOTHUP");
    strcat(the_path, ".DAT");

    gHeadup_model = BrModelLoad(the_path);
    gHeadup_material = BrMaterialAllocate("gHeadup_material");
    gHeadup_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gHeadup2_model = BrModelAllocate("gHeadup2_model", 4, 2);
    gHeadup2_material = BrMaterialAllocate("gHeadup2_material");
    gHeadup2_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gPowerupHUD_model = BrModelAllocate("gPowerupHUD_model", 4, 2);
    gPowerupHUD_material = BrMaterialAllocate("gPowerupHUD_material");
    gPowerupHUD_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gStatbarHUD1_model = BrModelAllocate("gStatbarHUD1_model", 4, 2);
    gStatbarHUD1_material = BrMaterialAllocate("gStatbarHUD1_material");
    gStatbarHUD1_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gHUDcurve_model = BrModelAllocate("gHUDcurve_model", 4, 2);
    gHUDcurve_material = BrMaterialAllocate("gHUDcurve_material");
    gHUDcurve_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gStatbarHUD3_model = BrModelAllocate("gStatbarHUD3_model", 4, 2);
    gStatbarHUD3_material = BrMaterialAllocate("gStatbarHUD3_material");
    gStatbarHUD3_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gHUDsquare_model = BrModelAllocate("gHUDsquare_model", 4, 2);
    gHUDsquare_material = BrMaterialAllocate("gHUDsquare_material");
    gHUDsquare_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gStatbarHUD5_model = BrModelAllocate("gStatbarHUD5_model", 4, 2);
    gStatbarHUD5_material = BrMaterialAllocate("gStatbarHUD5_material");
    gStatbarHUD5_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gTimerLeftHUD_model = BrModelAllocate("gTimerLeftHUD_model", 4, 2);
    gTimerLeftHUD_material = BrMaterialAllocate("gTimerLeftHUD_material");
    gTimerLeftHUD_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gTimerRightHUD_model = BrModelAllocate("gTimerRightHUD_model", 4, 2);
    gTimerRightHUD_material = BrMaterialAllocate("gTimerRightHUD_material");
    gTimerRightHUD_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gStatbarRightHUD_model = BrModelAllocate("gStatbarRightHUD_model", 4, 2);
    gStatbarRightHUD_material = BrMaterialAllocate("gStatbarRightHUD_material");
    gStatbarRightHUD_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gMapHUD_model = BrModelAllocate("gMapHUD_model", 4, 2);
    gMapHUD_material = BrMaterialAllocate("gMapHUD_material");
    gMapHUD_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gTestFont_model = BrModelAllocate("gTestFont_model", 4, 2);
    gTestFont_material = BrMaterialAllocate("gTestFont_material");
    gTestFont_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gArmour_model = BrModelAllocate("gArmour_model", 4, 2);
    gArmour_material = BrMaterialAllocate("gArmour_material");
    gArmour_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gPower_model = BrModelAllocate("gPower_model", 4, 2);
    gPower_material = BrMaterialAllocate("gPower_material");
    gPower_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);

    gOffence_model = BrModelAllocate("gOffence_model", 4, 2);
    gOffence_material = BrMaterialAllocate("gOffence_material");
    gOffense_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    if (gDim_model == NULL
            || gDim_material == NULL
            || gDim_actor == NULL
            || gPrat_model == NULL
            || gPrat_material == NULL
            || gPrat_actor == NULL
            || gHeadup_model == NULL
            || gHeadup_material == NULL
            || gHeadup_actor == NULL
            || gHeadup2_model == NULL
            || gHeadup2_material == NULL
            || gHeadup2_actor == NULL
            || gPowerupHUD_model == NULL
            || gPowerupHUD_material == NULL
            || gPowerupHUD_actor == NULL
            || gStatbarHUD1_model == NULL
            || gStatbarHUD1_material == NULL
            || gStatbarHUD1_actor == NULL
            || gHUDcurve_model == NULL
            || gHUDcurve_material == NULL
            || gHUDcurve_actor == NULL
            || gStatbarHUD3_model == NULL
            || gStatbarHUD3_material == NULL
            || gStatbarHUD3_actor == NULL
            || gHUDsquare_model == NULL
            || gHUDsquare_material == NULL
            || gHUDsquare_actor == NULL
            || gStatbarHUD5_model == NULL
            || gStatbarHUD5_material == NULL
            || gStatbarHUD5_actor == NULL
            || gTimerLeftHUD_model == NULL
            || gTimerLeftHUD_material == NULL
            || gTimerLeftHUD_actor == NULL
            || gTimerRightHUD_model == NULL
            || gTimerRightHUD_material == NULL
            || gTimerRightHUD_actor == NULL
            || gStatbarRightHUD_model == NULL
            || gStatbarRightHUD_material == NULL
            || gStatbarRightHUD_actor == NULL
            || gMapHUD_model == NULL
            || gMapHUD_material == NULL
            || gMapHUD_actor == NULL
            || gTestFont_model == NULL
            || gTestFont_material == NULL
            || gTestFont_actor == NULL
            || gArmour_model == NULL
            || gArmour_material == NULL
            || gArmour_actor == NULL
            || gPower_model == NULL
            || gPower_material == NULL
            || gPower_actor == NULL
            || gOffence_model == NULL
            || gOffence_material == NULL
            || gOffense_actor == NULL
            || g2d_camera == NULL
            || gHUD_root_actor == NULL) {
        FatalError(kFatalError_OOM_S);
    }

    g2d_camera->identifier = "A 2D camera, possibly even g2d_camera";
    camera_data = g2d_camera->type_data;
    camera_data->type = BR_CAMERA_PARALLEL;
    camera_data->hither_z = 1.0f;
    camera_data->yon_z = 3.0f;
    camera_data->width = (br_scalar)gScreen->width;
    camera_data->height = (br_scalar)gScreen->height;

    gDim_actor->identifier = "gDim_actor";
    gDim_actor->model = gDim_model;
    gDim_actor->material = gDim_material;
    gDim_model->faces[0].vertices[0] = 0;
    gDim_model->faces[0].vertices[1] = 1;
    gDim_model->faces[0].vertices[2] = 2;
    gDim_model->faces[1].vertices[0] = 2;
    gDim_model->faces[1].vertices[1] = 3;
    gDim_model->faces[1].vertices[2] = 0;
    BrVector3Set(&gDim_model->vertices[0].p, 150.0f, -20.0f, -2.0f);
    BrVector3Set(&gDim_model->vertices[1].p, 150.0f, -100.0f, -2.0f);
    BrVector3Set(&gDim_model->vertices[2].p, 200.0f, -100.0f, -2.0f);
    BrVector3Set(&gDim_model->vertices[3].p, 200.0f, -20.0f, -2.0f);
    gDim_material->colour = BR_COLOUR_RGB(0, 0, 0);
    gDim_material->flags = BR_MATF_ALWAYS_VISIBLE | BR_MATF_FORCE_FRONT;
    gDim_model->flags |= BR_MODF_KEEP_ORIGINAL;
    gDim_material->extra_prim = fadealpha_opacity0x80;
    BrModelAdd(gDim_model);
    BrMaterialAdd(gDim_material);

    gPrat_actor->identifier ="gPrat_actor";
    gPrat_actor->model = gPrat_model;
    gPrat_actor->material = gPrat_material;
    Prepare2DModelAndMaterial(gPrat_model, gPrat_material, 1, BR_COLOUR_RGB(0xff, 0xff, 0xff));
    BrVector2Set(&gPrat_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gPrat_model->vertices[1].map, 0.0f, 1.0f);
    BrVector2Set(&gPrat_model->vertices[2].map, 1.0f, 1.0f);
    BrVector2Set(&gPrat_model->vertices[3].map, 1.0f, 0.0f);
    BrModelAdd(gPrat_model);
    BrMaterialAdd(gPrat_material);

    gHeadup_actor->identifier = "gHeadup_actor";
    gHeadup_actor->model = gHeadup_model;
    gHeadup_actor->material = gHeadup_material;
    gHeadup_material->colour = BR_COLOUR_RGB(0x04, 0x0e, 0x4a);
    gHeadup_material->flags = BR_MATF_ALWAYS_VISIBLE | BR_MATF_FORCE_FRONT;
    gHeadup_material->extra_prim = fadealpha_opacity0x70;
    gHeadup_model->flags |= BR_MODF_KEEP_ORIGINAL;
    u = (float)gHeadup_dim_w / (float)HighResHeadupWidth(gHeadup_dim_w);
    v = (float)gHeadup_dim_h / (float)HighResHeadupHeight(gHeadup_dim_h);
    BrVector2Set(&gHeadup_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gHeadup_model->vertices[1].map, 0.0f, v);
    BrVector2Set(&gHeadup_model->vertices[2].map, u, v);
    BrVector2Set(&gHeadup_model->vertices[3].map, u, 0.0f);
    BrModelAdd(gHeadup_model);
    BrMaterialAdd(gHeadup_material);
    BrMatrix34Translate(&gHeadup_actor->t.t.mat,
            (float)(gHeadup_dim_x + 10 + gHeadup_dim_w),
            (float)(-gHeadup_dim_h / 2 - gHeadup_dim_y),
            -2.0f);

    gHeadup2_actor->identifier = "gHeadup2_actor";
    gHeadup2_actor->model = gHeadup2_model;
    gHeadup2_actor->material = gHeadup2_material;
    gHeadup2_model->faces[0].vertices[0] = 0;
    gHeadup2_model->faces[0].vertices[1] = 1;
    gHeadup2_model->faces[0].vertices[2] = 2;
    gHeadup2_model->faces[1].vertices[0] = 2;
    gHeadup2_model->faces[1].vertices[1] = 3;
    gHeadup2_model->faces[1].vertices[2] = 0;
    BrVector3Set(&gHeadup2_model->vertices[0].p, 150.0f, -20.0f, -2.0f);
    BrVector3Set(&gHeadup2_model->vertices[1].p, 150.0f, -100.0f, -2.0f);
    BrVector3Set(&gHeadup2_model->vertices[2].p, 200.0f, -100.0f, -2.0f);
    BrVector3Set(&gHeadup2_model->vertices[3].p, 200.0f, -20.0f, -2.0f);
    gHeadup2_material->colour = BR_COLOUR_RGB(0x04, 0x0e, 0x4a);
    gHeadup2_material->flags = BR_MATF_ALWAYS_VISIBLE | BR_MATF_FORCE_FRONT;
    gHeadup2_material->extra_prim = fadealpha_opacity0x70;
    gHeadup2_model->flags |= BR_MODF_KEEP_ORIGINAL;
    u = (float)gHeadup2_dim_w / (float)HighResHeadupWidth(gHeadup2_dim_w);
    v = (float)gHeadup2_dim_h / (float)HighResHeadupHeight(gHeadup2_dim_h);
    BrVector2Set(&gHeadup2_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gHeadup2_model->vertices[1].map, 0.0f, v);
    BrVector2Set(&gHeadup2_model->vertices[2].map, u, v);
    BrVector2Set(&gHeadup2_model->vertices[3].map, u, 0.0f);
    BrModelAdd(gHeadup2_model);
    BrMaterialAdd(gHeadup2_material);

    gPowerupHUD_actor->identifier = "gPowerupHUD_actor";
    gPowerupHUD_actor->model = gPowerupHUD_model;
    gPowerupHUD_actor->material = gPowerupHUD_material;
    Prepare2DModelAndMaterial(gPowerupHUD_model, gPowerupHUD_material, 1, BR_COLOUR_RGB(0x96, 0x96, 0x96));
    u = (float)gPowerupHUD_dim_w / (float)HighResHeadupWidth(gPowerupHUD_dim_w);
    v = (float)gPowerupHUD_dim_h / (float)HighResHeadupHeight(gPowerupHUD_dim_h);
    BrVector2Set(&gPowerupHUD_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gPowerupHUD_model->vertices[1].map, 0.0f, v);
    BrVector2Set(&gPowerupHUD_model->vertices[2].map, u, v);
    BrVector2Set(&gPowerupHUD_model->vertices[3].map, u, 0.0f);
    BrModelAdd(gPowerupHUD_model);
    BrMaterialAdd(gPowerupHUD_material);

    gStatbarHUD1_actor->identifier = "gStatbarHUD1_actor";
    gStatbarHUD1_actor->model = gStatbarHUD1_model;
    gStatbarHUD1_actor->material = gStatbarHUD1_material;
    Prepare2DModelAndMaterial(gStatbarHUD1_model, gStatbarHUD1_material, 1, BR_COLOUR_RGB(0x96, 0x96, 0x96));
    u = (float)gStatbarHUD1_dim_w / (float)HighResHeadupWidth(gStatbarHUD1_dim_w);
    v = (float)gStatbarHUD1_dim_h / (float)HighResHeadupHeight(gStatbarHUD1_dim_h);
    BrVector2Set(&gStatbarHUD1_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gStatbarHUD1_model->vertices[1].map, 0.0f, v);
    BrVector2Set(&gStatbarHUD1_model->vertices[2].map, u, v);
    BrVector2Set(&gStatbarHUD1_model->vertices[3].map, u, 0.0f);
    BrModelAdd(gStatbarHUD1_model);
    BrMaterialAdd(gStatbarHUD1_material);

    gHUDcurve_actor->identifier = "gHUDcurve_actor";
    gHUDcurve_actor->model = gHUDcurve_model;
    gHUDcurve_actor->material = gHUDcurve_material;
    Prepare2DModelAndMaterial(gHUDcurve_model, gHUDcurve_material, 1, BR_COLOUR_RGB(0x96, 0x96, 0x96));
    BrVector2Set(&gHUDcurve_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gHUDcurve_model->vertices[1].map, 0.0f, 1.0f);
    BrVector2Set(&gHUDcurve_model->vertices[2].map, 1.0f, 1.0f);
    BrVector2Set(&gHUDcurve_model->vertices[3].map, 1.0f, 0.0f);
    BrModelAdd(gHUDcurve_model);
    BrMaterialAdd(gHUDcurve_material);

    gStatbarHUD3_actor->identifier = "gStatbarHUD3_actor";
    gStatbarHUD3_actor->model = gStatbarHUD3_model;
    gStatbarHUD3_actor->material = gStatbarHUD3_material;
    gStatbarHUD3_model->faces[0].vertices[0] = 0;
    gStatbarHUD3_model->faces[0].vertices[1] = 1;
    gStatbarHUD3_model->faces[0].vertices[2] = 2;
    gStatbarHUD3_model->faces[1].vertices[0] = 2;
    gStatbarHUD3_model->faces[1].vertices[1] = 3;
    gStatbarHUD3_model->faces[1].vertices[2] = 0;
    BrVector3Set(&gStatbarHUD3_model->vertices[0].p, 150.0f, -20.0f, -2.0f);
    BrVector3Set(&gStatbarHUD3_model->vertices[1].p, 150.0f, -100.0f, -2.0f);
    BrVector3Set(&gStatbarHUD3_model->vertices[2].p, 200.0f, -100.0f, -2.0f);
    BrVector3Set(&gStatbarHUD3_model->vertices[3].p, 200.0f, -20.0f, -2.0f);
    gStatbarHUD3_material->colour = BR_COLOUR_RGB(0x04, 0x0e, 0x4a);

#ifdef REC2_V101A
    gStatbarHUD3_material->flags = BR_MATF_ALWAYS_VISIBLE | BR_MATF_FORCE_FRONT | BR_MATF_MAP_INTERPOLATION;
#endif
#ifdef REC2_V102A
    gStatbarHUD3_material->extra_prim = fadealpha_opacity0x70;
#endif
    gStatbarHUD3_model->flags |= BR_MODF_KEEP_ORIGINAL;
    u = (float)gStatbarHUD3_dim_w / (float)HighResHeadupWidth(gStatbarHUD3_dim_w);
    v = (float)gStatbarHUD3_dim_h / (float)HighResHeadupHeight(gStatbarHUD3_dim_h);
    BrVector2Set(&gStatbarHUD3_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gStatbarHUD3_model->vertices[1].map, 0.0f, v);
    BrVector2Set(&gStatbarHUD3_model->vertices[2].map, u, v);
    BrVector2Set(&gStatbarHUD3_model->vertices[3].map, u, 0.0f);
    BrModelAdd(gStatbarHUD3_model);
    BrMaterialAdd(gStatbarHUD3_material);

    gHUDsquare_actor->identifier = "gHUDsquare_actor";
    gHUDsquare_actor->model = gHUDsquare_model;
    gHUDsquare_actor->material = gHUDsquare_material;
    Prepare2DModelAndMaterial(gHUDsquare_model, gHUDsquare_material, 1, BR_COLOUR_RGB(0x96, 0x96, 0x96));
    u = (float)gHUDsquare_dim_w / (float)HighResHeadupWidth(gHUDsquare_dim_w);
    v = (float)gHUDsquare_dim_h / (float)HighResHeadupHeight(gHUDsquare_dim_h);
    BrVector2Set(&gHUDsquare_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gHUDsquare_model->vertices[1].map, 0.0f, v);
    BrVector2Set(&gHUDsquare_model->vertices[2].map, u, v);
    BrVector2Set(&gHUDsquare_model->vertices[3].map, u, 0.0f);
    BrModelAdd(gHUDsquare_model);
    BrMaterialAdd(gHUDsquare_material);

    gStatbarHUD5_actor->identifier = "gStatbarHUD5_actor";
    gStatbarHUD5_actor->model = gStatbarHUD5_model;
    gStatbarHUD5_actor->material = gStatbarHUD5_material;
    Prepare2DModelAndMaterial(gStatbarHUD5_model, gStatbarHUD5_material, 1, BR_COLOUR_RGB(0x96, 0x96, 0x96));
    u = (float)gStatbarHUD5_dim_w / (float)HighResHeadupWidth(gStatbarHUD5_dim_w);
    v = (float)gStatbarHUD5_dim_h / (float)HighResHeadupHeight(gStatbarHUD5_dim_h);
    BrVector2Set(&gStatbarHUD5_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gStatbarHUD5_model->vertices[1].map, 0.0f, v);
    BrVector2Set(&gStatbarHUD5_model->vertices[2].map, u, v);
    BrVector2Set(&gStatbarHUD5_model->vertices[3].map, u, 0.0f);
    BrModelAdd(gStatbarHUD5_model);
    BrMaterialAdd(gStatbarHUD5_material);

    gTimerLeftHUD_actor->identifier = "gTimerLeftHUD_actor";
    gTimerLeftHUD_actor->model = gTimerLeftHUD_model;
    gTimerLeftHUD_actor->material = gTimerLeftHUD_material;
    // FIXME: V101A has material->flags |= BR_MATF_MAP_INTERPOLATION (add pInterpolate option to macro?)
    Prepare2DModelAndMaterial(gTimerLeftHUD_model, gTimerLeftHUD_material, 1, BR_COLOUR_RGB(0x96, 0x96, 0x96));
    BrVector2Set(&gTimerLeftHUD_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gTimerLeftHUD_model->vertices[1].map, 0.0f, 1.0f);
    BrVector2Set(&gTimerLeftHUD_model->vertices[2].map, 1.0f, 1.0f);
    BrVector2Set(&gTimerLeftHUD_model->vertices[3].map, 1.0f, 0.0f);
    BrModelAdd(gTimerLeftHUD_model);
    BrMaterialAdd(gTimerLeftHUD_material);

    gTimerRightHUD_actor->identifier = "gTimerRightHUD_actor";
    gTimerRightHUD_actor->model = gTimerRightHUD_model;
    gTimerRightHUD_actor->material = gTimerRightHUD_material;
    // FIXME: V101A has material->flags |= BR_MATF_MAP_INTERPOLATION (add pInterpolate option to macro?)
    Prepare2DModelAndMaterial(gTimerRightHUD_model, gTimerRightHUD_material, 1, BR_COLOUR_RGB(0x96, 0x96, 0x96));
    u = (float)gTimerRightHUD_dim_w / (float)HighResHeadupWidth(gTimerRightHUD_dim_w);
    v = (float)gTimerRightHUD_dim_h / (float)HighResHeadupHeight(gTimerRightHUD_dim_h);
    BrVector2Set(&gTimerRightHUD_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gTimerRightHUD_model->vertices[1].map, 0.0f, v);
    BrVector2Set(&gTimerRightHUD_model->vertices[2].map, u, v);
    BrVector2Set(&gTimerRightHUD_model->vertices[3].map, u, 0.0f);
    BrModelAdd(gTimerRightHUD_model);
    BrMaterialAdd(gTimerRightHUD_material);

    gStatbarRightHUD_actor->identifier = "gStatbarRightHUD_actor";
    gStatbarRightHUD_actor->model = gStatbarRightHUD_model;
    gStatbarRightHUD_actor->material = gStatbarRightHUD_material;
    gStatbarRightHUD_model->faces[0].vertices[0] = 0;
    gStatbarRightHUD_model->faces[0].vertices[1] = 1;
    gStatbarRightHUD_model->faces[0].vertices[2] = 2;
    gStatbarRightHUD_model->faces[1].vertices[0] = 2;
    gStatbarRightHUD_model->faces[1].vertices[1] = 3;
    gStatbarRightHUD_model->faces[1].vertices[2] = 0;
    BrVector3Set(&gStatbarRightHUD_model->vertices[0].p, 150.0f, -20.0f, -2.0f);
    BrVector3Set(&gStatbarRightHUD_model->vertices[1].p, 150.0f, -100.0f, -2.0f);
    BrVector3Set(&gStatbarRightHUD_model->vertices[2].p, 200.0f, -100.0f, -2.0f);
    BrVector3Set(&gStatbarRightHUD_model->vertices[3].p, 200.0f, -20.0f, -2.0f);
    gStatbarRightHUD_material->colour = BR_COLOUR_RGB(0x04, 0x0e, 0x4a);
    gStatbarRightHUD_material->flags = BR_MATF_ALWAYS_VISIBLE | BR_MATF_FORCE_FRONT;
    gStatbarRightHUD_material->extra_prim = fadealpha_opacity0x70;
    gStatbarRightHUD_model->flags |= BR_MODF_KEEP_ORIGINAL;
    BrModelAdd(gStatbarRightHUD_model);
    BrMaterialAdd(gStatbarRightHUD_material);

    gMapHUD_actor->identifier = "gMapHUD_actor";
    gMapHUD_actor->model = gMapHUD_model;
    gMapHUD_actor->material = gMapHUD_material;
    Prepare2DModelAndMaterial(gMapHUD_model, gMapHUD_material, 1, BR_COLOUR_RGB(0x96, 0x96, 0x96));
    BrVector2Set(&gMapHUD_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gMapHUD_model->vertices[1].map, 0.0f, 1.0f);
    BrVector2Set(&gMapHUD_model->vertices[2].map, 1.0f, 1.0f);
    BrVector2Set(&gMapHUD_model->vertices[3].map, 1.0f, 0.0f);
    BrModelAdd(gMapHUD_model);
    BrMaterialAdd(gMapHUD_material);

    gTestFont_actor->identifier = "gTestFont_actor";
    gTestFont_actor->model = gTestFont_model;
    gTestFont_actor->material = gTestFont_material;
    Prepare2DModelAndMaterial(gTestFont_model, gTestFont_material, 1, BR_COLOUR_RGB(0x22, 0x35, 0x51));
    BrModelAdd(gTestFont_model);
    BrMaterialAdd(gTestFont_material);

    gArmour_actor->identifier = "gArmour_actor";
    gArmour_actor->model = gArmour_model;
    gArmour_actor->material = gArmour_material;
    // FIXME: V101A has material->flags |= BR_MATF_MAP_INTERPOLATION (add pInterpolate option to macro?)
    Prepare2DModelAndMaterial(gArmour_model, gArmour_material, 1, BR_COLOUR_RGB(0x96, 0x96, 0x96));
    BrVector2Set(&gArmour_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gArmour_model->vertices[1].map, 0.0f, 1.0f);
    BrVector2Set(&gArmour_model->vertices[2].map, 1.0f, 1.0f);
    BrVector2Set(&gArmour_model->vertices[3].map, 1.0f, 0.0f);
    BrModelAdd(gArmour_model);
    BrMaterialAdd(gArmour_material);

    gPower_actor->identifier = "gPower_actor";
    gPower_actor->model = gPower_model;
    gPower_actor->material = gPower_material;
    // FIXME: V101A has material->flags |= BR_MATF_MAP_INTERPOLATION (add pInterpolate option to macro?)
    Prepare2DModelAndMaterial(gPower_model, gPower_material, 1, BR_COLOUR_RGB(0x22, 0x35, 0x51));
    BrVector2Set(&gPower_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gPower_model->vertices[1].map, 0.0f, 1.0f);
    BrVector2Set(&gPower_model->vertices[2].map, 1.0f, 1.0f);
    BrVector2Set(&gPower_model->vertices[3].map, 1.0f, 0.0f);
    BrModelAdd(gPower_model);
    BrMaterialAdd(gPower_material);

    gOffense_actor->identifier = "gOffense_actor";
    gOffense_actor->model = gOffence_model;
    gOffense_actor->material = gOffence_material;
    // FIXME: V101A has material->flags |= BR_MATF_MAP_INTERPOLATION (add pInterpolate option to macro?)
    Prepare2DModelAndMaterial(gOffence_model, gOffence_material, 1, BR_COLOUR_RGB(0x22, 0x35, 0x51));
    BrVector2Set(&gOffence_model->vertices[0].map, 0.0f, 0.0f);
    BrVector2Set(&gOffence_model->vertices[1].map, 0.0f, 1.0f);
    BrVector2Set(&gOffence_model->vertices[2].map, 1.0f, 1.0f);
    BrVector2Set(&gOffence_model->vertices[3].map, 1.0f, 0.0f);
    BrModelAdd(gOffence_model);
    BrMaterialAdd(gOffence_material);

    Prepare2DModelToDim(gHeadup2_model, gHeadup2_dim_x, gHeadup2_dim_y, gHeadup2_dim_w, gHeadup2_dim_h);
    BrModelUpdate(gHeadup2_model, BR_MODU_VERTEX_POSITIONS);

    Prepare2DModelToDim(gPowerupHUD_model, gPowerupHUD_dim_x, gPowerupHUD_dim_y, gPowerupHUD_dim_w, gPowerupHUD_dim_h);
    BrModelUpdate(gPowerupHUD_model, BR_MODU_VERTEX_POSITIONS);

    Prepare2DModelToDim(gStatbarHUD1_model, gStatbarHUD1_dim_x, gStatbarHUD1_dim_y, gStatbarHUD1_dim_w, gStatbarHUD1_dim_h);
    BrModelUpdate(gStatbarHUD1_model, BR_MODU_VERTEX_POSITIONS);

    Prepare2DModelToDim(gStatbarHUD3_model, gStatbarHUD3_dim_x, gStatbarHUD3_dim_y, gStatbarHUD3_dim_w, gStatbarHUD3_dim_h);
    BrModelUpdate(gStatbarHUD3_model, BR_MODU_VERTEX_POSITIONS);

    Prepare2DModelToDim(gHUDsquare_model, gHUDsquare_dim_x, gHUDsquare_dim_y, gHUDsquare_dim_w, gHUDsquare_dim_h);
    BrModelUpdate(gHUDsquare_model, BR_MODU_VERTEX_POSITIONS);

    Prepare2DModelToDim(gStatbarHUD5_model, gStatbarHUD5_dim_x, gStatbarHUD5_dim_y, gStatbarHUD5_dim_w, gStatbarHUD5_dim_h);
    BrModelUpdate(gStatbarHUD5_model, BR_MODU_VERTEX_POSITIONS);

    Prepare2DModelToDim(gTimerLeftHUD_model, gTimerLeftHUD_dim_x, gTimerLeftHUD_dim_y, gTimerLeftHUD_dim_w, gTimerLeftHUD_dim_h);
    BrModelUpdate(gTimerLeftHUD_model, BR_MODU_VERTEX_POSITIONS);

    Prepare2DModelToDim(gTimerRightHUD_model, gTimerRightHUD_dim_x, gTimerRightHUD_dim_y, gTimerRightHUD_dim_w, gTimerRightHUD_dim_h);
    BrModelUpdate(gTimerRightHUD_model, BR_MODU_VERTEX_POSITIONS);

    Prepare2DModelToDim(gStatbarRightHUD_model, gStatbarRightHUD_dim_x, gStatbarRightHUD_dim_y, gStatbarRightHUD_dim_w, gStatbarRightHUD_dim_h);
    BrModelUpdate(gStatbarRightHUD_model, BR_MODU_VERTEX_POSITIONS);

    Prepare2DModelToDim(gArmour_model, gArmour_dim_x, gArmour_dim_y, gArmour_dim_w, gArmour_dim_h);
    BrModelUpdate(gArmour_model, BR_MODU_VERTEX_POSITIONS);

    Prepare2DModelToDim(gPower_model, gPower_dim_x, gPower_dim_y, gPower_dim_w, gPower_dim_h);
    BrModelUpdate(gPower_model, BR_MODU_VERTEX_POSITIONS);

    Prepare2DModelToDim(gOffence_model, gOffence_dim_x, gOffence_dim_y, gOffence_dim_w, gOffence_dim_h);
    BrModelUpdate(gOffence_model, BR_MODU_VERTEX_POSITIONS);
}
#endif

#if defined(REC2_MATCHING) && !defined(REC2_SW)
#pragma auto_inline(off)
#endif
// FUNCTION: CARMA2_HW 0x004815d0
// FUNCTION: CARMA2_CHEAT 0x00481960
void C2_HOOK_FASTCALL CheckTimedDemo(void) {
    FILE* f;
    tPath_name path;

    PathCat(path, gApplication_path, "DEMO.TXT");
    f = PFfopen(path, "rt");
    gDemo = f != NULL;
    if (gDemo) {
        PFfclose(f);
    }
}
#if defined(REC2_MATCHING) && !defined(REC2_SW)
#pragma auto_inline(on)
#endif

#ifdef REC2_HW
#define CONFIGURE_DEFAULT_TRACK_MATERIAL(MAT) \
    (MAT)->colour = ((br_colour*)gRender_palette->pixels)[227]; \
    MAT)->ka = 1.0f; \
    MAT)->kd = 0.0f; \
    MAT)->ks = 0.0f;
#endif
#ifdef REC2_SW
#define CONFIGURE_DEFAULT_TRACK_MATERIAL(MAT)
#endif

// void InitialiseApplication(int argc, char **argv);
#define InitialiseApplication(pArgc, pArgv) \
    do { \
        tTWTVFS twt; \
        REC2_CHEAT_RUN(br_model* arrow_model;) \
        \
        gProgram_state.sausage_eater_mode = gSausage_override; \
        InitQuickTimeStuff(); \
        memset(gTexture_maps, 0, sizeof(gTexture_maps)); \
        InitPackFiles(); \
        MAMSInitMem(); \
        if (gAustere_override || PDDoWeLeadAnAustereExistance()) { \
            gAusterity_mode = 1; \
        } else { \
            gAusterity_mode = 0; \
        } \
        srand((unsigned int)time(NULL)); \
        BrV1dbBeginWrapper_Float(); \
        CreateStainlessClasses(); \
        PDInstallErrorHandlers(); \
        InstallFindFailedHooks(); \
        InstallDRMemCalls(); \
        InstallDRFileCalls(); \
        twt = OpenPackFileAndSetTiffLoading(gApplication_path); \
        gApplicationDataTwtMounted = 1; \
        InitFogificateMaterials(); \
        PDInitTimer(); \
        InitWobbleStuff(); \
        LoadGeneralParameters(); \
        PrintMemoryDump(0, "AFTER LOADING GENERAL PARAMETERS"); \
        DefaultNetName(); \
        strcpy(gProgram_state.player_name, "MAX DAMAGE"); \
        RestoreOptions(); \
        LoadKeyMapping(); \
        if (!PDInitScreenVars(pArgc, pArgv)) { \
            FatalError(0); \
        } \
        CalcGrafDataIndex(); \
        PDSaveOriginalPalette(); \
        PDInitScreen(); \
        InitializeBRenderEnvironment(); \
        REC2_CHEAT_RUN(arrow_model = LoadModel("CPOINT.DAT");) \
        REC2_CHEAT_RUN(BrModelAdd(arrow_model);) \
        REC2_CHEAT_RUN(gArrow_actor = LoadActor("CPOINT.ACT");) \
        REC2_CHEAT_RUN(gArrow_actor->model = arrow_model;) \
        PrintMemoryDump(0, "AFTER INITIALISING BRENDER"); \
        CheckTimedDemo(); \
        InitDRFonts(); \
        gBig_font = LoadBRFont("BIGFONT.FNT"); \
        gFont_7 = LoadBRFont("FONT7.FNT"); \
        gHeadup_font = LoadBRFont("HEADUP.FNT"); \
        PrintMemoryDump(0, "AFTER LOADING FONTS"); \
        InitExplosions(); \
        PrintMemoryDump(0, "AFTER INITIALISING EXPLOSIONS"); \
        LoadMiscStrings(); \
        PrintMemoryDump(0, "AFTER LOADING MISC STRING"); \
        \
        REC2_V101A_RUN(InitialiseStorageSpace(0, &gMisc_storage_space, 500, 5, 500, 500, 10);) \
        \
        REC2_V102A_RUN(InitialiseStorageSpace(0, &gMisc_storage_space, 1000, 5, 1000, 1000, 10);) \
        \
        LoadInRegistees(); \
        InitMap(); \
        PrintMemoryDump(0, "AFTER INITIALISING GENERAL STORAGE AND LOADING IN REG"); \
        Init2DStuffForPolyFonts(); \
        REC2_HW_RUN(InitLineStuff();) \
        REC2_HW_RUN(InitSmokeStuff();) \
        REC2_HW_RUN(PrintMemoryDump(0, "AFTER INITING LINE AND SMOKE STUFF");) \
        REC2_HW_RUN(Init2DStuff();) \
        REC2_HW_RUN(InitTintedPolyStuff();) \
        REC2_SW_RUN(gHud_tinted1 = CreateTintedPoly(0, 0, 320, 200, 2, 0, 0, 0);) \
        REC2_HW_RUN(gHud_tinted1 = CreateTintedPoly(0, 0, 640, 480, 2, 0, 0, 0);) \
        REC2_HW_RUN(gHud_tinted2 = CreateTintedPoly(0, 0, 640, 480, 3, 2, 0, 0);) \
        REC2_HW_RUN(PrintMemoryDump(0, "AFTER INITING 2D STUFF");) \
        REC2_HW_RUN(InitLightingEffects();) \
        LoadInterfaceStrings(); \
        PrintMemoryDump(0, "AFTER INITING INTERFACE STRINGS"); \
        PrintMemoryDump(0, "AFTER INITING ACTION REPLAY"); \
        InitPhysics(); \
        PrintMemoryDump(0, "AFTER INITING PHYSICS"); \
        InitCrushSystems(); \
        PrintMemoryDump(0, "AFTER INITING CRUSH SYSTEMS"); \
        REC2_V102A_RUN(InitTreeSurgery();) \
        FlicPaletteAllocate(); \
        InitInterfaceLoadState(); \
        InitTransientBitmaps(); \
        PrintMemoryDump(0, "AFTER INITING OTHER INTERFACE STUFF"); \
        InitSound(); \
        PrintMemoryDump(0, "AFTER INITING SOUND"); \
        InitHeadups(); \
        PrintMemoryDump(0, "AFTER INITING HEADUPS"); \
        gDefault_track_material = BrMaterialAllocate("gDefault_track_material"); \
        gDefault_track_material->index_base = 227; \
        gDefault_track_material->index_range = 1; \
        REC2_HW_RUN(gDefault_track_material->colour = ((br_colour*)gRender_palette->pixels)[227];) \
        REC2_HW_RUN(gDefault_track_material->ka = 1.0f;) \
        REC2_HW_RUN(gDefault_track_material->kd = 0.0f;) \
        REC2_HW_RUN(gDefault_track_material->ks = 0.0f;) \
        BrMaterialAdd(gDefault_track_material); \
        InitPowerups(); \
        PrintMemoryDump(0, "AFTER INITING POWERUPS"); \
        InitShadow(); \
        PrintMemoryDump(0, "AFTER INITING SHADOW"); \
        InitFlics(); \
        AllocateStandardLamp(); \
        InitPanGameAIWorld(); \
        PrintMemoryDump(0, "AFTER INITING AI WORLD"); \
        LoadPowerups(); \
        PrintMemoryDump(0, "AFTER LOADING POWERUPS"); \
        LoadRaces(gRace_list, &gNumber_of_races, -1); \
        PrintMemoryDump(0, "AFTER LOADING RACES"); \
        InitPaletteAnimate(); \
        InitRayCasting(); \
        InitDepthEffects(); \
        PrintMemoryDump(0, "AFTER INITING DEPTH EFFECTS"); \
        InitSmashing(); \
        PrintMemoryDump(0, "AFTER INITING SMASHING"); \
        \
        REC2_V101A_RUN(InitialiseStorageSpace(0, &gOur_car_storage_space, 100, 2, 100, 100, 10);) \
        REC2_V101A_RUN(InitialiseStorageSpace(0, &gTheir_cars_storage_space, 1100, 50, 1000, 1000, 50);) \
        REC2_V101A_RUN(InitialiseStorageSpace(0, &gDroneStorage, 1000, 50, 1000, 1000, 10);) \
        REC2_V101A_RUN(InitialiseStorageSpace(0, &gPedStorage, 100, 10, 50, 300, 100);) \
        REC2_V101A_RUN(InitialiseStorageSpace(0, &gTrack_storage_space, 500, 50, 500, 500, 50);) \
        \
        REC2_V102A_RUN(InitialiseStorageSpace(0, &gOur_car_storage_space, 200, 2, 200, 200, 10);) \
        REC2_V102A_RUN(InitialiseStorageSpace(0, &gTheir_cars_storage_space, 1500, 50, 1500, 1500, 50);) \
        REC2_V102A_RUN(InitialiseStorageSpace(0, &gDroneStorage, 500, 50, 500, 228, 10);) \
        REC2_V102A_RUN(InitialiseStorageSpace(0, &gPedStorage, 200, 10, 100, 500, 200);) \
        REC2_V102A_RUN(InitialiseStorageSpace(0, &gTrack_storage_space, 1000, 50, 1000, 1000, 50);) \
        FinishLoadingGeneral(); \
        PrintMemoryDump(0, "AFTER FINISHING LOADING GENERAL"); \
        InitOilSpills(); \
        for (;;) { \
            if (!gAustere_time) { \
                break; \
            } \
            if (PDGetTotalTime() - gAustere_time >= 2000) { \
                break; \
            } \
        } \
        ClearEntireScreen(); \
        InitSkids(); \
        PrintMemoryDump(0, "AFTER INITING SPILLS AND SKIDS"); \
        InitPolyPedSystem(); \
        gProgram_state.track_spec.the_actor = NULL; \
        gCD_is_in_drive = TestForOriginalCarmaCDinDrive(); \
        LoadHeadupImages(); \
        InitGame(gDev_initial_race); \
        BrMatrix34Identity(&gCamera_to_world); \
        BrMatrix34Identity(&gRearview_camera_to_world); \
        PrintMemoryDump(0, "AFTER APPLICATION INITIALISATION (JUST INITED PED SYSTEM)"); \
        memset(gPickedup_powerups, 0, sizeof(gPickedup_powerups)); \
        memset(gUnknown_00705b80, 0, sizeof(gUnknown_00705b80)); \
        ClosePackFileAndSetTiffLoading(twt); \
        gApplicationDataTwtMounted = 0; \
    } while (0)

void C2_HOOK_FASTCALL DoDevelopmentThings(void) {

}

// FUNCTION: CARMA2_HW 0x0047dd20
// FUNCTION: CARMA2_SW 0x0047df00
// FUNCTION: CARMA2_CHEAT 0x0047e0a0
void C2_HOOK_FASTCALL InitialiseDeathRace(int pArgc, const char** pArgv) {

    PDInitialiseSystem();
    DoDevelopmentThings();
    InitialiseApplication(pArgc, pArgv);
    gInitialisation_finished = 1;
}

// FUNCTION: CARMA2_HW 0x00481620
// FUNCTION: CARMA2_SW 0x0047e7a0
// FUNCTION: CARMA2_CHEAT 0x004819b0
void C2_HOOK_FASTCALL InitGameAccordingToSkillLevel(void) {
    int i;

    gProgram_state.rank = gInitial_rank;
    gProgram_state.credits = gStarting_money[gProgram_state.skill_level];
    gProgram_state.credits_per_rank = gCredits_per_rank[gProgram_state.skill_level];
    for (i = 0; i < (int)REC2_ASIZE(gInitial_APO); i++) {
        gCurrent_APO_levels[i] = gNet_mode != eNet_mode_none ? gInitial_APO[i].initial_network[gCurrent_net_game->type] : gInitial_APO[i].initial[gProgram_state.skill_level];
        gCurrent_APO_potential_levels[i] = gNet_mode != eNet_mode_none ? gInitial_APO_potential[i].initial_network[gCurrent_net_game->type] : gInitial_APO_potential[i].initial[gProgram_state.skill_level];
    }
}

// FUNCTION: CARMA2_HW 0x004816b0
// FUNCTION: CARMA2_SW 0x0047e830
// FUNCTION: CARMA2_CHEAT 0x00481a40
void C2_HOOK_FASTCALL InitGame(int pStart_race) {
    int i;

    gProgram_state.field_0x2c = 0;
    gNo_current_game = 0;
    gWaiting_for_unpause = 1;
    gWait_for_it = 0;
    gGame_to_load = -1;
    gCurrent_race.number_of_racers = 0;
    InitFogificateMaterials();
    DisableAutoFogification();
    gGame_initialized = 1;
    gNet_mode_of_last_game = gNet_mode;
    gNo_races_yet = 1;
    NetPlayerStatusChanged(ePlayer_status_loading);
    gCurrent_race_group = gRace_list[pStart_race].group;
    gIs_boundary_race = gRace_list[pStart_race].is_boundary;
    gProgram_state.current_race_index = pStart_race;
    for (i = 0; i < gNumber_of_races; i++) {
        gRace_list[i].count_opponents = 0;
    }
    for (i = 0; i < gNumber_of_racers; i++) {
        gOpponents[i].dead = 0;
    }
    gProgram_state.number_of_cars = 1;
    gProgram_state.cars_available[0] = 0;
    gProgram_state.current_car_index = 0;
    gProgram_state.game_completed = 0;
    gProgram_state.redo_race_index = -1;

    InitGameAccordingToSkillLevel();
}

inline void C2_HOOK_FASTCALL LoadInTrack(void) {

    LoadTrack(gProgram_state.track_file_name, &gProgram_state.track_spec, &gCurrent_race);
}

// FUNCTION: CARMA2_HW 0x00481830
// FUNCTION: CARMA2_SW 0x0047e9b0
// FUNCTION: CARMA2_CHEAT 0x00481bc0
void C2_HOOK_FASTCALL InitRace(void) {
    int i;

    gMap_view = 1;
    InitFogificateMaterials();
    InitSmashTargets();
    ClearAllRuntimeVariables();
    PHILInit();
    SetUpTestObjects();
    InitTargetLock();
    ReinitSmashing();
    InitRepairAnimations();
    ResetExplosions();
    ClearWobbles();
    ClearHeadups();
    ResetOilSpills();
    HideSkids();
    ResetPedNearness();
    PossibleService();
    InitPedsForRace();
    BuildColourTable(gRender_palette);
    PossibleService();
    gDAT_0074c6d0 = 0;
    gINT_0074b780 = 0;
    gLast_camera_special_volume = NULL;
    if (!TranslationMode()) {
        LoadFont(1);
        LoadFont(2);
    }
    LoadFont(3);
    LoadFont(4);
    LoadFont(5);
    PossibleService();
    LoadFont(6);
    LoadFont(7);
    LoadFont(8);
    LoadFont(23);
    PossibleService();
    ResetRecoveryVouchers();
    gMap_time = 0;
    gProgram_state.cockpit_image_index = 0;
    PossibleService();
    gProgram_state.which_view = eView_forward;
    gProgram_state.new_view = eView_undefined;
    gProgram_state.pratcam_move_start = 0;
    gAction_replay_mode = 0;
    InitPratcam();
    gProgram_state.peds_killed = 0;
    gProgram_state.revs = 2000;
    gProgram_state.current_car.speed = 0.0f;
    gProgram_state.current_car.steering_angle = 0.0f;
    gProgram_state.current_car.lf_sus_position = 0.0f;
    gProgram_state.current_car.rf_sus_position = 0.0f;
    gProgram_state.current_car.lr_sus_position = 0.0f;
    gProgram_state.current_car.rr_sus_position = 0.0f;
    PossibleService();
    gAuto_repair = 0;
    SetIntegerMapRenders();
    AdjustRenderScreenSize();
    PrintMemoryDump(0, "DIRECTLY BEFORE LOADING IN TRACK");
    LoadInTrack();
    if (gYon_multiplier != 1.0f) {
        AdjustRenderScreenSize();
    }
    PrintMemoryDump(0, "DIRECTLY AFTER LOADING IN TRACK");
    ResetCrushSystems();
    LoadAIWorldForRace(&gCurrent_race);
#ifdef REC2_CHEAT
    gProgram_state.frame_rate_headup = NewTextHeadupSlot(0, 0, 0, -1, "");
    gProgram_state.field26_0x68 = NewTextHeadupSlot(15, 0, 0, -1, "");
#endif
    for (i = 0; i < (int)REC2_ASIZE(gRace_head_ups); i++) {
        gRace_head_ups[i] = NewTextHeadupSlot(16 + i, 0, 0, -1, "");
    }
#define APO_LEVEL(APO, I) (gNet_mode != eNet_mode_none ? (APO)[I].initial_network[gCurrent_net_game->type] : (APO)[I].initial[gProgram_state.skill_level])
    if (gNet_mode != eNet_mode_none) {
        gNet_cash_headup = NewTextHeadupSlot(13, 0, 0, -6, "");
        gNet_ped_headup = NewTextHeadupSlot(14, 0, 0, -6, "");
        for (i = 0; i < (int)REC2_ASIZE(gInitial_powerup_slots); i++) {
            gInitial_powerup_slots[i] = APO_LEVEL(gMax_APO, i);
        }
    } else {
        gCredits_won_headup = NewTextHeadupSlot(1, 0, 0, -6, "");
        gPed_kill_count_headup = NewTextHeadupSlot(2, 0, 0, -6, "");
        gCar_kill_count_headup = NewTextHeadupSlot(12, 0, 0, -6, "");
        gTimer_headup = NewTextHeadupSlot(7, 0, 0, -5, "");
        gTime_awarded_headup = NewTextHeadupSlot(11, 0, 0, -2, "");
        gLaps_headup = NewTextHeadupSlot(8, 0, 0, -6, "");
        for (i = 0; i < (int)REC2_ASIZE(gInitial_powerup_slots); i++) {
            gInitial_powerup_slots[i] = (APO_LEVEL(gMax_APO, i) - APO_LEVEL(gInitial_APO_potential, i) - 1) * gCurrent_race.index / (gNumber_of_races - 1)
                + 1 + APO_LEVEL(gInitial_APO_potential, i);
        }
    }
#undef APO_LEVEL
#ifdef REC2_HW
    InstantDepthChange(gProgram_state.default_depth_effect.type,
        gProgram_state.default_depth_effect.sky_texture,
        gProgram_state.default_depth_effect.start,
        gProgram_state.default_depth_effect.end,
        gProgram_state.default_depth_effect.colour.red,
        gProgram_state.default_depth_effect.colour.green,
        gProgram_state.default_depth_effect.colour.blue,
        1);
    gSwap_sky_texture = NULL;
    if (!GetSkyTextureOn()) {
        ToggleSkyQuietly();
    }
    gSwap_depth_effect_type = eDepth_effect_none;
    if (!GetDepthCueingOn()) {
        ToggleDepthCueingQuietly();
    }
#endif
    PrintMemoryDump(0, "AFTER LOADING IN AI STUFF");
    SaveShadeTables();
    gCountdown = 7;
    gLap = 1;
    gTimer = gCurrent_race.initial_timer[gProgram_state.skill_level] * 1000;
    if (gNet_mode != eNet_mode_none && gCurrent_net_game->type == eNet_game_type_5) {
        gTotal_laps = gCurrent_net_game->options.starting_target;
    } else {
        gTotal_laps = gCurrent_race.total_laps;
    }
    gCheckpoint = 1;
    gCheckpoint_count = gCurrent_race.check_point_count;
#ifdef REC2_CHEAT
    gFreeze_timer = 1;
#else
    gFreeze_timer = 0;
#endif
    gFree_repairs = 0;
    if (gNet_mode != eNet_mode_none) {
        gShow_opponents = gCurrent_net_game->options.show_players_on_map;
    } else {
        gShow_opponents = 1;
    }
    gOn_drugs = 0;
    gRace_finished = 0;
    gOpponent_speed_factor = 1.0f;
    gCop_speed_factor = 1.0f;
    gGravity_multiplier = gDefault_gravity;
    gPinball_factor = 0.0f;
    gInstant_handbrake = 0;
    gShow_peds_on_map = 0;
    PossibleService();
    SetCarSuspGiveAndHeight(&gProgram_state.current_car, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    ResetPowerups();
    PossibleService();
    ResetSparks();
    PossibleService();
    PossibleService();
    InitPlayers();
    if (gNet_mode != eNet_mode_none) {
        gProgram_state.credits = gCurrent_net_game->options.starting_credits;
        InitNetGameplayStuff();
    }
    gInitialised_grid = 0;
    SetCameraType(gAction_replay_camera_mode);
    Modify2DCopyPixelmaps();
#ifndef REC2_CHEAT
    SetupFFBValues();
#endif
#ifdef REC2_HW
    PossibleLock(1);
    PossibleUnlock(1);
#endif
}

// FUNCTION: CARMA2_HW 0x00481e90
// FUNCTION: CARMA2_SW 0x0047efd0
// FUNCTION: CARMA2_CHEAT 0x004821b0
int C2_HOOK_FASTCALL GetScreenSize(void) {

    return gRender_indent;
}

// FUNCTION: CARMA2_HW 0x00481ea0
// FUNCTION: CARMA2_SW 0x0047efe0
// FUNCTION: CARMA2_CHEAT 0x004821c0
void C2_HOOK_FASTCALL SetScreenSize(int pNew_size) {

    gRender_indent = pNew_size;
}
