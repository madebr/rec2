/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "v1dbfile.h"

#include "actsupt.h"
#include "chunkids.h"
#include "dbsetup.h"
#include "matsupt.h"
#include "modsupt.h"
#include "regsupt.h"
#include "stackids.h"

#include "core/fw/brqsort.h"
#include "core/fw/datafile.h"
#include "core/fw/diag.h"
#include "core/fw/file.h"
#include "core/fw/genfile.h"
#include "core/fw/resource.h"
#include "core/fw/scratch.h"

#include "c2_stdlib.h"
#include "c2_string.h"

#include <stddef.h>

// GLOBAL: CARMA2_HW 0x00663490
// GLOBAL: CARMA2_SW 0x0065dc28
br_file_struct_member br_vertex_FM[] = {
    { DF_TYPE_BR_SCALAR, offsetof(br_vertex, p.v[0]), "p.v[X]", NULL },
    { DF_TYPE_BR_SCALAR, offsetof(br_vertex, p.v[1]), "p.v[Y]", NULL },
    { DF_TYPE_BR_SCALAR, offsetof(br_vertex, p.v[2]), "p.v[Z]", NULL },
};

// GLOBAL: CARMA2_HW 0x006634c0
// GLOBAL: CARMA2_SW 0x0065dc58
// GLOBAL: CARMA2_CHEAT 0x0066ad78
br_file_struct br_vertex_F = { "br_vertex", BR_ASIZE(br_vertex_FM), br_vertex_FM, sizeof(br_vertex) };

// GLOBAL: CARMA2_HW 0x006634d0
// GLOBAL: CARMA2_SW 0x0065dc68
br_file_struct_member br_vertex_uv_FM[] = {
    { DF_TYPE_BR_SCALAR, offsetof(br_vertex, map.v[0]), "map.v[0]", NULL },
    { DF_TYPE_BR_SCALAR, offsetof(br_vertex, map.v[1]), "map.v[1]", NULL },
};

// GLOBAL: CARMA2_HW 0x006634f0
// GLOBAL: CARMA2_SW 0x0065dc88
// GLOBAL: CARMA2_CHEAT 0x0066ada8
br_file_struct br_vertex_uv_F = { "br_vertex_uv", BR_ASIZE(br_vertex_uv_FM), br_vertex_uv_FM, sizeof(br_vertex) };

// GLOBAL: CARMA2_HW 0x00663500
// GLOBAL: CARMA2_SW 0x0065dc98
br_file_struct_member br_old_vertex_uv_FM[] = {
    { DF_TYPE_BR_SCALAR, offsetof(br_vertex, p.v[0]), "p.v[X]", NULL },
    { DF_TYPE_BR_SCALAR, offsetof(br_vertex, p.v[1]), "p.v[Y]", NULL },
    { DF_TYPE_BR_SCALAR, offsetof(br_vertex, p.v[2]), "p.v[Z]", NULL },
    { DF_TYPE_BR_SCALAR, offsetof(br_vertex, map.v[0]), "map.v[0]", NULL },
    { DF_TYPE_BR_SCALAR, offsetof(br_vertex, map.v[1]), "map.v[1]", NULL },
};

// GLOBAL: CARMA2_HW 0x00663550
// GLOBAL: CARMA2_SW 0x0065dce8
br_file_struct br_old_vertex_uv_F = { "br_old_vertex_uv", BR_ASIZE(br_old_vertex_uv_FM), br_old_vertex_uv_FM, sizeof(br_vertex) };

// GLOBAL: CARMA2_HW 0x00663560
// GLOBAL: CARMA2_SW 0x0065dcf8
br_file_struct_member br_face_FM[] = {
    { DF_TYPE_BR_UINT_16, offsetof(br_face, vertices), "vertices[0]", NULL },
    { DF_TYPE_BR_UINT_16, offsetof(br_face, vertices[1]), "vertices[1]", NULL },
    { DF_TYPE_BR_UINT_16, offsetof(br_face, vertices[2]), "vertices[2]", NULL },
    { DF_TYPE_BR_UINT_16, offsetof(br_face, smoothing), "smoothing", NULL },
    { DF_TYPE_BR_UINT_8, offsetof(br_face, flags), "flags", NULL },
};

// GLOBAL: CARMA2_HW 0x006635b0
// GLOBAL: CARMA2_SW 0x0065dd48
// GLOBAL: CARMA2_CHEAT 0x0066ae68
br_file_struct br_face_F = { "br_face", BR_ASIZE(br_face_FM), br_face_FM, sizeof(br_face) };

// GLOBAL: CARMA2_HW 0x006635c0
// GLOBAL: CARMA2_SW 0x0065dd58
br_file_struct_member br_old_face_1_FM[] = {
    { DF_TYPE_BR_UINT_16, offsetof(br_face, vertices[0]), "vertices[0]", NULL },
    { DF_TYPE_BR_UINT_16, offsetof(br_face, vertices[1]), "vertices[1]", NULL },
    { DF_TYPE_BR_UINT_16, offsetof(br_face, vertices[2]), "vertices[2]", NULL },
    { DF_TYPE_BR_UINT_8, offsetof(br_face, smoothing), "smoothing", NULL },
    { DF_TYPE_BR_UINT_8, offsetof(br_face, flags), "flags", NULL },
};

// GLOBAL: CARMA2_HW 0x00663610
// GLOBAL: CARMA2_SW 0x0065dda8
// GLOBAL: CARMA2_CHEAT 0x0066aec8
br_file_struct br_old_face_1_F = { "br_old_face_1", BR_ASIZE(br_old_face_1_FM), br_old_face_1_FM, sizeof(br_face) };

// GLOBAL: CARMA2_HW 0x00663620
// GLOBAL: CARMA2_SW 0x0065ddb8
br_file_struct_member br_old_face_FM[] = {
    { DF_TYPE_BR_UINT_16, offsetof(br_face, vertices[0]), "vertices[0]", NULL },
    { DF_TYPE_BR_UINT_16, offsetof(br_face, vertices[1]), "vertices[1]", NULL },
    { DF_TYPE_BR_UINT_16, offsetof(br_face, vertices[2]), "vertices[2]", NULL },
    { DF_TYPE_BR_UINT_16, offsetof(br_face, material), "material", NULL },
    { DF_TYPE_BR_UINT_32, offsetof(br_face, smoothing), "smoothing", NULL },
};

// GLOBAL: CARMA2_HW 0x00663670
// GLOBAL: CARMA2_SW 0x0065de08
// GLOBAL: CARMA2_CHEAT 0x0066af28
br_file_struct br_old_face_F ={ "br_old_face", BR_ASIZE(br_old_face_FM), br_old_face_FM, sizeof(br_face) };

// GLOBAL: CARMA2_HW 0x00663680
// GLOBAL: CARMA2_SW 0x0065de18
br_file_struct_member br_model_FM[] = {
    { DF_TYPE_BR_UINT_16, offsetof(br_model, flags), "flags", NULL },
    { DF_TYPE_ASCIZ, offsetof(br_model, identifier), "identifier", NULL },
};

// GLOBAL: CARMA2_HW 0x006636a0
// GLOBAL: CARMA2_SW 0x0065de38
// GLOBAL: CARMA2_CHEAT 0x0066af58
br_file_struct br_model_F ={ "br_model", BR_ASIZE(br_model_FM), br_model_FM, sizeof(br_model) };


// GLOBAL: CARMA2_HW 0x006636b0
// GLOBAL: CARMA2_SW 0x0065de48
br_file_struct_member br_old_model_1_FM[] = {
    { DF_TYPE_ASCIZ, offsetof(br_model, identifier), "identifier", NULL },
};

// GLOBAL: CARMA2_HW 0x006636c0
// GLOBAL: CARMA2_SW 0x0065de58
// GLOBAL: CARMA2_CHEAT 0x0066af78
br_file_struct br_old_model_1_F = { "br_old_model_1", 1, br_old_model_1_FM, sizeof(br_model) };

// GLOBAL: CARMA2_HW 0x006636d0
// GLOBAL: CARMA2_SW 0x0065de68
br_file_struct_member br_pivot_FM[] = {
    { DF_TYPE_BR_SCALAR, offsetof(br_model, pivot.v[0]), "pivot.v[X]", NULL },
    { DF_TYPE_BR_SCALAR, offsetof(br_model, pivot.v[1]), "pivot.v[Y]", NULL },
    { DF_TYPE_BR_SCALAR, offsetof(br_model, pivot.v[2]), "pivot.v[Z]", NULL },
};

// GLOBAL: CARMA2_HW 0x00663700
// GLOBAL: CARMA2_SW 0x0065de98
// GLOBAL: CARMA2_CHEAT 0x0066afb8
br_file_struct br_pivot_F = { "br_pivot", 3, br_pivot_FM, sizeof(br_model) };

// GLOBAL: CARMA2_HW 0x00663710
// GLOBAL: CARMA2_SW 0x0065dea8
br_file_struct_member br_material_old_FM[] = {
    { DF_TYPE_BR_COLOUR, offsetof(br_material, colour), "colour", NULL },
    { DF_TYPE_BR_UINT_8, offsetof(br_material, opacity), "opacity", NULL },
    { DF_TYPE_BR_UFRACTION, offsetof(br_material, ka), "ka", NULL },
    { DF_TYPE_BR_UFRACTION, offsetof(br_material, kd), "kd", NULL },
    { DF_TYPE_BR_UFRACTION, offsetof(br_material, ks), "ks", NULL },
    { DF_TYPE_BR_SCALAR, offsetof(br_material, power), "power", NULL },
    { DF_TYPE_BR_UINT_16, offsetof(br_material, flags), "flags", NULL },
    { DF_TYPE_BR_VECTOR2, offsetof(br_material, map_transform.m[0]), "map_transform.m[0]", NULL },
    { DF_TYPE_BR_VECTOR2, offsetof(br_material, map_transform.m[1]), "map_transform.m[1]", NULL },
    { DF_TYPE_BR_VECTOR2, offsetof(br_material, map_transform.m[2]), "map_transform.m[2]", NULL },
    { DF_TYPE_BR_UINT_8, offsetof(br_material, index_base), "index_base", NULL },
    { DF_TYPE_BR_UINT_8, offsetof(br_material, index_range), "index_range", NULL },
    { DF_TYPE_ASCIZ, offsetof(br_material, identifier), "identifier", NULL },
};

