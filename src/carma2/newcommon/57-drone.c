/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "57-drone.h"

#include "00-car.h"

#include "05-drmem.h"
#include "08-loading1.h"
#include "10-loading2.h"
#include "15-displays.h"
#include "23-piping.h"
#include "28-world3.h"
#include "30-opponent.h"
#include "32-spark.h"
#include "34-finteray.h"
#include "41-utility.h"
#include "49-physics.h"
#include "52-errors.h"
#include "56-aiworld.h"
#include "60-phil.h"
#include "70-packfile.h"
#include "c2_stdio.h"
#include "c2_string.h"
#include "globvars.h"
#include "globvrpb.h"
#include "platform.h"
#include "rec2_macros.h"

#include <math.h>

// GLOBAL: CARMA2_HW 0x00594780
// GLOBAL: CARMA2_SW 0x0058f6e0
// GLOBAL: CARMA2_CHEAT 0x0059b0d8
const char* gGroove_funk_type_names[3] = {
    "spinnyGroove",
    "steeringGroove",
    "spinnyFunk",
};

// GLOBAL: CARMA2_HW 0x00594790
// GLOBAL: CARMA2_SW 0x0058f6f0
// GLOBAL: CARMA2_CHEAT 0x0059b0e8
const char* gAxis_names[3] = {
    "x",
    "y",
    "z",
};

// GLOBAL: CARMA2_HW 0x005947a0
// GLOBAL: CARMA2_SW 0x0058f700
// GLOBAL: CARMA2_CHEAT 0x0059b0f8
const char* gFunk_speed_control_names[2] = {
    "controlled",
    "dronespeed",
};

// GLOBAL: CARMA2_HW 0x005947a8
// GLOBAL: CARMA2_SW 0x0058f708
// GLOBAL: CARMA2_CHEAT 0x0059b100
const char* gReverseness_type_names[2] = {
    "forward",
    "reverse",
};

// GLOBAL: CARMA2_HW 0x00594770
// GLOBAL: CARMA2_SW 0x0058f6d0
// GLOBAL: CARMA2_CHEAT 0x0059b0c8
const char* gDrone_type_names[4] = {
    "CAR",
    "PLANE",
    "TRAIN",
    "CHOPPER",
};

// GLOBAL: CARMA2_HW 0x006820b8
// GLOBAL: CARMA2_SW 0x0067c7f8
// GLOBAL: CARMA2_CHEAT 0x00689960
int gDrones_unmodified;

// GLOBAL: CARMA2_HW 0x006820c0
// GLOBAL: CARMA2_SW 0x0067c800
// GLOBAL: CARMA2_CHEAT 0x00689968
br_vector3 gRender_bounds_centre;

// GLOBAL: CARMA2_HW 0x006820d0
// GLOBAL: CARMA2_SW 0x0067c810
// GLOBAL: CARMA2_CHEAT 0x00689978
int gCount_drones;

// GLOBAL: CARMA2_HW 0x006820d4
// GLOBAL: CARMA2_SW 0x0067c814
// GLOBAL: CARMA2_CHEAT 0x0068997c
undefined4 gDAT_006820d4;

// GLOBAL: CARMA2_HW 0x00682178
// GLOBAL: CARMA2_SW 0x0067c8b8
// GLOBAL: CARMA2_CHEAT 0x00689a20
tDrone_form gDrone_forms[64];

// GLOBAL: CARMA2_HW 0x0068450c
// GLOBAL: CARMA2_SW 0x0067ec4c
// GLOBAL: CARMA2_CHEAT 0x0068bdb4
int gCount_drone_forms;

// GLOBAL: CARMA2_HW 0x00684510
// GLOBAL: CARMA2_SW 0x0067ec50
// GLOBAL: CARMA2_CHEAT 0x0068bdb8
int gCount_drone_path_nodes;

// GLOBAL: CARMA2_HW 0x006844f8
// GLOBAL: CARMA2_SW 0x0067ec38
// GLOBAL: CARMA2_CHEAT 0x0068bda0
int gCurrent_selected_drone;

// GLOBAL: CARMA2_HW 0x006844fc
// GLOBAL: CARMA2_SW 0x0067ec3c
// GLOBAL: CARMA2_CHEAT 0x0068bda4
undefined4 gDAT_006844fc;

// GLOBAL: CARMA2_HW 0x00684504
// GLOBAL: CARMA2_SW 0x0067ec44
// GLOBAL: CARMA2_CHEAT 0x0068bdac
tDrone_spec* gDrone_specs;

// GLOBAL: CARMA2_HW 0x00684508
// GLOBAL: CARMA2_SW 0x0067ec48
// GLOBAL: CARMA2_CHEAT 0x0068bdb0
tDrone_path_node* gDrone_path_nodes;

// GLOBAL: CARMA2_HW 0x0068451c
// GLOBAL: CARMA2_SW 0x0067ec5c
// GLOBAL: CARMA2_CHEAT 0x0068bdc4
br_model* gStatic_drone_path_model;

// GLOBAL: CARMA2_HW 0x00684520
// GLOBAL: CARMA2_SW 0x0067ec60
// GLOBAL: CARMA2_CHEAT 0x0068bdc8
br_model* gElasticatey_drone_path_model;

/* FIXME: name is a guess */
// GLOBAL: CARMA2_HW 0x00684524
// GLOBAL: CARMA2_SW 0x0067ec64
// GLOBAL: CARMA2_CHEAT 0x0068bdcc
br_actor* gStatic_drone_path_model_actor;

// GLOBAL: CARMA2_HW 0x00684528
// GLOBAL: CARMA2_SW 0x0067ec68
// GLOBAL: CARMA2_CHEAT 0x0068bdd0
br_actor* gDrone_path_model_actor;

// GLOBAL: CARMA2_HW 0x00684530
// GLOBAL: CARMA2_SW 0x0067ec70
// GLOBAL: CARMA2_CHEAT 0x0068bdd8
int gDrone_paths_elasticating;

/* FIXME: name is a guess */
// GLOBAL: CARMA2_HW 0x00684538
// GLOBAL: CARMA2_SW 0x0067ec78
// GLOBAL: CARMA2_CHEAT 0x0068bde0
int gStatic_drone_path_model_max_vertices;

// GLOBAL: CARMA2_HW 0x0068453c
// GLOBAL: CARMA2_SW 0x0067ec7c
// GLOBAL: CARMA2_CHEAT 0x0068bde4
int gStatic_drone_path_model_max_faces;

// GLOBAL: CARMA2_HW 0x00594750
// GLOBAL: CARMA2_SW 0x0058f6b0
// GLOBAL: CARMA2_CHEAT 0x0059b0a8
tDrone_form_within_processing_distance_cbfn* gDrone_form_within_processing_distance_functions[4] = {
    DroneCarWithinProcessingDistance,
    DronePlaneWithinProcessingDistance,
    DroneTrainWithinProcessingDistance,
    DronePlaneWithinProcessingDistance,
};

// GLOBAL: CARMA2_HW 0x00594760
// GLOBAL: CARMA2_SW 0x0058f6c0
// GLOBAL: CARMA2_CHEAT 0x0059b0b8
tDrone_form_within_rendering_distance_cbfn* gDrone_form_within_rendering_distance_functions[4] = {
    DroneCarWithinRenderingDistance,
    DronePlaneWithinRenderingDistance,
    DroneTrainWithinRenderingDistance,
    DronePlaneWithinRenderingDistance,
};

// GLOBAL: CARMA2_HW 0x005947b0
// GLOBAL: CARMA2_SW 0x0058f710
// GLOBAL: CARMA2_CHEAT 0x0059b108
int gSelected_drone_path_node_index = -1;

// GLOBAL: CARMA2_HW 0x005947b4
// GLOBAL: CARMA2_SW 0x0058f714
// GLOBAL: CARMA2_CHEAT 0x0059b10c
int gSelected_edit_drone_path = -1;

// GLOBAL: CARMA2_HW 0x005947b8
// GLOBAL: CARMA2_SW 0x0058f718
// GLOBAL: CARMA2_CHEAT 0x0059b110
int gSelected_drone_path_index = -1;

// GLOBAL: CARMA2_HW 0x006820cc
// GLOBAL: CARMA2_SW 0x0067c80c
// GLOBAL: CARMA2_CHEAT 0x00689974
tU32 gNext_drone_edit_path_munge;

// GLOBAL: CARMA2_HW 0x00684518
// GLOBAL: CARMA2_SW 0x0067ec58
// GLOBAL: CARMA2_CHEAT 0x0068bdc0
int gTraffic_disabled;

// GLOBAL: CARMA2_HW 0x00681fb0
// GLOBAL: CARMA2_SW 0x0067c6f0
// GLOBAL: CARMA2_CHEAT 0x00689858
int gINT_00681fb0;

// GLOBAL: CARMA2_HW 0x00594738
// GLOBAL: CARMA2_SW 0x0058f698
// GLOBAL: CARMA2_CHEAT 0x0059b090
tDrone_state_function* gDrone_state_functions[6] = {
    NULL,
    DroneStateFuncReset,
    DroneStateFuncControlledMovement,
    DroneStateFuncPhysicsActive,
    DroneStateFuncStationaryPassive,
    NULL,
};

// GLOBAL: CARMA2_HW 0x00681fb4
// GLOBAL: CARMA2_SW 0x0067c6f4
// GLOBAL: CARMA2_CHEAT 0x0068985c
int gCount_active_drones;

// GLOBAL: CARMA2_HW 0x00684500
// GLOBAL: CARMA2_SW 0x0067ec40
// GLOBAL: CARMA2_CHEAT 0x0068bda8
int gCount_rendered_drones;

// GLOBAL: CARMA2_HW 0x0068452c
// GLOBAL: CARMA2_SW 0x0067ec6c
// GLOBAL: CARMA2_CHEAT 0x0068bdd4
int gShow_drone_paths;

// GLOBAL: CARMA2_HW 0x005947c0
// GLOBAL: CARMA2_SW 0x0058f720
// GLOBAL: CARMA2_CHEAT 0x0059b118
br_vector3 gDefault_drone_direction = { { 0.0f, 0.0f, -1.0f } };

// GLOBAL: CARMA2_HW 0x006820d8
// GLOBAL: CARMA2_SW 0x0067c818
// GLOBAL: CARMA2_CHEAT 0x00689980
tDrone_crush_data gDrone_crush_data;

// GLOBAL: CARMA2_HW 0x00684514
// GLOBAL: CARMA2_SW 0x0067ec54
// GLOBAL: CARMA2_CHEAT 0x0068bdbc
int gFrame;

// FUNCTION: CARMA2_HW 0x0044cfc0
// FUNCTION: CARMA2_SW 0x0044cd70
// FUNCTION: CARMA2_CHEAT 0x0044d510
void C2_HOOK_CDECL DoNotDprintf_drone(const char* pMessage, ...) {

}

// FUNCTION: CARMA2_HW 0x00451620
// FUNCTION: CARMA2_SW 0x004513b0
// FUNCTION: CARMA2_CHEAT 0x00451b70
inline void C2_HOOK_FASTCALL CrappyLittleVector3DPrintf(const char* pName, const br_vector3* pVector) {
    DoNotDprintf_drone("%d: %s: %3.3f, %3.3f, %3.3f", gFrame, pName, pVector->v[0], pVector->v[1], pVector->v[2]);
}

inline void C2_HOOK_FASTCALL CrappyLittleDrivingStateInfoDprintf(void) {

}

// DroneStraightestArcForCorner2D

// FUNCTION: CARMA2_HW 0x0044f640
// FUNCTION: CARMA2_SW 0x0044f3e0
// FUNCTION: CARMA2_CHEAT 0x0044fb90
FILE* C2_HOOK_FASTCALL OpenDroneFile(char* pDrone_name) {
    tPath_name the_path;
    FILE* f;

    strcpy(the_path, gApplication_path);
    PathCat(the_path, the_path, "DRONES");
    PathCat(the_path, the_path, pDrone_name);
    PathCat(the_path, the_path, pDrone_name);
    strcat(the_path, ".TXT");
    f = DRfopen(the_path, "rt");
    if (f == NULL) {
        FatalError(kFatalError_UnableToOpenDroneFileOrFileCorrupted_S, the_path);
    }
    return f;
}

