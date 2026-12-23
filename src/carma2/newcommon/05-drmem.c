/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "05-drmem.h"

#include "brender/brender.h"
#include "52-errors.h"

#include "rec2_macros.h"
#include "rec2_types.h"

#ifdef REC2_MATCHING
#include <windows.h>

extern SYSTEM_INFO gSystem_info;
#endif

// GLOBAL: CARMA2_HW 0x006815c8
// GLOBAL: CARMA2_SW 0x0067bd08
br_resource_class gStainless_classes[126];

// GLOBAL: CARMA2_HW 0x005937e8
// GLOBAL: CARMA2_SW 0x0058e748
// GLOBAL: CARMA2_CHEAT 0x0059a140
br_allocator gAllocator = {
    "Death Race",
    DRStdlibAllocate,
    DRStdlibFree,
    DRStdlibInquire,
    Claim4ByteAlignment
};

// GLOBAL: CARMA2_HW 0x00681fa4
// GLOBAL: CARMA2_SW 0x0067c6e4
// GLOBAL: CARMA2_CHEAT 0x0068984c
int gNon_fatal_allocation_errors;

// GLOBAL: CARMA2_HW 0x005933e8
// GLOBAL: CARMA2_SW 0x0058e348
// GLOBAL: CARMA2_CHEAT 0x00599d40
const char* gMem_names[256] = {
    "",
    "BR_MEMORY_SCRATCH",
    "BR_MEMORY_PIXELMAP",
    "BR_MEMORY_PIXELS",
    "BR_MEMORY_VERTICES",
    "BR_MEMORY_FACES",
    "BR_MEMORY_GROUPS",
    "BR_MEMORY_MODEL",
    "BR_MEMORY_MATERIAL",
    "BR_MEMORY_MATERIAL_INDEX",
    "BR_MEMORY_ACTOR",
    "BR_MEMORY_PREPARED_VERTICES",
    "BR_MEMORY_PREPARED_FACES",
    "BR_MEMORY_LIGHT",
    "BR_MEMORY_CAMERA",
    "BR_MEMORY_BOUNDS",
    "BR_MEMORY_CLIP_PLANE",
    "BR_MEMORY_STRING",
    "BR_MEMORY_REGISTRY",
    "BR_MEMORY_TRANSFORM",
    "BR_MEMORY_RESOURCE_CLASS",
    "BR_MEMORY_FILE",
    "BR_MEMORY_ANCHOR",
    "BR_MEMORY_POOL",
    "BR_MEMORY_RENDER_MATERIAL",
    "BR_MEMORY_DATAFILE",
    "BR_MEMORY_IMAGE",
    "BR_MEMORY_IMAGE_ARENA",
    "BR_MEMORY_IMAGE_SECTIONS",
    "BR_MEMORY_IMAGE_NAMES",
    "BR_MEMORY_EXCEPTION_HANDLER",
    "BR_MEMORY_RENDER_DATA",
    "BR_MEMORY_TOKEN",
    "BR_MEMORY_TOKEN_MAP",
    "BR_MEMORY_OBJECT",
    "BR_MEMORY_OBJECT_DATA",
    "BR_MEMORY_DRIVER",
    "BR_MEMORY_LEXER",
    "BR_MEMORY_OBJECT_LIST",
    "BR_MEMORY_OBJECT_LIST_ENTRY",
    "BR_MEMORY_ENABLED_ACTORS",
    "BR_MEMORY_FMT_RESULTS",
    "BR_MEMORY_PREPARED_MODEL",
    "BR_MEMORY_ORDER_TABLE",
    "BR_MEMORY_TOKEN_VALUE",
    "BR_MEMORY_TOKEN_TEMPLATE",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "kBoner_mem_type_remap",
    "kBoner_mem_type_sequence",
    "kMem_nodes_array",
    "kMem_sections_array",
    "kBoner_mem_type_frame_2",
    "kMem_columns_z",
    "kMem_columns_x",
    "kMem_non_car_list",
    "kMem_simp_level",
    "kMem_crush_data",
    "kMem_drone_collision_stuff",
    "kBoner_mem_type_form",
    "kBoner_mem_type_actor_sets",
    "kBoner_mem_type_simple_phys",
    "kBoner_mem_type_boned_phys",
    "kBoner_mem_type_bone_info",
    "kBoner_mem_type_boned_coll",
    "kBoner_mem_type_boned_coll_obj",
    "kBoner_mem_type_simple_coll_obj",
    "kBoner_mem_type_actor_ptrs",
    "kBoner_mem_type_moves",
    "kBoner_mem_type_stored_ptrs",
    "kBoner_mem_type_stored",
    "kBoner_mem_type_person",
    "kBoner_mem_type_person_parts",
    "kBoner_mem_type_person_moves",
    "kBoner_mem_type_char_instance",
    "kMem_boner_type_frames",
    "kMem_smash_levels",
    "kMem_smash_side_effects",
    "kMem_damage_clauses",
    "kMem_undamaged_vertices",
    "kMem_race_text_chunk",
    "kMem_race_text_str",
    "kMem_oppo_array",
    "kMem_oppo_text_chunk",
    "kMem_oppo_text_str",
    "kMem_br_font",
    "kMem_br_font_wid",
    "kMem_br_font_enc",
    "kMem_br_font_glyphs",
    "kMem_oppo_car_spec",
    "kMem_misc_string",
    "kMem_mac_host_buffer_1",
    "kMem_mac_host_buffer_2",
    "kMem_mac_net_details",
    "kMem_back_pixels",
    "kMem_quit_vfy_pixels",
    "kMem_quit_vfy_pal",
    "kMem_net_min_messages",
    "kMem_net_mid_messages",
    "kMem_net_max_messages",
    "kMem_net_pid_details",
    "kMem_net_car_spec",
    "kMem_dynamic_message",
    "kMem_player_list_join",
    "kMem_player_list_leave",
    "kMem_oppo_new_nodes",
    "kMem_oppo_new_sections",
    "kMem_drone_model_dup",
    "kMem_oppo_bit_per_node",
    "kMem_smash_poly_array",
    "kMem_smash_vertex_array",
    "kMem_ped_array_stain",
    "kMem_ped_array",
    "kMem_ped_instructions",
    "kMem_ped_new_instruc",
    "kMem_pipe_model_geometry",
    "kMem_powerup_array",
    "kMem_powerup_parms",
    "kMem_noisey_parts",
    "kMem_sound_generator",
    "kMem_pratcam_flic_array",
    "kMem_pratcam_flic_data",
    "kMem_pratcam_sequence_array",
    "kMem_pratcam_pixelmap",
    "kMem_video_pixels",
    "kMem_funk_prox_array",
    "kMem_new_mat_id",
    "kMem_packed_file",
    "kMem_stored_smash",
    "kMem_special_volume",
    "kMem_special_screen",
    "kMem_new_special_vol",
    "kMem_saved_game",
    "kMem_new_save_game",
    "kMem_stor_space_table",
    "kMem_boner",
    "kMem_ped_face_cache",
    "kMem_misc_poly_ped",
    "kMem_physics_joint",
    "kMem_funk_spec",
    "kMem_groove_spec",
    "kMem_non_car_spec",
    "kMem_S3_scan_name",
    "kMem_S3_sound_header",
    "kMem_S3_sample",
    "kMem_S3_mac_channel",
    "kMem_S3_mac_path",
    "kMem_S3_sentinel",
    "kMem_S3_outlet",
    "kMem_S3_channel",
    "kMem_S3_descriptor",
    "kMem_S3_reverse_buffer",
    "kMem_S3_source",
    "kMem_drone_specs",
    "kMem_drone_paths",
    "kMem_S3_DOS_SOS_patch",
    "kMem_S3_DOS_SOS_song_structure",
    "kMem_S3_DOS_SOS_song_data",
    "kMem_S3_Windows_95_load_WAV_file",
    "kMem_S3_Windows_95_create_temp_buffer_space_to_reverse_sample",
    "kMem_S3_Windows_95_path",
    "kMem_drone_funk_groove",
    "kMem_abuse_text",
    "kMem_action_replay_buffer",
    "kMem_master_crush_data",
    "kMem_collision_object",
    "kMem_collision_shape",
    "kMem_smashable_info",
    "kMem_smashable_env_info",
    "kMem_detached_bit_non_car_spec",
    "kMem_cloned_block",
    "kMem_explosion_data",
    "kMem_misc",
    "kMem_exception",
    NULL,
};