// GLOBAL: CARMA2_HW 0x006637e0
// GLOBAL: CARMA2_SW 0x0065df78
// GLOBAL: CARMA2_CHEAT 0x0066b098
br_file_struct br_material_old_F = { "br_material_old", BR_ASIZE(br_material_old_FM), br_material_old_FM, sizeof(br_material) };

// GLOBAL: CARMA2_HW 0x006637f0
// GLOBAL: CARMA2_SW 0x0065df88
br_file_struct_member br_material_FM[] = {
    { DF_TYPE_BR_COLOUR, offsetof(br_material, colour), "colour", NULL },
    { DF_TYPE_BR_UINT_8, offsetof(br_material, opacity), "opacity", NULL },
    { DF_TYPE_BR_UFRACTION, offsetof(br_material, ka), "ka", NULL },
    { DF_TYPE_BR_UFRACTION, offsetof(br_material, kd), "kd", NULL },
    { DF_TYPE_BR_UFRACTION, offsetof(br_material, ks), "ks", NULL },
    { DF_TYPE_BR_SCALAR, offsetof(br_material, power), "power", NULL },
    { DF_TYPE_BR_UINT_32, offsetof(br_material, flags), "flags", NULL },
    { DF_TYPE_BR_VECTOR2, offsetof(br_material, map_transform.m[0]), "map_transform.m[0]", NULL },
    { DF_TYPE_BR_VECTOR2, offsetof(br_material, map_transform.m[1]), "map_transform.m[1]", NULL },
    { DF_TYPE_BR_VECTOR2, offsetof(br_material, map_transform.m[2]), "map_transform.m[2]", NULL },
    { DF_TYPE_BR_UINT_8, offsetof(br_material, index_base), "index_base", NULL },
    { DF_TYPE_BR_UINT_8, offsetof(br_material, index_range), "index_range", NULL },
    { DF_TYPE_BR_SCALAR, offsetof(br_material, fog_min), "fog_min", NULL },
    { DF_TYPE_BR_SCALAR, offsetof(br_material, fog_max), "fog_max", NULL },
    { DF_TYPE_BR_COLOUR, offsetof(br_material, fog_colour), "fog_colour", NULL },
    { DF_TYPE_BR_INT_32, offsetof(br_material, subdivide_tolerance), "subdivide_tolerance", NULL },
    { DF_TYPE_ASCIZ, offsetof(br_material, identifier), "identifier", NULL },
};

// GLOBAL: CARMA2_HW 0x00663900
// GLOBAL: CARMA2_SW 0x0065e098
// GLOBAL: CARMA2_CHEAT 0x0066b1b8
br_file_struct br_material_F = { "br_material", BR_ASIZE(br_material_FM), br_material_FM, sizeof(br_material) };

// GLOBAL: CARMA2_HW 0x00663910
// GLOBAL: CARMA2_SW 0x0065e0a8
// GLOBAL: CARMA2_CHEAT 0x0066b1c8
br_df_material_map_item MaterialMaps[] = {
    { CHUNKID_MATERIAL_COLOUR_MAP, offsetof(br_material, colour_map), 0 },
    { CHUNKID_MATERIAL_INDEX_BLEND, offsetof(br_material, index_blend), 1 },
    { CHUNKID_MATERIAL_INDEX_SHADE, offsetof(br_material, index_shade), 1 },
    { CHUNKID_MATERIAL_SCREENDOOR, offsetof(br_material, screendoor), 1 },
    { CHUNKID_MATERIAL_INDEX_FOG, offsetof(br_material, index_fog), 1 },
};

// GLOBAL: CARMA2_HW 0x00663950
// GLOBAL: CARMA2_SW 0x0065e0e8
br_file_enum_member actor_type_FM[] = {
    { 0, "BR_ACTOR_NONE" },
    { 1, "BR_ACTOR_MODEL" },
    { 2, "BR_ACTOR_LIGHT" },
    { 3, "BR_ACTOR_CAMERA" },
    { 4, "_BR_ACTOR_RESERVED" },
    { 5, "BR_ACTOR_BOUNDS" },
    { 6, "BR_ACTOR_BOUNDS_CORRECT" },
    { 7, "BR_ACTOR_CLIP_PLANE" },
};

// GLOBAL: CARMA2_HW 0x00663990
// GLOBAL: CARMA2_SW 0x0065e128
br_file_enum actor_type_F ={ BR_ASIZE(actor_type_FM), actor_type_FM };

// GLOBAL: CARMA2_HW 0x00663998
// GLOBAL: CARMA2_SW 0x0065e130
br_file_enum_member render_style_FM[] = {
    { 0, "BR_RSTYLE_DEFAULT"},
    { 1, "BR_RSTYLE_NONE"},
    { 2, "BR_RSTYLE_POINTS"},
    { 3, "BR_RSTYLE_EDGES"},
    { 4, "BR_RSTYLE_FACES"},
    { 5, "BR_RSTYLE_BOUNDING_POINTS"},
    { 6, "BR_RSTYLE_BOUNDING_EDGES"},
    { 7, "BR_RSTYLE_BOUNDING_FACES"},
};

// GLOBAL: CARMA2_HW 0x006639d8
// GLOBAL: CARMA2_SW 0x0065e170
br_file_enum render_style_F = { 8, render_style_FM };

// GLOBAL: CARMA2_HW 0x006639e0
// GLOBAL: CARMA2_SW 0x0065e178
br_file_struct_member br_actor_FM[] = {
    { DF_TYPE_ENUM_8, offsetof(br_actor, type), "type", &actor_type_F },
    { DF_TYPE_ENUM_8, offsetof(br_actor, render_style), "render_style", &render_style_F },
    { DF_TYPE_ASCIZ, offsetof(br_actor, identifier), "identifier", NULL },
};

// GLOBAL: CARMA2_HW 0x00663a10
// GLOBAL: CARMA2_SW 0x0065e1a8
// GLOBAL: CARMA2_CHEAT 0x0066b2c8
br_file_struct br_actor_F = { "br_actor", BR_ASIZE(br_actor_FM), br_actor_FM, sizeof(br_actor) };

// GLOBAL: CARMA2_HW 0x00663a20
// GLOBAL: CARMA2_SW 0x0065e1b8
br_file_struct_member br_transform_matrix34_FM[] ={
    { DF_TYPE_BR_VECTOR3, offsetof(br_transform, t.mat.m[0]), "t.mat.m[0]", NULL },
    { DF_TYPE_BR_VECTOR3, offsetof(br_transform, t.mat.m[1]), "t.mat.m[1]", NULL },
    { DF_TYPE_BR_VECTOR3, offsetof(br_transform, t.mat.m[2]), "t.mat.m[2]", NULL },
    { DF_TYPE_BR_VECTOR3, offsetof(br_transform, t.mat.m[3]), "t.mat.m[3]", NULL },
};

// GLOBAL: CARMA2_HW 0x00663a60
// GLOBAL: CARMA2_SW 0x0065e1f8
br_file_struct br_transform_matrix34_F ={ "br_transform_matrix34", BR_ASIZE(br_transform_matrix34_FM), br_transform_matrix34_FM, sizeof(br_transform) };

// GLOBAL: CARMA2_HW 0x00663a70
// GLOBAL: CARMA2_SW 0x0065e208
br_file_struct_member br_transform_quat_FM[] = {
    { DF_TYPE_BR_SCALAR, offsetof(br_transform, t.quat.q.x), "t.quat.q.x", NULL },
    { DF_TYPE_BR_SCALAR, offsetof(br_transform, t.quat.q.y), "t.quat.q.y", NULL },
    { DF_TYPE_BR_SCALAR, offsetof(br_transform, t.quat.q.z), "t.quat.q.z", NULL },
    { DF_TYPE_BR_SCALAR, offsetof(br_transform, t.quat.q.w), "t.quat.q.w", NULL },
    { DF_TYPE_BR_VECTOR3, offsetof(br_transform, t.quat.t), "t.quat.t", NULL },
};

// GLOBAL: CARMA2_HW 0x00663ac0
// GLOBAL: CARMA2_SW 0x0065e258
br_file_struct br_transform_quat_F = { "br_transform_quat", BR_ASIZE(br_transform_quat_FM), br_transform_quat_FM, sizeof(br_transform) };

// GLOBAL: CARMA2_HW 0x00663ad0
// GLOBAL: CARMA2_SW 0x0065e268
br_file_enum_member angle_order_FM[] = {
    { 0, "BR_EULER_XYZ_S" },
    { 8, "BR_EULER_XYX_S" },
    { 4, "BR_EULER_XZY_S" },
    { 12, "BR_EULER_XZX_S" },
    { 1, "BR_EULER_YZX_S" },
    { 9, "BR_EULER_YZY_S" },
    { 5, "BR_EULER_YXZ_S" },
    { 13, "BR_EULER_YXY_S" },
    { 2, "BR_EULER_ZXY_S" },
    { 10, "BR_EULER_ZXZ_S" },
    { 6, "BR_EULER_ZYX_S" },
    { 14, "BR_EULER_ZYZ_S" },
    { 16, "BR_EULER_ZYX_R" },
    { 24, "BR_EULER_XYX_R" },
    { 20, "BR_EULER_YZX_R" },
    { 28, "BR_EULER_XZX_R" },
    { 17, "BR_EULER_XZY_R" },
    { 25, "BR_EULER_YZY_R" },
    { 21, "BR_EULER_ZXY_R" },
    { 29, "BR_EULER_YXY_R" },
    { 18, "BR_EULER_YXZ_R" },
    { 26, "BR_EULER_ZXZ_R" },
    { 22, "BR_EULER_XYZ_R" },
    { 30, "BR_EULER_ZYZ_R" },
};