inline void C2_HOOK_FASTCALL LoadDroneTypeInfo(char* pDrone_name) {
    tPath_name the_path;
    char s[256];
    FILE* f;
    tTWTVFS twt;
    tDrone_form* form;
    char* str;
    int version;
    int i;
    int type;

    type = -1;
    strcpy(the_path, gApplication_path);
    PathCat(the_path, the_path, "DRONES");
    PathCat(the_path, the_path, pDrone_name);
    twt = OpenPackFileAndSetTiffLoading(the_path);
    f = OpenDroneFile(pDrone_name);
    form = &gDrone_forms[gCount_drone_forms];
    GetALineAndDontArgue(f, s);
    strtok(s, "\t ,/");
    if (strcmp(s, "VERSION") == 0) {
        str = strtok(NULL, "\t ,/");
        if (sscanf(str, "%d", &version) != 1) {
            FatalError(kFatalError_UnableToOpenDroneFileOrFileCorrupted_S, pDrone_name);
        }
    } else {
        FatalError(kFatalError_UnableToOpenDroneFileOrFileCorrupted_S, pDrone_name);
    }
    if (version < 2) {
        FatalError(kFatalError_UnableToOpenDroneFileOrFileCorrupted_S, pDrone_name);
    }
    GetALineAndDontArgue(f, s);
    str = strtok(s, "\t ,/");
    if (strcmp(pDrone_name, str) != 0) {
        FatalError(kFatalError_UnableToOpenDroneFileOrFileCorrupted_S, pDrone_name);
    }
    strncpy(form->name, pDrone_name, 12);
    GetALineAndDontArgue(f, s);
    str = strtok(s, "\t ,/");
    for (i = 0; i < 4; i++) {
        if (strcmp(gDrone_type_names[i], str) == 0) {
            type = i;
            break;
        }
    }
    if (type < 0) {
        FatalError(kFatalError_UnableToOpenDroneFileOrFileCorrupted_S, pDrone_name);
    } else {
        form->type = type;
    }
    form->M = GetAScalar(f);
    GetThreeFloats(f, &form->center.v[0], &form->center.v[1], &form->center.v[2]);
    GetALineAndDontArgue(f, s);
    str = strtok(s, "\t ,/");
    if (strcmp(str, "smooth") == 0) {
        form->flags |= 0x1;
    } else if (strcmp(str, "sharp") == 0) {
        form->flags &= ~0x1;
    } else {
        FatalError(kFatalError_UnableToOpenDroneFileOrFileCorrupted_S, pDrone_name);
    }
    GetALineAndDontArgue(f, s);
    str = strtok(s, "\t ,/");
    if (strcmp(str, "constant") == 0) {
        form->speed = GetAScalar(f);
    } else if (strcmp(str, "variable") == 0) {
        form->speed = -1.0f;
        form->max_acceleration = GetAScalar(f);
        form->max_speed = GetAScalar(f);
        form->min_speed = GetAScalar(f);
    } else {
        FatalError(kFatalError_UnableToOpenDroneFileOrFileCorrupted_S, pDrone_name);
    }
    form->crushability = GetAScalar(f);
    if (form->crushability != 0.0f) {
        GetPairOfFloats(f, &form->crush_limits_front, &form->crush_limits_back);
        GetPairOfFloats(f, &form->crush_limits_left, &form->crush_limits_right);
        GetPairOfFloats(f, &form->crush_limits_bottom, &form->crush_limits_top);
    }
    GetALineAndDontArgue(f, s);
    str = strtok(s, "\t ,/");
    if (strcmp(str, "respawn") == 0) {
        form->flags |= 0x2;
    } else if (strcmp(str, "norespawn") == 0) {
        form->flags &= ~0x2;
    } else {
        FatalError(kFatalError_UnableToOpenDroneFileOrFileCorrupted_S, pDrone_name);
    }
    GetALineAndDontArgue(f, s);
    str = strtok(s, "\t ,/");
    if (strcmp(str, "vertical") == 0) {
        form->flags |= 0x10;
    } else if (strcmp(str, "inline") == 0) {
        form->flags &= ~0x10;
    } else {
        FatalError(kFatalError_UnableToOpenDroneFileOrFileCorrupted_S, pDrone_name);
    }
    GetALineAndDontArgue(f, s);
    str = strtok(s, "\t ,/");
    if (strcmp(str, "always") == 0) {
        form->flags |= 0x4;
    } else if (strcmp(str, "distance") == 0) {
        form->flags &= ~0x4;
    } else {
        FatalError(kFatalError_UnableToOpenDroneFileOrFileCorrupted_S, pDrone_name);
    }
    form->flags &= ~0x8;
    if (version >= 3) {
        GetALineAndDontArgue(f, s);
        str = strtok(s, "\t ,/");
        if (strcmp(str, "drivable_on") == 0) {
            form->flags |= 0x8;
        } else if (strcmp(str, "not_drivable_on") == 0) {
            form->flags &= ~0x8;
        } else {
            FatalError(kFatalError_UnableToOpenDroneFileOrFileCorrupted_S, pDrone_name);
        }
    }
    PFfclose(f);
    ClosePackFileAndSetTiffLoading(twt);
}

void C2_HOOK_FASTCALL ReallyRemoveDroneFromPHIL(tDrone_spec* pDrone) {
    PHILRemoveObject(&pDrone->collision_info);
}

void C2_HOOK_FASTCALL RemoveDroneFromPHIL(tDrone_spec* pDrone) {
    ReallyRemoveDroneFromPHIL(pDrone);
}

// FUNCTION: CARMA2_HW 0x0044f980
// FUNCTION: CARMA2_SW 0x0044f720
// FUNCTION: CARMA2_CHEAT 0x0044fed0
inline void C2_HOOK_FASTCALL InitDroneCollisionObject(tDrone_spec* pDrone) {
    br_bounds3 bnds;
    br_vector3 size;
    tPhysics_shape* original_shape;
    tPhysics_object* object;

    object = &pDrone->collision_info;
    BrActorToBounds(&bnds, pDrone->actor);
    bnds.min.v[1] += 0.001f;
    if (pDrone->field_0x46) {
        original_shape = object->shape;
    }
    memset(object, 0, sizeof(*object));
    if (pDrone->field_0x46) {
        object->shape = original_shape;
    } else {
        object->shape = (tPhysics_shape*)AllocateShapeBox(kMem_drone_collision_stuff);
        object->shape->box.common.bb = bnds;
        object->shape->box.common.field_0x1c = bnds;
        object->shape->box.common.next = NULL;
        pDrone->field_0x46 = 1;
    }
    object->flags_0x238 = 16;
    object->owner = pDrone;
    object->actor = pDrone->actor;
    object->M = pDrone->form->M;
    BrVector3Set(&object->cmpos, 0.0f, 0.09f, 0.0f);
    BrVector3Set(&object->field_0x54, 0.0f, -0.4f / WORLD_SCALE, 0.0f);
    BrMatrix34Copy(&object->transform_matrix, &pDrone->actor->t.t.mat);
    object->box_face_ref = gFace_num__car - 2;
    object->field_0x1a0 = 0x100000;
    FillInShape(object->shape);
    UpdateCollisionObject(object);
    GetNewBoundingBox(&object->field_0xf4, &object->bb1, &object->transform_matrix);
    BrVector3Sub(&size, &bnds.max, &bnds.min);
    object->I.v[0] = (size.v[1] * size.v[1] + size.v[2] * size.v[2]) * (object->M / 12.0f);
    object->I.v[1] = (size.v[2] * size.v[2] + size.v[0] * size.v[0]) * (object->M / 12.0f);
    object->I.v[2] = (size.v[0] * size.v[0] + size.v[1] * size.v[1]) * (object->M / 12.0f);
    object->cmpos.v[0] = (br_scalar)(bnds.min.v[0] + pDrone->form->center.v[1] * size.v[0] / 100.0);
    object->cmpos.v[1] = (br_scalar)(bnds.min.v[1] + pDrone->form->center.v[2] * size.v[1] / 100.0);
    object->cmpos.v[2] = (br_scalar)(bnds.min.v[2] + pDrone->form->center.v[0] * size.v[2] / 100.0);
    if (pDrone->form->type == kDroneType_train) {
        object->world_friction = -0.75f;
    }
    object->disable_move_rotate = 1;
    object->field_0xed = 1;
    object->flags |= 0x40;
    object->drivable_on = (pDrone->form->flags >> 3) & 0x1;
    BrVector3SetFloat(&object->v, 0.0f, 0.0f, 0.0f);
    BrVector3SetFloat(&object->omega, 0.0f, 0.0f, 0.0f);
    BrVector3SetFloat(&object->rotate_omega, 0.0f, 0.0f, 0.0f);
    BrVector3SetFloat(&object->velocity_car_space, 0.0f, 0.0f, 0.0f);
}

// FUNCTION: CARMA2_HW 0x00451650
// FUNCTION: CARMA2_SW 0x004513e0
// FUNCTION: CARMA2_CHEAT 0x00451ba0
int C2_HOOK_FASTCALL ReallyAddDroneToPHIL(tDrone_spec* pDrone) {

    if (PHILAddObject(&pDrone->collision_info)) {
        return 0;
    }
    PHILSetObjectProperty(&pDrone->collision_info, 0, 1.0);
    PHILSetObjectProperty(&pDrone->collision_info, 3, 1);
    PHILSetObjectProperty(&pDrone->collision_info, 7, 1);
    PHILSetObjectProperty(&pDrone->collision_info, 6, 1);
    return 1;
}

inline int C2_HOOK_FASTCALL AddDroneToPHIL(tDrone_spec* pDrone) {

    return ReallyAddDroneToPHIL(pDrone);
}

// FUNCTION: CARMA2_HW 0x00451070
// FUNCTION: CARMA2_SW 0x00450e00
// FUNCTION: CARMA2_CHEAT 0x004515c0
void C2_HOOK_FASTCALL PreprocessDronePaths(void) {
    int i;
    int j;

    for (i = 0; i < gCount_drone_path_nodes; i++) {
        for (j = 0; j < gDrone_path_nodes[i].count_sections; j++) {
            BrVector3Sub(&gDrone_path_nodes[i].sections[j].field_0x04, &gDrone_path_nodes[gDrone_path_nodes[i].sections[j].node1].position, &gDrone_path_nodes[i].position);
            gDrone_path_nodes[i].sections[j].field_0x1c = BrVector3Length(&gDrone_path_nodes[i].sections[j].field_0x04);
            BrVector3Normalise(&gDrone_path_nodes[i].sections[j].field_0x10, &gDrone_path_nodes[i].sections[j].field_0x04);
        }
    }
}

// FUNCTION: CARMA2_HW 0x00450600
// FUNCTION: CARMA2_SW 0x00450390
// FUNCTION: CARMA2_CHEAT 0x00450b50
int C2_HOOK_CDECL LinkyCallback(br_actor* pActor, void* pData) {
    tLinkyCallback_context* context;
    int i;

    context = pData;
    if (pActor->type != BR_ACTOR_MODEL) {
        return 0;
    }
    pActor->render_style = BR_RSTYLE_DEFAULT;
    for (i = context->model_start; i < context->model_start + context->model_end; i++) {
        if (DRStricmp(gDroneStorage.models[i]->identifier, pActor->model->identifier) == 0) {
            pActor->model = gDroneStorage.models[i];
            return 0;
        }
    }
    PDFatalError("No drone model");
    return 0;
}

inline void C2_HOOK_FASTCALL LinkDroneActorsToModelsAndSetRenderStyle(tDrone_spec* pDrone_spec, int pModel_start, int pModel_end) {
    tLinkyCallback_context context;

    context.drone = pDrone_spec;
    context.model_start = pModel_start;
    context.model_end = pModel_end;
    DRActorEnumRecurse(pDrone_spec->model_actor, LinkyCallback, &context);
}

