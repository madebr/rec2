/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "pmfile.h"

#include "pmmem.h"
#include "pmdsptch.h"

#include "core/fw/datafile.h"
#include "core/fw/diag.h"
#include "core/fw/genfile.h"
#include "core/fw/resource.h"

#include "core/v1db/chunkids.h"
#include "core/v1db/stackids.h"

#include "c2_string.h"

#include <stddef.h>

// GLOBAL: CARMA2_HW 0x0066d7c8
// GLOBAL: CARMA2_SW 0x00667f58
// GLOBAL: CARMA2_CHEAT 0x00675078
br_file_enum_member pixelmap_type_FM[] = {
    { BR_PMT_INDEX_1, "BR_PMT_INDEX_1", },
    { BR_PMT_INDEX_2, "BR_PMT_INDEX_2", },
    { BR_PMT_INDEX_4, "BR_PMT_INDEX_4", },
    { BR_PMT_INDEX_8, "BR_PMT_INDEX_8", },
    { BR_PMT_RGB_555, "BR_PMT_RGB_555", },
    { BR_PMT_RGB_565, "BR_PMT_RGB_565", },
    { BR_PMT_RGB_888, "BR_PMT_RGB_888", },
    { BR_PMT_RGBX_888, "BR_PMT_RGBX_888", },
    { BR_PMT_RGBA_8888, "BR_PMT_RGBA_8888", },
    { BR_PMT_YUYV_8888, "BR_PMT_YUYV_8888", },
    { BR_PMT_YUV_888, "BR_PMT_YUV_888", },
    { BR_PMT_DEPTH_16, "BR_PMT_DEPTH_16", },
    { BR_PMT_DEPTH_32, "BR_PMT_DEPTH_32", },
    { BR_PMT_ALPHA_8, "BR_PMT_ALPHA_8", },
    { BR_PMT_INDEXA_88, "BR_PMT_INDEXA_88", },
};

// GLOBAL: CARMA2_HW 0x0066d840
// GLOBAL: CARMA2_SW 0x00667fd0
// GLOBAL: CARMA2_CHEAT 0x006750f0
br_file_enum pixelmap_type_F ={ BR_ASIZE(pixelmap_type_FM), pixelmap_type_FM };

// GLOBAL: CARMA2_HW 0x0066d848
// GLOBAL: CARMA2_SW 0x00667fd8
// GLOBAL: CARMA2_CHEAT 0x006750f8
br_file_struct_member br_old_pixelmap_FM[] = {
    { DF_TYPE_ENUM_8, offsetof(br_pixelmap, type), "type", &pixelmap_type_F },
    { DF_TYPE_BR_UINT_16, offsetof(br_pixelmap, row_bytes), "row_bytes", NULL },
    { DF_TYPE_BR_UINT_16, offsetof(br_pixelmap, width), "width", NULL },
    { DF_TYPE_BR_UINT_16, offsetof(br_pixelmap, height), "height", NULL },
    { DF_TYPE_BR_UINT_16, offsetof(br_pixelmap, origin_x), "origin_x", NULL },
    { DF_TYPE_BR_UINT_16, offsetof(br_pixelmap, origin_y), "origin_y", NULL },
    { DF_TYPE_ASCIZ, offsetof(br_pixelmap, identifier), "identifier", NULL },
};

// GLOBAL: CARMA2_HW 0x0066d8b8
// GLOBAL: CARMA2_SW 0x00668048
// GLOBAL: CARMA2_CHEAT 0x00675168
br_file_struct_member br_pixelmap_FM[] = {
    { DF_TYPE_ENUM_8, offsetof(br_pixelmap, type), "type", &pixelmap_type_F },
    { DF_TYPE_BR_UINT_16, offsetof(br_pixelmap, row_bytes), "row_bytes", NULL },
    { DF_TYPE_BR_UINT_16, offsetof(br_pixelmap, width), "width", NULL },
    { DF_TYPE_BR_UINT_16, offsetof(br_pixelmap, height), "height", NULL },
    { DF_TYPE_BR_UINT_16, offsetof(br_pixelmap, origin_x), "origin_x", NULL },
    { DF_TYPE_BR_UINT_16, offsetof(br_pixelmap, origin_y), "origin_y", NULL },
    { DF_TYPE_BR_UINT_16, offsetof(br_pixelmap, mip_offset), "mip_offset", NULL },
    { DF_TYPE_ASCIZ, offsetof(br_pixelmap, identifier), "identifier", NULL },
};