// GLOBAL: CARMA2_HW 0x00663b90
// GLOBAL: CARMA2_SW 0x0065e328
br_file_enum angle_order_F = { BR_ASIZE(angle_order_FM), angle_order_FM };

// GLOBAL: CARMA2_HW 0x00663b98
// GLOBAL: CARMA2_SW 0x0065e330
br_file_struct_member br_transform_euler_FM[] = {
    { DF_TYPE_ENUM_8, offsetof(br_transform, t.euler.e.order), "t.euler.e.order", &angle_order_F },
    { DF_TYPE_BR_ANGLE, offsetof(br_transform, t.euler.e.a), "t.euler.e.a", NULL },
    { DF_TYPE_BR_ANGLE, offsetof(br_transform, t.euler.e.b), "t.euler.e.b", NULL },
    { DF_TYPE_BR_ANGLE, offsetof(br_transform, t.euler.e.c), "t.euler.e.c", NULL },
    { DF_TYPE_BR_VECTOR3, offsetof(br_transform, t.euler.t), "t.euler.t", NULL },
};

// GLOBAL: CARMA2_HW 0x00663be8
// GLOBAL: CARMA2_SW 0x0065e380
br_file_struct br_transform_euler_F = { "br_transform_euler", BR_ASIZE(br_transform_euler_FM), br_transform_euler_FM, sizeof(br_transform) };

// GLOBAL: CARMA2_HW 0x00663bf8
// GLOBAL: CARMA2_SW 0x0065e390
br_file_struct_member br_transform_look_up_FM[] = {
    { DF_TYPE_BR_VECTOR3, offsetof(br_transform, t.look_up.look), "t.look_up.look", NULL },
    { DF_TYPE_BR_VECTOR3, offsetof(br_transform, t.look_up.up), "t.look_up.up", NULL },
    { DF_TYPE_BR_VECTOR3, offsetof(br_transform, t.look_up.t), "t.look_up.t", NULL },
};

// GLOBAL: CARMA2_HW 0x00663c28
// GLOBAL: CARMA2_SW 0x0065e3c0
br_file_struct br_transform_look_up_F = { "br_transform_look_up", BR_ASIZE(br_transform_look_up_FM), br_transform_look_up_FM, sizeof(br_transform) };

// GLOBAL: CARMA2_HW 0x00663c38
// GLOBAL: CARMA2_SW 0x0065e3d0
br_file_struct_member br_transform_translation_FM[] ={
    { DF_TYPE_BR_VECTOR3, offsetof(br_transform, t.translate.t), "t.translate.t", NULL },
};

// GLOBAL: CARMA2_HW 0x00663c48
// GLOBAL: CARMA2_SW 0x0065e3e0
br_file_struct br_transform_translation_F = { "br_transform_translation", BR_ASIZE(br_transform_translation_FM), br_transform_translation_FM, sizeof(br_transform) };

// GLOBAL: CARMA2_HW 0x00663c58
// GLOBAL: CARMA2_SW 0x0065e3f0
// GLOBAL: CARMA2_CHEAT 0x0066b510
transform_type TransformTypes[] = {
    { CHUNKID_TRANSFORM_MAT34, &br_transform_matrix34_F },
    { CHUNKID_TRANSFORM_MAT34_LP, &br_transform_matrix34_F },
    { CHUNKID_TRANSFORM_QUAT, &br_transform_quat_F },
    { CHUNKID_TRANSFORM_EULER, &br_transform_euler_F },
    { CHUNKID_TRANSFORM_LOOK_UP, &br_transform_look_up_F },
    { CHUNKID_TRANSFORM_TRANSLATION, &br_transform_translation_F },
    { CHUNKID_TRANSFORM_IDENTITY, NULL },
};

// GLOBAL: CARMA2_HW 0x00663c90
// GLOBAL: CARMA2_SW 0x0065e428
br_file_struct_member br_bounds3_FM[] = {
    { DF_TYPE_BR_VECTOR3, offsetof(br_bounds3, min), "min", NULL },
    { DF_TYPE_BR_VECTOR3, offsetof(br_bounds3, max), "max", NULL },
};

// GLOBAL: CARMA2_HW 0x00663cb0
// GLOBAL: CARMA2_SW 0x0065e448
// GLOBAL: CARMA2_CHEAT 0x0066b568
br_file_struct br_bounds3_F = { "br_bounds3", BR_ASIZE(br_bounds3_FM), br_bounds3_FM, sizeof(br_bounds3) };

// GLOBAL: CARMA2_HW 0x00663cc0
// GLOBAL: CARMA2_SW 0x0065e458
br_file_struct_member br_plane_FM[] ={
    { DF_TYPE_BR_VECTOR4, offsetof(br_vector4, v), "eqn", NULL },
};

// GLOBAL: CARMA2_HW 0x00663cd0
// GLOBAL: CARMA2_SW 0x0065e468
// GLOBAL: CARMA2_CHEAT 0x0066b588
br_file_struct br_plane_F = { "br_plane", BR_ASIZE(br_plane_FM), br_plane_FM, sizeof(br_vector4) };

// GLOBAL: CARMA2_HW 0x00663ce0
// GLOBAL: CARMA2_SW 0x0065e478
br_file_enum_member light_type_FM[] = {
    { BR_LIGHT_POINT, "BR_LIGHT_POINT"},
    { BR_LIGHT_POINT_LOCAL_1, "BR_LIGHT_POINT_LOCAL_1"},
    { BR_LIGHT_POINT_LOCAL_2, "BR_LIGHT_POINT_LOCAL_2"},
    { BR_LIGHT_DIRECT, "BR_LIGHT_DIRECT"},
    { BR_LIGHT_SPOT, "BR_LIGHT_SPOT"},
    { BR_LIGHT_VIEW|BR_LIGHT_POINT, "BR_LIGHT_VIEW|BR_LIGHT_POINT"},
    {BR_LIGHT_VIEW|BR_LIGHT_POINT_LOCAL_1, "BR_LIGHT_VIEW|BR_LIGHT_POINT_LOCAL_1"},
    {BR_LIGHT_VIEW|BR_LIGHT_POINT_LOCAL_2, "BR_LIGHT_VIEW|BR_LIGHT_POINT_LOCAL_2"},
    { BR_LIGHT_VIEW|BR_LIGHT_DIRECT, "BR_LIGHT_VIEW|BR_LIGHT_DIRECT"},
    { BR_LIGHT_VIEW|BR_LIGHT_SPOT, "BR_LIGHT_VIEW|BR_LIGHT_SPOT"},
};

// GLOBAL: CARMA2_HW 0x00663d30
// GLOBAL: CARMA2_SW 0x0065e4c8
br_file_enum light_type_F = { BR_ASIZE(light_type_FM), light_type_FM };

// GLOBAL: CARMA2_HW 0x00663d38
// GLOBAL: CARMA2_SW 0x0065e4d0
br_file_struct_member br_light_FM[] = {
    { DF_TYPE_ENUM_8, offsetof(br_light, type), "type", &light_type_F },
    { DF_TYPE_BR_COLOUR, offsetof(br_light, colour), "colour", NULL },
    { DF_TYPE_BR_SCALAR, offsetof(br_light, attenuation_c), "attenuation_c", NULL },
    { DF_TYPE_BR_SCALAR, offsetof(br_light, attenuation_l), "attenuation_l", NULL },
    { DF_TYPE_BR_SCALAR, offsetof(br_light, attenuation_q), "attenuation_q", NULL },
    { DF_TYPE_BR_ANGLE, offsetof(br_light, cone_inner), "cone_inner", NULL },
    { DF_TYPE_BR_ANGLE, offsetof(br_light, cone_outer), "cone_outer", NULL },
    { DF_TYPE_ASCIZ, offsetof(br_light, identifier), "identifier", NULL },
};

// GLOBAL: CARMA2_HW 0x00663db8
// GLOBAL: CARMA2_SW 0x0065e550
// GLOBAL: CARMA2_CHEAT 0x0066b670
br_file_struct br_light_F = { "br_light", BR_ASIZE(br_light_FM), br_light_FM, sizeof(br_light) };

// GLOBAL: CARMA2_HW 0x00663dc8
// GLOBAL: CARMA2_SW 0x0065e560
br_file_enum_member camera_type_FM[] = {
    { 0, "BR_CAMERA_PARALLEL"},
    { 1, "BR_CAMERA_PERSPECTIVE"},
};

// GLOBAL: CARMA2_HW 0x00663dd8
// GLOBAL: CARMA2_SW 0x0065e570
br_file_enum camera_type_F = { BR_ASIZE(camera_type_FM), camera_type_FM };

// GLOBAL: CARMA2_HW 0x00663de0
// GLOBAL: CARMA2_SW 0x0065e578
br_file_struct_member br_camera_FM[] = {
    { DF_TYPE_ENUM_8, offsetof(br_camera, type), "type", &camera_type_F },
    { DF_TYPE_BR_ANGLE, offsetof(br_camera, field_of_view), "field_of_view", NULL },
    { DF_TYPE_BR_SCALAR, offsetof(br_camera, hither_z), "hither_z", NULL },
    { DF_TYPE_BR_SCALAR, offsetof(br_camera, yon_z), "yon_z", NULL },
    { DF_TYPE_BR_SCALAR, offsetof(br_camera, aspect), "aspect", NULL },
    { DF_TYPE_ASCIZ, offsetof(br_camera, identifier), "identifier", NULL },
};