// FUNCTION: CARMA2_HW 0x00450150
// FUNCTION: CARMA2_SW 0x0044fef0
// FUNCTION: CARMA2_CHEAT 0x004506a0
void C2_HOOK_FASTCALL LoadDroneActorsModels(tDrone_spec* pDrone_spec) {
    int i;
    int first_material;
    br_bounds* bounds;
    br_matrix34 mat;
    tPath_name the_path;
    char s[256];
    tPath_name actor_path;
    tDrone_form* form;

    PossibleService();
    BrMatrix34Identity(&mat);
    if (pDrone_spec->model_actor != NULL) {
        if (pDrone_spec->model_actor->parent != NULL) {
            BrActorRemove(pDrone_spec->model_actor);
        }
        BrActorFree(pDrone_spec->model_actor);
        pDrone_spec->model_actor = NULL;
    }
    if (pDrone_spec->actor != NULL) {
        BrMatrix34Copy(&mat, &pDrone_spec->actor->t.t.mat);
        if (pDrone_spec->actor->parent != NULL) {
            BrActorRemove(pDrone_spec->actor);
        }
        BrActorFree(pDrone_spec->actor);
        pDrone_spec->actor = NULL;
    }
    strcpy(gCurrent_load_directory, "DRONES");
    strcpy(gCurrent_load_name, pDrone_spec->form->name);
    strcpy(the_path, gApplication_path);
    PathCat(the_path, the_path, gCurrent_load_directory);
    PathCat(the_path, the_path, gCurrent_load_name);
    if (pDrone_spec->form->model_start < 0) {
        PrintMemoryDump(0, "BEFORE LOADING DRONE ACTORS/MODELS");
        LoadAllImagesInDirectory(&gDroneStorage, the_path);
        LoadAllShadeTablesInDirectory(&gDroneStorage, the_path);
        first_material = gDroneStorage.materials_count;
        LoadAllMaterialsInDirectory(&gDroneStorage, the_path, 2);
        for (i = first_material; i < gDroneStorage.materials_count; i++) {
            if (gDroneStorage.materials[i] != NULL && gDroneStorage.materials[i]->colour_map != NULL) {
                gDroneStorage.materials[i]->flags |= BR_MATF_LIGHT | BR_MATF_PRELIT;
#ifdef REC2_HW
                gDroneStorage.materials[i]->flags |= BR_MATF_SMOOTH;
#endif
#ifdef REC2_SW
                gDroneStorage.materials[i]->index_shade = gShade_list[0];
#endif
                BrMaterialUpdate(gDroneStorage.materials[i], BR_MATU_ALL);
            }
            PossibleService();
        }
        pDrone_spec->form->model_start = gDroneStorage.models_count;
        LoadAllModelsInDirectory(&gDroneStorage, the_path);
        pDrone_spec->form->model_end = gDroneStorage.models_count - pDrone_spec->form->model_start;
        if (pDrone_spec->form->crushability != 0.0f) {
            pDrone_spec->form->model_index = -1;
            for (i = pDrone_spec->form->model_start; i < pDrone_spec->form->model_start + pDrone_spec->form->model_end; i++) {
                if (DRStricmp(gDroneStorage.models[i]->identifier, pDrone_spec->form->name) == 0) {
                    pDrone_spec->form->model_index = i;
                    break;
                }
            }
            if (pDrone_spec->form->model_index < 0) {
                sprintf(s, "Can't find model called '%s' for drone '%s'", pDrone_spec->form->name, pDrone_spec->form->name);
                PDFatalError(s);
            }
        }
        PrintMemoryDump(0, "AFTER LOADING DRONE ACTORS/MODELS");
    }
    pDrone_spec->actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    BrMatrix34Copy(&pDrone_spec->actor->t.t.mat, &mat);
    sprintf(s, "Drone%d", pDrone_spec->id);
    pDrone_spec->actor->identifier = BrResStrDup(pDrone_spec->actor, s);
    BrActorAdd(gNon_track_actor, pDrone_spec->actor);
    PathCat(actor_path, the_path, pDrone_spec->form->name);
    strcat(actor_path, ".ACT");
    pDrone_spec->model_actor = BrActorLoad(actor_path);
    if (pDrone_spec->model_actor == NULL) {
        sprintf(s, "Can't load drone car actor file for %s", pDrone_spec->form->name);
        PDFatalError(s);
    }
    LinkDroneActorsToModelsAndSetRenderStyle(pDrone_spec, pDrone_spec->form->model_start, pDrone_spec->form->model_end);
    pDrone_spec->actor->render_style = BR_RSTYLE_NONE;
    BrActorAdd(pDrone_spec->actor, pDrone_spec->model_actor);
    form = pDrone_spec->form;
    if (!(form->flags & 0x20)) {
        bounds = &pDrone_spec->model_actor->model->bounds;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'br_scalar ', possible loss of data
#endif
        form->field_0x54.min.v[0] = (bounds->max.v[0] - bounds->min.v[0]) * (form->crush_limits_left * 0.01) + bounds->min.v[0];
        form->field_0x54.min.v[1] = (bounds->max.v[1] - bounds->min.v[1]) * (form->crush_limits_bottom * 0.01) + bounds->min.v[1];
        form->field_0x54.min.v[2] = (bounds->max.v[2] - bounds->min.v[2]) * (form->crush_limits_back * 0.01) + bounds->min.v[2];
        form->field_0x54.max.v[0] = bounds->max.v[0] - (bounds->max.v[0] - bounds->min.v[0]) * (form->crush_limits_right * 0.01);
        form->field_0x54.max.v[1] = bounds->max.v[1] - (bounds->max.v[1] - bounds->min.v[1]) * (form->crush_limits_top * 0.01);
        form->field_0x54.max.v[2] = bounds->max.v[2] - (bounds->max.v[2] - bounds->min.v[2]) * (form->crush_limits_front * 0.01);
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
        form->flags |= 0x20;
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

inline int C2_HOOK_FASTCALL ReadPastBoundsShapesHeader(FILE* pF) {
    char s[256];

    while (!PFfeof(pF)) {
        GetALineAndDontArgue(pF, s);
        if (strcmp(s, "START OF BOUNDING SHAPES") == 0) {
            DoNotDprintf_drone("ReadPastBoundsShapesHeader() returning TRUE");
            return 1;
        }
    }
    return 0;
}

inline int C2_HOOK_FASTCALL ReadPastThisLine(FILE* pF, const char* pLine) {
    char s[256];

    while (!PFfeof(pF)) {
        GetALineAndDontArgue(pF, s);
        if (strcmp(s, pLine) == 0) {
            return 1;
        }
    }
    return 0;
}

inline int C2_HOOK_FASTCALL MatchFGType(const char* pName) {
    int i;

    for (i = 0; i < REC2_ASIZE(gGroove_funk_type_names); i++) {
        if (strcmp(pName, gGroove_funk_type_names[i]) == 0) {
            return i;
        }
    }
    return -1;
}

inline int C2_HOOK_FASTCALL GetAxisFromString(const char* pName) {
    int i;

    for (i = 0; i < REC2_ASIZE(gAxis_names); i++) {
        if (strcmp(pName, gAxis_names[i]) == 0) {
            return i;
        }
    }
    return -1;
}

inline int C2_HOOK_FASTCALL GetSpeedControlFromString(const char* pName) {
    int i;

    for (i = 0; i < REC2_ASIZE(gFunk_speed_control_names); i++) {
        if (strcmp(pName, gFunk_speed_control_names[i]) == 0) {
            return i;
        }
    }
    return -1;
}

// FUNCTION: CARMA2_HW 0x00450b30
// FUNCTION: CARMA2_SW 0x004508c0
// FUNCTION: CARMA2_CHEAT 0x00451080
br_actor* C2_HOOK_CDECL MrFindy(br_actor* pActor, const char* pName) {

    if (DRStricmp(pActor->identifier, pName) == 0) {
        return pActor;
    } else {
        return NULL;
    }
}

inline br_actor* C2_HOOK_FASTCALL FindDroneChildActor(tDrone_spec* pDrone_spec, const char* pName) {

    return (br_actor*)DRActorEnumRecurse(pDrone_spec->model_actor, (br_actor_enum_cbfn*)MrFindy, (void*)pName);
}

inline int C2_HOOK_FASTCALL GetReversenessFromString(const char* pName) {
    int i;

    for (i = 0; i < REC2_ASIZE(gReverseness_type_names); i++) {
        if (strcmp(pName, gReverseness_type_names[i]) == 0) {
            return i;
        }
    }
    return -1;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00450680
// FUNCTION: CARMA2_SW 0x00450410
// FUNCTION: CARMA2_CHEAT 0x00450bd0
void C2_HOOK_FASTCALL LoadFunksAndGrooves(tDrone_spec* pDrone_spec, FILE* pF) {
    int value;
    tFunk_groove* item;
    char s[256];

    if (!ReadPastThisLine(pF, "START OF FUNKYGROOVY STUFF")) {
        FatalError(kFatalError_UnableToOpenDroneFileOrFileCorrupted_S, pDrone_spec->form->name);
    }
    if (pDrone_spec->funk_grooves == NULL) {
        pDrone_spec->funk_grooves = BrMemAllocate(sizeof(tFunk_grooves), kMem_drone_funk_groove);
    }
    GetALineAndDontArgue(pF, s);
    while (strcmp(s, "END OF FUNKYGROOVY STUFF") != 0 && !PFfeof(pF)) {
        if (pDrone_spec->funk_grooves->count >= (int)REC2_ASIZE(pDrone_spec->funk_grooves->items)) {
            FatalError(kFatalError_UnableToOpenDroneFileOrFileCorrupted_S, pDrone_spec->form->name);
        }
        item = &pDrone_spec->funk_grooves->items[pDrone_spec->funk_grooves->count];
        item->type = MatchFGType(s);
        switch (item->type) {
        case eFunk_groove_type_spinny_groove:
            GetALineAndDontArgue(pF, s);
            item->actor = FindDroneChildActor(pDrone_spec, s);
            if (item->actor == NULL) {
                FatalError(kFatalError_UnableToOpenDroneFileOrFileCorrupted_S, pDrone_spec->form->name);
            }
            GetALineAndDontArgue(pF, s);
            value = GetAxisFromString(s);
            if (value < 0) {
                FatalError(kFatalError_UnableToOpenDroneFileOrFileCorrupted_S, pDrone_spec->form->name);
            }
            item->spinny.axis = value;
            GetALineAndDontArgue(pF, s);
            value = GetSpeedControlFromString(s);
            if (value < 0) {
                FatalError(kFatalError_UnableToOpenDroneFileOrFileCorrupted_S, pDrone_spec->form->name);
            }
            item->spinny.speed_control = value;
            GetALineAndDontArgue(pF, s);
            value = GetReversenessFromString(s);
            if (value < 0) {
                FatalError(kFatalError_UnableToOpenDroneFileOrFileCorrupted_S, pDrone_spec->form->name);
            }
            item->spinny.reverse = value;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(push)
#pragma warning(disable : 4244) // '=' : conversion from 'double ' to 'br_scalar ', possible loss of data
#endif
            item->spinny.omega = GetAScalar(pF) * REC2_PI;
#if defined(_MSC_VER) && _MSC_VER >= 1400
#pragma warning(pop)
#endif
            break;
        case eFunk_groove_type_steering_groove:
            GetALineAndDontArgue(pF, s);
            item->actor = FindDroneChildActor(pDrone_spec, s);
            if (item->actor == NULL) {
                FatalError(kFatalError_UnableToOpenDroneFileOrFileCorrupted_S, pDrone_spec->form->name);
            }
            GetALineAndDontArgue(pF, s);
            value = GetReversenessFromString(s);
            if (value < 0) {
                FatalError(kFatalError_UnableToOpenDroneFileOrFileCorrupted_S, pDrone_spec->form->name);
            }
            item->steering.reverse = value;
            break;
        default:
            break;
        }
        pDrone_spec->funk_grooves->count++;
        GetALineAndDontArgue(pF, s);
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

inline void C2_HOOK_FASTCALL LoadDrone(int pIndex) {
    tPath_name the_path;
    tDrone_spec* drone;
    tTWTVFS twt;
    FILE* f;

    drone = &gDrone_specs[pIndex];
    strcpy(the_path, gApplication_path);
    PathCat(the_path, the_path, "DRONES");
    PathCat(the_path, the_path, drone->form->name);
    twt = OpenPackFileAndSetTiffLoading(the_path);
    LoadDroneActorsModels(drone);
    f = OpenDroneFile(drone->form->name);
    if (ReadPastBoundsShapesHeader(f)) {
        DoNotDprintf_drone("DRONE.C: Reading mechanics data for drone of type %s", drone->form->name);
        ReadMechanicsShapes(&drone->collision_info.shape, f);
        if (drone->collision_info.shape != NULL) {
            drone->field_0x46 = 1;
        }
    } else {
        FatalError(kFatalError_UnableToOpenDroneFileOrFileCorrupted_S, drone->form->name);
    }
    LoadFunksAndGrooves(drone, f);
    PFfclose(f);
    ClosePackFileAndSetTiffLoading(twt);
}

// CalculateDrivingInfo

inline void C2_HOOK_FASTCALL PauseDroneState(tDrone_spec* pDrone) {

    if (gDrone_state_functions[pDrone->current_state] != NULL) {
        gDrone_state_functions[pDrone->current_state](pDrone, eDrone_state_PAUSE);
    }
}

// FUNCTION: CARMA2_HW 0x004516b0
// FUNCTION: CARMA2_SW 0x00451440
// FUNCTION: CARMA2_CHEAT 0x00451c00
inline void C2_HOOK_FASTCALL UnPauseDroneState(tDrone_spec* pDrone) {

    if (gDrone_state_functions[pDrone->current_state] != NULL) {
        gDrone_state_functions[pDrone->current_state](pDrone, eDrone_state_DEFAULT);
    }
}

inline void C2_HOOK_FASTCALL NewDroneState(tDrone_spec* pDrone, int pNew_state) {
    int old_state;

    DoNotDprintf_drone("NewDroneState() Drone %d, Current state %d, New state %d", pDrone->id, pDrone->current_state, pNew_state);
    if (pDrone->current_state != pNew_state) {
        if (gDrone_state_functions[pDrone->current_state] != NULL) {
            gDrone_state_functions[pDrone->current_state](pDrone, eDrone_state_STOP);
        }
        old_state = pDrone->current_state;
        pDrone->time_last_munge = gTime_stamp_for_this_munging;
        pDrone->prev_states[1] = pDrone->prev_states[0];
        pDrone->prev_states[0] = old_state;
        pDrone->current_state = pNew_state;
        if (gDrone_state_functions[pNew_state] != NULL) {
            gDrone_state_functions[pNew_state](pDrone, eDrone_state_START);
        }
    }
}

inline void C2_HOOK_FASTCALL ResetDroneCrushyModel(br_model* pSource, br_model* pDest) {

    pDest->faces = pSource->faces;
    pDest->nfaces = pSource->nfaces;
    memcpy(pDest->vertices, pSource->vertices, pDest->nvertices * sizeof(br_vertex));
}

inline void C2_HOOK_FASTCALL ResetDroneModel(tDrone_spec* pDrone) {

    if (pDrone->field_0xf4 >= 0) {
        ResetDroneCrushyModel(gDroneStorage.models[pDrone->form->model_index], pDrone->form->models[pDrone->field_0xf4]);
        pDrone->form->field_0x80[pDrone->field_0xf4] = 0;
        pDrone->field_0xf4 = -1;
        pDrone->model_actor->model = gDroneStorage.models[pDrone->form->model_index];
    }
}

// FUNCTION: CARMA2_HW 0x0044ca90
// FUNCTION: CARMA2_SW 0x0044c840
// FUNCTION: CARMA2_CHEAT 0x0044cfe0
int C2_HOOK_FASTCALL DroneCarWithinRenderingDistance(const br_vector3* pPos) {

    if ((float)fabs(gRender_bounds_centre.v[0] - pPos->v[0]) < 15.f
        && (float)fabs(gRender_bounds_centre.v[1] - pPos->v[1]) < 12.f
        && (float)fabs(gRender_bounds_centre.v[2] - pPos->v[2]) < 15.f) {
        return 1;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x0044cae0
// FUNCTION: CARMA2_SW 0x0044c890
// FUNCTION: CARMA2_CHEAT 0x0044d030
int C2_HOOK_FASTCALL DronePlaneWithinRenderingDistance(const br_vector3* pPos) {

    if ((float)fabs(gRender_bounds_centre.v[0] - pPos->v[0]) < 40.f
        && (float)fabs(gRender_bounds_centre.v[1] - pPos->v[1]) < 30.f
        && (float)fabs(gRender_bounds_centre.v[2] - pPos->v[2]) < 40.f) {
        return 1;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x0044cb30
// FUNCTION: CARMA2_SW 0x0044c8e0
// FUNCTION: CARMA2_CHEAT 0x0044d080
int C2_HOOK_FASTCALL DroneTrainWithinRenderingDistance(const br_vector3* pPos) {

    if ((float)fabs(gRender_bounds_centre.v[0] - pPos->v[0]) < 50.f
        && (float)fabs(gRender_bounds_centre.v[1] - pPos->v[1]) < 20.f
        && (float)fabs(gRender_bounds_centre.v[2] - pPos->v[2]) < 50.f) {
        return 1;
    } else {
        return 0;
    }
}

inline void C2_HOOK_FASTCALL SemiInitDroneSpec(tDrone_spec* pDrone) {

    DoNotDprintf_drone("SemiInitDroneSpec() - REINITIALISING DRONE SPEC");
    pDrone->field_0xa_pathnode_id = pDrone->field_0x8_pathnode_id;
    pDrone->field_0xe = -1;
    pDrone->field_0xc = -1;
    pDrone->field_0x14 = 0;
    pDrone->field_0x10 = 0;
    BrVector3Set(&pDrone->field_0x18, 0.0f, 0.0f, 0.0f);
    BrVector3Copy(&pDrone->pos, &gDrone_path_nodes[pDrone->field_0xa_pathnode_id].position);
    pDrone->field_0xdc = 0;
    pDrone->field_0xe4 = 1.0f;
    pDrone->field_0x48 = 1.0f;
    ResetDroneModel(pDrone);
    pDrone->field_0x45 = gDrone_form_within_rendering_distance_functions[pDrone->form->type](&pDrone->actor->t.t.translate.t);
    pDrone->field_0x5d4 = 0;
    PipeDroneMatrix(pDrone);
}

// FUNCTION: CARMA2_HW 0x00451210
// FUNCTION: CARMA2_SW 0x00450fa0
// FUNCTION: CARMA2_CHEAT 0x00451760
void C2_HOOK_FASTCALL InitDroneSpec(tDrone_spec* pDrone_spec, int pNode) {

    DoNotDprintf_drone("InitDroneSpec() - INITIALISING DRONE SPEC");
    memset(pDrone_spec, 0, sizeof(*pDrone_spec));
    pDrone_spec->field_0xa_pathnode_id = pNode;
    pDrone_spec->field_0x8_pathnode_id = pNode;
    pDrone_spec->field_0xe = -1;
    pDrone_spec->field_0xc = -1;
    BrVector3Set(&pDrone_spec->field_0x18, 0.0f, 0.0f, 0.0f);
    BrVector3Copy(&pDrone_spec->pos, &gDrone_path_nodes[pNode].position);
    pDrone_spec->field_0xdc = 0;
    pDrone_spec->form = &gDrone_forms[gDrone_path_nodes[pNode].type];
    pDrone_spec->field_0xf4 = -1;
    pDrone_spec->current_state = 0;
    pDrone_spec->field_0x5d4 = 0;
    pDrone_spec->field_0xe4 = 1.0f;
    pDrone_spec->field_0x48 = 1.0f;
}

// ChooseNextNode

inline int C2_HOOK_FASTCALL DroneOrientationChanged(tDrone_spec* pDrone, float pDot) {
    if (BrVector3Dot((br_vector3*)pDrone->collision_info.transform_matrix.m[0], (br_vector3*)pDrone->actor->t.t.mat.m[0]) < pDot) {
        return 1;
    }
    if (BrVector3Dot((br_vector3*)pDrone->collision_info.transform_matrix.m[1], (br_vector3*)pDrone->actor->t.t.mat.m[1]) < pDot) {
        return 1;
    }
    if (BrVector3Dot((br_vector3*)pDrone->collision_info.transform_matrix.m[2], (br_vector3*)pDrone->actor->t.t.mat.m[2]) < pDot) {
        return 1;
    }
    return 0;
}

inline int C2_HOOK_FASTCALL DroneyObjectInSensiblePlace(tPhysics_object* pObject, tPhysics_object* pList) {
    tPhysics_object* object;

    for (object = pList; object != NULL; object = object->next) {
        if (pObject != object && TestObjectOverlap(pObject, object)) {
            return 0;
        }
    }
    return 1;
}

// FUNCTION: CARMA2_HW 0x004516d0
// FUNCTION: CARMA2_SW 0x00451460
// FUNCTION: CARMA2_CHEAT 0x00451c20
inline void C2_HOOK_FASTCALL StopRenderingThisDrone(tDrone_spec* pDrone) {

    if (pDrone->actor->render_style == BR_RSTYLE_FACES) {
        DoNotDprintf_drone("STOP RENDERING: %d", pDrone->id);
        gCount_rendered_drones--;
        pDrone->actor->render_style = BR_RSTYLE_NONE;
        PipeSingleDroneRender(pDrone, 0);
    }
}

// FUNCTION: CARMA2_HW 0x00451710
// FUNCTION: CARMA2_SW 0x004514a0
// FUNCTION: CARMA2_CHEAT 0x00451c60
void C2_HOOK_FASTCALL StopProcessingThisDrone(tDrone_spec* pDrone, int pForce) {

    if (pDrone->field_0x44) {
        if (pForce || (!(pDrone->form->flags & 0x4) && pDrone->current_state != 3 && gCount_active_drones > 0)) {
            pDrone->field_0x44 = 0;
            gCount_active_drones--;
            StopRenderingThisDrone(pDrone);
            RemoveDroneFromPHIL(pDrone);
            PauseDroneState(pDrone);
            DoNotDprintf_drone("PROCESSING OFF: Frame %d, Drone %d, state %d", gFrame, pDrone->id, pDrone->current_state);
            CrappyLittleVector3DPrintf("     Pos", &pDrone->actor->t.t.translate.t);
        }
    }
}

// FUNCTION: CARMA2_HW 0x00451810
// FUNCTION: CARMA2_SW 0x004515a0
// FUNCTION: CARMA2_CHEAT 0x00451d60
void C2_HOOK_FASTCALL StartRenderingThisDrone(tDrone_spec* pDrone) {
    tU8 render_style;

    render_style = pDrone->actor->render_style;
    if (render_style != BR_RSTYLE_FACES && (!gShow_drone_paths || render_style != BR_RSTYLE_BOUNDING_FACES)) {
        if (!gShow_drone_paths && (!pDrone->field_0x44 || gCount_rendered_drones >= 10)) {
            NewDroneState(pDrone, 1);
        } else {
            DoNotDprintf_drone("START RENDERING: %d", pDrone->id);
            gCount_rendered_drones++;
            pDrone->actor->render_style = BR_RSTYLE_FACES;
            PipeSingleDroneRender(pDrone, 1);
        }
    }
}

// FUNCTION: CARMA2_HW 0x004518e0
// FUNCTION: CARMA2_SW 0x00451670
// FUNCTION: CARMA2_CHEAT 0x00451e30
int C2_HOOK_FASTCALL CheckDroneInSensiblePlaceBeforeStartingToProcessTheCuntingThing(tDrone_spec* pDrone) {

    if (gTime_stamp_for_this_munging > pDrone->last_collide_check + 1000) {
        pDrone->last_collide_check = gTime_stamp_for_this_munging;
        InitDroneCollisionObject(pDrone);
        return DroneyObjectInSensiblePlace(&pDrone->collision_info, gPHIL_list_collision_infos);
    } else {
        return 0;
    }
}

inline void C2_HOOK_FASTCALL StartProcessingThisDrone(tDrone_spec* pDrone) {

    if (!gShow_drone_paths && pDrone->field_0x44 == 0 && ((pDrone->form->flags & 0x4) || gCount_active_drones < 12)) {
        if (CheckDroneInSensiblePlaceBeforeStartingToProcessTheCuntingThing(pDrone) && AddDroneToPHIL(pDrone)) {
            BrMatrix34Copy(&pDrone->collision_info.transform_matrix, &pDrone->actor->t.t.mat);
            pDrone->field_0x44 = 1;
            if (!(pDrone->form->flags & 0x4)) {
                gCount_active_drones++;
            }
            UnPauseDroneState(pDrone);
            DoNotDprintf_drone("PROCESSING ON: Frame %d, Drone %d, state %d", gFrame, pDrone->id, pDrone->current_state);
            CrappyLittleVector3DPrintf("    Pos", &pDrone->actor->t.t.translate.t);
        }
    }
}

// FUNCTION: CARMA2_HW 0x0044cb80
// FUNCTION: CARMA2_SW 0x0044c930
// FUNCTION: CARMA2_CHEAT 0x0044d0d0
int C2_HOOK_FASTCALL DroneCarWithinProcessingDistance(const br_vector3* pPos) {

    if ((float)fabs(gRender_bounds_centre.v[0] - pPos->v[0]) < 18.f
        && (float)fabs(gRender_bounds_centre.v[1] - pPos->v[1]) < 13.f
        && (float)fabs(gRender_bounds_centre.v[2] - pPos->v[2]) < 18.f) {
        return 1;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x0044cbd0
// FUNCTION: CARMA2_SW 0x0044c980
// FUNCTION: CARMA2_CHEAT 0x0044d120
int C2_HOOK_FASTCALL DronePlaneWithinProcessingDistance(const br_vector3* pPos) {

    if ((float)fabs(gRender_bounds_centre.v[0] - pPos->v[0]) < 43.f
        && (float)fabs(gRender_bounds_centre.v[1] - pPos->v[1]) < 31.f
        && (float)fabs(gRender_bounds_centre.v[2] - pPos->v[2]) < 43.f) {
        return 1;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x0044cc20
// FUNCTION: CARMA2_SW 0x0044c9d0
// FUNCTION: CARMA2_CHEAT 0x0044d170
int C2_HOOK_FASTCALL DroneTrainWithinProcessingDistance(const br_vector3* pPos) {

    if ((float)fabs(gRender_bounds_centre.v[0] - pPos->v[0]) < 43.f
        && (float)fabs(gRender_bounds_centre.v[1] - pPos->v[1]) < 31.f
        && (float)fabs(gRender_bounds_centre.v[2] - pPos->v[2]) < 43.f) {
        return 1;
    } else {
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x00451bd0
// FUNCTION: CARMA2_SW 0x00451960
// FUNCTION: CARMA2_CHEAT 0x00452120
void C2_HOOK_FASTCALL CalcRenderBoundsCentre(void) {
    br_vector3 direction;

    BrVector3Negate(&direction, (br_vector3*)gCamera_to_world.m[2]);
    BrVector3Normalise(&direction, &direction);
    BrVector3Scale(&direction, &direction, 5.0f);
    BrVector3Add(&gRender_bounds_centre, &direction, (br_vector3*)gCamera_to_world.m[3]);
}

#ifdef REC2_MATCHING
#pragma inline_depth(1)
#endif
inline void C2_HOOK_FASTCALL DoDroneDistanceChecks(tDrone_spec* pDrone) {
    int within_distance;

    if (pDrone->actor->t.t.translate.t.v[1] < gTrack_drone_min_y - 50.0f) {
        NewDroneState(pDrone, 5);
    } else {
        CalcRenderBoundsCentre();
        within_distance = gDrone_form_within_rendering_distance_functions[pDrone->form->type](&pDrone->actor->t.t.translate.t);
        pDrone->field_0x45 = within_distance;
        if (!pDrone->field_0x45) {
            if ((pDrone->form->flags & 0x4) || gDrone_form_within_processing_distance_functions[pDrone->form->type](&pDrone->actor->t.t.translate.t)) {
                within_distance = 1;
            } else {
                within_distance = 0;
            }
        }
        if (within_distance) {
            if (!pDrone->field_0x45 || gFirst_drone_processing) {
                StartProcessingThisDrone(pDrone);
            }
        } else {
            StopProcessingThisDrone(pDrone, 0);
        }
        if (pDrone->field_0x45) {
            StartRenderingThisDrone(pDrone);
        } else {
            StopRenderingThisDrone(pDrone);
        }
    }
}
#ifdef REC2_MATCHING
#pragma inline_depth()
#endif

// DoDroneFunkyGroovyThings

// FUNCTION: CARMA2_HW 0x00451ca0
// FUNCTION: CARMA2_SW 0x00451a30
// FUNCTION: CARMA2_CHEAT 0x004521f0
void C2_HOOK_FASTCALL ProcessThisDrone(int pIndex) {
    tDrone_spec* drone;
    br_scalar length;

    drone = &gDrone_specs[pIndex];
    BrVector3Copy(&drone->pos, &drone->actor->t.t.translate.t);
    if (gDrone_state_functions[drone->current_state] != NULL) {
        gDrone_state_functions[drone->current_state](drone, eDrone_state_RUN);
    }
    if (drone->field_0x45) {
        DoDroneFunkyGroovyThings(drone);
    }
    // BrVector3Sub(&drone->field_0x18, &drone->actor->t.t.translate.t, &drone->pos);
    drone->field_0x18.v[0] = drone->actor->t.t.translate.t.v[0] - drone->pos.v[0];
    drone->field_0x18.v[1] = drone->actor->t.t.translate.t.v[1] - drone->pos.v[1];
    drone->field_0x18.v[2] = length = drone->actor->t.t.translate.t.v[2] - drone->pos.v[2];
    if ((drone->field_0x44 && DroneOrientationChanged(drone, 0.92f)) || (length = BrVector3Length(&drone->field_0x18)) > 1.0) {
        BrMatrix34Copy(&drone->collision_info.transform_matrix, &drone->actor->t.t.mat);
        DoNotDprintf_drone("REASSERTING OBJECT MATRIX: v length %f, Frame %d, Drone %d, state %d: ",
            length, gFrame, drone->id, drone->current_state);
        if (drone->current_state == 2) {
            CrappyLittleDrivingStateInfoDprintf();
        }
    }
    drone->field_0x18.v[0] /= gDrone_delta_time;
    drone->field_0x18.v[1] /= gDrone_delta_time;
    drone->field_0x18.v[2] /= gDrone_delta_time;
}

// FUNCTION: CARMA2_HW 0x0044cc70
// FUNCTION: CARMA2_SW 0x0044ca20
// FUNCTION: CARMA2_CHEAT 0x0044d1c0
void C2_HOOK_FASTCALL DroneStateFuncReset(tDrone_spec* pDrone, tDroneStateFuncState pState) {

    switch (pState) {
    case eDrone_state_START:
        DoNotDprintf_drone("DroneStateFuncReset() START");
        StopRenderingThisDrone(pDrone);
        StopProcessingThisDrone(pDrone, 1);
        SemiInitDroneSpec(pDrone);
        BrVector3Copy(&pDrone->actor->t.t.translate.t, &gDrone_path_nodes[pDrone->field_0x8_pathnode_id].position);
        break;
    case eDrone_state_RUN:
        DoNotDprintf_drone("DroneStateFuncReset() RUN");
        if (!gShow_drone_paths) {
            NewDroneState(pDrone, 2);
        }
        break;
    case eDrone_state_STOP:
        DoNotDprintf_drone("DroneStateFuncReset() STOP");
        break;
    default:
        break;
    }
}

inline void C2_HOOK_FASTCALL InitDroneDrivingInfo(tDrone_spec* pDrone) {
    pDrone->field_0xdc = 0;
    pDrone->field_0xe4 = 0.0f;
    pDrone->field_0x48 = 0.0f;
    pDrone->field_0x4c = 0.0f;
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// STUB: CARMA2_HW 0x0044d2a0
// STUB: CARMA2_SW 0x0044d050
// STUB: CARMA2_CHEAT 0x0044d7f0
void C2_HOOK_FASTCALL MoveThisDronePlane(tDrone_spec* pDrone) {
    NOT_IMPLEMENTED();
}

// STUB: CARMA2_HW 0x0044e540
// STUB: CARMA2_SW 0x0044e2e0
// STUB: CARMA2_CHEAT 0x0044ea90
void C2_HOOK_FASTCALL MoveThisDroneCar(tDrone_spec* pDrone) {
    NOT_IMPLEMENTED();
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x0044cfd0
// FUNCTION: CARMA2_SW 0x0044cd80
// FUNCTION: CARMA2_CHEAT 0x0044d520
void C2_HOOK_FASTCALL PipeDroneMatrix(tDrone_spec* pDrone) {
    tCompressed_matrix34 compressed_mat;
    br_scalar radius;
    br_scalar speed;

    BrVector3Set(&compressed_mat.m[0],
        DRScalarToU16(pDrone->actor->t.t.mat.m[0][0], -1.f, 1.f),
        DRScalarToU16(pDrone->actor->t.t.mat.m[0][1], -1.f, 1.f),
        DRScalarToU16(pDrone->actor->t.t.mat.m[0][2], -1.f, 1.f));
    BrVector3Set(&compressed_mat.m[1],
        DRScalarToU16(pDrone->actor->t.t.mat.m[1][0], -1.f, 1.f),
        DRScalarToU16(pDrone->actor->t.t.mat.m[1][1], -1.f, 1.f),
        DRScalarToU16(pDrone->actor->t.t.mat.m[1][2], -1.f, 1.f));
    BrVector3Set(&compressed_mat.m[2],
        DRScalarToU16(pDrone->actor->t.t.mat.m[2][0], -1.f, 1.f),
        DRScalarToU16(pDrone->actor->t.t.mat.m[2][1], -1.f, 1.f),
        DRScalarToU16(pDrone->actor->t.t.mat.m[2][2], -1.f, 1.f));
    BrVector3Set(&compressed_mat.m[3],
        DRScalarToU16(pDrone->actor->t.t.mat.m[3][0], -1000.f, 1000.f),
        DRScalarToU16(pDrone->actor->t.t.mat.m[3][1], -1000.f, 1000.f),
        DRScalarToU16(pDrone->actor->t.t.mat.m[3][2], -1000.f, 1000.f));

    radius = MIN(pDrone->h_radius, 100.f);
    speed = pDrone->left_turn ? pDrone->field_0x48 : -pDrone->field_0x48;
    PipeSingleDroneCornerPos(pDrone, DRScalarToU16(speed, -500.f, 500.f), DRScalarToU16(pDrone->field_0x74, 0.f, 1.f), DRScalarToU16(radius, 0.f, 100.f), &compressed_mat);
}

inline void C2_HOOK_FASTCALL PossiblyPipeDroneMovement(tDrone_spec* pDrone) {
    if (pDrone->field_0xdc == 1) {
        PipeSingleDroneStraightPos(pDrone, pDrone->field_0x10,
            DRScalarToU16(pDrone->field_0x48, -500.0f, 500.0f),
            DRScalarToU16(pDrone->field_0x4c, 0.0f, 255.0f));
    } else if (pDrone->field_0xdc == 2) {
        PipeDroneMatrix(pDrone);
    } else {
        PDEnterDebugger("Keith");
    }
}

// FUNCTION: CARMA2_HW 0x0044d1d0
// FUNCTION: CARMA2_SW 0x0044cf80
// FUNCTION: CARMA2_CHEAT 0x0044d720
void C2_HOOK_FASTCALL DroneStateFuncControlledMovement(tDrone_spec* pDrone, tDroneStateFuncState pState) {

    switch (pState) {
    case eDrone_state_START:
        DoNotDprintf_drone("DroneStateFuncControlledMovement() START");
        InitDroneDrivingInfo(pDrone);
        break;
    case eDrone_state_RUN:
        DoNotDprintf_drone("DroneStateFuncControlledMovement() RUN");
        if (pDrone->field_0x44) {
            switch (pDrone->form->type) {
            case kDroneType_plane:
                MoveThisDronePlane(pDrone);
                break;
            default:
                MoveThisDroneCar(pDrone);
                break;
            }
            PossiblyPipeDroneMovement(pDrone);
        }
        break;
    default:
        DoNotDprintf_drone("DroneStateFuncControlledMovement() DEFAULT");
        break;
    }
}

inline void C2_HOOK_FASTCALL DoDroneHaltingStuff(tDrone_spec* pDrone) {

    pDrone->collision_info.field_0x1a0 = 0x100000;
    PHILSetObjectProperty(&pDrone->collision_info, 3, 1);
    pDrone->field_0x5d4 = 0;
}

// FUNCTION: CARMA2_HW 0x0044eb70
// FUNCTION: CARMA2_SW 0x0044e910
// FUNCTION: CARMA2_CHEAT 0x0044f0c0
void C2_HOOK_FASTCALL DroneStateFuncPhysicsActive(tDrone_spec* pDrone, tDroneStateFuncState pState) {

    switch (pState) {
    case eDrone_state_RUN:
        DoNotDprintf_drone("DroneStateFuncPhysicsActive() RUN");
        if ((!pDrone->field_0x44 || ((pDrone->form->flags & 0x4) && !pDrone->field_0x45)) && (pDrone->form->flags & 0x2)) {
            RemoveDroneFromPHIL(pDrone);
            DoDroneHaltingStuff(pDrone);
            NewDroneState(pDrone, 1);
        }
        break;
    default:
        break;
    }
}

// FUNCTION: CARMA2_HW 0x0044ec50
// FUNCTION: CARMA2_SW 0x0044e9f0
// FUNCTION: CARMA2_CHEAT 0x0044f1a0
void C2_HOOK_FASTCALL DroneStateFuncStationaryPassive(tDrone_spec* pDrone, tDroneStateFuncState pState) {

    switch (pState) {
    case eDrone_state_RUN:
        DoNotDprintf_drone("DroneStateFuncStationaryPassive() RUN");
        if ((!pDrone->field_0x44 || ((pDrone->form->flags & 0x4) && !pDrone->field_0x45)) && (pDrone->form->flags & 0x2)) {
            NewDroneState(pDrone, 1);
        }
        break;
    default:
        break;
    }
}

inline int C2_HOOK_FASTCALL GetNewCrushyModelForDrone(tDrone_spec* pDrone) {
    int i;

    for (i = 0; i < pDrone->form->count_models; i++) {
        if (!pDrone->form->field_0x80[i]) {
            pDrone->form->field_0x80[i] = 1;
            pDrone->field_0xf4 = i;
            pDrone->model_actor->model = pDrone->form->models[i];
            return 1;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0044ecf0
// FUNCTION: CARMA2_SW 0x0044ea90
// FUNCTION: CARMA2_CHEAT 0x0044f240
void C2_HOOK_FASTCALL SetTrafficOn(int pTraffic_on) {

    gTraffic_disabled = !pTraffic_on;
}

// FUNCTION: CARMA2_HW 0x0044ed00
// FUNCTION: CARMA2_SW 0x0044eaa0
// FUNCTION: CARMA2_CHEAT 0x0044f250
int C2_HOOK_FASTCALL OtherPerambulatoryInstasificationIsEnablificated(void) {

    return !gTraffic_disabled;
}

// FUNCTION: CARMA2_HW 0x0044ed10
// FUNCTION: CARMA2_SW 0x0044eab0
// FUNCTION: CARMA2_CHEAT 0x0044f260
void C2_HOOK_FASTCALL LoadPanGameDroneInfo(void) {
    tPath_name the_path;
    char s[256];
    FILE* f;
    char* str;
    int version;

    strcpy(the_path, gApplication_path);
    PathCat(the_path, the_path, "DRONES");
    PathCat(the_path, the_path, "DRONE.TXT");
    f = DRfopen(the_path, "rt");
    if (f == NULL) {
        FatalError(kFatalError_UnableToOpenDroneFileOrFileCorrupted_S, the_path);
    }
    GetALineAndDontArgue(f, s);
    strtok(s, "\t ,/");
    if (strcmp(s, "VERSION") == 0) {
        str = strtok(NULL, "\t ,/");
        if (sscanf(str, "%d", &version) != 1) {
            FatalError(kFatalError_UnableToOpenDroneFileOrFileCorrupted_S, the_path);
        }
    } else {
        FatalError(kFatalError_UnableToOpenDroneFileOrFileCorrupted_S, the_path);
    }
    gCount_drone_forms = 0;
    memset(gDrone_forms, 0, sizeof(gDrone_forms));
    GetALineAndDontArgue(f, s);
    while (gCount_drone_forms < 64 && strcmp(s, "END OF DRONES") != 0 && !PFfeof(f)) {
        LoadDroneTypeInfo(s);
        GetALineAndDontArgue(f, s);
        gCount_drone_forms++;
    }
    PFfclose(f);
}

// FUNCTION: CARMA2_HW 0x0044f700
// FUNCTION: CARMA2_SW 0x0044f4a0
// FUNCTION: CARMA2_CHEAT 0x0044fc50
void C2_HOOK_FASTCALL InitDrones(tRace_info* pRace_info) {
    /* FIXME: InitialiseAIWorldForRace passes pRace_info in ecx; the Mac version has no parameter */
    int i;

    gDrones_unmodified = 1;
    gCount_rendered_drones = 0;
    gCurrent_selected_drone = 0;
    gDAT_006820d4 = 0;
    gDAT_006844fc = 0;
    gINT_00681fb0 = 0;
    for (i = 0; i < gCount_drones; i++) {
        NewDroneState(&gDrone_specs[i], 1);
        if (gDrone_specs[i].form->type == kDroneType_plane) {
            StartProcessingThisDrone(&gDrone_specs[i]);
        }
    }
}

// FUNCTION: CARMA2_HW 0x0044fc10
// FUNCTION: CARMA2_SW 0x0044f9b0
// FUNCTION: CARMA2_CHEAT 0x00450160
void C2_HOOK_FASTCALL DisposeDronesRaceStuff(void) {
    int i;

    if (gCount_drones == 0) {
        return;
    }

    for (i = 0; i < gCount_drones; i++) {

        if (gDrone_specs[i].actor->parent != NULL) {
            BrActorRemove(gDrone_specs[i].actor);
        }
        BrActorFree(gDrone_specs[i].actor);
        RemoveDroneFromPHIL(&gDrone_specs[i]);
        if (gDrone_specs[i].field_0x46) {
            FreeShape(gDrone_specs[i].collision_info.shape);
            gDrone_specs[i].field_0x46 = 0;
        }

        if (gDrone_specs[i].funk_grooves != NULL) {
            BrMemFree(gDrone_specs[i].funk_grooves);
            gDrone_specs[i].funk_grooves = NULL;
        }
    }

    for (i = 0; i < gCount_drone_forms; i++) {

        if (gDrone_forms[i].field_0x80 != NULL) {
            int j;

            BrMemFree(gDrone_forms[i].field_0x80);
            gDrone_forms[i].field_0x80 = NULL;
            for (j = 0; j < gDrone_forms[i].count_models; j++) {
                BrModelRemove(gDrone_forms[i].models[j]);
                gDrone_forms[i].models[j]->nfaces = 0;
                gDrone_forms[i].models[j]->faces = NULL;
                BrModelFree(gDrone_forms[i].models[j]);
            }
            if (gDrone_forms[i].models != NULL) {
                BrMemFree(gDrone_forms[i].models);
                gDrone_forms[i].models = NULL;
            }
        }
    }
    ClearOutStorageSpace(&gDroneStorage);
    BrMemFree(gDrone_specs);
    gDrone_specs = NULL;
    gCount_drones = 0;
    BrMemFree(gDrone_path_nodes);
    gDrone_path_nodes = NULL;
    gCount_drone_path_nodes = 0;
}

// FUNCTION: CARMA2_HW 0x0044fda0
// FUNCTION: CARMA2_SW 0x0044fb40
// FUNCTION: CARMA2_CHEAT 0x004502f0
void C2_HOOK_FASTCALL LoadPerRaceDroneStuff(void) {
    int i;
    int j;
    int count;
    tDrone_form* form;
    br_model* model;

    for (i = 0; i < gCount_drone_forms; i++) {
        form = &gDrone_forms[i];
        form->field_0x6c = 0;
        form->model_start = -1;
        form->model_end = 0;
        form->model_index = -1;
        form->count_models = 0;
        form->field_0x80 = NULL;
        form->models = NULL;
    }
    for (i = 0; i < gCount_drones; i++) {
        gDrone_specs[i].form->field_0x6c++;
        LoadDrone(i);
    }
    for (i = 0; i < gCount_drone_forms; i++) {
        form = &gDrone_forms[i];
        if (form->field_0x6c != 0) {
            if (form->crushability != 0.0f) {
                if ((int)form->field_0x6c > 10) {
                    count = 10;
                } else {
                    count = form->field_0x6c;
                }
            } else {
                count = 0;
            }
            form->count_models = count;
            if (form->count_models != 0) {
                form->models = BrMemCalloc(form->count_models, sizeof(br_model*), kMem_drone_model_dup);
                form->field_0x80 = BrMemCalloc(form->count_models, sizeof(tU8), kMem_drone_model_dup);
                for (j = 0; j < form->count_models; j++) {
                    model = gDroneStorage.models[form->model_index];
                    form->models[j] = BrModelAllocate(model->identifier, model->nvertices, 0);
                    form->models[j]->flags |= BR_MODF_UPDATEABLE;
                    ResetDroneCrushyModel(model, form->models[j]);
                    BrModelAdd(form->models[j]);
                }
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x00450b50
// FUNCTION: CARMA2_SW 0x004508e0
// FUNCTION: CARMA2_CHEAT 0x004510a0
tDrone_crush_data* C2_HOOK_FASTCALL GetDroneCrushData(tPhysics_object* pObject) {
    tDrone_spec* drone;

    drone = pObject->owner;
    if (drone->form->crushability == 0.0f) {
        return NULL;
    }
    if (drone->field_0xf4 < 0 && !GetNewCrushyModelForDrone(drone)) {
        return NULL;
    }
    gDrone_crush_data.model = drone->model_actor->model;
    gDrone_crush_data.crushability = drone->form->crushability;
    gDrone_crush_data.bounds = drone->form->field_0x54;
    return &gDrone_crush_data;
}

inline void C2_HOOK_FASTCALL AllocateAndInitDrones(void) {
    int i;
    int drone_i;

    drone_i = 0;
    gDrone_specs = BrMemAllocate(gCount_drones * sizeof(tDrone_spec), kMem_drone_specs);
    for (i = 0; i < gCount_drone_path_nodes; i++) {
        if (gDrone_path_nodes[i].type >= 0) {
            InitDroneSpec(&gDrone_specs[drone_i], i);
            gDrone_specs[drone_i].id = drone_i;
            drone_i++;
        }
    }
}

// FUNCTION: CARMA2_HW 0x00450bf0
// FUNCTION: CARMA2_SW 0x00450980
// FUNCTION: CARMA2_CHEAT 0x00451140
void C2_HOOK_FASTCALL LoadInDronePaths(FILE* pF) {
    char s[256];
    char s2[256];
    char* res;
    int version;
    int i;
    int j;
    br_scalar float_buffer[12];
    tDrone_path_node* node;

    DoNotDprintf_drone("Start of LoadInDronePaths()...");
    do {
        res = GetALineAndDontArgue(pF, s);
    } while (res != NULL && strcmp("START OF DRONE PATHS", s) != 0);
    if (res == NULL) {
        PDFatalError("Corrupt race text file - No drone path info");
    }
    gCount_drones = 0;
    gCount_drone_path_nodes = 0;
    if (gNet_mode == eNet_mode_none && !gTraffic_disabled) {
        version = GetAnInt(pF);
        if (version > 0) {
            if (version != 2) {
                PDFatalError("Drones paths are not version 2");
            }
            gCount_drone_path_nodes = GetAnInt(pF);
            if (gCount_drone_path_nodes != 0) {
                gDrone_path_nodes = BrMemAllocate(gCount_drone_path_nodes * sizeof(tDrone_path_node), kMem_drone_paths);
            }
            for (i = 0; i < gCount_drone_path_nodes; i++) {
                node = &gDrone_path_nodes[i];
                GetNScalars(pF, 3, float_buffer);
                node->position.v[0] = float_buffer[0];
                node->position.v[1] = float_buffer[1];
                node->position.v[2] = float_buffer[2];
                s[0] = '\0';
                GetAString(pF, s);
                Uppercaseificate(s, s);
                node->type = -1;
                if (strlen(s) != 0) {
                    if (strcmp(s, "NONE") != 0) {
                    for (j = 0; j < gCount_drone_forms; j++) {
                        if (strcmp(s, gDrone_forms[j].name) == 0) {
                            node->type = j;
                        }
                    }
                    if (node->type < 0) {
                        sprintf(s2, "ERROR - '%s' no such drone type in drone node %d", s, i);
                        PDFatalError(s2);
                    }
                    }
                } else {
                    sprintf(s, "Corrupt race text file - drone type corrupt in drone node %d", i);
                    PDFatalError(s);
                }
                GetNScalars(pF, 1, float_buffer);
                node->field_0x12e = (tU8)float_buffer[0];
                node->count_sections = GetAnInt(pF);
                if (node->count_sections > REC2_ASIZE(node->sections)) {
                    sprintf(s, "ERROR - drone node %d has too many sections", i);
                    PDFatalError(s);
                }
                for (j = 0; j < node->count_sections; j++) {
                    GetNScalars(pF, 4, float_buffer);
                    node->sections[j].node1 = (tS16)float_buffer[0];
                    node->sections[j].node2 = (tS16)float_buffer[1];
                    node->sections[j].field_0x21 = (tU8)float_buffer[2];
                    node->sections[j].type = (tU8)float_buffer[3];
                    if (node->sections[j].type > 7) { // FIXME: introduce enum for drone section type
                        PDEnterDebugger("Weird type for drone section");
                    }
                }
                if (node->type >= 0) {
                    // FIXME: add constant for maximum drone count
                    if (gCount_drones < 200) {
                        gCount_drones++;
                    } else {
                        sprintf(s, "Too many drones in race (limit %d)", 200);
                        PDFatalError(s);
                    }
                }
            }
        }
    }
    do {
        res = GetALineAndDontArgue(pF, s);
    } while (res != NULL && strcmp("END OF DRONE PATHS", s) != 0);
    PreprocessDronePaths();
    AllocateAndInitDrones();
    DoNotDprintf_drone("End of LoadInDronePaths(), totals:");
    DoNotDprintf_drone("Nodes: %d", gCount_drone_path_nodes);
}

// FUNCTION: CARMA2_HW 0x004512d0
// FUNCTION: CARMA2_SW 0x00451060
// FUNCTION: CARMA2_CHEAT 0x00451820
void C2_HOOK_FASTCALL DronePreCollisionStuff(void) {
    gINT_00681fb0 = 0;
    gFrame++;
}

// FUNCTION: CARMA2_HW 0x004512f0
// FUNCTION: CARMA2_SW 0x00451080
// FUNCTION: CARMA2_CHEAT 0x00451840
void C2_HOOK_FASTCALL DoDronePerGameFrameStuff(void) {
    int i;

    UpdateEditModels();
    gDAT_006844fc = 0;
    gDAT_006820d4 = 0;
    if (gDrones_unmodified) {
        for (i = 0; i < gCount_drones; i++) {
            DoDroneDistanceChecks(&gDrone_specs[i]);
            if (gDrone_specs[i].current_state != 5) {
                ProcessThisDrone(i);
            }
            DoNotDprintf_drone("FINISHED processing Drone %d, state %d", gDrone_specs[i].id, gDrone_specs[i].current_state);
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00451e70
// FUNCTION: CARMA2_SW 0x00451c00
// FUNCTION: CARMA2_CHEAT 0x004523c0
void C2_HOOK_FASTCALL DoDroneFunkyGroovyThings(tDrone_spec* pDrone) {
    tFunk_groove* groove;
    float position;
    float speed;
    float f;
    int left_turn;
    int i;
    float delta_time;
    float angle;

    delta_time = (float)(gAction_replay_mode ? gFrame_period / 1000.0 : gDrone_delta_time);
    position = gAction_replay_mode ? pDrone->field_0xe0 : pDrone->field_0x74;
    speed = gAction_replay_mode ? pDrone->field_0xe4 : pDrone->field_0x48;
    if (gAction_replay_mode) {
        if (speed < 0.0f) {
            speed = -speed;
            left_turn = 0;
        } else {
            left_turn = 1;
        }
    } else {
        left_turn = pDrone->left_turn;
    }
    if (pDrone->funk_grooves == NULL) {
        return;
    }
    if (!gAction_replay_mode && (pDrone->current_state == 3 || pDrone->current_state == 4)) {
        return;
    }
    for (i = 0; i < pDrone->funk_grooves->count; i++) {
        groove = &pDrone->funk_grooves->items[i];

        switch (groove->type) {
        case eFunk_groove_type_spinny_groove:
            if (groove->spinny.speed_control) {
                angle = speed * delta_time / groove->spinny.omega;
            } else {
                angle = 0.0f;
            }
            if (!groove->spinny.reverse) {
                angle = -angle;
            }
            switch (groove->spinny.axis) {
            case tFunk_groove_axis_x:
                BrMatrix34PreRotateX(&groove->actor->t.t.mat, (br_angle)(angle * 65536.0f));
                break;
            case tFunk_groove_axis_y:
                BrMatrix34PreRotateY(&groove->actor->t.t.mat, (br_angle)(angle * 65536.0f));
                break;
            case tFunk_groove_axis_z:
                BrMatrix34PreRotateZ(&groove->actor->t.t.mat, (br_angle)(angle * 65536.0f));
                break;
            }
            break;
        case eFunk_groove_type_steering_groove:
            if (gAction_replay_mode) {
                f = (10.0f - MIN(10.0f, MAX(0.0f, pDrone->field_0xe8))) / 70.0f;
            } else if (pDrone->field_0xdc == 2) {
                f = (10.0f - MIN(10.0f, MAX(0.0f, pDrone->h_radius))) / 70.0f;
            } else {
                f = 0.0f;
            }
            if (position < 0.5) {
                angle = position;
            } else {
                angle = 1.0f - position;
            }
            angle = angle * f * 2.0f;
            if (groove->steering.reverse) {
                angle = -angle;
            }
            if (left_turn) {
                angle = -angle;
            }
            BrVector3Set((br_vector3*)groove->actor->t.t.mat.m[0], 1.0f, 0.0f, 0.0f);
            BrVector3Set((br_vector3*)groove->actor->t.t.mat.m[1], 0.0f, 1.0f, 0.0f);
            BrVector3Set((br_vector3*)groove->actor->t.t.mat.m[2], 0.0f, 0.0f, 1.0f);
            BrMatrix34PreRotateY(&groove->actor->t.t.mat, (br_angle)(angle * 65536.0f));
            if (pDrone->field_0xdc == 2) {
                DoNotDprintf_drone("STEERING GROOVE: rot %f, h_radius %f, reverse %d, left_turn %d",
                    angle, pDrone->h_radius, groove->steering.reverse, pDrone->left_turn);
            }
            break;
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// MyDroneHathCollideth

// MyDroneHathHalteth

// MoveMyDroneBaby

#ifdef REC2_CHEAT
// FUNCTION: CARMA2_CHEAT 0x00452980
void C2_HOOK_FASTCALL DumpDronePhysicsState(const tPhysics_object* pObject) {
    tDrone_spec* drone;
    br_vector3 tv;
    br_vector3 tv2;

    drone = pObject->owner;
    BrVector3Sub(&tv, &pObject->actor->t.t.translate.t, (br_vector3*)pObject->transform_matrix.m[3]);
    DoNotDprintf_drone("************");
    DoNotDprintf_drone("%d: DRONE PHYSICS WARNING - Drone index %d", gFrame, drone->id);
    DoNotDprintf_drone("guilty length %f", BrVector3Length(&tv));
    DoNotDprintf_drone("State %d, last state %d, last last state %d", drone->current_state, drone->prev_states[0], drone->prev_states[1]);
    if (pObject->actor == drone->actor) {
        DoNotDprintf_drone("Object and drone actors are the same thing. OK.");
    } else {
        DoNotDprintf_drone("FUCKING HELL! Object and drone actors differ!");
    }
    BrVector3Sub(&tv2, &pObject->actor->t.t.translate.t, &drone->pos);
    CrappyLittleVector3DPrintf("Object matrix-to-actor v", &tv);
    CrappyLittleVector3DPrintf("Alleged current_v", &tv2);
    CrappyLittleVector3DPrintf("Drone spec current_v", &drone->field_0x18);
}
#endif

// FUNCTION: CARMA2_HW 0x004525c0
// FUNCTION: CARMA2_SW 0x00452350
void C2_HOOK_FASTCALL DroneLookWhereYoureGoingYouBlindCunt(void) {
}

// FUNCTION: CARMA2_HW 0x004525d0
// FUNCTION: CARMA2_SW 0x00452360
void C2_HOOK_FASTCALL SelectNextDrone(void) {
    char s[64];

    gCurrent_selected_drone++;
    if (gCurrent_selected_drone >= gCount_drones) {
        gCurrent_selected_drone = 0;
    }
    sprintf(s, "Drone %d", gCurrent_selected_drone);
    NewTextHeadupSlot(4, 0, 3000, -1, s);
}

// FUNCTION: CARMA2_HW 0x00452620
// FUNCTION: CARMA2_SW 0x004523b0
void C2_HOOK_FASTCALL SelectPreviousDrone(void) {
    char s[64];

    if (gCount_drones != 0) {
        gCurrent_selected_drone--;
        if (gCurrent_selected_drone < 0) {
            gCurrent_selected_drone = gCount_drones - 1;
        }
    }
    sprintf(s, "Drone %d", gCurrent_selected_drone);
    NewTextHeadupSlot(4, 0, 3000, -1, s);
}

// FUNCTION: CARMA2_HW 0x00452680
// FUNCTION: CARMA2_SW 0x00452410
// FUNCTION: CARMA2_CHEAT 0x00452bd0
int C2_HOOK_FASTCALL OKToViewDrones(void) {
    return 0;
}

// FUNCTION: CARMA2_HW 0x00452690
// FUNCTION: CARMA2_SW 0x00452420
br_matrix34* C2_HOOK_FASTCALL GetCurrentViewDroneMat(void) {
    return &gDrone_specs[gCurrent_selected_drone].actor->t.t.mat;
}

// FUNCTION: CARMA2_HW 0x004526c0
// FUNCTION: CARMA2_SW 0x00452450
// FUNCTION: CARMA2_CHEAT 0x00452c20
br_vector3* C2_HOOK_FASTCALL GetCurrentViewDroneDirection(void) {

    StartRenderingThisDrone(&gDrone_specs[gCurrent_selected_drone]);
    if (BrVector3LengthSquared(&gDrone_specs[gCurrent_selected_drone].field_0x18) > 0.0f) {
        return &gDrone_specs[gCurrent_selected_drone].field_0x18;
    } else {
        return &gDefault_drone_direction;
    }
}

// ApplyDroneRender2

// FUNCTION: CARMA2_HW 0x00452880
// FUNCTION: CARMA2_SW 0x00452610
// FUNCTION: CARMA2_CHEAT 0x00452de0
void C2_HOOK_FASTCALL ApplyDroneStraightPos2(int pDrone_id, tDrone_path_node_section* pSection, tU16 pSpeed, tU16 pDistance) {
    br_vector3 direction;
    tDrone_spec* drone;

    drone = &gDrone_specs[pDrone_id];
    drone->field_0xe4 = DRU16ToScalar(pSpeed, -500.0f, 500.0f);
    drone->field_0xe0 = 0.0f;
    BrVector3Scale(&direction, &pSection->field_0x10, pSection->field_0x1c - DRU16ToScalar(pDistance, 0.0f, 255.0f));
    BrVector3Negate(&direction, &direction);
    BrVector3Add(&drone->actor->t.t.translate.t, &gDrone_path_nodes[pSection->node1].position, &direction);
    BrVector3Copy(&direction, &pSection->field_0x10);
    if (drone->form->flags & 0x10) {
        direction.v[1] = 0.0f;
    }
    PointActorAlongThisBloodyVector(drone->actor, &direction);
    DoDroneFunkyGroovyThings(drone);
}

// FUNCTION: CARMA2_HW 0x004529d0
// FUNCTION: CARMA2_SW 0x00452760
// FUNCTION: CARMA2_CHEAT 0x00452f30
void C2_HOOK_FASTCALL ApplyDroneCornerPos2(int pDrone_id, tU16 pSpeed, tU16 pField_0x74, tU16 pRadius, const tCompressed_matrix34* pMatrix) {
    tDrone_spec* drone;

    drone = &gDrone_specs[pDrone_id];
    drone->field_0xe4 = DRU16ToScalar(pSpeed, -500.0f, 500.0f);
    drone->field_0xe0 = DRU16ToScalar(pField_0x74, 0.0f, 1.0f);
    drone->field_0xe8 = DRU16ToScalar(pRadius, 0.0f, 100.0f);
    drone->actor->t.t.mat.m[0][0] = DRU16ToScalar(pMatrix->m[0].v[0], -1.0f, 1.0f);
    drone->actor->t.t.mat.m[0][1] = DRU16ToScalar(pMatrix->m[0].v[1], -1.0f, 1.0f);
    drone->actor->t.t.mat.m[0][2] = DRU16ToScalar(pMatrix->m[0].v[2], -1.0f, 1.0f);
    drone->actor->t.t.mat.m[1][0] = DRU16ToScalar(pMatrix->m[1].v[0], -1.0f, 1.0f);
    drone->actor->t.t.mat.m[1][1] = DRU16ToScalar(pMatrix->m[1].v[1], -1.0f, 1.0f);
    drone->actor->t.t.mat.m[1][2] = DRU16ToScalar(pMatrix->m[1].v[2], -1.0f, 1.0f);
    drone->actor->t.t.mat.m[2][0] = DRU16ToScalar(pMatrix->m[2].v[0], -1.0f, 1.0f);
    drone->actor->t.t.mat.m[2][1] = DRU16ToScalar(pMatrix->m[2].v[1], -1.0f, 1.0f);
    drone->actor->t.t.mat.m[2][2] = DRU16ToScalar(pMatrix->m[2].v[2], -1.0f, 1.0f);
    drone->actor->t.t.mat.m[3][0] = DRU16ToScalar(pMatrix->m[3].v[0], -1000.0f, 1000.0f);
    drone->actor->t.t.mat.m[3][1] = DRU16ToScalar(pMatrix->m[3].v[1], -1000.0f, 1000.0f);
    drone->actor->t.t.mat.m[3][2] = DRU16ToScalar(pMatrix->m[3].v[2], -1000.0f, 1000.0f);
    DoDroneFunkyGroovyThings(drone);
}

// FUNCTION: CARMA2_HW 0x00452f40
// FUNCTION: CARMA2_SW 0x00452cd0
// FUNCTION: CARMA2_CHEAT 0x004534a0
void C2_HOOK_FASTCALL ReallocModelFacesAndVertices(br_model* pModel, int pCount_faces, int pCount_vertices) {
    int i;
    br_vertex* vertices;
    br_face* faces;

    vertices = BrResAllocate(pModel, pCount_vertices * sizeof(br_vertex), BR_MEMORY_VERTICES);
    BrBlockFill(vertices, 0, pCount_vertices * sizeof(br_vertex) / sizeof(br_uint_32));
    if (pModel->nvertices != 0) {
        for (i = 0; i < (pModel->nvertices < pCount_vertices ? pModel->nvertices : pCount_vertices); i++) {
            vertices[i] = pModel->vertices[i];
        }
        BrResRemove(pModel->vertices);
        BrResFree(pModel->vertices);
    }
    pModel->nvertices = pCount_vertices;
    pModel->vertices = vertices;
    faces = BrResAllocate(pModel, pCount_faces * sizeof(br_face), BR_MEMORY_FACES);
    BrBlockFill(faces, 0, pCount_faces * sizeof(br_face) / sizeof(br_uint_32));
    if (pModel->nfaces != 0) {
        for (i = 0; i < (pModel->nfaces < pCount_faces ? pModel->nfaces : pCount_faces); i++) {
            faces[i] = pModel->faces[i];
        }
        BrResRemove(pModel->faces);
        BrResFree(pModel->faces);
    }
    pModel->nfaces = pCount_faces;
    pModel->faces = faces;
}

inline void C2_HOOK_FASTCALL CalcNFacesAndVerticesInEditModel(int* pCount_faces, int* pCount_vertices) {
    int i;
    int j;

    *pCount_faces = gCount_drone_path_nodes * 12;
    *pCount_vertices = gCount_drone_path_nodes * 8;
    for (i = 0; i < gCount_drone_path_nodes; i++) {
        for (j = 0; j < gDrone_path_nodes[i].count_sections; j++) {
            *pCount_faces += 2;
            *pCount_vertices += 4;
        }
    }
}

// FUNCTION: CARMA2_HW 0x00452ba0
// FUNCTION: CARMA2_SW 0x00452930
// FUNCTION: CARMA2_CHEAT 0x00453100
int C2_HOOK_FASTCALL InitialiseEditModelsEtc(void) {
    int count_faces;
    int count_vertices;
    int i;
    int j;
    tDrone_path_node* node;

    if (gStatic_drone_path_model_actor == NULL) {
        gStatic_drone_path_model_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
        BrActorAdd(gNon_track_actor, gStatic_drone_path_model_actor);
    }
    if (gDrone_path_model_actor == NULL) {
        gDrone_path_model_actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
        BrActorAdd(gNon_track_actor, gDrone_path_model_actor);
    }
    if (gStatic_drone_path_model == NULL) {
        gStatic_drone_path_model = BrModelAllocate("StaticDronePathModel", 3, 1);
        gStatic_drone_path_model->flags |= BR_MODF_GENERATE_TAGS | BR_MODF_KEEP_ORIGINAL | BR_MODF_DONT_WELD;
        BrModelAdd(gStatic_drone_path_model);
    }
    if (gElasticatey_drone_path_model == NULL) {
        gElasticatey_drone_path_model = BrModelAllocate("ElasticateyDronePathModel", 3, 1);
        gElasticatey_drone_path_model->flags |= BR_MODF_GENERATE_TAGS | BR_MODF_KEEP_ORIGINAL | BR_MODF_DONT_WELD;
        BrModelAdd(gElasticatey_drone_path_model);
    }
    if (gStatic_drone_path_model_actor == NULL || gDrone_path_model_actor == NULL || gStatic_drone_path_model == NULL || gElasticatey_drone_path_model == NULL) {
        return 0;
    }
    gStatic_drone_path_model_actor->model = gStatic_drone_path_model;
    gStatic_drone_path_model_actor->type = BR_ACTOR_MODEL;
    gStatic_drone_path_model_actor->render_style = gCount_drone_path_nodes != 0 ? BR_RSTYLE_FACES : BR_RSTYLE_NONE;
    gDrone_path_model_actor->model = gElasticatey_drone_path_model;
    gDrone_path_model_actor->type = BR_ACTOR_MODEL;
    gDrone_path_model_actor->render_style = gDrone_paths_elasticating ? BR_RSTYLE_FACES : BR_RSTYLE_NONE;
    ReallocModelFacesAndVertices(gElasticatey_drone_path_model, 2, 4);
    CalcNFacesAndVerticesInEditModel(&count_faces, &count_vertices);
    if (count_vertices > gStatic_drone_path_model_max_vertices || count_faces > gStatic_drone_path_model_max_faces) {
        ReallocModelFacesAndVertices(gStatic_drone_path_model, count_faces, count_vertices);
        gStatic_drone_path_model_max_vertices = count_vertices;
        gStatic_drone_path_model_max_faces = count_faces;
    } else {
        gStatic_drone_path_model->nvertices = count_vertices;
        gStatic_drone_path_model->nfaces = count_faces;
    }
    count_faces = 0;
    count_vertices = 0;
    for (i = 0; i < gCount_drone_path_nodes; i++) {
        if (i == gSelected_edit_drone_path) {
            MakeAIEditCubeHere(gStatic_drone_path_model, count_vertices, count_faces, &gDrone_path_nodes[i].position, gMat_dk_turq, gMat_lt_turq, gMat_lt_turq);
        } else if (gDrone_path_nodes[i].field_0x12e & 0x1) {
            MakeAIEditCubeHere(gStatic_drone_path_model, count_vertices, count_faces, &gDrone_path_nodes[i].position, gMat_dk_yel, gMat_md_yel, gMat_lt_yel);
        } else {
            MakeAIEditCubeHere(gStatic_drone_path_model, count_vertices, count_faces, &gDrone_path_nodes[i].position, gMat_dk_grn, gMat_md_grn, gMat_lt_grn);
        }
        count_faces += 12;
        count_vertices += 8;
    }
    for (i = 0; i < gCount_drone_path_nodes; i++) {
        node = &gDrone_path_nodes[i];
        for (j = 0; j < ((node->field_0x12e & 0x1) ? 1 : node->count_sections); j++) {
            if (node->field_0x12e & 0x1) {
                if (node->sections[j].node1 >= 0) {
                    MakeAISimpleEditSectionHere(gStatic_drone_path_model, count_vertices, count_faces, &node->position, &gDrone_path_nodes[node->sections[j].node1].position, gMat_dk_yel, gMat_lt_yel);
                }
            } else {
                MakeAISimpleEditSectionHere(gStatic_drone_path_model, count_vertices, count_faces, &node->position, &gDrone_path_nodes[node->sections[j].node1].position, gMat_dk_grn, gMat_lt_grn);
            }
            count_faces += 2;
            count_vertices += 4;
        }
    }
    if (count_vertices != 0) {
        BrModelUpdate(gStatic_drone_path_model, BR_MODU_ALL);
    } else {
        gStatic_drone_path_model_actor->render_style = BR_RSTYLE_NONE;
    }
    WriteOutDronePaths();
    return 1;
}

inline void C2_HOOK_FASTCALL UpdateEditModels(void) {

    if (gDrone_path_model_actor != NULL && gElasticatey_drone_path_model != NULL && gDrone_paths_elasticating && gSelected_drone_path_node_index >= 0) {
        MakeAISimpleEditSectionHere(gElasticatey_drone_path_model, 0, 0, &gDrone_path_nodes[gSelected_drone_path_node_index].position, &gProgram_state.current_car.car_master_actor->t.t.translate.t, gMat_dk_grn, gMat_lt_grn);
        BrModelUpdate(gElasticatey_drone_path_model, BR_MODU_ALL);
    }
    if (gSelected_edit_drone_path >= 0 && gTime_stamp_for_this_munging > gNext_drone_edit_path_munge) {
        gSelected_edit_drone_path = -1;
        InitialiseEditModelsEtc();
    }
    if (gSelected_drone_path_index >= 0) {
        if (gTime_stamp_for_this_munging % 1000 > 700) {
            gDrone_specs[gSelected_drone_path_index].actor->render_style = BR_RSTYLE_BOUNDING_FACES;
        } else {
            gDrone_specs[gSelected_drone_path_index].actor->render_style = BR_RSTYLE_FACES;
        }
    }
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif
// STUB: CARMA2_HW 0x00453050
// STUB: CARMA2_SW 0x00452de0
// STUB: CARMA2_CHEAT 0x004535b0
void C2_HOOK_FASTCALL WriteOutDronePaths(void) {
    NOT_IMPLEMENTED();
}
#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