#ifdef REC2_MATCHING
// GLOBAL: CARMA2_HW 0x00681fa8
// GLOBAL: CARMA2_SW 0x0067c6e8
// GLOBAL: CARMA2_CHEAT 0x00689850
br_size_t gPage_size;
#endif

// FUNCTION: CARMA2_HW 0x0044c7f0
// FUNCTION: CARMA2_SW 0x0044c5a0
// FUNCTION: CARMA2_CHEAT 0x0044cd40
void C2_HOOK_FASTCALL SetNonFatalAllocationErrors(void) {

    gNon_fatal_allocation_errors = 1;
}

// FUNCTION: CARMA2_HW 0x0044c800
// FUNCTION: CARMA2_SW 0x0044c5b0
// FUNCTION: CARMA2_CHEAT 0x0044cd50
void C2_HOOK_FASTCALL ResetNonFatalAllocationErrors(void) {

    gNon_fatal_allocation_errors = 0;
}

// FUNCTION: CARMA2_HW 0x0044c810
// FUNCTION: CARMA2_SW 0x0044c5c0
// FUNCTION: CARMA2_CHEAT 0x0044cd60
int C2_HOOK_FASTCALL AllocationErrorsAreFatal(void) {

    return !gNon_fatal_allocation_errors;
}

// FUNCTION: CARMA2_HW 0x0044c820
// FUNCTION: CARMA2_SW 0x0044c5d0
// FUNCTION: CARMA2_CHEAT 0x0044cd70
void C2_HOOK_FASTCALL MAMSInitMem(void) {

}