// GLOBAL: CARMA2_HW 0x0066d938
// GLOBAL: CARMA2_SW 0x006680c8
// GLOBAL: CARMA2_CHEAT 0x006751e8
br_file_struct br_pixelmap_F = { "br_pixelmap", BR_ASIZE(br_pixelmap_FM), br_pixelmap_FM, sizeof(br_pixelmap) };

// GLOBAL: CARMA2_HW 0x0066d948
// GLOBAL: CARMA2_CHEAT 0x006751f8
br_file_struct br_old_pixelmap_F = { "br_old_pixelmap", BR_ASIZE(br_old_pixelmap_FM), br_old_pixelmap_FM, sizeof(br_pixelmap) };

// GLOBAL: CARMA2_HW 0x0066d958
// GLOBAL: CARMA2_SW 0x006680e8
// GLOBAL: CARMA2_CHEAT 0x00675208
br_chunks_table_entry PixelmapLoadEntries[5] = {
    { CHUNKID_END, 0u, FopRead_END },
    { CHUNKID_PIXELMAP, 0u, FopRead_PIXELMAP },
    { CHUNKID_PIXELMAP_PIXELS, 0u, FopRead_PIXELS },
    { CHUNKID_PIXELMAP_ADD_MAP, 0u, FopRead_ADD_MAP },
    { CHUNKID_OLD_PIXELMAP, 0u, FopRead_OLD_PIXELMAP },
};

// GLOBAL: CARMA2_HW 0x0066d998
// GLOBAL: CARMA2_SW 0x00668128
// GLOBAL: CARMA2_CHEAT 0x00675248
br_chunks_table PixelmapLoadTable = { BR_ASIZE(PixelmapLoadEntries), PixelmapLoadEntries };

