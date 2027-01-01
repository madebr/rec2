/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2027 rec2 developers
 */

#ifndef REC2_GLOBVRBM_H
#define REC2_GLOBVRBM_H

#include "c2_hooks.h"

#include <brender/br_types.h>

extern int gCar_flying;
extern br_actor* gPrat_actor;
extern br_actor* g2d_camera;
extern br_actor* gPowerupHUD_actor;
extern br_actor* gStatbarHUD1_actor;
extern br_actor* gHeadup2_actor;
extern br_actor* gHUDsquare_actor;
extern br_actor* gMapHUD_actor;
extern br_actor* gTimerRightHUD_actor;
extern br_actor* gOffense_actor;
extern br_actor* gTimerLeftHUD_actor;
extern br_actor* gPower_actor;
extern br_actor* gHUDcurve_actor;
extern br_actor* gStatbarRightHUD_actor;
extern br_actor* gHeadup_actor;
extern br_actor* gStatbarHUD5_actor;
extern br_actor* gDim_actor;
extern br_actor* gArmour_actor;
extern br_actor* gHUD_root_actor;
extern br_actor* gStatbarHUD3_actor;
extern br_actor* gTestFont_actor;

extern br_model* gPrat_model;
extern br_model* gMapHUD_model;
extern br_model* gStatbarRightHUD_model;
extern br_model* gTestFont_model;
extern br_model* gHeadup_model;
extern br_model* gHUDsquare_model;
extern br_model* gTimerRightHUD_model;
extern br_model* gOffence_model;
extern br_model* gTimerLeftHUD_model;
extern br_model* gPower_model;
extern br_model* gStatbarHUD5_model;
extern br_model* gStatbarHUD3_model;
extern br_model* gStatbarHUD1_model;
extern br_model* gPowerupHUD_model;
extern br_model* gHeadup2_model;
extern br_model* gDim_model;
extern br_model* gHUDcurve_model;
extern br_model* gArmour_model;

extern br_material* gPowerupHUD_material;
extern br_material* gTestFont_material;
extern br_material* gArmour_material;
extern br_material* gStatbarHUD1_material;
extern br_material* gStatbarHUD5_material;
extern br_material* gHeadup_material;
extern br_material* gStatbarHUD3_material;
extern br_material* gOffence_material;
extern br_material* gPower_material;
extern br_material* gStatbarRightHUD_material;
extern br_material* gPrat_material;
extern br_material* gHUDcurve_material;
extern br_material* gMapHUD_material;
extern br_material* gHeadup2_material;
extern br_material* gTimerRightHUD_material;
extern br_material* gDim_material;
extern br_material* gHUDsquare_material;
extern br_material* gTimerLeftHUD_material;

extern int gHeadup_dim_w;
extern int gHeadup_dim_h;
extern int gHeadup_dim_x;
extern int gHeadup_dim_y;

extern int gHeadup2_dim_w;
extern int gHeadup2_dim_h;
extern int gHeadup2_dim_x;
extern int gHeadup2_dim_y;

extern int gPowerupHUD_dim_w;
extern int gPowerupHUD_dim_h;
extern int gPowerupHUD_dim_x;
extern int gPowerupHUD_dim_y;

extern int gStatbarHUD1_dim_w;
extern int gStatbarHUD1_dim_h;
extern int gStatbarHUD1_dim_x;
extern int gStatbarHUD1_dim_y;

extern int gStatbarHUD3_dim_w;
extern int gStatbarHUD3_dim_h;
extern int gStatbarHUD3_dim_x;
extern int gStatbarHUD3_dim_y;

extern int gHUDsquare_dim_w;
extern int gHUDsquare_dim_h;
extern int gHUDsquare_dim_x;
extern int gHUDsquare_dim_y;

extern int gStatbarHUD5_dim_w;
extern int gStatbarHUD5_dim_h;
extern int gStatbarHUD5_dim_x;
extern int gStatbarHUD5_dim_y;

extern int gStatbarRightHUD_dim_w;
extern int gStatbarRightHUD_dim_h;
extern int gStatbarRightHUD_dim_x;
extern int gStatbarRightHUD_dim_y;

extern int gTimerLeftHUD_dim_w;
extern int gTimerLeftHUD_dim_h;
extern int gTimerLeftHUD_dim_x;
extern int gTimerLeftHUD_dim_y;

extern int gTimerRightHUD_dim_w;
extern int gTimerRightHUD_dim_h;
extern int gTimerRightHUD_dim_x;
extern int gTimerRightHUD_dim_y;

extern int gArmour_dim_w;
extern int gArmour_dim_h;
extern int gArmour_dim_x;
extern int gArmour_dim_y;

extern int gPower_dim_w;
extern int gPower_dim_h;
extern int gPower_dim_x;
extern int gPower_dim_y;

extern int gOffence_dim_w;
extern int gOffence_dim_h;
extern int gOffence_dim_x;
extern int gOffence_dim_y;

#endif //REC2_GLOBVRBM_H