// FUNCTION: CARMA2_HW 0x0044c850
// FUNCTION: CARMA2_SW 0x0044c600
// FUNCTION: CARMA2_CHEAT 0x0044cda0
void C2_HOOK_FASTCALL PrintMemoryDump(int pFlags, char* pTitle) {

}

// FUNCTION: CARMA2_HW 0x0044c860
// FUNCTION: CARMA2_SW 0x0044c610
// FUNCTION: CARMA2_CHEAT 0x0044cdb0
void C2_HOOK_FASTCALL TouchMemoryPages(void* pMemory, br_size_t pSize) {
#ifdef REC2_MATCHING
    br_size_t offset;

    if (gPage_size == 0) {
        GetSystemInfo(&gSystem_info);
        gPage_size = gSystem_info.dwPageSize;
    }
    for (offset = gPage_size * 16; offset < pSize; offset += gPage_size) {
        *((volatile br_uint_8*)pMemory + (offset - 16 * gPage_size)) = *((volatile br_uint_8*)pMemory + (offset - 16 * gPage_size));
        *((volatile br_uint_8*)pMemory + offset) = *((volatile br_uint_8*)pMemory + offset);
    }
#else
    (void)pMemory;
    (void)pSize;
#endif
}

// FUNCTION: CARMA2_HW 0x0044c8c0
// FUNCTION: CARMA2_SW 0x0044c670
// FUNCTION: CARMA2_CHEAT 0x0044ce10
void* C2_HOOK_CDECL DRStdlibAllocate(br_size_t size, br_uint_8 type) {
    void* p;
    char s[256];

#ifdef REC2_MATCHING
    if (size != 0) {
        p = HeapAlloc(GetProcessHeap(), 0, size);
        if (p != NULL) {
            TouchMemoryPages(p, size);
            return p;
        }
        if (!gNon_fatal_allocation_errors) {
            sprintf(s, "%s/%d", gMem_names[type], size);
            FatalError(kFatalError_OOM_S, s);
        }
    }
    return NULL;
#else
    if (size != 0) {
        p = malloc(size);
        if (p == NULL && !gNon_fatal_allocation_errors) {
            sprintf(s, "%s/%d", gMem_names[type], size);
            FatalError(kFatalError_OOM_S, s);
        }
        return p;
    }
    return NULL;
#endif
}

// FUNCTION: CARMA2_HW 0x0044c990
// FUNCTION: CARMA2_SW 0x0044c740
// FUNCTION: CARMA2_CHEAT 0x0044cee0
void C2_HOOK_CDECL DRStdlibFree(void* mem) {

    #ifdef REC2_MATCHING
    if (mem == NULL) {
        FatalError(kFatalError_OOM_S, "NULL POINTER BEING FREED");
    }
    HeapFree(GetProcessHeap(), 0, mem);
#else
    free(mem);
#endif
}

// FUNCTION: CARMA2_HW 0x0044c9c0
// FUNCTION: CARMA2_SW 0x0044c770
// FUNCTION: CARMA2_CHEAT 0x0044cf10
br_size_t C2_HOOK_CDECL DRStdlibInquire(br_uint_8 type) {
    return 0;
}

// FUNCTION: CARMA2_HW 0x0044c9d0
// FUNCTION: CARMA2_SW 0x0044c780
// FUNCTION: CARMA2_CHEAT 0x0044cf20
br_uint_32 C2_HOOK_CDECL Claim4ByteAlignment(br_uint_8 type) {
    return 4;
}

// FUNCTION: CARMA2_HW 0x0044c9e0
// FUNCTION: CARMA2_SW 0x0044c790
// FUNCTION: CARMA2_CHEAT 0x0044cf30
void C2_HOOK_FASTCALL InstallDRMemCalls(void) {

    BrAllocatorSet(&gAllocator);
}

// MAMSUnlock (see plaform)

// MAMSLock (see plaform)

// FUNCTION: CARMA2_HW 0x0044ca40
// FUNCTION: CARMA2_SW 0x0044c7f0
// FUNCTION: CARMA2_CHEAT 0x0044cf90
void C2_HOOK_FASTCALL CreateStainlessClasses(void) {
    int i;

    for (i = 129; i < 129 + (int)REC2_ASIZE(gStainless_classes); i++) {
        gStainless_classes[i - 129].res_class = i;
        if (!BrResClassAdd(&gStainless_classes[i - 129])) {
            FatalError(kFatalError_OOM_S);
        }
    }
}

// FUNCTION: CARMA2_HW 0x0044ca80
// FUNCTION: CARMA2_SW 0x0044c830
// FUNCTION: CARMA2_CHEAT 0x0044cfd0
void C2_HOOK_FASTCALL CheckMemory(void) {

}