int C2_HOOK_STDCALL FopWrite_PIXELMAP(br_datafile* df, br_pixelmap* pixelmap) {
    br_pixelmap pmap;

    memcpy(&pmap, pixelmap, sizeof(br_pixelmap));
    pmap.row_bytes = (pmTypeInfo[pmap.type].bits >> 3) * pmap.width;
    df->prims->chunk_write(df, CHUNKID_PIXELMAP, df->prims->struct_size(df, &br_pixelmap_F, &pmap));
    df->prims->struct_write(df, &br_pixelmap_F, &pmap);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00538da0
// FUNCTION: CARMA2_SW 0x00534440
// FUNCTION: CARMA2_CHEAT 0x0053e990
int C2_HOOK_STDCALL FopRead_OLD_PIXELMAP(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_pixelmap* pp;

    pp = (br_pixelmap*)DevicePixelmapMemAllocate(BR_PMAF_NO_PIXELS | BR_PMAF_INVERTED, 0, 0, 0, 2);
    df->res = pp;
    df->prims->struct_read(df, &br_old_pixelmap_F, pp);
    df->res = NULL;
    pp->row_bytes = (pmTypeInfo[pp->type].bits >> 3) * pp->width;
    DfPush(DF_PIXELMAP, pp, 1);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00538e00
// FUNCTION: CARMA2_SW 0x005344a0
// FUNCTION: CARMA2_CHEAT 0x0053e9f0
int C2_HOOK_STDCALL FopRead_PIXELMAP(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_pixelmap* pp;

    pp = (br_pixelmap*)DevicePixelmapMemAllocate(BR_PMAF_NO_PIXELS | BR_PMAF_INVERTED, 0, 0, 0, 2);
    df->res = pp;
    df->prims->struct_read(df, &br_pixelmap_F, pp);
    df->res = NULL;
#ifdef BRENDER_FIX_BUGS
    /* The type is a byte out of the file and indexes pmTypeInfo[]: refuse one past its end. */
    if (pp->type >= BR_ASIZE(pmTypeInfo)) {
        BrPixelmapFree(pp);
        return -1;
    }
#endif
    pp->row_bytes = (pmTypeInfo[pp->type].bits >> 3) * pp->width;
    DfPush(DF_PIXELMAP, pp, 1);
    return 0;
}

static int FopWrite_PIXELS(br_datafile* df, br_pixelmap* pixelmap) {
    int size = pmTypeInfo[pixelmap->type].file_size;
    int bytes = pmTypeInfo[pixelmap->type].bits >> 3;
    int block_count = (pixelmap->width * bytes) / size;
    char* pixels;

    pixels = (char*)pixelmap->pixels + pixelmap->base_y * pixelmap->row_bytes + pixelmap->base_x * bytes;
    if (pixelmap->mip_offset != 0) {
        int mipSize = 0;
        int currentMipSize;

        for (currentMipSize = pixelmap->width; currentMipSize != 0; currentMipSize >>= 1) {
            mipSize += currentMipSize * currentMipSize * bytes;
        }
        df->prims->chunk_write(df, CHUNKID_PIXELMAP_PIXELS, df->prims->block_size(df, pixels, mipSize / size, mipSize, 1, size));
        df->prims->block_write(df, pixels, mipSize / size, mipSize, 1, size);
    } else {
        df->prims->chunk_write(df, CHUNKID_PIXELMAP_PIXELS, df->prims->block_size(df, pixels, block_count, pixelmap->row_bytes, pixelmap->height, size));
        df->prims->block_write(df, pixels, block_count, pixelmap->row_bytes, pixelmap->height, size);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00538e60
// FUNCTION: CARMA2_SW 0x00534500
// FUNCTION: CARMA2_CHEAT 0x0053ea50
int C2_HOOK_STDCALL FopRead_PIXELS(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    int icount;
    br_pixelmap* pp;
    int size;
#ifdef BRENDER_FIX_BUGS
    br_uint_32 need;
#endif

    pp = DfTop(DF_PIXELMAP, NULL);
    size = pmTypeInfo[pp->type].file_size;
#ifdef BRENDER_FIX_BUGS
    /*
     * A chunk too short for the map's rows would leave a map with a stride and too few
     * pixels behind it. A bottom-up map has a negative row_bytes; a mipmapped map's block
     * covers every level, so it is left alone. Only a binary chunk length counts bytes:
     * a text chunk length counts lines.
     */
    if (pp->mip_offset != 0) {
        need = 0;
    } else {
        need = (pp->row_bytes < 0 ? -pp->row_bytes : pp->row_bytes) * pp->height;
    }
    if (df->prims->block_read == DfBlockReadBinary && length < need) {
        return -1;
    }
#endif
    df->res = pp;
    pp->pixels = df->prims->block_read(df, NULL, &icount, size, BR_MEMORY_PIXELS);
#ifdef BRENDER_FIX_BUGS
    /* The block carries its own count, so check the allocation it was read into as well. */
    if (pp->pixels != NULL && need != 0 && BrResSize(pp->pixels) < need) {
        BrResFree(pp->pixels);
        pp->pixels = NULL;
        df->res = NULL;
        return -1;
    }
#endif
    pp->flags |= BR_PMF_LINEAR;
    df->res = NULL;
    return 0;
}

int C2_HOOK_STDCALL FopWrite_ADD_MAP(br_datafile* df) {

    df->prims->chunk_write(df, CHUNKID_PIXELMAP_ADD_MAP, 0);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00538ec0
// FUNCTION: CARMA2_SW 0x00534560
// FUNCTION: CARMA2_CHEAT 0x0053eab0
int C2_HOOK_STDCALL FopRead_ADD_MAP(br_datafile* df, br_uint_32 id, br_uint_32 length, br_uint_32 count) {
    br_pixelmap* pp;
    br_pixelmap* map;

    map = DfPop(DF_PIXELMAP, 0);
    pp = DfTop(DF_PIXELMAP, 0);
    pp->map = map;
    BrResAdd(pp, map);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00538ef0
// FUNCTION: CARMA2_SW 0x00534590
// FUNCTION: CARMA2_CHEAT 0x0053eae0
br_uint_32 C2_HOOK_CDECL BrPixelmapLoadMany(const char* filename, br_pixelmap** pixelmaps, br_uint_16 num) {
    br_datafile* df;
    int count;
    int r;

    df = DfOpen(filename, 0, BRT_FIXED);
    if (df == NULL) {
        return 0;
    }
    for (count = 0; count < num; ) {
        r = DfChunksInterpret(df, &PixelmapLoadTable);
#ifdef BRENDER_FIX_BUGS
        /* A handler refused the data: drop the unfinished maps instead of returning them. */
        if (r < 0) {
            while (DfTopType() == DF_PIXELMAP) {
                BrPixelmapFree(DfPop(DF_PIXELMAP, NULL));
            }
            break;
        }
#endif
        if (DfTopType() == DF_PIXELMAP) {
            pixelmaps[count++] = DfPop(DF_PIXELMAP, 0);
        }
        if (r == 0) {
            break;
        }
    }
    DfClose(df);
    return count;
}

// FUNCTION: CARMA2_HW 0x00539170
// FUNCTION: CARMA2_SW 0x00534810
// FUNCTION: CARMA2_CHEAT 0x0053ed60
int C2_HOOK_STDCALL WritePixelmap(br_pixelmap* pp, br_datafile* df) {

    BrPixelmapDirectLock(pp, 1);
#ifdef BRENDER_FIX_BUGS
    if (pp->pixels == NULL) {
        _BrAssert("pp->pixels", "pmfile.c", 291);
    }
#endif
    FopWrite_PIXELMAP(df, pp);
    if (pp->map != NULL) {
        WritePixelmap(pp->map, df);
        FopWrite_ADD_MAP(df);
    }
    FopWrite_PIXELS(df, pp);
    BrPixelmapDirectUnlock(pp);
    return 0;
}

// FUNCTION: CARMA2_HW 0x00538f60
// FUNCTION: CARMA2_SW 0x00534600
// FUNCTION: CARMA2_CHEAT 0x0053eb50
br_uint_32 C2_HOOK_CDECL BrPixelmapSaveMany(const char* filename, br_pixelmap** pixelmaps, br_uint_16 num) {
    br_datafile* df;
    int i;

    df = DfOpen(filename, 1, BRT_FIXED);
    if (df == NULL) {
        return 0;
    }
    FopWrite_FILE_INFO(df, 2);
    for (i = 0; i < num; i++) {
        WritePixelmap(pixelmaps[i], df);
        FopWrite_END(df);
    }
    DfClose(df);
    return num;
}

// FUNCTION: CARMA2_HW 0x00539320
// FUNCTION: CARMA2_SW 0x005349c0
// FUNCTION: CARMA2_CHEAT 0x0053ef10
br_pixelmap* C2_HOOK_CDECL BrPixelmapLoad(const char* filename) {
    br_pixelmap* ptr;

    if (BrPixelmapLoadMany(filename, &ptr, 1) == 1) {
        return ptr;
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x005393a0
// FUNCTION: CARMA2_SW 0x00534a40
// FUNCTION: CARMA2_CHEAT 0x0053ef90
br_uint_32 C2_HOOK_CDECL BrPixelmapSave(const char* filename, br_pixelmap* ptr) {

    return BrPixelmapSaveMany(filename, &ptr, 1);
}