// GLOBAL: CARMA2_HW 0x00663e40
// GLOBAL: CARMA2_SW 0x0065e5d8
// GLOBAL: CARMA2_CHEAT 0x0066b6f8
br_file_struct br_camera_F = { "br_camera", BR_ASIZE(br_camera_FM), br_camera_FM, sizeof(br_camera) };

// GLOBAL: CARMA2_HW 0x00663e50
// GLOBAL: CARMA2_SW 0x0065e5e8
// GLOBAL: CARMA2_CHEAT 0x0066b708
br_chunks_table_entry ModelLoadEntries[] = {
    { CHUNKID_END, 0u, FopRead_END },
    { CHUNKID_OLD_MATERIAL_INDEX, 0u, FopRead_OLD_MATERIAL_INDEX },
    { CHUNKID_OLD_VERTICES, 0u, FopRead_OLD_VERTICES },
    { CHUNKID_OLD_VERTICES_UV, 0u, FopRead_OLD_VERTICES_UV },
    { CHUNKID_OLD_FACES, 0u, FopRead_OLD_FACES },
    { CHUNKID_OLD_MODEL, 0u, FopRead_OLD_MODEL },
    { CHUNKID_OLD_FACES_1, 1u, FopRead_OLD_FACES_1 },
    { CHUNKID_OLD_MODEL_1, 0u, FopRead_OLD_MODEL_1 },
    { CHUNKID_MODEL, 0u, FopRead_MODEL },
    { CHUNKID_MATERIAL_INDEX, 1u, FopRead_MATERIAL_INDEX },
    { CHUNKID_MODEL_VERTICES, 1u, FopRead_VERTICES },
    { CHUNKID_MODEL_VERTEX_UV, 1u, FopRead_VERTEX_UV },
    { CHUNKID_MODEL_FACES, 1u, FopRead_FACES },
    { CHUNKID_MODEL_FACE_MATERIAL, 0u, FopRead_FACE_MATERIAL },
    { CHUNKID_MODEL_PIVOT, 0u, FopRead_PIVOT },
};

// GLOBAL: CARMA2_HW 0x00663f08
// GLOBAL: CARMA2_SW 0x0065e6a0
// GLOBAL: CARMA2_CHEAT 0x0066b7c0
br_chunks_table ModelLoadTable = { BR_ASIZE(ModelLoadEntries), ModelLoadEntries };

// GLOBAL: CARMA2_HW 0x00663f10
// GLOBAL: CARMA2_SW 0x0065e6a8
br_chunks_table_entry ActorLoadEntries[] = {
    { CHUNKID_END, 0u, FopRead_END },
    { CHUNKID_ACTOR, 0u, FopRead_ACTOR },
    { CHUNKID_ACTOR_MODEL, 0u, FopRead_ACTOR_MODEL },
    { CHUNKID_ACTOR_TRANSFORM, 0u, FopRead_ACTOR_TRANSFORM },
    { CHUNKID_ACTOR_MATERIAL, 0u, FopRead_ACTOR_MATERIAL },
    { CHUNKID_ACTOR_LIGHT, 0u, FopRead_ACTOR_LIGHT },
    { CHUNKID_ACTOR_CAMERA, 0u, FopRead_ACTOR_CAMERA },
    { CHUNKID_ACTOR_BOUNDS, 0u, FopRead_ACTOR_BOUNDS },
    { CHUNKID_ACTOR_CLIP_PLANE, 0u, FopRead_ACTOR_CLIP_PLANE },
    { CHUNKID_ACTOR_ADD_CHILD, 0u, FopRead_ACTOR_ADD_CHILD },
    { CHUNKID_TRANSFORM_MAT34, 0u, FopRead_TRANSFORM },
    { CHUNKID_TRANSFORM_MAT34_LP, 0u, FopRead_TRANSFORM },
    { CHUNKID_TRANSFORM_QUAT, 0u, FopRead_TRANSFORM },
    { CHUNKID_TRANSFORM_EULER, 0u, FopRead_TRANSFORM },
    { CHUNKID_TRANSFORM_LOOK_UP, 0u, FopRead_TRANSFORM },
    { CHUNKID_TRANSFORM_TRANSLATION, 0u, FopRead_TRANSFORM },
    { CHUNKID_TRANSFORM_IDENTITY, 0u, FopRead_TRANSFORM },
    { CHUNKID_BOUNDS, 0u, FopRead_BOUNDS },
    { CHUNKID_LIGHT, 0u, FopRead_LIGHT },
    { CHUNKID_CAMERA, 0u, FopRead_CAMERA },
    { CHUNKID_PLANE, 0u, FopRead_PLANE },
};

// GLOBAL: CARMA2_HW 0x00664010
// GLOBAL: CARMA2_SW 0x0065e7a8
br_chunks_table ActorLoadTable = { BR_ASIZE(ActorLoadEntries), ActorLoadEntries };

// GLOBAL: CARMA2_HW 0x00664018
// GLOBAL: CARMA2_SW 0x0065e7b0
// GLOBAL: CARMA2_CHEAT 0x0066b8d0
br_chunks_table_entry MaterialLoadEntries[] = {
    { CHUNKID_END, 0u, FopRead_END },
    { CHUNKID_MATERIAL_OLD, 0u, FopRead_MATERIAL_OLD },
    { CHUNKID_MATERIAL_COLOUR_MAP, 0u, FopRead_PIXELMAP_REF },
    { CHUNKID_MATERIAL_INDEX_BLEND, 0u, FopRead_PIXELMAP_REF },
    { CHUNKID_MATERIAL_INDEX_SHADE, 0u, FopRead_PIXELMAP_REF },
    { CHUNKID_MATERIAL_SCREENDOOR, 0u, FopRead_PIXELMAP_REF },
    { CHUNKID_MATERIAL_INDEX_FOG, 0u, FopRead_PIXELMAP_REF },
    { CHUNKID_MATERIAL, 0u, FopRead_MATERIAL },
};

// GLOBAL: CARMA2_HW 0x00664078
// GLOBAL: CARMA2_SW 0x0065e810
// GLOBAL: CARMA2_CHEAT 0x0066b930
br_chunks_table MaterialLoadTable = { BR_ASIZE(MaterialLoadEntries), MaterialLoadEntries };

int C2_HOOK_STDCALL FopWrite_VERTICES(br_datafile* df, br_vertex* vertices, int nvertices) {

    df->prims->chunk_write(df, CHUNKID_MODEL_VERTICES, df->prims->struct_size(df, &br_vertex_F, NULL) * nvertices + df->prims->count_size(df));
    df->prims->count_write(df, nvertices);
    DfStructWriteArray(df, &br_vertex_F, vertices, nvertices);
    return 0;
}

// FUNCTION: CARMA2_HW 0x005232a0
// FUNCTION: CARMA2_SW 0x0051e940
// FUNCTION: CARMA2_CHEAT 0x00528e90
int C2_HOOK_STDCALL FopRead_VERTICES(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_model* mp;

    mp = DfTop(DF_MODEL, NULL);
    mp->vertices = BrResAllocate(mp, sizeof(br_vertex) * count, BR_MEMORY_VERTICES);
    DfStructReadArray(df, &br_vertex_F, mp->vertices, count);
    mp->nvertices = count;
    return 0;
}

// FUNCTION: CARMA2_HW 0x005232f0
// FUNCTION: CARMA2_SW 0x0051e990
// FUNCTION: CARMA2_CHEAT 0x00528ee0
int C2_HOOK_STDCALL FopRead_OLD_VERTICES(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    void *ptr;

    count = length / df->prims->struct_size(df, &br_vertex_F, NULL);
    ptr = BrResAllocate(v1db.res, count* sizeof(br_vertex), BR_MEMORY_VERTICES);
    DfStructReadArray(df, &br_vertex_F, ptr, count);
    DfPush(DF_VERTEX, ptr, count);
    return 0;
}

