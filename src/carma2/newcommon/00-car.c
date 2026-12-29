/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "00-car.h"

#include "01-network.h"
#include "02-init.h"
#include "04-netgame.h"
#include "09-funks.h"
#include "10-loading2.h"
#include "13-crush1.h"
#include "15-displays.h"
#include "16-graphics1.h"
#include "17-world2.h"
#include "18-graphics2.h"
#include "20-skidmark.h"
#include "22-replay.h"
#include "23-piping.h"
#include "27-powerup.h"
#include "28-world3.h"
#include "29-raycast.h"
#include "30-opponent.h"
#include "32-spark.h"
#include "34-finteray.h"
#include "36-trig.h"
#include "37-brucetrk.h"
#include "39-oil.h"
#include "41-utility.h"
#include "43-pratcam.h"
#include "49-physics.h"
#include "51-smash.h"
#include "53-controls.h"
#include "55-volume.h"
#include "57-drone.h"
#include "58-crush2.h"
#include "59-camera.h"
#include "60-phil.h"
#include "61-pedestrn-phys.h"
#include "69-sound.h"
#include "brender/brender.h"
#include "globvars.h"
#include "globvrkm.h"
#include "globvrpb.h"
#include "platform.h"

#include "c2_math.h"
#include "c2_stdio.h"
#include "rec2_macros.h"

#include <limits.h>
#include <math.h>

// GLOBAL: CARMA2_HW 0x0079ef2c
// GLOBAL: CARMA2_SW 0x007954cc
// GLOBAL: CARMA2_CHEAT 0x007a65cc
int gNum_cars_and_non_cars;

// GLOBAL: CARMA2_HW 0x0058f660
// GLOBAL: CARMA2_SW 0x0058a660
// GLOBAL: CARMA2_CHEAT 0x005946f0
tControl_car_cbfn* const ControlCar[6] = {
    ControlCar1,
    ControlCar2,
    ControlCar3,
    ControlCar4,
    ControlCar5,
    NULL,
};

// GLOBAL: CARMA2_HW 0x0058f678
// GLOBAL: CARMA2_SW 0x0058a678
// GLOBAL: CARMA2_CHEAT 0x00594708
int gControl__car = 3;

// GLOBAL: CARMA2_HW 0x0079eda0
// GLOBAL: CARMA2_SW 0x00795340
// GLOBAL: CARMA2_CHEAT 0x007a6440
tNon_car_spec* gActive_non_car_list[99];

// GLOBAL: CARMA2_HW 0x006793c0
// GLOBAL: CARMA2_SW 0x00673b30
// GLOBAL: CARMA2_CHEAT 0x00680c70
int gSkid_tag[2];

// GLOBAL: CARMA2_HW 0x006793c8
// GLOBAL: CARMA2_SW 0x00673b38
// GLOBAL: CARMA2_CHEAT 0x00680c78
tCar_spec* gLast_car_to_skid[2];

// GLOBAL: CARMA2_HW 0x0067935c
// GLOBAL: CARMA2_SW 0x00673acc
// GLOBAL: CARMA2_CHEAT 0x00680c0c
int gLast_crunch_vol;

// GLOBAL: CARMA2_HW 0x0058f680
// GLOBAL: CARMA2_SW 0x0058a680
// GLOBAL: CARMA2_CHEAT 0x00594710
const int gMetal_crunch_sound_id[5] = {
    eSoundId_Smash1,
    eSoundId_Smash2,
    eSoundId_Smash3,
    eSoundId_Smash4,
    eSoundId_SmCrash2,
};

// GLOBAL: CARMA2_HW 0x0058f6e0
// GLOBAL: CARMA2_SW 0x0058a6e0
// GLOBAL: CARMA2_CHEAT 0x00594770
const tPhysics_callbacks gCar_physics_callbacks = {
    &gWorld_callbacks,
    APTCPreCollision,
    APTCPostCollision,
    APTCChangedObjects,
    APTCActiveHalted,
    APTCPassiveActivated,
    NULL,
};

// GLOBAL: CARMA2_HW 0x0074a5f4
// GLOBAL: CARMA2_SW 0x007410b4
// GLOBAL: CARMA2_CHEAT 0x00751c94
int gOver_shoot;

// GLOBAL: CARMA2_HW 0x0079ef40
// GLOBAL: CARMA2_SW 0x007954e0
// GLOBAL: CARMA2_CHEAT 0x007a65e0
tS8 gNon_car_spec_indices[100];

// GLOBAL: CARMA2_HW 0x00676854
// GLOBAL: CARMA2_SW 0x00670fc4
// GLOBAL: CARMA2_CHEAT 0x0067e104
int gStop_opponents_moving;

// GLOBAL: CARMA2_HW 0x0067939c
// GLOBAL: CARMA2_SW 0x00673b0c
// GLOBAL: CARMA2_CHEAT 0x00680c4c
int gTesting_car_for_sensible_place;

// GLOBAL: CARMA2_HW 0x00763500
// GLOBAL: CARMA2_SW 0x00759a60
// GLOBAL: CARMA2_CHEAT 0x0076aba0
int gCunning_stunt_bonus[3];

// GLOBAL: CARMA2_HW 0x0074d1c0
// GLOBAL: CARMA2_SW 0x00743720
// GLOBAL: CARMA2_CHEAT 0x00754860
float gArmour_starting_value[100];

// GLOBAL: CARMA2_HW 0x00761f5c
// GLOBAL: CARMA2_SW 0x007584bc
// GLOBAL: CARMA2_CHEAT 0x007695fc
int gExplosion_sound_id;

// GLOBAL: CARMA2_HW 0x00761f60
// GLOBAL: CARMA2_SW 0x007584c0
// GLOBAL: CARMA2_CHEAT 0x00769600
float gPower_starting_value[100];

// GLOBAL: CARMA2_HW 0x00761d40
// GLOBAL: CARMA2_SW 0x007582a0
// GLOBAL: CARMA2_CHEAT 0x007693e0
float gOffensive_starting_value[100];

// GLOBAL: CARMA2_HW 0x0075ba20
// GLOBAL: CARMA2_SW 0x00751f80
// GLOBAL: CARMA2_CHEAT 0x007630c0
tFloat_bunch_info gCar_softness;

// GLOBAL: CARMA2_HW 0x0074d600
// GLOBAL: CARMA2_SW 0x00743b60
// GLOBAL: CARMA2_CHEAT 0x00754ca0
tFloat_bunch_info gCar_car_damage_multiplier;

// GLOBAL: CARMA2_HW 0x0068b8d0
// GLOBAL: CARMA2_SW 0x00685e30
// GLOBAL: CARMA2_CHEAT 0x00693178
br_vector3 gZero_v__car;  // FIXME: make const?

// GLOBAL: CARMA2_HW 0x006793a0
// GLOBAL: CARMA2_SW 0x00673b10
// GLOBAL: CARMA2_CHEAT 0x00680c50
int gFreeze_mechanics;

// GLOBAL: CARMA2_HW 0x006793a4
// GLOBAL: CARMA2_SW 0x00673b14
// GLOBAL: CARMA2_CHEAT 0x00680c54
tU32 gLast_cunning_stunt;

// GLOBAL: CARMA2_HW 0x006793dc
// GLOBAL: CARMA2_SW 0x00673b4c
// GLOBAL: CARMA2_CHEAT 0x00680c8c
int gNum_active_non_cars;

// GLOBAL: CARMA2_HW 0x006793d0
// GLOBAL: CARMA2_SW 0x00673b40
// GLOBAL: CARMA2_CHEAT 0x00680c80
int gEliminate_faces;

// GLOBAL: CARMA2_HW 0x00679364
// GLOBAL: CARMA2_SW 0x00673ad4
// GLOBAL: CARMA2_CHEAT 0x00680c14
int gIn_the_sea;

// GLOBAL: CARMA2_HW 0x0065d010
// GLOBAL: CARMA2_SW 0x00657948
// GLOBAL: CARMA2_CHEAT 0x006646cc
int gFace_num__car = 1;

// GLOBAL: CARMA2_HW 0x00744820
// GLOBAL: CARMA2_SW 0x0073b2e0
// GLOBAL: CARMA2_CHEAT 0x0074bec0
tFace_ref gFace_list__car[300];

// GLOBAL: CARMA2_HW 0x00679360
// GLOBAL: CARMA2_SW 0x00673ad0
// GLOBAL: CARMA2_CHEAT 0x00680c10
br_scalar gMin_world_y;

// GLOBAL: CARMA2_HW 0x006793e0
// GLOBAL: CARMA2_SW 0x00673b50
// GLOBAL: CARMA2_CHEAT 0x00680c90
int gCamera_has_collided;

// GLOBAL: CARMA2_HW 0x006793e4
// GLOBAL: CARMA2_SW 0x00673b54
// GLOBAL: CARMA2_CHEAT 0x00680c94
tPhysics_object* gUnknown_car_collision_info;

// GLOBAL: CARMA2_HW 0x006793d4
// GLOBAL: CARMA2_SW 0x00673b44
int gDouble_pling_water;

// GLOBAL: CARMA2_HW 0x0079ed88
// GLOBAL: CARMA2_SW 0x00795328
// GLOBAL: CARMA2_CHEAT 0x007a6428
int gDrivable_on_count;

// GLOBAL: CARMA2_HW 0x0079ecc0
// GLOBAL: CARMA2_SW 0x00795260
// GLOBAL: CARMA2_CHEAT 0x007a6360
tPhysics_object* gDrivable_on_list[50];

// GLOBAL: CARMA2_HW 0x00679390
// GLOBAL: CARMA2_SW 0x00673b00
// GLOBAL: CARMA2_CHEAT 0x00680c40
br_vector3 gCar_to_view_original_v;

// FUNCTION: CARMA2_HW 0x00413cc0
// FUNCTION: CARMA2_SW 0x00413cf0
// FUNCTION: CARMA2_CHEAT 0x00413f20
void C2_HOOK_FASTCALL DamageUnit(tCar_spec* pCar, tDamage_type pUnit_type, int pDamage_amount) {
    tDamage_unit* the_damage;

    if (pDamage_amount <= 0) {
        return;
    }
    the_damage = &pCar->damage_units[pUnit_type];
    the_damage->damage_level += pDamage_amount;
    if (the_damage->damage_level >= 100) {
        the_damage->damage_level = 99;
    }
}

// FUNCTION: CARMA2_HW 0x00413d00
// FUNCTION: CARMA2_SW 0x00413d30
// FUNCTION: CARMA2_CHEAT 0x00413f60
void C2_HOOK_FASTCALL DamageEngine(int pDamage_amount) {
    DamageUnit(&gProgram_state.current_car, eDamage_engine, pDamage_amount);
    SortOutSmoke(&gProgram_state.current_car);
}

// FUNCTION: CARMA2_HW 0x00413d30
// FUNCTION: CARMA2_SW 0x00413d60
// FUNCTION: CARMA2_CHEAT 0x00413f90
void C2_HOOK_FASTCALL DamageTrans(int pAmount) {
    DamageUnit(&gProgram_state.current_car, eDamage_transmission, pAmount);
    SortOutSmoke(&gProgram_state.current_car);
}

// FUNCTION: CARMA2_HW 0x00413d60
// FUNCTION: CARMA2_SW 0x00413d90
// FUNCTION: CARMA2_CHEAT 0x00413fc0
void C2_HOOK_FASTCALL DamageSteering(int pDamage_amount) {
    DamageUnit(&gProgram_state.current_car, eDamage_steering, pDamage_amount);
    SortOutSmoke(&gProgram_state.current_car);
}

// FUNCTION: CARMA2_HW 0x00413d90
// FUNCTION: CARMA2_SW 0x00413dc0
// FUNCTION: CARMA2_CHEAT 0x00413ff0
void C2_HOOK_FASTCALL DamageLFWheel(int pDamage_amount) {
    DamageUnit(&gProgram_state.current_car, eDamage_lf_wheel, pDamage_amount);
    SortOutSmoke(&gProgram_state.current_car);
}

// FUNCTION: CARMA2_HW 0x00413dc0
// FUNCTION: CARMA2_SW 0x00413df0
// FUNCTION: CARMA2_CHEAT 0x00414020
void C2_HOOK_FASTCALL DamageLFBrake(int pDamage_amount) {
    DamageUnit(&gProgram_state.current_car, eDamage_lf_brake, pDamage_amount);
    SortOutSmoke(&gProgram_state.current_car);
}

// FUNCTION: CARMA2_HW 0x00413df0
// FUNCTION: CARMA2_SW 0x00413e20
// FUNCTION: CARMA2_CHEAT 0x00414050
void C2_HOOK_FASTCALL DamageLRBrake(int pDamage_amount) {
    DamageUnit(&gProgram_state.current_car, eDamage_lr_brake, pDamage_amount);
    SortOutSmoke(&gProgram_state.current_car);
}

// FUNCTION: CARMA2_HW 0x00413e20
// FUNCTION: CARMA2_SW 0x00413e50
// FUNCTION: CARMA2_CHEAT 0x00414080
void C2_HOOK_FASTCALL DamageLRWheel(int pDamage_amount) {
    DamageUnit(&gProgram_state.current_car, eDamage_lr_wheel, pDamage_amount);
    SortOutSmoke(&gProgram_state.current_car);
}

// FUNCTION: CARMA2_HW 0x00413e50
// FUNCTION: CARMA2_SW 0x00413e80
// FUNCTION: CARMA2_CHEAT 0x004140b0
void C2_HOOK_FASTCALL DamageRFWheel(int pDamage_amount) {
    DamageUnit(&gProgram_state.current_car, eDamage_rf_wheel, pDamage_amount);
    SortOutSmoke(&gProgram_state.current_car);
}

// FUNCTION: CARMA2_HW 0x00413e80
// FUNCTION: CARMA2_SW 0x00413eb0
// FUNCTION: CARMA2_CHEAT 0x004140e0
void C2_HOOK_FASTCALL DamageRFBrake(int pDamage_amount) {
    DamageUnit(&gProgram_state.current_car, eDamage_rf_brake, pDamage_amount);
    SortOutSmoke(&gProgram_state.current_car);
}

// FUNCTION: CARMA2_HW 0x00413eb0
// FUNCTION: CARMA2_SW 0x00413ee0
// FUNCTION: CARMA2_CHEAT 0x00414110
void C2_HOOK_FASTCALL DamageRRBrake(int pDamage_amount) {
    DamageUnit(&gProgram_state.current_car, eDamage_rr_brake, pDamage_amount);
    SortOutSmoke(&gProgram_state.current_car);
}

// FUNCTION: CARMA2_HW 0x00413ee0
// FUNCTION: CARMA2_SW 0x00413f10
// FUNCTION: CARMA2_CHEAT 0x00414140
void C2_HOOK_FASTCALL DamageRRWheel(int pDamage_amount) {
    DamageUnit(&gProgram_state.current_car, eDamage_rr_wheel, pDamage_amount);
    SortOutSmoke(&gProgram_state.current_car);
}

// FUNCTION: CARMA2_HW 0x00413f10
// FUNCTION: CARMA2_SW 0x00413f40
// FUNCTION: CARMA2_CHEAT 0x00414170
intptr_t C2_HOOK_CDECL SwitchCarModel(br_actor* pActor, void* pData) {

    if (pActor->user != NULL) {
        int* index = pData;
        tUser_crush_data* crush_data = pActor->user;
        br_model* model = crush_data->models[*index];

        if (model != NULL) {
            pActor->model = model;
            pActor->type = BR_ACTOR_MODEL;
            return 0;
        }
    }
    pActor->model = NULL;
    pActor->type = BR_ACTOR_NONE;
    return 0;
}

// FUNCTION: CARMA2_HW 0x00413f40
// FUNCTION: CARMA2_SW 0x00413f70
// FUNCTION: CARMA2_CHEAT 0x004141a0
void C2_HOOK_FASTCALL SwitchCarModels(tCar_spec* pCar, int pIndex) {
    DRActorEnumRecurse(pCar->car_model_actor, SwitchCarModel, &pIndex);
    pCar->field_0xe18 = pIndex;
}

// FUNCTION: CARMA2_HW 0x00413f70
// FUNCTION: CARMA2_SW 0x00413fa0
// FUNCTION: CARMA2_CHEAT 0x004141d0
void C2_HOOK_FASTCALL InitialiseCar2(tCar_spec* pCar, int pClear_disabled_flag) {
    int index;
    int j;
    br_matrix34 safe_position;
    tNet_game_player_info* net_player;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, field_0x261, 0x261);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, message_time, 0x268);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tPhysics_object, field_0x49c, 0x49c);

    PossibleService();
    if (pCar->disabled && pClear_disabled_flag) {
        if (gNet_mode == eNet_mode_none) {
            EnableCar(pCar);
        } else {
            net_player = NetPlayerFromCar(pCar);
            if (net_player->player_status == ePlayer_status_ready || net_player->player_status == ePlayer_status_racing) {
                EnableCar(pCar);
            }
        }
    }
    InitCarSkidStuff(pCar);
    pCar->car_model_actor->render_style = BR_RSTYLE_DEFAULT;
    SwitchCarModels(pCar, 0);
    pCar->collision_info->last_special_volume = NULL;
    pCar->collision_info->auto_special_volume = NULL;
    pCar->field_0xc8 = NULL;
    if (pCar != NULL && pCar->driver == eDriver_local_human) {
        ResetRecoveryVouchers();
    }
    BrVector3SetFloat(&pCar->collision_info->v, 0.0f, 0.0f, 0.0f);
    BrVector3SetFloat(&pCar->collision_info->omega, 0.0f, 0.0f, 0.0f);
    pCar->curvature = 0.0f;
    pCar->field_0x1260 = 0.0f;
    BrMatrix34Copy(&safe_position, &pCar->car_master_actor->t.t.mat);
    if (safe_position.m[3][0] > 500.0f) {
        BrVector3Sub((br_vector3*)safe_position.m[3], (br_vector3*)safe_position.m[3], &gInitial_position);
    }
    BrMatrix34Copy(&pCar->old_frame_mat, &safe_position);
    BrMatrix34Copy(&pCar->collision_info->transform_matrix, &safe_position);
    BrMatrix34ApplyP(&pCar->pos, &pCar->collision_info->cmpos, &pCar->collision_info->transform_matrix);
    for (j = 0; j < REC2_ASIZE(pCar->oldd); j++) {
        pCar->oldd[j] = pCar->ride_height;
    }
    pCar->gear = 0;
    pCar->revs = 0.0f;
    pCar->traction_control = 1;
    BrVector3Negate(&pCar->direction, (br_vector3*)pCar->car_master_actor->t.t.mat.m[2]);
    for (j = 0; j < REC2_ASIZE(pCar->last_safe_positions); j++) {
        BrMatrix34Copy(&pCar->last_safe_positions[j], &safe_position);
    }
    pCar->collision_info->field_0x261 = 0;
    pCar->collision_info->message_time = 0;
    pCar->dt = -1.0f;
    pCar->collision_info->field_0x49c = 1;
    pCar->time_to_recover = 0;
    pCar->repair_time  = 0;
    pCar->collision_info->water_d  = 10000.0f;

    switch (pCar->driver) {
    case eDriver_oppo:
        index = 0;
        for (j = 0; j < gCurrent_race.number_of_racers; j++) {
            if (gCurrent_race.opponent_list[j].car_spec != NULL
                    && gCurrent_race.opponent_list[j].car_spec->driver == eDriver_oppo) {
                if (pCar == gCurrent_race.opponent_list[j].car_spec) {
                    pCar->car_ID = (eVehicle_opponent << 8) + index;
                }
                index++;
            }
        }
        break;
    case eDriver_net_human:
        index = 0;
        for (j = 0; j < gCurrent_race.number_of_racers; j++) {
            if (gCurrent_race.opponent_list[j].car_spec != NULL
                    && gCurrent_race.opponent_list[j].car_spec->driver == eDriver_net_human) {
                if (pCar == gCurrent_race.opponent_list[j].car_spec) {
                    pCar->car_ID = (eVehicle_net_player << 8) + index;
                }
                index++;
            }
        }
        break;
    case eDriver_local_human:
        pCar->car_ID = 0;
        break;
#ifndef REC2_MATCHING
    default:
        break;
#endif
    }
    PossibleService();
    pCar->collision_info->box_face_ref = gFace_num__car - 2;
    pCar->collision_info->box_face_end = 0;
    pCar->collision_info->box_face_start = 0;
    pCar->collision_info->disable_move_rotate = 0;
    pCar->end_steering_damage_effect = 0;
    pCar->end_trans_damage_effect = 0;
    pCar->wheel_dam_offset[0] = 0.0f;
    pCar->wheel_dam_offset[1] = 0.0f;
    pCar->wheel_dam_offset[2] = 0.0f;
    pCar->wheel_dam_offset[3] = 0.0f;
    pCar->shadow_intersection_flags = 0;
    pCar->underwater_ability = 0;

    if (gNet_mode == eNet_mode_none) {
        net_player = NULL;
    } else {
        net_player = NetPlayerFromCar(pCar);
    }
    if (net_player != NULL && net_player->field_0x80) {
        pCar->invulnerable_no_crushage = 1;
        pCar->invulnerable_no_damage = 1;
        pCar->invulnerable_no_wastage = 1;
    } else {
        pCar->invulnerable_no_crushage = 0;
        pCar->invulnerable_no_damage = 0;
        pCar->invulnerable_no_wastage = 0;
    }
    pCar->wall_climber_mode = 0;
    pCar->grip_multiplier = 1.0f;
    pCar->damage_multiplier = 1.0f;
    pCar->field_0x4c8 = 1.0f;
    pCar->field_0x4d4 = 1.0f;
    pCar->bounce_rate = 0.0f;
    pCar->bounce_amount = 0.0f;
    pCar->knackered = 0;
    pCar->collision_info->last_special_volume = NULL;
    pCar->collision_info->auto_special_volume = NULL;
    RemoveFromCloakingList(pCar);
    TurnOffCloaking(NULL, pCar);
    if (pCar == NULL || pCar->driver != eDriver_local_human) {
        pCar->joystick.left = -1;
        pCar->joystick.right = -1;
    }
    TotallyRepairACar(pCar);
    SetCarSuspGiveAndHeight(pCar, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f);
    for (j = 0; j < REC2_ASIZE(pCar->powerups); j++) {
        pCar->powerups[j] = 0;
    }
    if (gNet_mode != eNet_mode_none && (net_player == NULL || !net_player->field_0x80)) {
        for (j = 0; j < (int)REC2_ASIZE(pCar->power_up_levels); j++) {
            pCar->power_up_levels[j] = gNet_mode != eNet_mode_none ? gInitial_APO[j].initial_network[gCurrent_net_game->type] : gInitial_APO[j].initial[gProgram_state.skill_level];
            pCar->power_up_slots[j] = gNet_mode != eNet_mode_none ? gInitial_APO_potential[j].initial_network[gCurrent_net_game->type] : gInitial_APO_potential[j].initial[gProgram_state.skill_level];
        }
    }
}

// FUNCTION: CARMA2_HW 0x00414400
// FUNCTION: CARMA2_SW 0x00414430
// FUNCTION: CARMA2_CHEAT 0x00414660
void C2_HOOK_FASTCALL InitialiseCar(tCar_spec* pCar) {
    InitialiseCar2(pCar, 1);
}

// FUNCTION: CARMA2_HW 0x00414410
// FUNCTION: CARMA2_SW 0x00414440
// FUNCTION: CARMA2_CHEAT 0x00414670
void C2_HOOK_FASTCALL InitialiseCarsEtc(tRace_info* pThe_race) {
    int i;
    int cat;
    int car_count;
    tCar_spec* car;
    br_bounds bnds;

    gProgram_state.initial_position = pThe_race->initial_position;
    gProgram_state.initial_yaw = pThe_race->initial_yaw;
    BrActorToBounds(&bnds, gProgram_state.track_spec.the_actor);
    gMin_world_y = bnds.min.v[1];
    gNum_active_non_cars = 0;
    for (cat = eVehicle_self; cat <= eVehicle_not_really; cat++) {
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
            if (cat != eVehicle_not_really) {
                InitialiseCar2(car, 1);
            }
        }
    }
    gCamera_yaw = 0;
    if (gAction_replay_camera_mode == kActionReplayCameraMode_Manual) {
        gCamera_type = 0;
        gAction_replay_camera_mode = kActionReplayCameraMode_Standard;
    }
    InitialiseExternalCamera();
    if (gUnknown_car_collision_info != NULL && gProgram_state.current_car.collision_info != gUnknown_car_collision_info->parent) {
        PhysicsAddObjectList(gProgram_state.current_car.collision_info, gUnknown_car_collision_info);
    }
}

// FUNCTION: CARMA2_HW 0x00414510
// FUNCTION: CARMA2_SW 0x00414540
// FUNCTION: CARMA2_CHEAT 0x00414770
void C2_HOOK_FASTCALL SetInitialPosition(tRace_info* pThe_race, int pCar_index, tU32 pGrid_index) {
    int place_on_grid;
    int i;
    int start_i;
    int j;
    br_actor* car_actor;
    br_angle initial_yaw;
    br_scalar nearest_y_above;
    br_scalar nearest_y_below;
    int below_face_index;
    int above_face_index;
    br_model* below_model;
    br_model* above_model;
    tCar_spec* car;
    br_vector3 grid_offset;
    br_vector3 dist;
    br_vector3 real_pos;
    br_matrix34 initial_yaw_matrix;
    tCompressed_matrix3 compressed;
    int inactive;

    car = pThe_race->opponent_list[pCar_index].car_spec;
    car_actor = car->car_master_actor;
    BrMatrix34Identity(&car_actor->t.t.mat);
    place_on_grid = 1;
    if (gNet_mode != eNet_mode_none && !gCurrent_net_game->options.grid_start && pThe_race->count_network_start_points != 0) {
        start_i = i = IRandomBetween(0, pThe_race->count_network_start_points - 1);
        do {
            PossibleService();
            for (j = 0; j < gNumber_of_net_players; j++) {
                if (j != pCar_index) {
                    BrVector3Copy(&real_pos, &pThe_race->opponent_list[j].car_spec->car_master_actor->t.t.translate.t);
                    if (real_pos.v[0] > 500.0f) {
                        BrVector3Sub(&real_pos, &real_pos, &gInitial_position);
                    }
                    BrVector3Sub(&dist, &real_pos, &pThe_race->net_starts[i].pos);
                    if (BrVector3LengthSquared(&dist) < 16.0f) {
                        break;
                    }
                }
            }
            if (j == gNumber_of_net_players) {
                BrVector3Copy(&car_actor->t.t.translate.t, &pThe_race->net_starts[i].pos);
                initial_yaw = BrDegreeToAngle(pThe_race->net_starts[i].yaw);
                place_on_grid = 0;
                break;
            }
            i++;
            if (i == pThe_race->count_network_start_points) {
                i = 0;
            }
        } while (i != start_i);
    }
    if (gNet_mode == eNet_mode_none && (int)pGrid_index < 0) {
        BrVector3Copy(&car_actor->t.t.translate.t, &pThe_race->net_starts[-((int)pGrid_index + 1)].pos);
        initial_yaw = BrDegreeToAngle(pThe_race->net_starts[-((int)pGrid_index + 1)].yaw);
        place_on_grid = 0;
    }
    if (place_on_grid) {
        initial_yaw = BrDegreeToAngle(pThe_race->initial_yaw);
        BrMatrix34RotateY(&initial_yaw_matrix, initial_yaw);
        grid_offset.v[0] = -(br_scalar)((int)pGrid_index % 2);
        grid_offset.v[1] = 0.0f;
        grid_offset.v[2] = (br_scalar)((int)pGrid_index % 2) * 0.4f - (br_scalar)((int)pGrid_index / 2) * -2.0f;
        BrMatrix34ApplyV(&car_actor->t.t.translate.t, &grid_offset, &initial_yaw_matrix);
        BrVector3Accumulate(&car_actor->t.t.translate.t, &pThe_race->initial_position);
    }
    if (gTrack_actor != NULL) {
        FindBestY(&car_actor->t.t.translate.t, gTrack_actor, 10.0f, &nearest_y_above, &nearest_y_below, &above_model, &below_model, &above_face_index, &below_face_index);
        if (nearest_y_above != 30000.0f) {
            car_actor->t.t.translate.t.v[1] = nearest_y_above;
        } else if (nearest_y_below != -30000.0f) {
            car_actor->t.t.translate.t.v[1] = nearest_y_below;
        } else {
            car_actor->t.t.translate.t.v[1] = 0.0f;
        }
    }
    BrMatrix34PreRotateY(&car_actor->t.t.mat, initial_yaw);
    if (gNet_mode != eNet_mode_none) {
        CompressMatrix34(&compressed, &inactive, &car_actor->t.t.mat);
        ExpandMatrix34(&car_actor->t.t.mat, &compressed, inactive);
        BrMatrix34Copy(&gNet_players[pThe_race->opponent_list[pCar_index].net_player_index].initial_position, &car->car_master_actor->t.t.mat);
    }
    if (gNet_mode != eNet_mode_none && car->disabled && car_actor->t.t.translate.t.v[0] < 500.0f) {
        DisableCar(car);
    }
}

// FUNCTION: CARMA2_HW 0x004148d0
// FUNCTION: CARMA2_SW 0x00414900
// FUNCTION: CARMA2_CHEAT 0x00414b30
void C2_HOOK_FASTCALL SetInitialPositions(tRace_info* pThe_race) {
    int i;

    for (i = 0; i < pThe_race->number_of_racers; i++) {
        int grid_index = pThe_race->opponent_list[i].ranking;

        if (grid_index >= 0) {
            grid_index = i;
        }
        SetInitialPosition(pThe_race, i, grid_index);
    }
}

// InitialiseNonCar

// FUNCTION: CARMA2_HW 0x00414910
// FUNCTION: CARMA2_SW 0x00414940
void C2_HOOK_FASTCALL NewFaceListCallBack(tPhysics_object* pObject, tFace_ref* pFace) {
    br_bounds3 current_bounds;
    br_scalar old_d;
    float prop7;

    old_d = pObject->water_d;
    if (pObject->owner == NULL) {
        return;
    }
    prop7 = PHILGetObjectProperty(pObject, 7);
    if (pObject->flags_0x238 != 1 && prop7 == 0.0f) {
        return;
    }
    if (pObject != NULL
            && pObject->owner != NULL
            && pObject->flags_0x238 == 1
            && ((tCar_spec*)pObject->owner)->driver == eDriver_local_human
            && pObject->water_d != 10000.0f
            && gDouble_pling_water
            && BrVector3Dot(&pObject->water_normal, &pObject->field_0xf4.max) - pObject->water_d <= 0.0f) {
        gIn_the_sea = 1;
        FreezeCamera();
    }
    if (pFace != NULL && (float)fabs(pFace->normal.v[1]) > 0.9f) {
        BrVector3Copy(&pObject->water_normal, &pFace->normal);
        if (pObject->water_normal.v[1] < 0.0f) {
            BrVector3Negate(&pObject->water_normal, &pObject->water_normal);
        }
        pObject->water_d = BrVector3Dot(&pFace->v[0], &pObject->water_normal);
        if (pObject != NULL
            && pObject->owner != NULL
            && pObject->flags_0x238 == 1
            && ((tCar_spec*)pObject->owner)->driver == eDriver_local_human) {
            if (pFace->material->identifier[1] == '!') {
                if (BrVector3Dot(&pObject->field_0xf4.min, &pObject->water_normal) - pObject->water_d < 0.0f) {
                    GetNewBoundingBox(&current_bounds, &pObject->bb1, &pObject->actor->t.t.mat);
                    if (BrVector3Dot(&current_bounds.min, &pObject->water_normal) - pObject->water_d < 0.0f) {
                        gIn_the_sea = 1;
                        FreezeCamera();
                    }
                }
                gDouble_pling_water = 1;
            } else {
                gDouble_pling_water = 0;
            }
        }
    } else {
        pObject->water_d = 10000.f;
        if (pObject != NULL
                && pObject->owner != NULL
                && pObject->flags_0x238 == 1
                && ((tCar_spec*)pObject->owner)->driver == eDriver_local_human) {
            gIn_the_sea = gIn_the_sea == 1 ? 2 : 0;
        }
    }
    if (fabs(old_d - pObject->water_d) > 1e-05) {
        if (PHILGetObjectProperty(pObject, 6) != 0.f) {
            ARStartPipingSession(ePipe_chunk_extended_splash);
            AddExtendedSplashToPipingSession(pObject, pObject);
            AREndPipingSession();
        }
        if (pObject != NULL && pObject->owner != NULL && pObject->flags_0x238 == 1) {
            tCar_spec* owner = (tCar_spec*)pObject->owner;
            if (owner != NULL && owner->driver > 5) {
                ARStartPipingSession(ePipe_chunk_splash);
                AddSplashToPipingSession(pObject);
                AREndPipingSession();
                return;
            }
            ARStartPipingSession(ePipe_chunk_extended_splash);
            AddExtendedSplashToPipingSession(pObject, pObject->actor);
            AREndPipingSession();
            return;
        }
        if (pObject != NULL && pObject->owner != NULL && pObject->flags_0x238 >= 2 && pObject->flags_0x238 <= 4) {
            ARStartPipingSession(ePipe_chunk_extended_splash);
            AddExtendedSplashToPipingSession(pObject, pObject->owner);
            AREndPipingSession();
        }
    }
}