int C2_HOOK_STDCALL FopWrite_VERTEX_UV(br_datafile* df, br_vertex* vertices, int nvertices) {

    df->prims->chunk_write(df, CHUNKID_MODEL_VERTEX_UV, df->prims->struct_size(df, &br_vertex_uv_F, NULL) * nvertices + df->prims->count_size(df));
    df->prims->count_write(df, nvertices);
    DfStructWriteArray(df, &br_vertex_uv_F, vertices, nvertices);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523350
// FUNCTION: CARMA2_SW 0x0051e9f0
// FUNCTION: CARMA2_CHEAT 0x00528f40
int C2_HOOK_STDCALL FopRead_VERTEX_UV(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_model* mp;

    mp = DfTop(DF_MODEL, NULL);
    if (count > mp->nvertices) {
        BrFailure("Vertex UV: too many entries");
    }
    DfStructReadArray(df, &br_vertex_uv_F, mp->vertices, count);
    return 0;
}

// FUNCTION: CARMA2_HW 0x005233a0
// FUNCTION: CARMA2_SW 0x0051ea40
// FUNCTION: CARMA2_CHEAT 0x00528f90
int C2_HOOK_STDCALL FopRead_OLD_VERTICES_UV(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    void* ptr;

    count = length / df->prims->struct_size(df, &br_old_vertex_uv_F, NULL);
    ptr = BrResAllocate(v1db.res, count * sizeof(br_vertex), BR_MEMORY_VERTICES);
    DfStructReadArray(df, &br_old_vertex_uv_F, ptr, count);
    DfPush(DF_VERTEX, ptr, count);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523400
// FUNCTION: CARMA2_SW 0x0051eaa0
// FUNCTION: CARMA2_CHEAT 0x00528ff0
int C2_HOOK_STDCALL FopRead_MATERIAL_INDEX(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    char name[256];
    br_material** mip;
    br_uint_32 i;

    mip = (br_material**)BrResAllocate(v1db.res, sizeof(intptr_t) * (count + 1), BR_MEMORY_MATERIAL_INDEX);
    mip[0] = NULL;
    for (i = 1; i < count + 1; i++) {
        mip[i] = BrMaterialFind(df->prims->name_read(df, name));
    }
    DfPush(DF_MATERIAL_INDEX, mip, count + 1);
    return 0;
}

int C2_HOOK_STDCALL FopWrite_MATERIAL_INDEX(br_datafile* df, br_material** materials, int nmaterials) {
    int i;
    int s;

    s = df->prims->count_size(df);
    for (i = 0; i < nmaterials; i++) {
        s += df->prims->name_size(df, materials[i]->identifier);
    }
    df->prims->chunk_write(df, CHUNKID_MATERIAL_INDEX, s);
    df->prims->count_write(df, nmaterials);
    for (i = 0; i < nmaterials; i++) {
        df->prims->name_write(df, materials[i]->identifier);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523490
// FUNCTION: CARMA2_SW 0x0051eb30
// FUNCTION: CARMA2_CHEAT 0x00529080
int C2_HOOK_STDCALL FopRead_OLD_MATERIAL_INDEX(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    char* mblock;
    char* cp;
    int i;
    int num_materials;
    br_material** mip;

    mblock = BrScratchAllocate(length);
    if (BrFileRead(mblock, 1, length, df->h) != length) {
        BrFailure("could not read material index");
    }
    for (i = 0, cp = mblock, num_materials = 0; i < (int)length; i++) {
        if (*cp++ == '\0') {
            num_materials += 1;
        }
    }
    mip = BrResAllocate(v1db.res, num_materials * sizeof(*mip), BR_MEMORY_MATERIAL_INDEX);
    cp = mblock;
    for (i = 0; i < num_materials; i++) {
        mip[i] = BrMaterialFind(cp);
        while (*cp++ != '\0') {
        }
    }
    BrScratchFree(mblock);
    DfPush(DF_MATERIAL_INDEX, mip, num_materials);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523550
// FUNCTION: CARMA2_SW 0x0051ebf0
// FUNCTION: CARMA2_CHEAT 0x00529140
int C2_HOOK_STDCALL FopRead_FACES(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_model* mp;
    int i;

    C2_HOOK_BUG_ON(sizeof(br_face) != 40);
    C2_HOOK_ASSERT(count <= 0xffff);

    mp = DfTop(DF_MODEL, NULL);
    mp->faces = (br_face*)BrResAllocate(mp, sizeof(br_face) * count, BR_MEMORY_FACES);
    mp->nfaces = (br_uint_16)count;
    DfStructReadArray(df, &br_face_F, mp->faces, mp->nfaces);
    for (i = 0; i < mp->nfaces; i++) {
        if (mp->faces[i].smoothing == 0) {
            mp->faces[i].smoothing = -1;
        }
        // Differs slightly from DethRace here
    }
    return 0;
}

int C2_HOOK_STDCALL FopWrite_FACES(br_datafile* df, br_face* faces, int nfaces) {

    df->prims->chunk_write(df, CHUNKID_MODEL_FACES, df->prims->struct_size(df, &br_face_F, NULL) * nfaces + df->prims->count_size(df));
    df->prims->count_write(df, nfaces);
    DfStructWriteArray(df, &br_face_F, faces, nfaces);
    return 0;
}

// FUNCTION: CARMA2_HW 0x005235d0
// FUNCTION: CARMA2_SW 0x0051ec70
// FUNCTION: CARMA2_CHEAT 0x005291c0
int C2_HOOK_STDCALL FopRead_OLD_FACES_1(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_model* mp;
    int i;

    mp = DfTop(DF_MODEL, NULL);
    mp->faces = BrResAllocate(mp, count * sizeof(br_face), BR_MEMORY_FACES);
    mp->nfaces = count;
    DfStructReadArray(df, &br_old_face_1_F, mp->faces, (br_uint_16)count);
    for (i = 0; i < mp->nfaces; i++) {
        if (mp->faces[i].smoothing == 0) {
            mp->faces[i].smoothing = -1;
        } else {
            mp->faces[i].smoothing = 1 << ((mp->faces[i].smoothing - 1) % 16);
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523670
// FUNCTION: CARMA2_SW 0x0051ed10
// FUNCTION: CARMA2_CHEAT 0x00529260
int C2_HOOK_STDCALL FopRead_OLD_FACES(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_face* fp;
    br_material** mip;
    int mi_count;
    br_uint_32 i;
    br_uint_32 nfaces;
    void* ptr;

    nfaces = length / df->prims->struct_size(df, &br_old_face_F, NULL);
    ptr = DfPop(DF_VERTEX, (int*)&i);
    mip = DfPop(DF_MATERIAL_INDEX, &mi_count);
    DfPush(DF_VERTEX, ptr, i);
    fp = BrResAllocate(v1db.res, sizeof(br_face) * nfaces, BR_MEMORY_FACES);
    DfStructReadArray(df, &br_old_face_F, fp, nfaces);
    for (i = 0; i < nfaces; i++) {
        union u_mat_u16 {
            br_material mat;
            br_uint_16 u16;
        };
        fp[i].material = mip[((union u_mat_u16*)&fp[i].material)->u16];
        if (fp[i].smoothing == 0) {
            fp[i].smoothing = -1;
        }
    }
    BrResFree(mip);
    DfPush(DF_FACE, fp, nfaces);
    return 0;
}

inline int C2_HOOK_STDCALL FopWrite_FACE_MATERIAL(br_datafile* df, br_face* faces, int nfaces, br_material** mindex, int nmaterials) {
    br_uint_16* block;
    br_uint_16* ip;
    br_face* fp;
    int i;
    int j;

    block = BrResAllocate(v1db.res, nfaces * sizeof(br_uint_16), BR_MEMORY_MATERIAL_INDEX);
    for (i = 0, fp = faces, ip = block; i < nfaces; i++, fp++, ip++) {
        *ip = 0;
        if (fp->material != NULL) {
            for (j = 0; j < nmaterials; j++) {
                if (mindex[j] == fp->material) {
                    *ip = j + 1;
                    break;
                }
            }
        }
    }
    df->prims->chunk_write(df, CHUNKID_MODEL_FACE_MATERIAL, df->prims->block_size(df, block, nfaces, 0, 1, sizeof(br_uint_16)));
    df->prims->block_write(df, block, nfaces, 0, 1, sizeof(br_uint_16));
    BrResFree(block);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523750
// FUNCTION: CARMA2_SW 0x0051edf0
// FUNCTION: CARMA2_CHEAT 0x00529340
int C2_HOOK_STDCALL FopRead_FACE_MATERIAL(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_material** mindex;
    int nmaterials;
    br_model* mp;
    br_face* fp;
    br_uint_16* block;
    br_uint_16* ip;
    int block_count;
    int i;

    mindex = DfPop(DF_MATERIAL_INDEX, &nmaterials);
    mp = DfTop(DF_MODEL, NULL);

    block = BrScratchAllocate(length);
    block_count = mp->nfaces;
    block = df->prims->block_read(df, block, &block_count, sizeof(br_uint_16), 0);

    if (block_count > mp->nfaces) {
        BrFailure("Face Materials: too many entries");
    }

    fp = mp->faces;
    ip = block;
    for (i = 0; i < block_count; i++, fp++, ip++) {
        fp->material = (*ip < nmaterials) ? mindex[*ip] : NULL;
    }

    BrScratchFree(block);
    BrResFree(mindex);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523810
// FUNCTION: CARMA2_SW 0x0051eeb0
// FUNCTION: CARMA2_CHEAT 0x00529400
int C2_HOOK_STDCALL FopRead_MODEL(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_model* mp;

    mp = BrModelAllocate(NULL, 0, 0);
    df->res = mp;
    df->prims->struct_read(df, &br_model_F, mp);
    df->res = NULL;
    mp->flags &= (BR_MODF_DONT_WELD | BR_MODF_KEEP_ORIGINAL | BR_MODF_GENERATE_TAGS | BR_MODF_QUICK_UPDATE);
    DfPush(DF_MODEL, mp, 1);
    return 0;
}

int C2_HOOK_STDCALL FopWrite_MODEL(br_datafile* df, const br_model* mp) {
    br_model temp_model;

    temp_model = *mp;
    temp_model.flags &= BR_MODF_DONT_WELD | BR_MODF_KEEP_ORIGINAL | BR_MODF_GENERATE_TAGS | BR_MODF_QUICK_UPDATE;
    df->prims->chunk_write(df, CHUNKID_MODEL, df->prims->struct_size(df, &br_model_F, &temp_model));
    df->prims->struct_write(df, &br_model_F, &temp_model);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523860
// FUNCTION: CARMA2_SW 0x0051ef00
// FUNCTION: CARMA2_CHEAT 0x00529450
int C2_HOOK_STDCALL FopRead_OLD_MODEL_1(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_model* mp;

    mp = BrModelAllocate(NULL, 0, 0);
    df->res = mp;
    df->prims->struct_read(df, &br_old_model_1_F, mp);
    df->res = NULL;
    DfPush(DF_MODEL, mp, 1);
    return 0;
}

// FUNCTION: CARMA2_HW 0x005238a0
// FUNCTION: CARMA2_SW 0x0051ef40
// FUNCTION: CARMA2_CHEAT 0x00529490
int C2_HOOK_STDCALL FopRead_OLD_MODEL(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_model* mp;
    int i;

    mp = BrModelAllocate(NULL, 0, 0);
    df->res = mp;
    df->prims->struct_read(df, &br_model_F, mp);
    df->res = NULL;
    mp->faces = DfPop(DF_FACE, &i);
    mp->nfaces = i;
    mp->vertices = DfPop(DF_VERTEX, &i);
    mp->nvertices = i;
    BrResAdd(mp, mp->faces);
    BrResAdd(mp, mp->vertices);
    mp->flags = mp->flags & (BR_STATE_SURFACE | BR_STATE_MATRIX | BR_STATE_ENABLE | BR_STATE_CLIP);
    DfPush(DF_MODEL, mp, 1);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523930
// FUNCTION: CARMA2_SW 0x0051efd0
// FUNCTION: CARMA2_CHEAT 0x00529520
int C2_HOOK_STDCALL FopRead_PIVOT(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_model* mp;

    mp = DfPop(DF_MODEL, NULL);
    df->res = mp;
    df->prims->struct_read(df, &br_pivot_F, mp);
    df->res = NULL;
    DfPush(DF_MODEL, mp, 1);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523970
// FUNCTION: CARMA2_SW 0x0051f010
// FUNCTION: CARMA2_CHEAT 0x00529560
int C2_HOOK_STDCALL FopRead_MATERIAL_OLD(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_material* mp;
    mp = BrMaterialAllocate(NULL);
    df->res = mp;
    df->prims->struct_read(df, &br_material_old_F, mp);
    df->res = NULL;
    DfPush(DF_MATERIAL, mp, 1);
    return 0;
}

// FUNCTION: CARMA2_HW 0x005239b0
// FUNCTION: CARMA2_SW 0x0051f050
// FUNCTION: CARMA2_CHEAT 0x005295a0
int C2_HOOK_STDCALL FopRead_MATERIAL(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_material* mp;

    mp = BrMaterialAllocate(NULL);
    df->res = mp;
    df->prims->struct_read(df, &br_material_F, mp);
    df->res = NULL;
    DfPush(DF_MATERIAL, mp, 1);
    return 0;
}

int C2_HOOK_STDCALL FopWrite_MATERIAL(br_datafile* df, br_material* mp) {

    df->prims->chunk_write(df, CHUNKID_MATERIAL, df->prims->struct_size(df, &br_material_F, mp));
    df->prims->struct_write(df, &br_material_F, mp);
    return 0;
}

// FUNCTION: CARMA2_HW 0x005239f0
// FUNCTION: CARMA2_SW 0x0051f090
// FUNCTION: CARMA2_CHEAT 0x005295e0
int C2_HOOK_STDCALL FopRead_PIXELMAP_REF(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_pixelmap* pm;
    char name[256];
    char* mp;
    int i;

    for (i = 0; i < BR_ASIZE(MaterialMaps); i++) {
        if (id == MaterialMaps[i].id) {
            break;
        }
    }

#ifdef BRENDER_FIX_BUGS
    if (i >= BR_ASIZE(MaterialMaps)) {
        // FIXME: error message
        abort();
    }
#endif

    mp = DfTop(DF_MATERIAL, NULL);
    if (MaterialMaps[i].table != 0) {
        pm = BrTableFind(df->prims->name_read(df, name));
    } else {
        pm = BrMapFind(df->prims->name_read(df, name));
    }
    *(br_pixelmap**)(mp + MaterialMaps[i].offset) = pm;
    return 0;
}

int C2_HOOK_STDCALL FopWrite_PIXELMAP_REF(br_datafile* df, int id, br_pixelmap* pixelmap) {

    df->prims->chunk_write(df, id, df->prims->name_size(df, pixelmap->identifier));
    df->prims->name_write(df, pixelmap->identifier);
    return 0;
}

int C2_HOOK_STDCALL FopWrite_ACTOR(br_datafile* df, br_actor* ap) {

    df->prims->chunk_write(df, CHUNKID_ACTOR, df->prims->struct_size(df, &br_actor_F, ap));
    df->prims->struct_write(df, &br_actor_F, ap);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523a70
// FUNCTION: CARMA2_SW 0x0051f110
// FUNCTION: CARMA2_CHEAT 0x00529660
int C2_HOOK_STDCALL FopRead_ACTOR(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_actor* ap;

    ap = BrActorAllocate(BR_ACTOR_NONE, NULL);
    df->res = ap;
    df->prims->struct_read(df, &br_actor_F, ap);
    df->res = NULL;
    ap->t.type = BR_TRANSFORM_IDENTITY;
    DfPush(DF_ACTOR, ap, 1);
    return 0;
}

int C2_HOOK_STDCALL FopWrite_ACTOR_MODEL(br_datafile* df, br_model* model) {

    df->prims->chunk_write(df, CHUNKID_ACTOR_MODEL, df->prims->name_size(df, model->identifier));
    df->prims->name_write(df, model->identifier);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523ac0
// FUNCTION: CARMA2_SW 0x0051f160
// FUNCTION: CARMA2_CHEAT 0x005296b0
int C2_HOOK_STDCALL FopRead_ACTOR_MODEL(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    char name[256];
    br_actor* a;

    a = DfTop(DF_ACTOR, NULL);
    a->model = BrModelFind(df->prims->name_read(df, name));
    return 0;
}

int C2_HOOK_STDCALL FopWrite_ACTOR_MATERIAL(br_datafile* df, br_material* material) {

    df->prims->chunk_write(df, CHUNKID_ACTOR_MATERIAL, df->prims->name_size(df, material->identifier));
    df->prims->name_write(df, material->identifier);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523b00
// FUNCTION: CARMA2_SW 0x0051f1a0
// FUNCTION: CARMA2_CHEAT 0x005296f0
int C2_HOOK_STDCALL FopRead_ACTOR_MATERIAL(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    char name[256];
    br_actor* a;

    a = DfTop(DF_ACTOR, NULL);
    a->material = BrMaterialFind(df->prims->name_read(df, name));
    return 0;
}

int C2_HOOK_STDCALL FopWrite_ACTOR_TRANSFORM(br_datafile* df) {

    df->prims->chunk_write(df, CHUNKID_ACTOR_TRANSFORM, 0);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523b40
// FUNCTION: CARMA2_SW 0x0051f1e0
// FUNCTION: CARMA2_CHEAT 0x00529730
int C2_HOOK_STDCALL FopRead_ACTOR_TRANSFORM(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_actor* a;
    br_transform* tp;

    tp = DfPop(DF_TRANSFORM, NULL);
    a = DfTop(DF_ACTOR, NULL);
    memcpy(&a->t, tp, sizeof(br_transform));
    BrResFree(tp);
    return 0;
}

int C2_HOOK_STDCALL FopWrite_ACTOR_LIGHT(br_datafile* df) {

    df->prims->chunk_write(df, CHUNKID_ACTOR_LIGHT, 0);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523b80
// FUNCTION: CARMA2_SW 0x0051f220
// FUNCTION: CARMA2_CHEAT 0x00529770
int C2_HOOK_STDCALL FopRead_ACTOR_LIGHT(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_actor* a;
    br_light* lp;

    lp = DfPop(DF_LIGHT, NULL);
    a = DfTop(DF_ACTOR, NULL);
    a->type_data = lp;
    return 0;
}

int C2_HOOK_STDCALL FopWrite_ACTOR_CAMERA(br_datafile* df) {

    df->prims->chunk_write(df, CHUNKID_ACTOR_CAMERA, 0);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523ba0
// FUNCTION: CARMA2_SW 0x0051f240
// FUNCTION: CARMA2_CHEAT 0x00529790
int C2_HOOK_STDCALL FopRead_ACTOR_CAMERA(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_actor* a;
    br_light* cp;

    cp = DfPop(DF_CAMERA, NULL);
    a = DfTop(DF_ACTOR, NULL);
    a->type_data = cp;
    return 0;
}

int C2_HOOK_STDCALL FopWrite_ACTOR_BOUNDS(br_datafile* df) {

    df->prims->chunk_write(df, CHUNKID_ACTOR_BOUNDS, 0);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523bc0
// FUNCTION: CARMA2_SW 0x0051f260
// FUNCTION: CARMA2_CHEAT 0x005297b0
int C2_HOOK_STDCALL FopRead_ACTOR_BOUNDS(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_actor* a;
    br_bounds* bp;

    bp = DfPop(DF_BOUNDS, NULL);
    a = DfTop(DF_ACTOR, NULL);
    a->type_data = bp;
    return 0;
}

int C2_HOOK_STDCALL FopWrite_ACTOR_CLIP_PLANE(br_datafile* df) {

    df->prims->chunk_write(df, CHUNKID_ACTOR_CLIP_PLANE, 0);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523be0
// FUNCTION: CARMA2_SW 0x0051f280
// FUNCTION: CARMA2_CHEAT 0x005297d0
int C2_HOOK_STDCALL FopRead_ACTOR_CLIP_PLANE(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_actor* a;
    br_vector4* vp;

    vp = DfPop(DF_CLIP_PLANE, NULL);
    a = DfTop(DF_ACTOR, NULL);
    a->type_data = vp;
    return 0;
}

int C2_HOOK_STDCALL FopWrite_ACTOR_ADD_CHILD(br_datafile* df) {

    df->prims->chunk_write(df, CHUNKID_ACTOR_ADD_CHILD, 0);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523c00
// FUNCTION: CARMA2_SW 0x0051f2a0
// FUNCTION: CARMA2_CHEAT 0x005297f0
int C2_HOOK_STDCALL FopRead_ACTOR_ADD_CHILD(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_actor* a;
    br_actor* p;

    a = DfPop(DF_ACTOR, NULL);
    p = DfTop(DF_ACTOR, NULL);
    BrActorAdd(p, a);

    return 0;
}

int C2_HOOK_STDCALL FopWrite_TRANSFORM(br_datafile* df, br_transform* t) {
    transform_type* tt;

    tt = &TransformTypes[t->type];
    if (tt->fs != NULL) {
        df->prims->chunk_write(df, tt->id, df->prims->struct_size(df, tt->fs, t));
        df->prims->struct_write(df, tt->fs, t);
    } else {
        df->prims->chunk_write(df, tt->id, 0);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523c30
// FUNCTION: CARMA2_SW 0x0051f2d0
// FUNCTION: CARMA2_CHEAT 0x00529820
int C2_HOOK_STDCALL FopRead_TRANSFORM(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    int t;
    br_transform* tp;

    for (t = 0; t < BR_ASIZE(TransformTypes); t++) {
        if (TransformTypes[t].id == id) {
            break;
        }
    }
#ifdef BRENDER_FIX_BUGS
    if (t >= BR_ASIZE(TransformTypes)) {
        abort(); // FIXME: LOG_PANIC("transform type not found!");
    }
#endif
    tp = (br_transform*)BrResAllocate(v1db.res, sizeof(br_transform), BR_MEMORY_TRANSFORM);
    tp->type = t;
    df->res = tp;
    if (TransformTypes[t].fs) {
        df->prims->struct_read(df, TransformTypes[t].fs, tp);
    }
    df->res = NULL;
    DfPush(DF_TRANSFORM, tp, 1);
    return 0;
}

int C2_HOOK_STDCALL FopWrite_BOUNDS(br_datafile* df, br_bounds* bp) {

    df->prims->chunk_write(df, CHUNKID_BOUNDS, df->prims->struct_size(df, &br_bounds3_F, bp));
    df->prims->struct_write(df, &br_bounds3_F, bp);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523ca0
// FUNCTION: CARMA2_SW 0x0051f340
// FUNCTION: CARMA2_CHEAT 0x00529890
int C2_HOOK_STDCALL FopRead_BOUNDS(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_bounds3* bp;

    bp = BrResAllocate(v1db.res, sizeof(br_bounds3), BR_MEMORY_BOUNDS);
    df->res = bp;
    df->prims->struct_read(df, &br_bounds3_F, bp);
    df->res = NULL;
    DfPush(DF_BOUNDS, bp, 1);
    return 0;
}

int C2_HOOK_STDCALL FopWrite_PLANE(br_datafile* df, br_vector4* pp) {

    df->prims->chunk_write(df, CHUNKID_PLANE, df->prims->struct_size(df, &br_plane_F, pp));
    df->prims->struct_write(df, &br_plane_F, pp);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523cf0
// FUNCTION: CARMA2_SW 0x0051f390
// FUNCTION: CARMA2_CHEAT 0x005298e0
int C2_HOOK_STDCALL FopRead_PLANE(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_vector4* pp;

    pp = BrResAllocate(v1db.res, sizeof(br_vector4), BR_MEMORY_CLIP_PLANE);
    df->res = pp;
    df->prims->struct_read(df, &br_plane_F, pp);
    df->res = NULL;
    DfPush(DF_CLIP_PLANE, pp, 1);
    return 0;
}

int C2_HOOK_STDCALL FopWrite_LIGHT(br_datafile* df, br_light* lp) {

    df->prims->chunk_write(df, CHUNKID_LIGHT, df->prims->struct_size(df, &br_light_F, lp));
    df->prims->struct_write(df, &br_light_F, lp);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523d40
// FUNCTION: CARMA2_SW 0x0051f3e0
// FUNCTION: CARMA2_CHEAT 0x00529930
int C2_HOOK_STDCALL FopRead_LIGHT(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_light* lp;

    lp = BrResAllocate(v1db.res, sizeof(br_light), BR_MEMORY_LIGHT);
    df->res = lp;
    df->prims->struct_read(df, &br_light_F, lp);
    df->res = NULL;
    DfPush(DF_LIGHT, lp, 1);
    return 0;
}

int C2_HOOK_STDCALL FopWrite_CAMERA(br_datafile* df, br_camera* cp) {

    df->prims->chunk_write(df, CHUNKID_CAMERA, df->prims->struct_size(df, &br_camera_F, cp));
    df->prims->struct_write(df, &br_camera_F, cp);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523d90
// FUNCTION: CARMA2_SW 0x0051f430
// FUNCTION: CARMA2_CHEAT 0x00529980
int C2_HOOK_STDCALL FopRead_CAMERA(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_camera* cp;

    cp = BrResAllocate(v1db.res, sizeof(br_camera), BR_MEMORY_CAMERA);
    df->res = cp;
    df->prims->struct_read(df, &br_camera_F, cp);
    df->res = NULL;
    DfPush(DF_CAMERA, cp, 1);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523de0
// FUNCTION: CARMA2_SW 0x0051f480
// FUNCTION: CARMA2_CHEAT 0x005299d0
br_uint_32 C2_HOOK_CDECL BrModelLoadMany(char* filename, br_model** models, br_uint_16 num) {
    int count;
    int r;
    br_datafile* df;

    df = DfOpen(filename, 0, BRT_FLOAT);
    if (df == NULL) {
        return 0;
    }
    count = 0;
    do {
        if (count >= num) {
            break;
        }
        r = DfChunksInterpret(df, &ModelLoadTable);
        if (DfTopType() == DF_MODEL) {
            models[count] = DfPop(DF_MODEL, NULL);
            count++;
        }
    } while (r != 0);
    DfClose(df);
    return count;
}

// FUNCTION: CARMA2_HW 0x00524310
// FUNCTION: CARMA2_SW 0x0051f9b0
// FUNCTION: CARMA2_CHEAT 0x00529f00
int C2_HOOK_CDECL PtrCompare(const void* a, const void* b) {

    if (*(uintptr_t*)a > *(uintptr_t*)b) {
        return -1;
    }
    return *(uintptr_t*)a < *(uintptr_t*)b;
}

// FUNCTION: CARMA2_HW 0x00523ee0
// FUNCTION: CARMA2_SW 0x0051f580
// FUNCTION: CARMA2_CHEAT 0x00529ad0
br_uint_32 C2_HOOK_CDECL WriteModel(const br_model* mp, br_datafile* df) {
    br_material** mindex;
    br_vertex* vp;
    int nmaterials;
    int i;
    int has_uv;

    if ((mp->vertices == NULL) | (mp->faces == NULL)) {
        if (mp->identifier != NULL) {
            BrWarning(mp->identifier);
        }
        BrWarning("Model must have vertex and face information to save.");
        BrWarning("This information may have neem stripped on addition to");
        BrWarning("the registry. To prevent this, set the BR_MODF_UPDATEABLE");
        BrFailure("flag before adding the model to the registry.");
        return 0;
    }
    if (mp->faces != NULL) {
        mindex = BrResAllocate(v1db.res, mp->nfaces * sizeof(*mindex), BR_MEMORY_MATERIAL_INDEX);
        for (i = 0; i < mp->nfaces; i++) {
            mindex[i] = mp->faces[i].material;
        }
        BrQsort(mindex, mp->nfaces, sizeof(*mindex), PtrCompare);
        for (i = 1, nmaterials = 1; i < mp->nfaces; i++) {
            if (mindex[i] != mindex[i - 1]) {
                mindex[nmaterials++] = mindex[i];
            }
        }
        if (mindex[nmaterials - 1] == NULL) {
            nmaterials--;
        }
    }
    has_uv = 0;
    for (i = 0, vp = mp->vertices; i < mp->nvertices; i++, vp++) {
        if (vp->map.v[0] != 0.0f || vp->map.v[1] != 0.0f) {
            has_uv = 1;
            break;
        }
    }

    FopWrite_MODEL(df, mp);
    if (mp->nvertices != 0) {
        FopWrite_VERTICES(df, mp->vertices, mp->nvertices);
        if (has_uv != 0) {
            FopWrite_VERTEX_UV(df, mp->vertices, mp->nvertices);
        }
    }
    if (mp->nfaces != 0) {
        FopWrite_FACES(df, mp->faces, mp->nfaces);
        if (nmaterials != 0) {
            FopWrite_MATERIAL_INDEX(df, mindex, nmaterials);
            FopWrite_FACE_MATERIAL(df, mp->faces, mp->nfaces, mindex, nmaterials);
        }
    }
    FopWrite_END(df);
    BrResFree(mindex);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00523e50
// FUNCTION: CARMA2_SW 0x0051f4f0
// FUNCTION: CARMA2_CHEAT 0x00529a40
br_uint_32 C2_HOOK_CDECL BrModelSaveMany(char* filename, br_model** models, br_uint_16 num) {
    br_datafile* df;
    int i;
    int m;

    df = DfOpen(filename, 1, BRT_FLOAT);
    if (df == NULL) {
        return 0;
    }
    FopWrite_FILE_INFO(df, FILE_TYPE_MODEL);
    if (models != NULL) {
        for (i = 0; i < num; i++) {
            WriteModel(models[i], df);
        }
        m = num;
    } else {
        BrModelEnum(NULL, (br_model_enum_cbfn*)&WriteModel, df);
        m = BrModelCount(NULL);
    }
    DfClose(df);
    return m;
}

// FUNCTION: CARMA2_HW 0x00524330
// FUNCTION: CARMA2_SW 0x0051f9d0
// FUNCTION: CARMA2_CHEAT 0x00529f20
br_uint_32 C2_HOOK_CDECL BrActorLoadMany(char* filename, br_actor** actors, br_uint_16 num) {
    br_datafile* df;
    int count;
    int r;

    df = DfOpen(filename, 0, BRT_FLOAT);
    if (df == NULL) {
        return 0;
    }

    count = 0;
    do {
        if (count >= num) {
            break;
        }
        r = DfChunksInterpret(df, &ActorLoadTable);
        if (DfTopType() == DF_ACTOR) {
            actors[count] = DfPop(DF_ACTOR, NULL);
            count++;
        }
    } while (r != 0);
    DfClose(df);
    return count;
}

// FUNCTION: CARMA2_HW 0x00524400
// FUNCTION: CARMA2_SW 0x0051faa0
// FUNCTION: CARMA2_CHEAT 0x00529ff0
int C2_HOOK_STDCALL WriteActor(br_actor* a, br_datafile* df) {
    br_actor* ap;
    br_actor* last_ap;

    FopWrite_ACTOR(df, a);
    if (a->t.type != BR_TRANSFORM_IDENTITY) {
        FopWrite_TRANSFORM(df, &a->t);
        FopWrite_ACTOR_TRANSFORM(df);
    }
    if (a->material != NULL) {
        FopWrite_ACTOR_MATERIAL(df, a->material);
    }
    if (a->model != NULL) {
        FopWrite_ACTOR_MODEL(df, a->model);
    }
    if (a->type_data != NULL) {
        switch (a->type) {
        case BR_ACTOR_LIGHT:
            FopWrite_LIGHT(df, a->type_data);
            FopWrite_ACTOR_LIGHT(df);
            break;
        case BR_ACTOR_CAMERA:
            FopWrite_CAMERA(df, a->type_data);
            FopWrite_ACTOR_CAMERA(df);
            break;
        case BR_ACTOR_BOUNDS:
            FopWrite_BOUNDS(df, a->type_data);
            FopWrite_ACTOR_BOUNDS(df);
            break;
        case BR_ACTOR_CLIP_PLANE:
            FopWrite_PLANE(df, a->type_data);
            FopWrite_ACTOR_CLIP_PLANE(df);
            break;
        }
    }
    if (a->children != NULL) {
        for (ap = a->children; ap != NULL; ap = ap->next) {
            last_ap = ap;
        }
        for (ap = last_ap; ; ap = (br_actor*)ap->prev) {
            WriteActor(ap, df);
            FopWrite_ACTOR_ADD_CHILD(df);
            if (ap == a->children) {
                break;
            }
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x005243a0
// FUNCTION: CARMA2_SW 0x0051fa40
// FUNCTION: CARMA2_CHEAT 0x00529f90
br_uint_32 C2_HOOK_CDECL BrActorSaveMany(char* filename, br_actor** actors, br_uint_16 num) {
    br_datafile* df;
    int i;

    df = DfOpen(filename, 1, BRT_FLOAT);
    if (df == NULL) {
        return 0;
    }
    FopWrite_FILE_INFO(df, FILE_TYPE_ACTORS);
    for (i = 0; i < num; i++) {
        WriteActor(actors[i], df);
        FopWrite_END(df);
    }
    DfClose(df);
    return num;
}

// FUNCTION: CARMA2_HW 0x00524600
// FUNCTION: CARMA2_SW 0x0051fca0
// FUNCTION: CARMA2_CHEAT 0x0052a1f0
br_uint_32 C2_HOOK_CDECL BrMaterialLoadMany(char* filename, br_material** materials, br_uint_16 num) {
    br_datafile* df;
    int count;
    int r;

    df = DfOpen(filename, 0, BRT_FLOAT);
    if (df == NULL) {
        return 0;
    }
    count = 0;
    do {
        if (count >= num) {
            break;
        }
        r = DfChunksInterpret(df, &MaterialLoadTable);
        if (DfTopType() == DF_MATERIAL) {
            materials[count] = DfPop(DF_MATERIAL, NULL);
            ++count;
        }
    } while (r != 0);
    DfClose(df);
    return count;
}

// FUNCTION: CARMA2_HW 0x005247f0
// FUNCTION: CARMA2_SW 0x0051fe90
// FUNCTION: CARMA2_CHEAT 0x0052a3e0
br_uint_32 C2_HOOK_CDECL WriteMaterial(br_material* mp, void* df) {

    FopWrite_MATERIAL(df, mp);
    if (mp->colour_map != NULL) {
        FopWrite_PIXELMAP_REF(df, CHUNKID_MATERIAL_COLOUR_MAP, mp->colour_map);
    }
    if (mp->index_shade != NULL) {
        FopWrite_PIXELMAP_REF(df, CHUNKID_MATERIAL_INDEX_SHADE, mp->index_shade);
    }
    if (mp->index_blend != NULL) {
        FopWrite_PIXELMAP_REF(df, CHUNKID_MATERIAL_INDEX_BLEND, mp->index_blend);
    }
    if (mp->screendoor != NULL) {
        FopWrite_PIXELMAP_REF(df, CHUNKID_MATERIAL_SCREENDOOR, mp->screendoor);
    }
    if (mp->index_fog != NULL) {
        FopWrite_PIXELMAP_REF(df, CHUNKID_MATERIAL_INDEX_FOG, mp->index_fog);
    }
    FopWrite_END(df);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00524670
// FUNCTION: CARMA2_SW 0x0051fd10
// FUNCTION: CARMA2_CHEAT 0x0052a260
br_uint_32 C2_HOOK_CDECL BrMaterialSaveMany(char* filename, br_material** materials, br_uint_16 num) {
    br_datafile* df;
    int i;
    int count;

    df = DfOpen(filename, 1, BRT_FLOAT);
    if (df == NULL) {
        return 0;
    }
#ifdef BRENDER_FIX_BUGS
    FopWrite_FILE_INFO(df, FILE_TYPE_MATERIAL);
#else
    FopWrite_FILE_INFO(df, FILE_TYPE_MATERIAL_OLD);
#endif
    if (materials == NULL) {
        BrMaterialEnum(NULL, WriteMaterial, df);
        count = BrMaterialCount(NULL);
    } else {
        for (i = 0; i < num; i++) {
            WriteMaterial(materials[i], df);
        }
        count = num;
    }
    DfClose(df);
    return count;
}

// FUNCTION: CARMA2_HW 0x005248e0
// FUNCTION: CARMA2_SW 0x0051ff80
// FUNCTION: CARMA2_CHEAT 0x0052a4d0
br_model* C2_HOOK_CDECL BrModelLoad(char* filename) {
    br_model* ptr;

    if (BrModelLoadMany(filename, &ptr, 1) == 1) {
        return ptr;
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x00524960
// FUNCTION: CARMA2_SW 0x00520000
// FUNCTION: CARMA2_CHEAT 0x0052a550
br_uint_32 C2_HOOK_CDECL BrModelSave(char* filename, br_model* ptr) {

    return BrModelSaveMany(filename, &ptr, 1);
}

// FUNCTION: CARMA2_HW 0x005249e0
// FUNCTION: CARMA2_SW 0x00520080
// FUNCTION: CARMA2_CHEAT 0x0052a5d0
br_material* C2_HOOK_CDECL BrMaterialLoad(char* filename) {
    br_material* ptr;

    if (BrMaterialLoadMany(filename, &ptr, 1) == 1) {
        return ptr;
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x00524a60
// FUNCTION: CARMA2_SW 0x00520100
// FUNCTION: CARMA2_CHEAT 0x0052a650
br_uint_32 C2_HOOK_CDECL BrMaterialSave(char* filename, br_material* ptr) {

    return BrMaterialSaveMany(filename, &ptr, 1);
}

// FUNCTION: CARMA2_HW 0x00524be0
// FUNCTION: CARMA2_SW 0x00520280
// FUNCTION: CARMA2_CHEAT 0x0052a7d0
br_actor* C2_HOOK_CDECL BrActorLoad(char* filename) {
    br_actor* ptr;

    if (BrActorLoadMany(filename, &ptr, 1) == 1) {
        return ptr;
    }
    // FIXME: LOG_DEBUG("loadmany fail");
    return NULL;
}

// FUNCTION: CARMA2_HW 0x00524c60
// FUNCTION: CARMA2_SW 0x00520300
// FUNCTION: CARMA2_CHEAT 0x0052a850
br_uint_32 C2_HOOK_CDECL BrActorSave(char* filename, br_actor* ptr) {

    return BrActorSaveMany(filename, &ptr, 1);
}

// FUNCTION: CARMA2_HW 0x00524cb0
// FUNCTION: CARMA2_SW 0x00520350
// FUNCTION: CARMA2_CHEAT 0x0052a8a0
br_error C2_HOOK_CDECL BrModelFileCount(char* filename, br_uint_16* num) {
    br_datafile* df;

    df = DfOpen(filename, 0, BRT_FLOAT);
    if (df == NULL) {
        if (num == NULL) {
            return 0x1002;
        } else {
            *num = 0;
            return 0x1002;
        }
    }
    if (num == NULL) {
        return 0;
    }
    *num = 0;
    while (DfChunksInterpret(df, &ModelLoadTable) != 0) {
        if (DfTopType() == DF_MODEL) {
            *num += 1;
            DfPop(DF_MODEL, NULL);
        }
    }
    DfClose(df);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00524d30
// FUNCTION: CARMA2_SW 0x005203d0
// FUNCTION: CARMA2_CHEAT 0x0052a920
br_error C2_HOOK_CDECL BrActorFileCount(char* filename, br_uint_16* num) {
    br_datafile* df;

    df = DfOpen(filename, 0, BRT_FLOAT);
    if (df == NULL) {
        if (num == NULL) {
            return 0x1002;
        } else {
            *num = 0;
            return 0x1002;
        }
    }
    if (num == NULL) {
        return 0;
    }
    *num = 0;
    while (DfChunksInterpret(df, &ActorLoadTable) != 0) {
        if (DfTopType() == DF_ACTOR) {
            *num += 1;
            DfPop(DF_ACTOR, NULL);
        }
    }
    DfClose(df);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00524db0
// FUNCTION: CARMA2_SW 0x00520450
// FUNCTION: CARMA2_CHEAT 0x0052a9a0
br_error C2_HOOK_CDECL BrMaterialFileCount(char* filename, br_uint_16* num) {
    br_datafile* df;

    df = DfOpen(filename, 0, BRT_FLOAT);
    if (df == NULL) {
        if (num == NULL) {
            return 0x1002;
        } else {
            *num = 0;
            return 0x1002;
        }
    }
    if (num == NULL) {
        return 0;
    }
    *num = 0;
    while (DfChunksInterpret(df, &MaterialLoadTable) != 0) {
        if (DfTopType() == DF_MATERIAL) {
            *num += 1;
            DfPop(DF_MATERIAL, NULL);
        }
    }
    DfClose(df);
    return 0;
}