// FUNCTION: CARMA2_HW 0x00414ca0
// FUNCTION: CARMA2_SW 0x00414cd0
// FUNCTION: CARMA2_CHEAT 0x00414f00
int C2_HOOK_FASTCALL IsCarInTheSea(void) {

    return gIn_the_sea;
}

inline void C2_HOOK_FASTCALL RememberSafePosition(tCar_spec* car, tU32 pTime_difference) {
    // GLOBAL: CARMA2_HW 0x006793ec
    // GLOBAL: CARMA2_SW 0x00673b5c
    // GLOBAL: CARMA2_CHEAT 0x00680c9c
    static tU32 time_count;
    int i;
    br_vector3 r;

    time_count += pTime_difference;
    if (time_count < 5000) {
        return;
    }
    time_count = 4000;
    if (car->disabled) {
        return;
    }
    if (car->car_crush_spec != NULL && car->car_crush_spec->field_0x4b8) {
        return;
    }
    for (i = 0; i < 4; i++) {
        if (car->oldd[i] >= car->susp_height[i >> 1]) {
            return;
        }
    }
    if ((car->collision_info->last_special_volume == NULL || car->collision_info->last_special_volume->gravity_multiplier == 1.0)
        && gCurrent_race.material_modifiers[car->material_index[0]].tyre_road_friction >= 0.1
        && gCurrent_race.material_modifiers[car->material_index[1]].tyre_road_friction >= 0.1
        && gCurrent_race.material_modifiers[car->material_index[2]].tyre_road_friction >= 0.1
        && gCurrent_race.material_modifiers[car->material_index[3]].tyre_road_friction >= 0.1
        && !car->field_0x195c
        && car->car_master_actor->t.t.mat.m[1][1] >= 0.8f) {

        for (i = 0; i < 4; i++) {
            BrVector3Sub(&r, &car->car_master_actor->t.t.translate.t, (br_vector3*)car->last_safe_positions[i].m[3]);

            if (BrVector3LengthSquared(&r) < 8.4015961f) {
                return;
            }
        }
        for (i = 18; i > 0; i--) {
            BrMatrix34Copy(&car->last_safe_positions[i], &car->last_safe_positions[i - 1]);
        }
        BrMatrix34Copy(&car->last_safe_positions[0], &car->car_master_actor->t.t.mat);
        time_count = 0;
    }
}

// ControlNetCars

// FUNCTION: CARMA2_HW 0x00414cb0
// FUNCTION: CARMA2_SW 0x00414ce0
// FUNCTION: CARMA2_CHEAT 0x00414f10
void C2_HOOK_FASTCALL ControlOurCar(tU32 pTime_difference) {
    // GLOBAL: CARMA2_HW 0x0058f6d8
    // GLOBAL: CARMA2_SW 0x0058a6d8
    // GLOBAL: CARMA2_CHEAT 0x00594768
    static int last_key_down = 1;
    tCar_spec* car;
    tU32 time;
    br_vector3 minus_k;
    br_vector3 tmp;
    br_vector3 delta_omega;
    br_vector3 up;

    car = &gProgram_state.current_car;

    if (car->keys.change_down) {
        if (!last_key_down) {
            last_key_down = 1;

            if (car->number_of_wheels_on_ground <= 2
                    && BrVector3LengthSquared(&car->collision_info->v) < REC2_SQR(0.2)
                    && car->oldd[0] == car->susp_height[0]
                    && car->oldd[1] == car->susp_height[0]
                    && (car->frame_collision_flag || car->collision_info->disable_move_rotate)) {

                BrVector3Set(&up, 0.f, 1.f, 0.f);
                BrVector3Cross(&tmp, (br_vector3*)car->collision_info->transform_matrix.m[1], &up);
                BrVector3Normalise(&tmp, &tmp);
                BrMatrix34TApplyV(&delta_omega, &tmp, &car->collision_info->transform_matrix);
                BrVector3Accumulate(&car->collision_info->omega, &delta_omega);
                car->collision_info->disable_move_rotate = 0;
            }
        }
    } else {
        last_key_down = 0;
    }
    if (gNet_mode != eNet_mode_none) {
        int i;

        for (i = 0; i < gNumber_of_net_players; i++) {

            if (i != gThis_net_player_index) {
                ControlCar[gControl__car](gNet_players[i].car, 0.001f * pTime_difference);
            }
        }
    }
    if (gCar_flying) {
        FlyCar(gCar_to_view, 0.001f * pTime_difference);
        return;
    }

    time = GetTotalTime();
    if (car->damage_units[eDamage_steering].damage_level > 40) {
        if (car->end_steering_damage_effect != 0) {
            if (car->end_steering_damage_effect > time || car->damage_units[eDamage_steering].damage_level == 99) {
                car->keys.left = car->false_key_left;
                car->keys.right = car->false_key_right;
            } else {
                car->end_steering_damage_effect = 0;
            }
        } else {
            if (PercentageChance((int)(pTime_difference * (car->damage_units[eDamage_steering].damage_level - 40) * 0.0045)) && fabs(car->collision_info->velocity_car_space.v[2]) > 1. / (10000. * WORLD_SCALE_D)) {
                if (car->keys.left || car->keys.right) {
                    car->false_key_left = !car->keys.left;
                    car->false_key_right = !car->keys.right;
                } else {
                    if (PercentageChance(50)) {
                        car->false_key_left = 1;
                    } else {
                        car->false_key_right = 1;
                    }
                }
                car->end_steering_damage_effect = (tU32)(time + FRandomBetween(0.0f, (float)(25 * (car->damage_units[eDamage_steering].damage_level - 40))));
            }
        }
    }
    if (car->damage_units[eDamage_transmission].damage_level > 40) {
        if (car->end_trans_damage_effect != 0) {
            if (car->end_trans_damage_effect > time || car->damage_units[eDamage_transmission].damage_level == 99) {
                car->gear = 0;
                car->just_changed_gear = 1;
            } else {
                car->end_trans_damage_effect = 0;
            }
        } else {
            if (PercentageChance((int)(pTime_difference * (car->damage_units[eDamage_transmission].damage_level - 40) * 0.006))) {
                car->end_trans_damage_effect = (tU32)(time + FRandomBetween(0.0f, (float)(50 * (car->damage_units[eDamage_transmission].damage_level - 40))));
            }
        }
    }
    ControlCar[gControl__car](car, 0.001f * pTime_difference);
    RememberSafePosition(car, pTime_difference);
    if (gCamera_reset) {
        BrVector3SetFloat(&minus_k, 0.0f, 0.0f, -1.0f);
        gCamera_sign = 0;
        BrMatrix34ApplyV(&car->direction, &minus_k, &car->car_master_actor->t.t.mat);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00415300
// FUNCTION: CARMA2_SW 0x00415330
// FUNCTION: CARMA2_CHEAT 0x00415560
void C2_HOOK_FASTCALL CalcEngineForce(tCar_spec* pCar, br_scalar pDt) {
    br_scalar speed;
    br_scalar factor;
    tS32 joy;

    #if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'br_scalar ', possible loss of data
#endif

    speed = -pCar->collision_info->velocity_car_space.v[2] * WORLD_SCALE_D;
    pCar->acc_force = 0.0f;
    if (pCar->revs == 0.0f) {
        pCar->gear = 0;
    }
    if ((!pCar->keys.backwards && pCar->gear < 0) ||
            (pCar->gear == 0 && speed < -0.5 && !pCar->keys.backwards)) {
        pCar->keys.backwards = !pCar->keys.backwards;
        pCar->keys.acc ^= pCar->keys.dec;
        pCar->keys.dec ^= pCar->keys.acc;
        pCar->keys.acc ^= pCar->keys.dec;
        joy = pCar->joystick.acc;
        pCar->joystick.acc = pCar->joystick.dec;
        pCar->joystick.dec = joy;
    }
    if ((pCar->keys.backwards && pCar->gear > 0) ||
        (pCar->gear == 0 && speed > 0.5 && pCar->keys.backwards)) {
        pCar->keys.backwards = !pCar->keys.backwards;
        pCar->keys.acc ^= pCar->keys.dec;
        pCar->keys.dec ^= pCar->keys.acc;
        pCar->keys.acc ^= pCar->keys.dec;
        joy = pCar->joystick.acc;
        pCar->joystick.acc = pCar->joystick.dec;
        pCar->joystick.dec = joy;
    }
    if (pCar->gear == 0 && !pCar->keys.acc && pCar->joystick.acc <= 0 &&
        (pCar->keys.dec || pCar->joystick.dec > 0) && !pCar->keys.backwards &&
        (float)fabs(speed) < 1.0f) {
        pCar->keys.backwards = 1;
        pCar->keys.acc = pCar->keys.dec;
        pCar->keys.dec = 0;
        joy = pCar->joystick.acc;
        pCar->joystick.acc = pCar->joystick.dec;
        pCar->joystick.dec = joy;
    }

    pCar->torque = (pCar->revs * pCar->revs * -1e-08f) - 0.2;
    if (pCar->keys.acc || pCar->joystick.acc >= 0) {
        if (fabs(pCar->curvature) > pCar->maxcurve * 0.5f && pCar->gear < 2 &&
            pCar->gear != 0 && pCar->traction_control && pCar->joystick.acc < 0) {
            factor = 0.7f;
        } else if (pCar->joystick.acc >= 0) {
            factor = (br_scalar)(pCar->joystick.acc * (1.0 / 54613.0));
        } else {
            factor = 1.2f;
        }
        factor = factor * pCar->field_0x4d4;
        factor = factor * gPower_starting_value[pCar->power_up_levels[1]];
        if (pCar->damage_units[0].damage_level > 10) {
            factor = factor * (1.0f - (pCar->damage_units[0].damage_level - 10) * 0.01f);
        }
        pCar->torque = pCar->torque + factor;
    } else {
        pCar->traction_control = 1;
    }

    if (pCar->keys.dec || (pCar->keys.acc && pCar->gear == 0) ||
        pCar->joystick.dec > 0 || (pCar->joystick.acc > 0 && pCar->gear == 0)) {
        if (pCar->joystick.dec > 0) {
            br_scalar bi = pCar->brake_increase;
            br_scalar q = (br_scalar)(pCar->joystick.dec / 65536);
            pCar->brake_force = pCar->initial_brake + bi * q;
        }
        if (pCar->brake_force == 0.0f) {
            pCar->brake_force = pCar->initial_brake;
        } else {
            br_scalar bi = pCar->brake_increase;
            pCar->brake_force = pCar->brake_force + bi * pDt;
            if (pCar->brake_force > pCar->initial_brake + pCar->brake_increase) {
                pCar->brake_force = pCar->initial_brake + pCar->brake_increase;
            }
        }
    } else {
        pCar->brake_force = 0.0f;
    }

    if (pCar->gear == 0) {
        return;
    }
    pCar->acc_force = pCar->force_torque_ratio * pCar->torque / (float)pCar->gear;
    if (pCar->brake_force != 0.0f) {
        pCar->revs = pCar->target_revs;
    } else if (pCar->revs - 1.0f > pCar->target_revs || pCar->revs + 1.f < pCar->target_revs) {
        br_scalar lt;
        br_scalar ts;
        br_scalar numerator;
        br_scalar denominator;

        lt = 1.0 / (pCar->speed_revs_ratio * pCar->collision_info->M);
        ts = 1.0 / (pCar->force_torque_ratio * 0.0002);
        numerator = (pCar->torque * pDt * 5000.0) + (pCar->revs - pCar->target_revs);
        denominator = ((lt / (float)pCar->gear) + (ts * (float)pCar->gear)) * pDt;
        pCar->acc_force += numerator / denominator;
    }
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

inline void C2_HOOK_FASTCALL PrepareCars(tU32 pFrame_start_time) {
    int i;
    tCar_spec* car;
    int flag;
    // GLOBAL: CARMA2_HW 0x006793f4
    // GLOBAL: CARMA2_SW 0x00673b64
    // GLOBAL: CARMA2_CHEAT 0x00680ca4
    static tU32 last_frame_start;

    (void)last_frame_start;

    last_frame_start = pFrame_start_time;
    for (i = 0; i < gNum_cars_and_non_cars; i++) {
        car = gActive_car_list[i];
        if (gOver_shoot && car->collision_info->collision_flag) {
            flag = 1;
        } else {
            flag = 0;
        }
        car->frame_collision_flag = flag;
        if (car != NULL && car->driver > eDriver_5) {
            RecordLastDamage(car);
            if (car->driver == eDriver_oppo && gStop_opponents_moving) {
                car->acc_force = 0.0f;
                car->brake_force = 0.0f;
                car->keys.acc = 0;
                car->keys.dec = 0;
                car->joystick.acc = -1;
                car->joystick.dec = -1;
            }
            if (!car->wheel_slip) {
                StopSkid(car);
            }
            if (car->driver == eDriver_net_human && car->collision_info->message_time < pFrame_start_time - 1000) {
                car->keys.acc = 0;
                car->keys.dec = 0;
                car->joystick.acc = -1;
                car->joystick.dec = -1;
                car->keys.horn = 0;
            }
            SetSmokeLastDamageLevel(car);
        }
    }
}

// FUNCTION: CARMA2_HW 0x004157e0
// FUNCTION: CARMA2_SW 0x00415810
// FUNCTION: CARMA2_CHEAT 0x00415a40
void C2_HOOK_FASTCALL CalcGraphicalWheelStuff(tCar_spec* pCar) {

    pCar->steering_angle = (br_scalar)BrRadianToDegree(atan((pCar->wpos[0].v[2] - pCar->wpos[2].v[2]) * (pCar->field_0x1260 + pCar->curvature)));
    pCar->lr_sus_position = (br_scalar)((pCar->wpos[0].v[1] - pCar->oldd[0]) / WORLD_SCALE_D);
    pCar->rr_sus_position = (br_scalar)((pCar->wpos[1].v[1] - pCar->oldd[1]) / WORLD_SCALE_D);
    pCar->lf_sus_position = (br_scalar)((pCar->wpos[2].v[1] - pCar->oldd[2]) / WORLD_SCALE_D);
    pCar->rf_sus_position = (br_scalar)((pCar->wpos[3].v[1] - pCar->oldd[3]) / WORLD_SCALE_D);
    PipeSingleGraphicalWheelStuff(pCar);
}

// FUNCTION: CARMA2_HW 0x00416500
// FUNCTION: CARMA2_SW 0x00416530
// FUNCTION: CARMA2_CHEAT 0x00416760
void C2_HOOK_FASTCALL FinishCars(tU32 pLast_frame_time, tU32 pTime) {
    tCar_spec* car;
    br_vector3 minus_k;
    br_vector3 tv;
    int i;
    int wheel;
    float old_speed;
    float ts;

    if (gCar_flying) {
        BrMatrix34Copy(&gCar_to_view->collision_info->actor->t.t.mat, &gCar_to_view->collision_info->transform_matrix);
    }
    for (i = 0; i < gNum_cars_and_non_cars; i++) {
        car = gActive_car_list[i];
        BrMatrix34ApplyP(&car->pos, &car->collision_info->cmpos, &car->car_master_actor->t.t.mat);
        old_speed = car->speed;
        car->speed = BR_LENGTH2(car->collision_info->v.v[0], car->collision_info->v.v[2]) * 0.001f;
        BrVector3Negate(&minus_k, (br_vector3*)car->car_master_actor->t.t.mat.m[2]);
        if (old_speed < 0.0001f && car->speed > 0.0001f) {
            car->speed = 0.0001f;
        }
        if (car->speed > 0.0001f) {
            BrVector3Normalise(&car->direction, &car->collision_info->v);
        } else {
            if (BrVector3Dot(&car->direction, &minus_k) >= 0.0f) {
                BrVector3SetFloat(&minus_k, 0.0f, 0.0f, -1.0f);
            } else {
                BrVector3SetFloat(&minus_k, 0.0f, 0.0f, 1.0f);
            }
            BrMatrix34ApplyV(&car->direction, &minus_k, &car->car_master_actor->t.t.mat);
        }
        if (car != NULL && car->driver > eDriver_5) {
            car->speedo_speed = BrVector3Dot(&minus_k, &car->collision_info->v) * 0.001f;
            CalcGraphicalWheelStuff(car);
            for (wheel = 0; wheel < 4; wheel++) {
                if (car->oldd[wheel] < car->susp_height[wheel >> 1]
                        && gCurrent_race.material_modifiers[car->material_index[wheel]].smoke_type >= 2
                        && !car->collision_info->disable_move_rotate) {
                    GenerateContinuousSmoke(car, wheel, pTime);
                }
            }
        }
    }
    if (gPHIL_last_physics_tick > pLast_frame_time && gCar_to_view->speed > 0.0001f) {
        ts = (float)(gPHIL_last_physics_tick - pLast_frame_time) * 0.025f;
        BrVector3Sub(&tv, &gCar_to_view_original_v, &gCar_to_view->collision_info->v);
        BrVector3Scale(&tv, &tv, ts);
        BrVector3Accumulate(&tv, &gCar_to_view->collision_info->v);
        BrVector3Normalise(&gCar_to_view->direction, &tv);
    }
}

inline void C2_HOOK_FASTCALL GetNonCars(void) {
    int i;
    int j;

    gNum_cars_and_non_cars = gNum_active_cars + gNum_active_non_cars;
    j = 0;
    for (i = gNum_active_cars; i < gNum_cars_and_non_cars; i++) {
        gActive_car_list[i] = (tCar_spec*)gActive_non_car_list[j];
        j++;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00415c40
// FUNCTION: CARMA2_SW 0x00415c70
// FUNCTION: CARMA2_CHEAT 0x00415ea0
void C2_HOOK_FASTCALL GetNetPos(tCar_spec* pCar) {
    int i;
    br_scalar amount;

    if (gNet_mode == eNet_mode_host && pCar->collision_info->field_0x49c > pCar->collision_info->field_0x274) {
        pCar->collision_info->field_0x261 = 0;
        pCar->dt = -1.0f;
        return;
    }
    switch (pCar->collision_info->field_0xf0) {
    case 0:
        WriteHierarchyNetworkStuff(pCar->collision_info->field_0x294, pCar->collision_info, 2);
        break;
    case 1:
        WriteHierarchyNetworkStuff(pCar->collision_info->field_0x294, pCar->collision_info, 1);
        break;
    case 2:
        WriteHierarchyNetworkStuff(pCar->collision_info->field_0x294, pCar->collision_info, 1);
        break;
    }
    if (pCar != NULL && pCar->driver > eDriver_5) {
        for (i = 0; i < 4; i++) {
            pCar->oldd[i] = (float)pCar->collision_info->field_0x26c[i] * pCar->susp_height[i >> 1] / 255.0f;
        }
        if (pCar != NULL && pCar->driver == eDriver_net_human) {
            pCar->revs = (float)pCar->collision_info->field_0x27a;
        }
        if (pCar != NULL && pCar->driver >= eDriver_net_human && pCar->collision_info->field_0x27c > pCar->repair_time) {
            if (pCar->collision_info->field_0x27c - pCar->repair_time >= 100000) {
                TotallyRepairACar(pCar);
                pCar->repair_time = pCar->collision_info->field_0x27c;
            } else {
                RepairCar2(pCar, pCar->collision_info->field_0x27c - pCar->repair_time, &amount);
            }
            for (i = 0; i < 12; i++) {
                pCar->damage_units[i].damage_level = pCar->collision_info->field_0x280[i];
            }
            SetSmokeLastDamageLevel(pCar);
            StopCarSmoking(pCar);
        } else {
            for (i = 0; i < 12; i++) {
                pCar->damage_units[i].damage_level = pCar->collision_info->field_0x280[i];
            }
            SortOutSmoke(pCar);
        }
        if (pCar->collision_info->disable_move_rotate && BrVector3LengthSquared(&pCar->collision_info->v) != 0.0f) {
            pCar->collision_info->disable_move_rotate = 0;
        }
        if (pCar != NULL && pCar->driver >= eDriver_net_human
                && (pCar->collision_info->field_0x292 & 0x1)
                && (pCar->collision_info->field_0x290 != pCar->car_crush_spec->field_0x24 || (pCar != NULL && pCar->driver == eDriver_local_human))) {
            if (pCar->collision_info->field_0x292 & 0x2) {
                CopyBendInMessage(pCar);
            } else if (pCar->car_crush_spec->field_0x144) {
                CompletelyUnBendCar(pCar);
            }
            if (pCar->collision_info->field_0x292 & 0x4) {
                CopySplitInMessage(pCar);
            } else if (pCar->car_crush_spec->field_0x4b8) {
                WeldCar(pCar);
            }
            DecodeNetShapeData(pCar, pCar->collision_info->field_0x2fc);
        }
        if (pCar == NULL || pCar->driver != eDriver_local_human) {
            for (i = 0; i < 4; i++) {
                pCar->wheel_dam_offset[i] = pCar->collision_info->field_0x48c[i];
            }
        }
        GetFacesNearObject(pCar->collision_info, &gWorld_callbacks);
    }
    pCar->collision_info->field_0x261 = 0;
    if (gNet_mode == eNet_mode_client) {
        pCar->collision_info->field_0x49c = pCar->collision_info->field_0x274;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

void C2_HOOK_FASTCALL MungeCarsMass(tCar_spec* pCar, double pFactor) {

#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '*=' : conversion from 'double ' to 'float ', possible loss of data
#endif
    pCar->collision_info->M *= pFactor;
    BrVector3Scale(&pCar->collision_info->I, &pCar->collision_info->I, pFactor);
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
}

// FUNCTION: CARMA2_HW 0x00415ef0
// FUNCTION: CARMA2_SW 0x00415f20
// FUNCTION: CARMA2_CHEAT 0x00416150
void C2_HOOK_FASTCALL AddDrag(const tCar_spec* pCar, tPhysics_object* pObject, br_scalar pDelta_time) {
    br_scalar drag;
    br_scalar k;
    br_scalar m;
    br_vector3 v;

    drag = pDelta_time * 0.0005f;
    if (pObject->last_special_volume != NULL) {
        k = pObject->last_special_volume->viscosity_multiplier;
        if (pCar->underwater_ability) {
            k = (br_scalar)(k * 0.6);
        }
        drag *= k;
        drag *= pObject->water_depth_factor;
    }

    m = pObject->M;
    k = (br_scalar)(BrVector3Length(&pObject->v) * drag * WORLD_SCALE_D) / m;
    BrVector3Scale(&v, &pObject->v, k);
    DRVector3Diminish(&pObject->v, &v);

    k = BrVector3Length(&pObject->omega) * drag;
    BrVector3Scale(&v, &pObject->omega, k);
    ApplyDiminishingTorque(pObject, &v);
}

// FUNCTION: CARMA2_HW 0x00416030
// FUNCTION: CARMA2_SW 0x00416060
// FUNCTION: CARMA2_CHEAT 0x00416290
void C2_HOOK_FASTCALL DragChildren(tCar_spec* pCar, tPhysics_object* pObject) {

    for (; pObject != NULL; pObject = pObject->next) {
        AddDrag(pCar, pObject, 0.04f);
        if (pObject->child != NULL) {
            DragChildren(pCar, pObject->child);
        }
    }
}

inline void C2_HOOK_FASTCALL DoCarStuff(tCar_spec* pCar) {

    BrMatrix34Copy(&pCar->car_master_actor->t.t.mat, &pCar->collision_info->transform_matrix);
    if (pCar->collision_info->field_0x261 == 16
            && pCar->collision_info->message_time == gPHIL_last_physics_tick) {
        if (pCar == NULL || pCar->driver != eDriver_local_human) {
            pCar->curvature = (int)pCar->collision_info->field_0x278 * pCar->maxcurve / 32767.0f;
        }
        if (gNet_mode == eNet_mode_host) {
            pCar->collision_info->field_0xf0 = 1;
            GetNetPos(pCar);
        } else {
            GetNetPos(pCar);
        }
    }
    if (!pCar->disabled) {
        if (!(pCar->collision_info->disable_move_rotate
                && gPalette_fade_time != 0
                && pCar != NULL
                && pCar->driver == eDriver_local_human)) {
            if (pCar->collision_info->box_face_ref != gFace_num__car
                    && (pCar->collision_info->box_face_ref != gFace_num__car - 1
                        || pCar->collision_info->box_face_start <= gFace_count)) {
                GetFacesNearObject(pCar->collision_info, &gWorld_callbacks);
            }
            if (pCar->dt != 0.0f) {
                MoveAndCollideCar(pCar, 0.04f);
            }
            if (pCar->collision_info->child != NULL) {
                ApplyGravity(pCar->collision_info->child);
                DragChildren(pCar, pCar->collision_info->child);
                PositionChildren(pCar->collision_info);
            }
        }
    }
}

inline void C2_HOOK_FASTCALL DoNonCarStuff(tNon_car_spec* pNon_car) {

    if (pNon_car->collision_info->field_0x261 != 0
            && pNon_car->collision_info->message_time == gPHIL_last_physics_tick) {
        GetNetPos((tCar_spec*)pNon_car);
    }
    if (pNon_car->flags & 0x10000) {
        if (pNon_car->field_0xf8 != 0 && pNon_car->field_0xf8 < GetRaceTime()) {
            pNon_car->field_0xf8 = 0;
            pNon_car->flags = (pNon_car->flags & 0xffff0100) | 0x100;
            pNon_car->collision_info->disable_move_rotate = 0;
        }
    }
    if (!pNon_car->collision_info->disable_move_rotate
            || (pNon_car->flags & 0xff) != 0
            || (pNon_car->flags & 0xff00) != 0) {
        pNon_car->collision_info->disable_move_rotate = 0;
        if (pNon_car->field_0xc4 != 0.0f) {
            MoveAndCollideNonCar(pNon_car, 0.04f);
        }
        if (pNon_car->collision_info->child != NULL) {
            ApplyGravity(pNon_car->collision_info->child);
            PositionChildren(pNon_car->collision_info);
        }
    }
}

void C2_HOOK_FASTCALL RemoveFlyingCar(tCar_spec* pCar) {

    pCar->collision_info->transform_matrix.m[3][1] += 1000.0f;
    BrMatrix34Copy(&pCar->car_master_actor->t.t.mat, &pCar->collision_info->transform_matrix);
    PositionChildren(pCar->collision_info);
    SetHierarchyDoingNothingFlag(pCar->collision_info, 0x1);
}

void C2_HOOK_FASTCALL RestoreFlyingCar(tCar_spec* pCar) {

    pCar->collision_info->transform_matrix.m[3][1] -= 1000.0f;
    BrMatrix34Copy(&pCar->car_master_actor->t.t.mat, &pCar->collision_info->transform_matrix);
    PositionChildren(pCar->collision_info);
    SetHierarchyDoingNothingFlag(pCar->collision_info, 0);
}

void C2_HOOK_FASTCALL GetDrivableOnList(tPhysics_object *pObjects) {
    tPhysics_object* object;

    gDrivable_on_count = 0;
    for (object = pObjects; object != NULL && gDrivable_on_count < REC2_ASIZE(gDrivable_on_list); object = object->next) {
        if (object->drivable_on) {
            gDrivable_on_list[gDrivable_on_count++] = object;
        }
    }
}

// FUNCTION: CARMA2_HW 0x00415890
// FUNCTION: CARMA2_SW 0x004158c0
// FUNCTION: CARMA2_CHEAT 0x00415af0
void C2_HOOK_FASTCALL APTCPreCollision(void) {
    int i;

    GetDrivableOnList(gPHIL_list_collision_infos);

    BrVector3Copy(&gCar_to_view_original_v, &gCar_to_view->collision_info->v);

    for (i = 0; i < gNum_active_cars; i++) {
        if (gActive_car_list[i] != NULL && gActive_car_list[i]->driver > eDriver_5) {
            DoCarStuff(gActive_car_list[i]);
        }
    }
    for (i = 0; i < gNum_active_non_cars; i++) {
        DoNonCarStuff(gActive_non_car_list[i]);
    }
    for (i = 0; i < gNum_active_cars; i++) {
        if (gActive_car_list[i]->field_0x4c8 != 1.0f) {
            MungeCarsMass(gActive_car_list[i], gActive_car_list[i]->field_0x4c8);
        }
    }
    if (gCar_flying) {
        RemoveFlyingCar(gCar_to_view);
    }
    MinePreCollisionStuff();
    PedPreCollisionStuff();
    DronePreCollisionStuff();
}

// FUNCTION: CARMA2_HW 0x004161a0
// FUNCTION: CARMA2_SW 0x004161d0
// FUNCTION: CARMA2_CHEAT 0x00416400
void C2_HOOK_FASTCALL SetCollisionFlagsAndStuff(tPhysics_object* pObject) {
    tPhysics_object* child;
    tCar_spec* car;
    int collided;

    for (; pObject != NULL; pObject = pObject->next) {
        if (gNet_mode == eNet_mode_host) {
            collided = (pObject->collision_flag & 0x2) != 0 || (pObject->flags & 0x1000) != 0;
            for (child = pObject->child; child != NULL; child = child->next) {
                collided |= child->collision_flag & 0x2;
            }
            if (collided) {
                pObject->field_0x49c = gPHIL_last_physics_tick + 40;
                if (pObject != NULL && pObject->owner != NULL && pObject->flags_0x238 == 1) {
                    car = pObject->owner;
                    if (car->driver > 5 && car->car_crush_spec != NULL) {
                        SetAllShapeStatusFlags(car->car_crush_spec->network_stuff);
                    }
                }
            }
        }
        pObject->disable_move_rotate &= ~0x2;
        SetCollisionFlagsAndStuff(pObject->child);
    }
}

// FUNCTION: CARMA2_HW 0x00416070
// FUNCTION: CARMA2_SW 0x004160a0
// FUNCTION: CARMA2_CHEAT 0x004162d0
void C2_HOOK_FASTCALL APTCPostCollision(void) {
    int i;

    if (gCar_flying) {
        RestoreFlyingCar(gCar_to_view);
    }
    for (i = 0; i < gNum_active_cars; i++) {
        if (gActive_car_list[i]->field_0x4c8 != 1.0) {
            MungeCarsMass(gActive_car_list[i], (br_scalar)(1.0 / gActive_car_list[i]->field_0x4c8));
        }
        if (gActive_car_list[i]->number_of_wheels_on_ground != 0) {
            SetHierarchyDoingNothingFlag(gActive_car_list[i]->collision_info, 0);
        }
    }
    for (i = 0; i < gNum_cars_and_non_cars; i++) {
        gActive_car_list[i]->frame_collision_flag |= (tS8)gActive_car_list[i]->collision_info->collision_flag;
    }
    DoQueuedNetSmashes();
    if (gNet_mode != eNet_mode_none) {
        DoQueuedNetDetaching();
    }
    SetCollisionFlagsAndStuff(gPHIL_list_collision_infos);
}

// STUB: CARMA2_HW 0x00416270
// STUB: CARMA2_SW 0x004162a0
// STUB: CARMA2_CHEAT 0x004164d0
int C2_HOOK_FASTCALL APTCActiveHalted(tPhysics_object* pObject) {
    NOT_IMPLEMENTED();
}

// STUB: CARMA2_HW 0x004162b0
// STUB: CARMA2_SW 0x004162e0
// STUB: CARMA2_CHEAT 0x00416510
int C2_HOOK_FASTCALL APTCPassiveActivated(tPhysics_object* pObject, tPhysics_object* pOther) {
    NOT_IMPLEMENTED();
}

// STUB: CARMA2_HW 0x00416300
// STUB: CARMA2_SW 0x00416330
// STUB: CARMA2_CHEAT 0x00416560
void C2_HOOK_FASTCALL APTCChangedObjects(tPhysics_object* pObject, undefined4 pArg2) {
    NOT_IMPLEMENTED();
}

// FUNCTION: CARMA2_HW 0x00416340
// FUNCTION: CARMA2_SW 0x00416370
// FUNCTION: CARMA2_CHEAT 0x004165a0
void C2_HOOK_FASTCALL ApplyPhysicsToCars(tU32 pLast_tick_time, tU32 pFrame_period) {

    if (gFreeze_mechanics) {
        return;
    }
    if (gNet_mode == eNet_mode_client) {
        ForceRebuildActiveCarList();
    }
    GetNonCars();
    PrepareCars(pLast_tick_time);
    PHILDoPhysics(&gCar_physics_callbacks, pLast_tick_time, pFrame_period);
    if (TimeToSendData()) {
        SendCarData(gPHIL_last_physics_tick);
        SendMines(gPHIL_last_physics_tick);
    }
    FinishCars(pLast_tick_time + pFrame_period, pFrame_period);
    CheckForDeAttachmentOfNonCars(pFrame_period);
}

// FUNCTION: CARMA2_HW 0x004168c0
// FUNCTION: CARMA2_SW 0x004168f0
// FUNCTION: CARMA2_CHEAT 0x00416b20
void C2_HOOK_FASTCALL MoveAndCollideCar(tCar_spec* pCar, br_scalar pDt) {
    tPhysics_object* car_info;
    br_vector3 tv;
    int wheel;

    if (pCar->dt >= 0.0f) {
        pDt = pCar->dt;
    }
    if (pDt == 0.0f) {
        return;
    }
    if (gCar_flying && pCar == gCar_to_view) {
        return;
    }
    pCar->new_skidding = 0;
    if (pCar->collision_info->water_d != 10000.0f) {
        TestAutoSpecialVolume(pCar->collision_info);
    }
    MungeSpecialVolume(pCar->collision_info);
    BrVector3Scale((br_vector3*)pCar->car_master_actor->t.t.mat.m[3], (br_vector3*)pCar->car_master_actor->t.t.mat.m[3], WORLD_SCALE);
    if (pCar->field_0x18c8 != 0) {
        car_info = pCar->collision_info;
        if (!car_info->disable_move_rotate) {
            if (car_info->last_special_volume == NULL) {
                car_info->v.v[1] = (br_scalar)(car_info->v.v[1] - pDt * 10.0f / WORLD_SCALE_D);
            } else {
                car_info->v.v[1] = (br_scalar)(car_info->v.v[1] - pDt * 10.0f * car_info->last_special_volume->gravity_multiplier / WORLD_SCALE_D);
            }
        }
        if (pCar->field_0x18c8 == 2) {
            BrMatrix34TApplyV(&tv, (br_vector3*)gCamera->t.t.mat.m[0], &pCar->collision_info->actor->t.t.mat);
            BrVector3Normalise(&tv, &tv);
            if (pCar->keys.dec) {
                BrVector3Accumulate(&pCar->collision_info->omega, &tv);
            }
            if (pCar->keys.acc) {
                BrVector3Sub(&pCar->collision_info->omega, &pCar->collision_info->omega, &tv);
            }
            BrVector3Normalise(&tv, &pCar->collision_info->velocity_car_space);
            if (pCar->keys.right) {
                BrVector3Accumulate(&pCar->collision_info->omega, &tv);
            }
            if (pCar->keys.left) {
                BrVector3Sub(&pCar->collision_info->omega, &pCar->collision_info->omega, &tv);
            }
            if (pCar->keys.brake) {
                BrVector3Set(&pCar->collision_info->omega, 0.0f, 0.0f, 0.0f);
            }
        }
    } else {
        if (pCar == NULL || pCar->driver < eDriver_net_human) {
            CalcForce(pCar, pDt);
        } else {
            if (gCar_flying && pCar->driver == eDriver_local_human) {
                pCar->acc_force = 0.0f;
            } else {
                CalcEngineForce(pCar, pDt);
            }
            CalcForce(pCar, pDt);
            DoRevs(pCar, pDt);
        }
    }
    BrVector3InvScale((br_vector3*)pCar->car_master_actor->t.t.mat.m[3], (br_vector3*)pCar->car_master_actor->t.t.mat.m[3], WORLD_SCALE);
    BrMatrix34ApplyP(&pCar->pos, &pCar->collision_info->cmpos, &pCar->collision_info->transform_matrix);
    for (wheel = 0; wheel < 4; wheel++) {
        SkidMark(pCar, wheel);
    }
}

// FUNCTION: CARMA2_HW 0x00417030
// FUNCTION: CARMA2_SW 0x00417060
// FUNCTION: CARMA2_CHEAT 0x00417290
void C2_HOOK_FASTCALL MoveAndCollideNonCar(tNon_car_spec* pNon_car, br_scalar pDt) {

    if (pNon_car->collision_info->water_d != 10000.0f) {
        TestAutoSpecialVolume(pNon_car->collision_info);
    }
    MungeSpecialVolume(pNon_car->collision_info);
    if (pNon_car->field_0xc4 >= 0.0f) {
        pDt = pNon_car->field_0xc4;
    }
    NonCarCalcForce(pNon_car, pDt);
    BrMatrix34ApplyP(&pNon_car->pos, &pNon_car->centre_of_mass_world_scale, &pNon_car->car_master_actor->t.t.mat);
    BrVector3InvScale(&pNon_car->pos, &pNon_car->pos, WORLD_SCALE);
}

// FUNCTION: CARMA2_HW 0x00417180
// FUNCTION: CARMA2_SW 0x004171b0
// FUNCTION: CARMA2_CHEAT 0x004173e0
void C2_HOOK_FASTCALL ControlCar2(tCar_spec* pCar, br_scalar pDt) {
    br_scalar time_steps;

    pCar->acc_force = 0.0f;
    if (pCar->keys.acc) {
        pCar->acc_force = 7.0f * pCar->collision_info->M;
    }
    if (pCar->keys.dec) {
        pCar->acc_force = -(7.0f * pCar->collision_info->M);
    }
    if (pCar->keys.left) {
        if (pCar->turn_speed < 0.0f) {
            pCar->turn_speed = 0.0f;
        }
        if (pCar->curvature < 0.0f) {
            pCar->turn_speed = (float)(pCar->turn_speed + 0.01 * pDt / 0.04 / 2.0);
        } else {
            time_steps = pDt / 0.04f;
            pCar->turn_speed += time_steps * (0.05f / (5.0f + BrVector3Length(&pCar->collision_info->v))) / 2.0f;
        }
    }
    if (pCar->keys.right) {
        if (pCar->turn_speed > 0.0f) {
            pCar->turn_speed = 0.0f;
        }
        if (pCar->curvature > 0.0f) {
            pCar->turn_speed = (float)(pCar->turn_speed - 0.01 * pDt / 0.04 / 2.0);
        } else {
            time_steps = pDt / 0.04f;
            pCar->turn_speed -= time_steps * (0.05f / (5.0f + BrVector3Length(&pCar->collision_info->v))) / 2.0f;
        }
    }
    if (!pCar->keys.left && !pCar->keys.right) {
        pCar->turn_speed = 0.0f;
    }
    pCar->curvature += pCar->turn_speed;
    if (pCar->curvature > pCar->maxcurve) {
        pCar->curvature = pCar->maxcurve;
    }
    if (pCar->curvature < -pCar->maxcurve) {
        pCar->curvature = -pCar->maxcurve;
    }
}

// FUNCTION: CARMA2_HW 0x004173b0
// FUNCTION: CARMA2_SW 0x004173e0
// FUNCTION: CARMA2_CHEAT 0x00417610
void C2_HOOK_FASTCALL ControlCar3(tCar_spec* pCar, br_scalar pDt) {
    br_scalar time_steps;

    if (pCar->keys.left) {
        if (pCar->turn_speed < 0.0f) {
            pCar->turn_speed = 0.0f;
        }
        if (pCar->curvature < 0.0f || pCar->collision_info->omega.v[1] < 0.0f) {
            pCar->turn_speed = (float)(pCar->turn_speed + 0.01 * pDt / 0.04 / 2.0 * 3.0);
        } else {
            time_steps = pDt / 0.04f;
            pCar->turn_speed = (float)(pCar->turn_speed + time_steps * (0.05f / (5.0f + BrVector3Length(&pCar->collision_info->v))) / 2.0f * 0.75);
        }
    }
    if (pCar->keys.right) {
        if (pCar->turn_speed > 0.0f) {
            pCar->turn_speed = 0.0f;
        }
        if (pCar->curvature > 0.0f || pCar->collision_info->omega.v[1] > 0.0f) {
            pCar->turn_speed = (float)(pCar->turn_speed - 0.01 * pDt / 0.04 / 2.0 * 3.0);
        } else {
            time_steps = pDt / 0.04f;
            pCar->turn_speed = (float)(pCar->turn_speed - time_steps * (0.05f / (5.0f + BrVector3Length(&pCar->collision_info->v))) / 2.0f * 0.75);
        }
    }
    if (!pCar->keys.left && !pCar->keys.right) {
        pCar->turn_speed = 0.0f;
    }
    pCar->curvature += pCar->turn_speed;
    if (pCar->curvature > pCar->maxcurve) {
        pCar->curvature = pCar->maxcurve;
    }
    if (pCar->curvature < -pCar->maxcurve) {
        pCar->curvature = -pCar->maxcurve;
    }
}

// FUNCTION: CARMA2_HW 0x004175e0
// FUNCTION: CARMA2_SW 0x00417610
// FUNCTION: CARMA2_CHEAT 0x00417840
void C2_HOOK_FASTCALL ControlCar4(tCar_spec* pCar, br_scalar pDt) {

    if (pCar->keys.left) {
        if (pCar->turn_speed < 0.0f) {
            pCar->turn_speed = 0.0f;
        }
        if (pCar->collision_info->velocity_car_space.v[2] > 0.0f) {
            pCar->turn_speed = (float)(pCar->turn_speed + pDt / 4.0);
        } else if ((pCar->curvature < 0.0f || pCar->collision_info->omega.v[1] < -0.001) && pCar->turn_speed == 0.0f) {
            pCar->turn_speed = (float)(25.0f * pDt * (0.05 / (5.0 + WORLD_SCALE_D * BrVector3Length(&pCar->collision_info->v))));
            if (pCar->collision_info->omega.v[1] < -0.01) {
                pCar->turn_speed = (float)(pCar->turn_speed - pDt * pCar->collision_info->omega.v[1] / 4.0);
            }
        } else {
            pCar->turn_speed = (float)(pCar->turn_speed - 25.0f * pDt * (0.05 / (5.0 + WORLD_SCALE_D * BrVector3Length(&pCar->collision_info->v))) / -4.0);
        }
    }
    if (pCar->keys.right) {
        if (pCar->turn_speed > 0.0f) {
            pCar->turn_speed = 0.0f;
        }
        if (pCar->collision_info->velocity_car_space.v[2] > 0.0f) {
            pCar->turn_speed = (float)(pCar->turn_speed - pDt / 4.0);
        } else if ((pCar->curvature > 0.0f || pCar->collision_info->omega.v[1] > 0.001) && pCar->turn_speed == 0.0f) {
            pCar->turn_speed = (float)(25.0f * pDt * (0.05 / (5.0 + WORLD_SCALE_D * BrVector3Length(&pCar->collision_info->v))) * -1.0);
            if (pCar->collision_info->omega.v[1] < -0.01) {
                pCar->turn_speed = (float)(pCar->turn_speed - pDt * pCar->collision_info->omega.v[1] / 4.0);
            }
        } else {
            pCar->turn_speed = (float)(pCar->turn_speed - 25.0f * pDt * (0.05 / (5.00 + WORLD_SCALE_D * BrVector3Length(&pCar->collision_info->v))) / 4.0);
        }
    }
    if (!pCar->keys.left && !pCar->keys.right) {
        pCar->turn_speed = 0.0f;
    } else if ((float)fabs(pCar->turn_speed) < (float)fabs(2.0f * pDt * pCar->curvature) && pCar->curvature * pCar->turn_speed < 0.0f) {
        pCar->turn_speed = -(2.0f * pDt * pCar->curvature);
    }
    pCar->curvature += pCar->turn_speed;
    if (pCar->joystick.left > 0) {
        float c = (float)pCar->joystick.left * (float)pCar->joystick.left / (float)UINT_MAX;
        pCar->curvature = c * pCar->maxcurve;
    } else if (pCar->joystick.right >= 0) {
        float c = -((float)pCar->joystick.right * (float)pCar->joystick.right / (float)UINT_MAX);
        pCar->curvature = c * pCar->maxcurve;
    }
    if (pCar->curvature > pCar->maxcurve) {
        pCar->curvature = pCar->maxcurve;
    }
    if (pCar->curvature < -pCar->maxcurve) {
        pCar->curvature = -pCar->maxcurve;
    }
}

// FUNCTION: CARMA2_HW 0x00417a20
// FUNCTION: CARMA2_SW 0x00417a50
// FUNCTION: CARMA2_CHEAT 0x00417c80
void C2_HOOK_FASTCALL ControlCar5(tCar_spec* pCar, br_scalar pDt) {
    br_scalar time_steps;

    pCar->acc_force = 0.0f;
    if (pCar->keys.acc) {
        pCar->acc_force = 7.0f * pCar->collision_info->M;
    }
    if (pCar->keys.dec) {
        pCar->acc_force = -(7.0f * pCar->collision_info->M);
    }
    if (pCar->keys.left) {
        if (pCar->turn_speed < 0.0f) {
            pCar->turn_speed = 0.0f;
        }
        if (pCar->curvature < 0.0f) {
            pCar->turn_speed = (float)(pCar->turn_speed + 0.01 * pDt / 0.04 / 2.0 * 0.5);
        } else {
            time_steps = pDt / 0.04f;
            pCar->turn_speed = (float)(pCar->turn_speed + time_steps * (0.05f / (5.0f + BrVector3Length(&pCar->collision_info->v))) / 2.0f * 0.5);
        }
    }
    if (pCar->keys.right) {
        if (pCar->turn_speed > 0.0f) {
            pCar->turn_speed = 0.0f;
        }
        if (pCar->curvature > 0.0f) {
            pCar->turn_speed = (float)(pCar->turn_speed - 0.01 * pDt / 0.04 / 2.0 * 0.5);
        } else {
            time_steps = pDt / 0.04f;
            pCar->turn_speed = (float)(pCar->turn_speed - time_steps * (0.05f / (5.0f + BrVector3Length(&pCar->collision_info->v))) / 2.0f * 0.5);
        }
    }
    if (!pCar->keys.left && !pCar->keys.right) {
        pCar->turn_speed = 0.0f;
        if (pCar->curvature < 0.0f && !pCar->keys.holdw) {
            time_steps = pDt / 0.04f;
            pCar->curvature = (float)(pCar->curvature + (0.05f / (5.0f + BrVector3Length(&pCar->collision_info->v))) * time_steps / 2.0f * 4.0);
            if (pCar->curvature > 0.0f) {
                pCar->curvature = 0.0f;
            }
        } else if (pCar->curvature > 0.0f && !pCar->keys.holdw) {
            time_steps = pDt / 0.04f;
            pCar->curvature = (float)(pCar->curvature - (0.05f / (5.0f + BrVector3Length(&pCar->collision_info->v))) * time_steps / 2.0f * 4.0);
            if (pCar->curvature < 0.0f) {
                pCar->curvature = 0.0f;
            }
        }
    }
    pCar->curvature += pCar->turn_speed;
    if (pCar->curvature > pCar->maxcurve) {
        pCar->curvature = pCar->maxcurve;
    }
    if (pCar->curvature < -pCar->maxcurve) {
        pCar->curvature = -pCar->maxcurve;
    }
    pCar->keys.left = 1;
}

// FUNCTION: CARMA2_HW 0x00417de0
// FUNCTION: CARMA2_SW 0x00417e10
// FUNCTION: CARMA2_CHEAT 0x00418040
void C2_HOOK_FASTCALL ControlCar1(tCar_spec* pCar, br_scalar pDt) {
    br_scalar time_steps;

    pCar->acc_force = 0.0f;
    if (pCar->keys.acc) {
        pCar->acc_force = 7.0f * pCar->collision_info->M;
    }
    if (pCar->keys.dec) {
        pCar->acc_force = -(7.0f * pCar->collision_info->M);
    }
    if (pCar->keys.left) {
        if (pCar->curvature < 0.0f) {
            pCar->curvature = (float)(pCar->curvature + pDt * 0.25);
        } else {
            time_steps = pDt / 0.04f;
            pCar->curvature = (float)(pCar->curvature + time_steps * (0.05f / (5.0f + BrVector3Length(&pCar->collision_info->v))));
        }
    }
    if (pCar->keys.right) {
        if (pCar->curvature > 0.0f) {
            pCar->curvature = (float)(pCar->curvature - pDt * 0.25);
        } else {
            time_steps = pDt / 0.04f;
            pCar->curvature = (float)(pCar->curvature - time_steps * (0.05f / (5.0f + BrVector3Length(&pCar->collision_info->v))));
        }
    }
    if (pCar->curvature > pCar->maxcurve) {
        pCar->curvature = pCar->maxcurve;
    }
    if (pCar->curvature < -pCar->maxcurve) {
        pCar->curvature = -pCar->maxcurve;
    }
}

// SteeringSelfCentre

// NonCarSnapOff

// TestNonCarSnapOff

// STUB: CARMA2_HW 0x00417fb0
// STUB: CARMA2_SW 0x00417fe0
// STUB: CARMA2_CHEAT 0x00418210
void C2_HOOK_FASTCALL TumbleObjectWithV(tPhysics_object* pObject, br_vector3* pV, float pArg3, float pArg4) {
    NOT_IMPLEMENTED();
}

// TumbleObject

// FUNCTION: CARMA2_HW 0x00418230
// FUNCTION: CARMA2_SW 0x00418260
// FUNCTION: CARMA2_CHEAT 0x00418490
void C2_HOOK_FASTCALL MakeLiftGoUp(tNon_car_spec* pNon_car) {

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tNon_car_spec, flags, 0x100);

    if (gNet_mode != eNet_mode_client) {
        pNon_car->flags &= ~0xff;
        pNon_car->flags |= 0x1;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x00418250
// STUB: CARMA2_SW 0x00418280
// STUB: CARMA2_CHEAT 0x004184b0
void C2_HOOK_FASTCALL NonCarCalcForce(tNon_car_spec* pNon_car, br_scalar pDt) {
    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// DoBumpiness

// SmashFacesWithWheels

// ConditionallyNoteSkid

// NudgeObject

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x00418850
// STUB: CARMA2_SW 0x00418880
// STUB: CARMA2_CHEAT 0x00418ab0
void C2_HOOK_FASTCALL CalcForce(tCar_spec* pCar, br_scalar pDt) {
    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

inline void C2_HOOK_FASTCALL DoRevs(tCar_spec* pCar, br_scalar pDt) {
    br_scalar wheel_spin_force;
    br_scalar ts;

    ts = (br_scalar)(-BrVector3Dot((br_vector3*)pCar->car_master_actor->t.t.mat.m[2], &pCar->collision_info->v) * WORLD_SCALE_D);
    if (pCar->gear == 0) {
        pCar->target_revs = 0.0f;
    } else {
        pCar->target_revs = ts / pCar->speed_revs_ratio / pCar->gear;
    }
    if (pCar->target_revs < 0.0f) {
        pCar->target_revs = 0.0f;
        pCar->gear = 0;
    }
    if (!pCar->number_of_wheels_on_ground || ((pCar->wheel_slip & 0x2) + 1) != 0 || pCar->gear == 0) {
        if (!pCar->number_of_wheels_on_ground) {
            wheel_spin_force = pCar->torque * pCar->force_torque_ratio;
        } else {
            wheel_spin_force = pCar->torque * pCar->force_torque_ratio - pCar->gear * pCar->acc_force;
        }
        if (pCar->gear == 0) {
            if (pCar->revs > 1000.0f && !pCar->keys.brake && (pCar->keys.acc || pCar->joystick.acc > 0) && !gCountdown) {
                if (pCar->keys.backwards) {
                    pCar->gear = -1;
                } else {
                    pCar->gear = 1;
                }
                pCar->target_revs = ts / pCar->speed_revs_ratio / pCar->gear;
            }
            wheel_spin_force = pCar->torque * pCar->force_torque_ratio;
        } else if (pCar->gear < 2 && (pCar->keys.dec || pCar->joystick.dec > 0) && (float)fabs(ts) < 1.0f && pCar->revs > 1000.0f) {
            pCar->gear = -pCar->gear;
        }
        pCar->revs = (br_scalar)(wheel_spin_force / pCar->force_torque_ratio * pDt / 0.0002 + pCar->revs);
        if (pCar->traction_control && wheel_spin_force > 0.0f && pCar->revs > pCar->target_revs && pCar->gear != 0 && pCar->target_revs > 1000.0f) {
            pCar->revs = pCar->target_revs;
        }
        if (pCar->revs <= 0.0f) {
            pCar->revs = 0.0f;
        }
    }
    while ((pCar->wheel_slip & 0x2) == 0 && pCar->target_revs > 6000.0f && pCar->gear < pCar->max_gear && pCar->gear > 0 && !pCar->just_changed_gear) {
        pCar->target_revs = pCar->target_revs * pCar->gear / (pCar->gear + 1);
        pCar->gear++;
    }
    while (pCar->gear > 1 && pCar->target_revs < 3000.0f && !pCar->just_changed_gear) {
        pCar->target_revs = pCar->target_revs * pCar->gear / (pCar->gear - 1);
        pCar->gear--;
    }
    if (pCar->revs < 200.0f && pCar->target_revs < 200.0f && pCar->gear <= 1 && !pCar->keys.acc && pCar->joystick.acc <= 0 && !pCar->just_changed_gear) {
        pCar->gear = 0;
    }
    if (pCar->just_changed_gear && pCar->revs < 6000.0f && pCar->revs > 200.0f && (pCar->gear < 2 || pCar->revs >= 3000.0f)) {
        pCar->just_changed_gear = 0;
    }
    if (pCar->revs >= 6000.0f && (pCar->keys.acc || pCar->joystick.acc > 0)) {
        pCar->just_changed_gear = 0;
    }
}

// ScrapeNoise

// FUNCTION: CARMA2_HW 0x0041bed0
// FUNCTION: CARMA2_SW 0x0041bf00
// FUNCTION: CARMA2_CHEAT 0x0041c130
void C2_HOOK_FASTCALL SkidNoise(tCar_spec* pC, int pWheel_num, br_scalar pV, int pMaterial) {
    br_vector3 pos;
    br_vector3 world_pos;
    br_vector3 wv;
    br_vector3 wvw;
    br_scalar ts;
    br_vector3 tv;
    // GLOBAL: CARMA2_HW 0x00679408
    // GLOBAL: CARMA2_SW 0x00673b78
    // GLOBAL: CARMA2_CHEAT 0x00680cb8
    static int last_skid_vol[2];
    int i;

    i = IRandomBetween(0, 1);
    if (pV < 5.0f) {
        return;
    }
    if (gCurrent_race.material_modifiers[pMaterial].tyre_noise_index == -1) {
        return;
    }
    if (IRandomBetween(0, 4) != 0) {
        return;
    }
    last_skid_vol[i] = (int)(pV * 10.0f);
    pos.v[0] = pC->wpos[pWheel_num].v[0];
    pos.v[1] = pC->wpos[pWheel_num].v[1] - pC->oldd[pWheel_num];
    pos.v[2] = pC->wpos[pWheel_num].v[2];
    BrMatrix34ApplyP(&world_pos, &pos, &pC->car_master_actor->t.t.mat);
    BrVector3Scale(&world_pos, &world_pos, 1.0f / WORLD_SCALE);
    if (!DRS3SoundStillPlaying(gSkid_tag[i]) || (pC != NULL && pC->driver == eDriver_local_human && gLast_car_to_skid[i] != pC)) {
        gSkid_tag[i] = DRS3StartSound3D(gCar_outlet, IRandomBetween(0, eSoundId_TyreScreeching_last - eSoundId_TyreScreeching) + eSoundId_TyreScreeching1, &world_pos, &pC->vel, 1, last_skid_vol[i], IRandomBetween(S3_FIXED_INT(0.75f), S3_FIXED_INT(1.25f)), S3_FIXED_INT(1));
        gLast_car_to_skid[i] = pC;
    }
    if (gCurrent_race.material_modifiers[pMaterial].smoke_type == 1) {
        BrVector3Cross(&wv, &pC->collision_info->omega, &pos);
        BrVector3Scale(&tv, &pC->collision_info->velocity_car_space, WORLD_SCALE);
        BrVector3Accumulate(&wv, &tv);
        ts = -BrVector3Dot(&wv, &pC->road_normal);
        BrVector3Scale(&wvw, &pC->road_normal, ts);
        BrVector3Accumulate(&wv, &wvw);
        BrMatrix34ApplyV(&wvw, &wv, &pC->car_master_actor->t.t.mat);
        CreatePuffOfSmoke(&world_pos, &wvw, pV / 25.0f, 1.0f, 4);
    }
}

inline void C2_HOOK_FASTCALL StopSkid(tCar_spec* pC) {

    if (gLast_car_to_skid[0] == pC) {
        DRS3StopSound(gSkid_tag[0]);
    }
    if (gLast_car_to_skid[1] == pC) {
        DRS3StopSound(gSkid_tag[1]);
    }
}

// FUNCTION: CARMA2_HW 0x0041ddc0
// FUNCTION: CARMA2_SW 0x0041ddf0
// FUNCTION: CARMA2_CHEAT 0x0041e020
void C2_HOOK_FASTCALL CrashNoise(br_vector3* pForce, br_vector3* pPosition, int pMaterial) {
    // GLOBAL: CARMA2_HW 0x00679410
    // GLOBAL: CARMA2_SW 0x00673b80
    // GLOBAL: CARMA2_CHEAT 0x00680cc0
    static int crunch_tag;
    int vol;
    br_vector3 velocity;

    vol = (int)(60.0 * BrVector3Length(pForce));
    if (gCurrent_race.material_modifiers[pMaterial].crash_noise_index != -1) {
        if (vol > 255) {
            vol = 255;
        }
        if ((crunch_tag == 0 || !DRS3SoundStillPlaying(crunch_tag)) && vol > 30) {
            gLast_crunch_vol = vol;
            BrVector3Set(&velocity, 0.0f, 0.0f, 0.0f);
            crunch_tag = DRS3StartSound3D(gCar_outlet,
                gMetal_crunch_sound_id[IRandomBetween(0, REC2_ASIZE(gMetal_crunch_sound_id) - 1)],
                pPosition, &velocity, 1, vol, IRandomBetween(S3_FIXED_INT(0.75f), S3_FIXED_INT(1.25f)), S3_FIXED_INT(1));
        }
    }
}

// CrushAndDamageCar

// PointInFaceByQuiteABitActually

// DoEnvironmentSmashes

// STUB: CARMA2_HW 0x0041c1b0
// STUB: CARMA2_SW 0x0041c1e0
int C2_HOOK_FASTCALL ProcessForcesCallback(void* pArg1, float *pArg2, int pArg3) {
    NOT_IMPLEMENTED();
}

// FUNCTION: CARMA2_HW 0x0041e310
// FUNCTION: CARMA2_SW 0x0041e340
int C2_HOOK_FASTCALL ProcessJointForcesCallBack(void* pArg1, void* pArg2, void* pArg3) {

    return 0;
}

// MultiFindFloorInBoxM

// MultiRayCastOnObjects

// MultiFindFloorInBoxBU

// FUNCTION: CARMA2_HW 0x0041e340
// FUNCTION: CARMA2_SW 0x0041e370
// FUNCTION: CARMA2_CHEAT 0x0041e5a0
void C2_HOOK_FASTCALL FindFace(br_vector3* pPosition, br_vector3* pDir, br_vector3* nor, br_scalar* t, br_material** material) {

    ActorFindFace(pPosition, pDir, gTrack_actor, nor, t, material, NULL);
}

// findfloor

// FUNCTION: CARMA2_HW 0x0041e480
// FUNCTION: CARMA2_SW 0x0041e4b0
// FUNCTION: CARMA2_CHEAT 0x0041e6e0
int C2_HOOK_FASTCALL FindFloorInBoxBU(br_vector3* pPosition, br_vector3* pDirection, br_vector3* pNormal, br_scalar* pDistance, tPhysics_object* pObject) {
    br_vector3 nor2;
    br_vector3 collision_position;
    int i;
    int j;
    br_scalar dist;
    tFace_ref* face_ref;

    *pDistance = 2.f;
    i = pObject->box_face_start;
    face_ref = &gFace_list__car[i];
    for (; i < pObject->box_face_end; i++, face_ref++) {
        if (gEliminate_faces && (face_ref->flags & 0x80) != 0) {
            continue;
        }
        CheckSingleFace(face_ref, pPosition, pDirection, &nor2, &dist, &collision_position);
        if (dist < *pDistance) {
            *pDistance = dist;
            j = i;
            BrVector3Copy(pNormal, &nor2);
        }
    }
    if (*pDistance < 2.f) {
        i = gFace_list__car[j].material->identifier[0] - ('0' - 1);
        if (i >= 0 && i < 11) {
            return i;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0041e570
// FUNCTION: CARMA2_SW 0x0041e5a0
// FUNCTION: CARMA2_CHEAT 0x0041e7d0
void C2_HOOK_FASTCALL FUN_0041e570(void) {
}

// FUNCTION: CARMA2_HW 0x0041e580
// FUNCTION: CARMA2_SW 0x0041e5b0
// FUNCTION: CARMA2_CHEAT 0x0041e7e0
void C2_HOOK_FASTCALL CancelPendingCunningStunt(void) {
    gQuite_wild_end = 0;
    gQuite_wild_start = 0;
    gOn_me_wheels_start = 0;
    gWoz_upside_down_at_all = 0;
    gWild_start = 0;
}

inline void C2_HOOK_FASTCALL SetAmbientPratCam(tCar_spec* pCar) {
    br_scalar vcs_x;
    br_scalar vcs_y;
    br_scalar vcs_z;
    br_scalar abs_vcs_x;
    br_scalar abs_vcs_y;
    br_scalar abs_vcs_z;
    br_scalar abs_omega_x;
    br_scalar abs_omega_y;
    br_scalar abs_omega_z;
    tU32 the_time;
    // GLOBAL: CARMA2_HW 0x00679370
    // GLOBAL: CARMA2_SW 0x00673ae0
    // GLOBAL: CARMA2_CHEAT 0x00680c20
    static tU32 last_time_on_ground;

    if (gRace_finished) {
        return;
    }
    the_time = GetTotalTime();
    if (pCar->number_of_wheels_on_ground != 0) {
        last_time_on_ground = the_time;
    }
    vcs_x = pCar->collision_info->velocity_car_space.v[0] / 1000.0f;
    vcs_y = pCar->collision_info->velocity_car_space.v[1] / 1000.0f;
    vcs_z = pCar->collision_info->velocity_car_space.v[2] / 1000.0f;
    abs_vcs_x = (br_scalar)fabs(vcs_x);
    abs_vcs_y = (br_scalar)fabs(vcs_y);
    abs_vcs_z = (br_scalar)fabs(vcs_z);
    abs_omega_x = (br_scalar)fabs(pCar->collision_info->omega.v[0]);
    abs_omega_y = (br_scalar)fabs(pCar->collision_info->omega.v[1]);
    abs_omega_z = (br_scalar)fabs(pCar->collision_info->omega.v[2]);

    if (abs_omega_x > 4.5f || abs_omega_z > 4.5f) {
        ChangeAmbientPratcam(9);
    } else if (abs_omega_y > 4.5f) {
        ChangeAmbientPratcam(12);
    } else if (abs_omega_x > 3.0f || abs_omega_z > 3.0f) {
        ChangeAmbientPratcam(8);
    } else if (abs_omega_y > 3.0f) {
        ChangeAmbientPratcam(11);
    } else if (pCar->car_master_actor->t.t.mat.m[1][1] < 0.1f) {
        ChangeAmbientPratcam(44);
    } else if (abs_vcs_y > abs_vcs_z && abs_vcs_y > abs_vcs_x && vcs_y < -0.004f) {
        ChangeAmbientPratcam(6);
    } else if (the_time - last_time_on_ground > 500) {
        ChangeAmbientPratcam(5);
    } else if (abs_vcs_x > abs_vcs_z && vcs_x > 0.001f) {
        ChangeAmbientPratcam(26);
    } else if (abs_vcs_x > abs_vcs_z && vcs_x < -0.001f) {
        ChangeAmbientPratcam(25);
    } else if (abs_omega_x > 1.5f || abs_omega_z > 1.5f) {
        ChangeAmbientPratcam(7);
    } else if (abs_omega_y > 1.5f) {
        ChangeAmbientPratcam(10);
    } else if (abs_vcs_z > 0.01f) {
        ChangeAmbientPratcam(3);
    } else if (abs_vcs_z > 0.004f) {
        ChangeAmbientPratcam(2);
    } else if (abs_vcs_z > 0.0015f) {
        ChangeAmbientPratcam(1);
    } else {
        ChangeAmbientPratcam(0);
    }
}

void C2_HOOK_FASTCALL SetTextureBits(tCar_spec* pCar) {
    pCar->field_0x18cc = 0;
    if (pCar->keys.brake || (pCar->brake_force != 0.f && (float)fabs(pCar->collision_info->velocity_car_space.v[2]) > 1.0 / (2000.0 * WORLD_SCALE_D))) {
        pCar->field_0x18cc |= 0x4;
    }
    if (pCar->gear < 0 || (!(pCar != NULL && pCar->driver == eDriver_local_human) && pCar->collision_info->velocity_car_space.v[2] > 0.0f)) {
        pCar->field_0x18cc |= 0x8;
    }
}

// FUNCTION: CARMA2_HW 0x0041e5a0
// FUNCTION: CARMA2_SW 0x0041e5d0
// FUNCTION: CARMA2_CHEAT 0x0041e800
void C2_HOOK_FASTCALL MungeSomeOtherCarGraphics(tU32 pFrame_period) {
    int i;
    tCar_spec* car;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tCar_spec, gear, 0x135c);

    for (i = 0; i < gNum_active_cars; i++) {
        car = gActive_car_list[i];
        if (car->car_master_actor->render_style != BR_RSTYLE_NONE && !gAction_replay_mode) {
            SetTextureBits(car);
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0041e660
// FUNCTION: CARMA2_SW 0x0041e690
// FUNCTION: CARMA2_CHEAT 0x0041e8c0
void C2_HOOK_FASTCALL MungeCarGraphics(tU32 pFrame_period) {
    tU32 the_time;
    int car;
    int cat;

    if (gNet_mode != eNet_mode_none
            && gCurrent_net_game->type == eNet_game_type_foxy
            && gThis_net_player_index == gIt_or_fox) {
        gProgram_state.current_car.power_up_levels[1] = 0;
    }
    SetAmbientPratCam(&gProgram_state.current_car);

    the_time = PDGetTotalTime();
    for (cat = eVehicle_self; cat <= eVehicle_net_player; cat++) {
        int car_count;

        if (cat == eVehicle_self) {
            car_count = 1;
        } else {
            car_count = GetCarCount(cat);
        }
        for (car = 0; car < car_count; car++) {
            tCar_spec* the_car;

            if (cat == eVehicle_self) {
                the_car = &gProgram_state.current_car;
            } else {
                the_car = GetCarSpec(cat, car);
            }
            if (!(the_car != NULL && the_car->driver == eDriver_local_human) && PointOutOfSight(&the_car->pos, gYon_squared)) {
                the_car->car_master_actor->render_style = BR_RSTYLE_NONE;
            } else {
                the_car->car_master_actor->render_style = BR_RSTYLE_DEFAULT;
            }
        }
    }
    if (!(gCar_to_view != NULL && gCar_to_view->driver == eDriver_oppo)) {
        gCar_to_view->car_master_actor->render_style = BR_RSTYLE_DEFAULT;
    }

    for (car = 0; car < gNum_active_cars; car++) {
        tCar_spec* the_car;

        the_car = gActive_car_list[car];
        if (the_car->car_master_actor->render_style != BR_RSTYLE_NONE && the_car != NULL && the_car->driver >= eDriver_oppo) {
            br_scalar car_x;
            br_scalar car_z;
            int oily_count;
            int i;

            the_car->shadow_intersection_flags = 0;
            car_x = the_car->car_master_actor->t.t.translate.t.v[0];
            car_z = the_car->car_master_actor->t.t.translate.t.v[2];
            oily_count = GetOilSpillCount();

            for (i = 0; i < oily_count; i++) {
                br_actor* oily_actor;
                br_scalar oily_size;

                GetOilSpillDetails(i, &oily_actor, &oily_size);
                if (oily_actor != NULL) {
                    br_scalar car_radius;

                    car_radius = the_car->collision_info->shape->common.bb.max.v[2] / WORLD_SCALE * 1.5f;
                    if (oily_actor->t.t.translate.t.v[0] - oily_size < car_x + car_radius
                            && oily_actor->t.t.translate.t.v[0] + oily_size > car_x - car_radius
                            && oily_actor->t.t.translate.t.v[2] - oily_size < car_z + car_radius
                            && oily_actor->t.t.translate.t.v[2] + oily_size > car_z - car_radius) {
                        the_car->shadow_intersection_flags |= 1 << i;
                    }
                }
            }
            if (the_car->driver < eDriver_net_human && (!gAction_replay_mode || !ARReplayIsReallyPaused())) {
                if (gCountdown) {
                    float sine_angle;
                    float raw_revs;
                    float rev_reducer;

                    sine_angle = FRandomBetween(0.4f, 1.6f) * ((float)GetTotalTime() / ((float)gCountdown * 100.0f));
                    sine_angle = frac(sine_angle) * 360.0f;
                    sine_angle = FastScalarSin((int)sine_angle);
                    raw_revs = the_car->red_line * (float)fabs(sine_angle);
                    rev_reducer = (11.0f - (float)(gCountdown)) / 10.0f;
                    the_car->revs = rev_reducer * raw_revs;
                } else {
                    the_car->revs = (the_car->speedo_speed / 0.003f - (float)(int)(the_car->speedo_speed / 0.003))
                                    * (float)(the_car->red_line - 800)
                                    + 800.0f;
                }
            }
            for (i = 0; i < the_car->number_of_steerable_wheels; i++) {
                ControlBoundFunkGroove(the_car->steering_ref[i], the_car->steering_angle);
            }
            for (i = 0; i < REC2_ASIZE(the_car->rf_sus_ref); i++) {
                ControlBoundFunkGroove(the_car->rf_sus_ref[i], the_car->rf_sus_position);
                if (i & 0x1) {
                    ControlBoundFunkGroove(the_car->lf_sus_ref[i], -the_car->lf_sus_position);
                } else {
                    ControlBoundFunkGroove(the_car->lf_sus_ref[i], the_car->lf_sus_position);
                }
            }
            for (i = 0; i < REC2_ASIZE(the_car->rr_sus_ref); i++) {
                ControlBoundFunkGroove(the_car->rr_sus_ref[i], the_car->rr_sus_position);
                if (i & 0x1) {
                    ControlBoundFunkGroove(the_car->lr_sus_ref[i], -the_car->lr_sus_position);
                } else {
                    ControlBoundFunkGroove(the_car->lr_sus_ref[i], the_car->lr_sus_position);
                }
            }
            if (!gAction_replay_mode || !ARReplayIsReallyPaused()) {
                float wheel_speed;

                wheel_speed = -(the_car->speedo_speed / the_car->non_driven_wheels_circum * (float)gFrame_period);
                if (gAction_replay_mode && ARGetReplayDirection() < 0) {
                    wheel_speed = -wheel_speed;
                }
                ControlBoundFunkGroovePlus(the_car->non_driven_wheels_spin_ref_1, wheel_speed);
                ControlBoundFunkGroovePlus(the_car->non_driven_wheels_spin_ref_2, wheel_speed);
                ControlBoundFunkGroovePlus(the_car->non_driven_wheels_spin_ref_3, wheel_speed);
                ControlBoundFunkGroovePlus(the_car->non_driven_wheels_spin_ref_4, wheel_speed);
                if (the_car->driver >= eDriver_net_human) {
                    if (the_car->gear != 0) {
                        wheel_speed = -(the_car->revs
                                        * the_car->speed_revs_ratio
                                        * (float)the_car->gear
                                        * (float)gFrame_period
                                        / (1000.0f * WORLD_SCALE))
                                        / the_car->driven_wheels_circum;
                    } else if (the_car->keys.brake) {
                        wheel_speed = 0.0;
                    } else {
                        wheel_speed = -(the_car->speedo_speed / the_car->driven_wheels_circum * (float)gFrame_period);
                    }
                    if (gAction_replay_mode && ARGetReplayDirection() < 0) {
                        wheel_speed = -wheel_speed;
                    }
                }
                ControlBoundFunkGroovePlus(the_car->driven_wheels_spin_ref_1, wheel_speed);
                ControlBoundFunkGroovePlus(the_car->driven_wheels_spin_ref_2, wheel_speed);
                ControlBoundFunkGroovePlus(the_car->driven_wheels_spin_ref_3, wheel_speed);
                ControlBoundFunkGroovePlus(the_car->driven_wheels_spin_ref_4, wheel_speed);
            }
            if (!gAction_replay_mode) {
                if (the_car->driver == eDriver_local_human && the_car->collision_info->M < 5.0f) {
                    br_scalar abs_omega_x;
                    br_scalar abs_omega_y;
                    br_scalar abs_omega_z;
                    int spinning_wildly;

                    abs_omega_x = (br_scalar)(fabs(the_car->collision_info->omega.v[0]) * ((WORLD_SCALE * WORLD_SCALE * the_car->collision_info->I.v[0] + 3.30) / 2.0));
                    abs_omega_y = (br_scalar)(fabs(the_car->collision_info->omega.v[1]) * ((WORLD_SCALE * WORLD_SCALE * the_car->collision_info->I.v[1] + 3.57) / 2.0));
                    abs_omega_z = (br_scalar)(fabs(the_car->collision_info->omega.v[2]) * ((WORLD_SCALE * WORLD_SCALE * the_car->collision_info->I.v[2] + 0.44) / 2.0));
                    spinning_wildly = abs_omega_x > 26.4f || abs_omega_y > 49.98f || abs_omega_z > 3.52f;
                    if (spinning_wildly && the_time - gLast_cunning_stunt > 10000) {
                        if (gWild_start == 0
                                || (the_car->collision_info->last_special_volume != NULL && the_car->collision_info->last_special_volume->gravity_multiplier != 1.0)) {
                            gWild_start = the_time;
                        } else if (the_time - gWild_start >= 500) {
                            DoFancyHeadup(18);
                            EarnCredits(gCunning_stunt_bonus[gProgram_state.skill_level]);
                            gLast_cunning_stunt = the_time;
                            gOn_me_wheels_start = 0;
                            gQuite_wild_end = 0;
                            gQuite_wild_start = 0;
                            gWoz_upside_down_at_all = 0;
                        }
                    } else {
                        int spinning_mildly;

                        gWild_start = 0;
                        spinning_mildly = abs_omega_x > 1.65f || abs_omega_z > 0.22f;
                        if (the_car->number_of_wheels_on_ground > 3) {
                            if (gQuite_wild_end == 0) {
                                gQuite_wild_end = the_time;
                            }
                            if (gQuite_wild_start == 0
                                    || the_time - gLast_cunning_stunt <= 10000) {
                                gWild_start = 0;
                            } else if (gQuite_wild_end - gQuite_wild_start >= 2000
                                    && gWoz_upside_down_at_all >= gQuite_wild_start
                                    && gWoz_upside_down_at_all <= gQuite_wild_end) {

                                if (gOn_me_wheels_start == 0) {
                                    if (the_time - gQuite_wild_end < 300) {
                                        gOn_me_wheels_start = the_time;
                                        gWild_start = 0;
                                    }
                                } else if (the_time - gOn_me_wheels_start > 500
                                        && !(the_car->collision_info->last_special_volume != NULL && the_car->collision_info->last_special_volume->gravity_multiplier != 1.0)) {
                                    DoFancyHeadup(18);
                                    EarnCredits(gCunning_stunt_bonus[gProgram_state.skill_level]);
                                    gLast_cunning_stunt = PDGetTotalTime();
                                    gQuite_wild_start = 0;
                                    gQuite_wild_end = 0;
                                    gOn_me_wheels_start = 0;
                                    gWoz_upside_down_at_all = 0;
                                } else {
                                    gWild_start = 0;
                                }
                            }
                        } else {
                            gOn_me_wheels_start = 0;
                            if (the_car->number_of_wheels_on_ground == 0 && spinning_mildly) {
                                if (gQuite_wild_start == 0) {
                                    gQuite_wild_start = the_time;
                                }
                                if (the_car->car_master_actor->t.t.mat.m[1][1] < -0.8f) {
                                    gWoz_upside_down_at_all = the_time;
                                }
                            } else {
                                gQuite_wild_end = the_time;
                            }
                        }
                    }
                }
            } else {
                MungeSpecialVolume(the_car->collision_info);
            }
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x0041f110
// FUNCTION: CARMA2_SW 0x0041f140
// FUNCTION: CARMA2_CHEAT 0x0041f370
void C2_HOOK_FASTCALL DoLODCarModels(void) {
    int i;
    int j;
    tCar_spec* car;
    float level;
    float factor;

    C2_HOOK_BUG_ON(REC2_ASIZE(gCar_simplification_factor) != 2);
    C2_HOOK_BUG_ON(REC2_ASIZE(gCar_simplification_factor[0]) != 5);

    for (i = 0; i < gNum_active_cars; i++) {
        car = gActive_car_list[i];
        if (car != NULL && car->driver > eDriver_oppo - 1 && car->car_master_actor->render_style != BR_RSTYLE_NONE) {
            level = Vector3DistanceSquared(&car->car_master_actor->t.t.translate.t, (br_vector3*)gCamera_to_world.m[3]);
            factor = gCar_simplification_factor[gGraf_spec_index][gCar_simplification_level];
            if (!(factor >= 0.001f)) {
                level = BR_SCALAR_MAX;
            } else {
                level /= factor;
            }
#ifdef REC2_SW
            if (gNet_mode != eNet_mode_none && (gNet_players[gIt_or_fox].car == car || NetPlayerFromCar(car)->field_0x80 != 0)) {
                level = 0.0f;
            }
#endif
            for (j = car->count_detail_levels - 1; j > 0; j--) {
                if (level > car->detail_levels[j]) {
                    break;
                }
            }
            if (j > 0) {
                int variant;

                variant = j;
                DRActorEnumRecurse(car->car_model_actor, SwitchCarModel, &variant);
                car->field_0xe18 = variant;
            } else if (!gAction_replay_mode && car->use_shell_model && car->shell_model != NULL) {
                DRActorEnumRecurse(car->car_model_actor, TurnOffNonGroovers, NULL);
                car->car_model_actor->type = BR_ACTOR_MODEL;
                car->car_model_actor->model = car->shell_model;
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x0041f280
// FUNCTION: CARMA2_SW 0x0041f300
// FUNCTION: CARMA2_CHEAT 0x0041f4e0
intptr_t C2_HOOK_CDECL TurnOffNonGroovers(br_actor* pActor, void* pData) {
    tUser_crush_data* crush_data = pActor->user;

    (void)pData;
    if (crush_data != NULL && crush_data->groove == NULL) {
        pActor->type = BR_ACTOR_NONE;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0041f2a0
// FUNCTION: CARMA2_SW 0x0041f320
// FUNCTION: CARMA2_CHEAT 0x0041f500
void C2_HOOK_FASTCALL DoComplexCarModels(void) {
    int i;
    tCar_spec* car;

    for (i = 0; i < gNum_active_cars; i++) {
        car = gActive_car_list[i];
        if (car != NULL && car->driver > 5) {
            SwitchCarModels(car, 0);
        }
    }
}

// FUNCTION: CARMA2_HW 0x0041f300
// FUNCTION: CARMA2_SW 0x0041f380
// FUNCTION: CARMA2_CHEAT 0x0041f560
void C2_HOOK_FASTCALL ResetCarScreens(void) {
    int cat;
    int car_count;
    int i;
    tCar_spec* the_car;

    for (cat = eVehicle_self; cat <= eVehicle_rozzer; cat++) {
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
            the_car->collision_info->last_special_volume = NULL;
        }
    }
    MungeCarGraphics(gFrame_period);
}

// FUNCTION: CARMA2_HW 0x0041f360
// FUNCTION: CARMA2_SW 0x0041f3e0
// FUNCTION: CARMA2_CHEAT 0x0041f5c0
void C2_HOOK_FASTCALL ToggleCarToCarCollisions(void) {

    gCar_car_collisions = !gCar_car_collisions;
    if (gCar_car_collisions) {
        NewTextHeadupSlot(4, 0, 3000, -4, "Car Car Collisions");
    } else {
        NewTextHeadupSlot(4, 0, 3000, -4, "Ghost Cars");
    }
}

// FUNCTION: CARMA2_HW 0x0041f3b0
// FUNCTION: CARMA2_SW 0x0041f430
// FUNCTION: CARMA2_CHEAT 0x0041f610
void C2_HOOK_FASTCALL SwapCar(void) {
}

// FUNCTION: CARMA2_HW 0x0041f3c0
// FUNCTION: CARMA2_SW 0x0041f440
// FUNCTION: CARMA2_CHEAT 0x0041f620
void C2_HOOK_FASTCALL AdjustDownForce(void) {
    char s[100];
    tCar_spec* c;

    c = gCar_to_view;
    c->downforce_to_weight += 50.0f;
    if (c->downforce_to_weight > 2000.0f) {
        c->downforce_to_weight = 50.0f;
    }
    if (c->downforce_to_weight > 300.0f) {
        c->downforce_to_weight = 2000.0f;
    }
    sprintf(s, "DownForceSpeed %f", c->downforce_to_weight);
    NewTextHeadupSlot(4, 0, 1500, -4, s);
}

// FUNCTION: CARMA2_HW 0x0041f450
// FUNCTION: CARMA2_SW 0x0041f4d0
// FUNCTION: CARMA2_CHEAT 0x0041f6b0
void C2_HOOK_FASTCALL FreezeMechanics(void) {

    gFreeze_mechanics = !gFreeze_mechanics;
    if (gFreeze_mechanics) {
        NewTextHeadupSlot(4, 0, 3000, -4, "Mechanics Frozen");
    } else {
        NewTextHeadupSlot(4, 0, 3000, -4, "Thawed Mechanics");
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x0041f4f0
// STUB: CARMA2_SW 0x0041f570
// STUB: CARMA2_CHEAT 0x0041f750
void C2_HOOK_FASTCALL FlyCar(tCar_spec* pCar, float pDelta_time) {
    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x0041fbe0
// FUNCTION: CARMA2_SW 0x0041fc60
// FUNCTION: CARMA2_CHEAT 0x0041fe40
float C2_HOOK_FASTCALL GetCarOverallBoundsMinY(const tCar_spec* pCar_spec) {
    float rear;
    float rear_susp;
    float rear_min;
    float front_min;
    float min_value;

    rear = pCar_spec->wpos[0].v[1];
    rear_susp = pCar_spec->susp_height[0];
    rear_min = rear - rear_susp;
    front_min = pCar_spec->wpos[2].v[1] - pCar_spec->susp_height[1];

    rear_min = rear_min / WORLD_SCALE;
    front_min = front_min / WORLD_SCALE;
    min_value = pCar_spec->collision_info->bb1.min.v[1];

    if (rear_min < front_min && rear_min < min_value) {
        return rear_min;
    }
    if (front_min < min_value) {
        return front_min;
    }
    return min_value;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x0041fc60
// FUNCTION: CARMA2_SW 0x0041fce0
// FUNCTION: CARMA2_CHEAT 0x0041fec0
void C2_HOOK_FASTCALL SetCarSuspGiveAndHeight(tCar_spec* pCar, float pFront_give_factor, float pRear_give_factor, float pDamping_factor, float pExtra_front_height, float pExtra_rear_height) {
    float ratio;
    float temp;
    float damping;

    pFront_give_factor = pCar->susp_give * pFront_give_factor * WORLD_SCALE;
    pRear_give_factor = pCar->steerable_suspension_give * pRear_give_factor * WORLD_SCALE;
    damping = pCar->damping * pDamping_factor;
    ratio = (float)fabs((pCar->wpos[0].v[2] - pCar->centre_of_mass_world_scale.v[2]) / (pCar->wpos[2].v[2] - pCar->centre_of_mass_world_scale.v[2]));
    temp = (float)(ratio + 1.0);
    pCar->sk[0] = (pCar->collision_info->M / temp) * 5.0f / pRear_give_factor;
    pCar->sb[0] = (pCar->collision_info->M / temp) * (br_scalar)sqrt(5.0) / (br_scalar)sqrt(pRear_give_factor);
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'float ', possible loss of data
#endif
    temp = 1.0 + 1.0 / ratio;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
    pCar->sk[1] = (pCar->collision_info->M / temp) * 5.0f / pFront_give_factor;
    pCar->sb[1] = (pCar->collision_info->M / temp) * (br_scalar)sqrt(5.0) / (br_scalar)sqrt(pFront_give_factor);
    pCar->sb[0] *= damping;
    pCar->sb[1] *= damping;
    pCar->susp_height[0] = pExtra_rear_height + (pCar->ride_height + pRear_give_factor);
    pCar->susp_height[1] = pExtra_front_height + (pCar->ride_height + pFront_give_factor);
    pCar->collision_info->bb2.min.v[1] = GetCarOverallBoundsMinY(pCar);
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x0041fe50
// FUNCTION: CARMA2_SW 0x0041fed0
// FUNCTION: CARMA2_CHEAT 0x004200b0
int C2_HOOK_FASTCALL TestForCarInSensiblePlace(tCar_spec* pCar_spec, br_vector3* pVec3) {
    int r;

    if (!gProgram_state.racing) {
        return 1;
    }
    gTesting_car_for_sensible_place = 1;
    r = TestForObjectInSensiblePlace(pCar_spec->collision_info,
        gPHIL_list_collision_infos,
        pVec3,
        &gWorld_callbacks);
    gTesting_car_for_sensible_place = 0;
    return r;
}

// FUNCTION: CARMA2_HW 0x0041ff00
// FUNCTION: CARMA2_SW 0x0041ff80
// FUNCTION: CARMA2_CHEAT 0x00420160
tNon_car_spec* C2_HOOK_FASTCALL PullActorFromWorld(br_actor* pActor) {
    if (!gPHIL_doing_physics && !gTesting_car_for_sensible_place) {
        return NULL;
    } else {
        return DoPullActorFromWorld(pActor);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x0041ff20
// STUB: CARMA2_SW 0x0041ffa0
// STUB: CARMA2_CHEAT 0x00420180
tNon_car_spec* C2_HOOK_FASTCALL DoPullActorFromWorld(br_actor* pActor) {
    NOT_IMPLEMENTED();
    return NULL;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x004207a0
// FUNCTION: CARMA2_SW 0x00420820
// FUNCTION: CARMA2_CHEAT 0x00420a00
int C2_HOOK_FASTCALL PipeNonCarObject(tPhysics_object* pObject, void* pContext) {
    tNon_car_spec* non_car;

    if (!pObject->disable_move_rotate && pObject->actor != NULL && pObject->actor->type_data != NULL) {
        non_car = pObject->actor->type_data;
        AddNonCarToPipingSession((tU16)non_car->car_ID, pObject->actor);
    }
    non_car = pObject->owner;
    non_car->field_0xfc = pObject->disable_move_rotate;
    return 0;
}

inline void C2_HOOK_FASTCALL PipeNonCars(void) {
    int i;

    ARStartPipingSession(ePipe_chunk_non_car);
    for (i = 0; i < gNum_active_non_cars; i++) {
        if (gActive_non_car_list[i]->car_ID != -1) {
            PhysicsObjectRecurse(gActive_non_car_list[i]->collision_info, PipeNonCarObject, NULL);
        }
    }
    AREndPipingSession();
}

// FUNCTION: CARMA2_HW 0x004203c0
// FUNCTION: CARMA2_SW 0x00420440
// FUNCTION: CARMA2_CHEAT 0x00420620
void C2_HOOK_FASTCALL CheckForDeAttachmentOfNonCars(tU32 pTime) {
    // GLOBAL: CARMA2_HW 0x00679418
    // GLOBAL: CARMA2_SW 0x00673b88
    // GLOBAL: CARMA2_CHEAT 0x00680cc8
    static tU32 total_time;
    int new_count;
    int i;
    int j;
    int drop;
    tNon_car_spec* non_car;
    tCar_spec* car;
    br_actor* non_car_actor;
    br_actor* parent;
    br_matrix34 mat;
    br_bounds3 bb;
    br_vector3 tv;
    tU8 col_x;
    tU8 col_z;

    new_count = 0;
    if (gNum_active_non_cars == 0) {
        return;
    }
    PipeNonCars();
    total_time += pTime;
    if (total_time < 1000) {
        return;
    }
    total_time = 0;
    for (i = 0; i < gNum_active_non_cars; i++) {
        non_car = gActive_non_car_list[i];
        if (gMin_world_y - 10.0f > non_car->car_master_actor->t.t.translate.t.v[1]) {
            non_car->collision_info->disable_move_rotate = 1;
        }
        if (TestForNan(&non_car->car_master_actor->t.t.translate.t.v[1])) {
            BrVector3Set(&non_car->collision_info->omega, 0.0f, 0.0f, 0.0f);
            BrMatrix34Identity(&non_car->car_master_actor->t.t.mat);
            BrVector3Set(&non_car->car_master_actor->t.t.translate.t, 2000.0f, 0.0f, 0.0f);
            non_car->collision_info->disable_move_rotate = 1;
        }
        non_car_actor = non_car->car_master_actor;
        gActive_non_car_list[new_count] = gActive_non_car_list[i];
        if (non_car->collision_info->disable_move_rotate && non_car->driver == eDriver_4) {
            drop = 1;
            for (j = 0; j < gNum_cars_and_non_cars; j++) {
                car = gActive_car_list[j];
                if ((tNon_car_spec*)car != non_car && !car->collision_info->disable_move_rotate) {
                    BrMatrix34Mul(&mat, &non_car_actor->t.t.mat, &car->collision_info->field_0x144);
                    GetNewBoundingBox(&bb, &non_car_actor->model->bounds, &mat);
                    if (bb.min.v[0] <= car->collision_info->field_0x124.max.v[0]
                            && bb.min.v[1] <= car->collision_info->field_0x124.max.v[1]
                            && bb.min.v[2] <= car->collision_info->field_0x124.max.v[2]
                            && bb.max.v[0] >= car->collision_info->field_0x124.min.v[0]
                            && bb.max.v[1] >= car->collision_info->field_0x124.min.v[1]
                            && bb.max.v[2] >= car->collision_info->field_0x124.min.v[2]) {
                        drop = 0;
                        break;
                    }
                }
            }
            if (drop) {
                if (non_car->flags & 0x10000) {
                    BrVector3Sub(&tv, &non_car->collision_info->field_0x17c, (br_vector3*)non_car->collision_info->transform_matrix.m[3]);
                    if (BrVector3LengthSquared(&tv) > REC2_SQR(0.005f)) {
                        drop = 0;
                    } else {
                        BrVector3Copy((br_vector3*)non_car->collision_info->transform_matrix.m[3], &non_car->collision_info->field_0x17c);
                    }
                }
                if (drop && (tCar_spec*)non_car != gCar_to_view) {
                    BrActorRemove(non_car_actor);
                    ClearSplashes(non_car->collision_info);
                    new_count -= 1;
                    non_car->driver = eDriver_non_car_unused_slot;
                    if (non_car->car_ID != -1) {
                        XZToColumnXZ(&col_x, &col_z, non_car_actor->t.t.mat.m[3][0], non_car_actor->t.t.mat.m[3][2], &gProgram_state.track_spec);
                        parent = gTrack_actor;
                        if (gProgram_state.track_spec.columns[col_z][col_x].actor_0x0 != NULL) {
                            parent = gProgram_state.track_spec.columns[col_z][col_x].actor_0x0;
                        }
                        BrActorAdd(parent, non_car_actor);
                    } else if (gAdditional_actors != NULL) {
                        BrActorAdd(gAdditional_actors, non_car_actor);
                    }
                    non_car_actor->type_data = NULL;
                    PHILRemoveObject(non_car->collision_info);
                }
            }
        }
        new_count += 1;
    }
    gNum_active_non_cars = new_count;
}

// FUNCTION: CARMA2_HW 0x004207e0
// FUNCTION: CARMA2_SW 0x00420860
// FUNCTION: CARMA2_CHEAT 0x00420a40
void C2_HOOK_FASTCALL AdjustNonCar(br_actor* pActor, const br_matrix34* pMatrix) {
    tU8 column_x;
    tU8 column_z;
    br_actor* parent;

    BrMatrix34Copy(&pActor->t.t.mat, pMatrix);
    if (pActor->parent == gNon_track_actor) {
        return;
    }
    XZToColumnXZ(&column_x, &column_z, pActor->t.t.mat.m[3][0], pActor->t.t.mat.m[3][2], &gProgram_state.track_spec);
    parent = gProgram_state.track_spec.columns[column_z][column_x].actor_0x0;
    if (parent != pActor->parent && parent != NULL) {
        BrActorRemove(pActor);
        BrActorAdd(gProgram_state.track_spec.columns[column_z][column_x].actor_0x0, pActor);
    }
}

// FUNCTION: CARMA2_HW 0x00420880
// FUNCTION: CARMA2_SW 0x00420900
// FUNCTION: CARMA2_CHEAT 0x00420ae0
int C2_HOOK_FASTCALL GetPrecalculatedFacesUnderCar(tCar_spec* pCar, tFace_ref** pFace_refs) {

    if (pCar->collision_info->box_face_ref != gFace_num__car) {
        if (pCar->collision_info->box_face_ref != gFace_num__car - 1 || pCar->collision_info->box_face_start <= gFace_count) {
            return 0;
        }
    }
    *pFace_refs = &gFace_list__car[pCar->collision_info->box_face_start];
    return pCar->collision_info->box_face_end - pCar->collision_info->box_face_start;
}

// FUNCTION: CARMA2_HW 0x004208f0
// FUNCTION: CARMA2_SW 0x00420970
// FUNCTION: CARMA2_CHEAT 0x00420b50
void C2_HOOK_FASTCALL TurnOnNonCar(int pIndex) {
    gProgram_state.track_spec.non_car_list[pIndex]->render_style = BR_RSTYLE_FACES;
}

// FUNCTION: CARMA2_HW 0x00420900
// FUNCTION: CARMA2_SW 0x00420980
// FUNCTION: CARMA2_CHEAT 0x00420b60
void C2_HOOK_FASTCALL TurnOffNonCar(int pIndex) {
    gProgram_state.track_spec.non_car_list[pIndex]->render_style = BR_RSTYLE_NONE;
}
