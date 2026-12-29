/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "pmmem.h"

#include "genclip.h"
#include "pmmemops.h"
#include "pmsetup.h"
#include "pmutils.h"

#include "core/fw/object.h"
#include "core/fw/resource.h"
#include "core/fw/tokenval.h"
#include "core/pixelmap/pmgen.h"

#include "c2_string.h"

// GLOBAL: CARMA2_HW 0x0066ea98
br_tv_template_entry matchTemplateEntries[] = {
    { BRT_USE_T,            NULL,  0, 2, 3, 0, 0, },
    { BRT_PIXEL_TYPE_U8,    NULL,  4, 2, 3, 0, 0, },
    { BRT_PIXEL_BITS_I32,   NULL,  8, 2, 3, 0, 0, },
    { BRT_RENDERER_O,       NULL, 20, 2, 3, 0, 0, },
    { BRT_WIDTH_I32,        NULL, 12, 2, 3, 0, 0, },
    { BRT_HEIGHT_I32,       NULL, 16, 2, 3, 0, 0, }
};

// GLOBAL: CARMA2_HW 0x0058baf0
// GLOBAL: CARMA2_SW 0x00586ab8
// GLOBAL: CARMA2_CHEAT 0x00590b58
br_device_pixelmap_dispatch devicePixelmapDispatch = {
    NULL,
    NULL,
    NULL,
    NULL,
    (void*)_M_br_device_pixelmap_mem_free,
    (void*)_M_br_device_pixelmap_mem_identifier,
    (void*)_M_br_device_pixelmap_mem_type,
    (void*)_M_br_device_pixelmap_mem_isType,
    (void*)_M_br_device_pixelmap_mem_device,
    (void*)_M_br_device_pixelmap_mem_space,
    (void*)_M_br_device_pixelmap_mem_queryTemplate,
    (void*)_M_br_object_query,
    (void*)_M_br_object_queryBuffer,
    (void*)_M_br_object_queryMany,
    (void*)_M_br_object_queryManySize,
    (void*)_M_br_object_queryAll,
    (void*)_M_br_object_queryAllSize,
    (void*)_M_br_device_pixelmap_mem_validSource,
    _M_br_device_pixelmap_mem_resize,
    _M_br_device_pixelmap_mem_match,
    _M_br_device_pixelmap_mem_allocateSub,
    _M_br_device_pixelmap_mem_copyTo,
    _M_br_device_pixelmap_mem_copyTo,
    _M_br_device_pixelmap_mem_copyFrom,
    _M_br_device_pixelmap_mem_fill,
    _M_br_device_pixelmap_gen_doubleBuffer,
    _M_br_device_pixelmap_gen_copyDirty,
    _M_br_device_pixelmap_gen_copyToDirty,
    _M_br_device_pixelmap_gen_copyFromDirty,
    _M_br_device_pixelmap_gen_fillDirty,
    _M_br_device_pixelmap_gen_doubleBufferDirty,
    _M_br_device_pixelmap_gen_rectangle,
    _M_br_device_pixelmap_gen_rectangle2,
    _M_br_device_pixelmap_mem_rectangleCopyTo,
    _M_br_device_pixelmap_mem_rectangleCopyTo,
    _M_br_device_pixelmap_mem_rectangleCopyFrom,
    _M_br_device_pixelmap_mem_rectangleStretchCopyTo,
    _M_br_device_pixelmap_mem_rectangleStretchCopyTo,
    _M_br_device_pixelmap_mem_rectangleStretchCopyFrom,
    _M_br_device_pixelmap_mem_rectangleFill,
    _M_br_device_pixelmap_mem_pixelSet,
    _M_br_device_pixelmap_mem_line,
    _M_br_device_pixelmap_mem_copyBits,
    (void*)_M_br_device_pixelmap_gen_text,
    (void*)_M_br_device_pixelmap_gen_textBounds,
    _M_br_device_pixelmap_mem_rowSize,
    _M_br_device_pixelmap_mem_rowQuery,
    _M_br_device_pixelmap_mem_rowSet,
    _M_br_device_pixelmap_mem_pixelQuery,
    _M_br_device_pixelmap_mem_pixelAddressQuery,
    _M_br_device_pixelmap_mem_pixelAddressSet,
    _M_br_device_pixelmap_mem_originSet,
    _M_br_device_pixelmap_mem_flush,
    _M_br_device_pixelmap_mem_synchronise,
    _M_br_device_pixelmap_mem_directLock,
    _M_br_device_pixelmap_mem_directUnlock,
};

// GLOBAL: CARMA2_HW 0x0058ba90
br_tv_template_entry devicePixelmapTemplateEntries[] = {
    { BRT_IDENTIFIER_CSTR, NULL, offsetof(br_pixelmap, identifier), 0x5, 0x3, 0, 0, },
    { BRT_WIDTH_I32, NULL, offsetof(br_pixelmap, width),            0x5, 0xd, 0, 0, },
    { BRT_HEIGHT_I32, NULL, offsetof(br_pixelmap, height),          0x5, 0xd, 0, 0, },
    { BRT_PIXEL_TYPE_U8, NULL, offsetof(br_pixelmap, type),         0x5, 0xc, 0, 0, },
};

// GLOBAL: CARMA2_HW 0x0058b990
// GLOBAL: CARMA2_SW 0x00586958
// GLOBAL: CARMA2_CHEAT 0x005909f8
pm_type_info pmTypeInfo[32] = {
    { 0x1,  0x1,  0x20, 0x1, },
    { 0x2,  0x1,  0x10, 0x1, },
    { 0x4,  0x1,  0x8,  0x1, },
    { 0x8,  0x1,  0x4,  0x1, },
    { 0x10, 0x2,  0x2,  0x2, },
    { 0x10, 0x2,  0x2,  0x2, },
    { 0x18, 0x3,  0x4,  0x2, },
    { 0x20, 0x4,  0x1,  0x2, },
    { 0x20, 0x4,  0x1,  0xa, },
    { 0x10, 0x1,  0x2,  0x10,},
    { 0x20, 0x1,  0x1,  0x10,},
    { 0x10, 0x2,  0x4,  0x4, },
    { 0x20, 0x4,  0x4,  0x4, },
    { 0x8,  0x1,  0x4,  0x8, },
    { 0x10, 0x2,  0x2,  0x9, },
    { 0x10, 0x2,  0x2,  0x9, },
    { 0x10, 0x2,  0x2,  0x9, },
    { 0x10, 0x2,  0x2,  0x9, },
    { 0x10, 0x2,  0x2,  0x9, },
    { 0x10, 0x2,  0x2,  0x9, },
    { 0x10, 0x2,  0x2,  0x9, },
    { 0x8,  0x1,  0x4,  0x2, },
    { 0x8,  0x1,  0x4,  0x4, },
    { 0x20, 0x4,  0x1,  0xa, },
    { 0x4,  0x1,  0x8,  0x8, },
    { 0x8,  0x1,  0x4,  0x9, },
    { 0x8,  0x1,  0x4,  0x9, },
    { 0x10, 0x2,  0x2,  0x4, },
    { 0x20, 0x4,  0x1,  0x4, },
    { 0x10, 0x2,  0x2,  0x4, },
    { 0x10, 0x2,  0x2,  0x4, },
    { 0x10, 0x2,  0x2,  0xa, },
};

// FUNCTION: CARMA2_HW 0x00539620
// FUNCTION: CARMA2_SW 0x00534cc0
// FUNCTION: CARMA2_CHEAT 0x0053f210
br_device_pixelmap* C2_HOOK_STDCALL DevicePixelmapMemAllocate(br_uint_8 type, br_uint_16 w, br_uint_16 h, void* pixels, int flags) {
    br_device_pixelmap* pm;
    pm_type_info* tip;

    C2_HOOK_BUG_ON(sizeof(br_pixelmap) != 0x44);

    tip = &pmTypeInfo[type];
    pm = BrResAllocate(_pixelmap.res, sizeof(br_device_pixelmap), BR_MEMORY_PIXELMAP);
    pm->pm_type = type;
    pm->dispatch = &devicePixelmapDispatch;
    pm->pm_identifier = NULL;
    pm->pm_map = NULL;
    pm->pm_flags = BR_PMF_LINEAR;
    pm->pm_copy_function = BR_PMCOPY_NORMAL;
    pm->pm_base_x = 0;
    pm->pm_base_y = 0;
    pm->pm_width = w;
    pm->pm_height = h;
    pm->pm_origin_x = 0;
    pm->pm_origin_y = 0;

    pm->pm_row_bytes = tip->bits * tip->align * ((w + tip->align - 1) / tip->align) / 8;

    if ((8 * pm->pm_row_bytes % tip->bits) == 0) {
        pm->pm_flags |= BR_PMF_ROW_WHOLEPIXELS;
    }
#ifdef BRENDER_FIX_BUGS
    /* Rows padded out to tip->align are not contiguous, so the map is only linear without padding. */
    if (pm->pm_width * tip->bits / 8 != pm->pm_row_bytes) {
        pm->pm_flags &= ~BR_PMF_LINEAR;
    }
#endif
    if (!(flags & BR_PMAF_NO_PIXELS)) {
        if (pixels != NULL) {
            pm->pm_pixels = pixels;
        } else {
            pm->pm_pixels = BrResAllocate(pm, pm->pm_height * pm->pm_row_bytes, BR_MEMORY_PIXELS);
        }
    }

     pm->pm_pixels_qualifier = GetSysQual();

    if (flags & BR_PMAF_INVERTED) {
        pm->pm_pixels = (char*)pm->pm_pixels + (pm->pm_height - 1) * pm->pm_row_bytes;
        pm->pm_row_bytes = -pm->pm_row_bytes;
    }
    return pm;
}

// FUNCTION: CARMA2_HW 0x00539730
// FUNCTION: CARMA2_SW 0x00534dd0
// FUNCTION: CARMA2_CHEAT 0x0053f320
void C2_HOOK_STDCALL CheckDispatch(br_device_pixelmap* pm) {
    if (pm->dispatch == NULL) {
        pm->dispatch = &devicePixelmapDispatch;
    }
}

// FUNCTION: CARMA2_HW 0x00539750
// FUNCTION: CARMA2_SW 0x00534df0
// FUNCTION: CARMA2_CHEAT 0x0053f340
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_allocateSub(br_device_pixelmap* self, br_device_pixelmap** newpm, br_rectangle* rect) {
    br_device_pixelmap* pm;
    br_rectangle out;

    if (PixelmapRectangleClip(&out, rect, (br_pixelmap*)self) == BR_CLIP_REJECT) {
        return 4098;
    }

    pm = (br_device_pixelmap*)BrResAllocate(_pixelmap.res, sizeof(br_pixelmap), BR_MEMORY_PIXELMAP);
    memcpy(pm, self, sizeof(br_pixelmap));
    pm->pm_base_x += out.x;
    pm->pm_base_y += out.y;
    pm->pm_width = out.w;
    pm->pm_height = out.h;
    pm->pm_origin_x = 0;
    pm->pm_origin_y = 0;
    pm->pm_stored = 0;
    pm->dispatch = &devicePixelmapDispatch;
    if (self->pm_width != pm->pm_width) {
        pm->pm_flags &= ~BR_PMF_LINEAR;
    }
    *newpm = pm;
    return 0;
}

// FUNCTION: CARMA2_HW 0x005397f0
// FUNCTION: CARMA2_SW 0x00534e90
// FUNCTION: CARMA2_CHEAT 0x0053f3e0
void C2_HOOK_CDECL _M_br_device_pixelmap_mem_free(br_device_pixelmap* self) {
    BrResFree(self);
}

// FUNCTION: CARMA2_HW 0x00539800
// FUNCTION: CARMA2_SW 0x00534ea0
// FUNCTION: CARMA2_CHEAT 0x0053f3f0
char* C2_HOOK_CDECL _M_br_device_pixelmap_mem_identifier(br_device_pixelmap* self) {

    return self->pm_identifier;
}

// FUNCTION: CARMA2_HW 0x00539810
// FUNCTION: CARMA2_SW 0x00534eb0
// FUNCTION: CARMA2_CHEAT 0x0053f400
br_token C2_HOOK_CDECL _M_br_device_pixelmap_mem_type(br_device_pixelmap* self) {

    return BRT_DEVICE_PIXELMAP;
}

// FUNCTION: CARMA2_HW 0x00539820
// FUNCTION: CARMA2_SW 0x00534ec0
// FUNCTION: CARMA2_CHEAT 0x0053f410
br_boolean C2_HOOK_CDECL _M_br_device_pixelmap_mem_isType(br_device_pixelmap* self, br_token t) {

    return t == BRT_DEVICE_PIXELMAP || t == BRT_OBJECT;
}

// FUNCTION: CARMA2_HW 0x00539840
// FUNCTION: CARMA2_SW 0x00534ee0
// FUNCTION: CARMA2_CHEAT 0x0053f430
br_device* C2_HOOK_CDECL _M_br_device_pixelmap_mem_device(br_device_pixelmap* self) {

    return NULL;
}

// FUNCTION: CARMA2_HW 0x00539850
// FUNCTION: CARMA2_SW 0x00534ef0
// FUNCTION: CARMA2_CHEAT 0x0053f440
br_int_32 C2_HOOK_CDECL _M_br_device_pixelmap_mem_space(br_device_pixelmap* self) {

    return BrResSizeTotal(self);
}

// FUNCTION: CARMA2_HW 0x00539860
// FUNCTION: CARMA2_SW 0x00534f00
// FUNCTION: CARMA2_CHEAT 0x0053f450
br_tv_template* C2_HOOK_CDECL _M_br_device_pixelmap_mem_queryTemplate(br_device_pixelmap* self) {

    if (_pixelmap.device_pixelmap_template == NULL) {
        _pixelmap.device_pixelmap_template = BrTVTemplateAllocate(_pixelmap.res, devicePixelmapTemplateEntries, BR_ASIZE(devicePixelmapTemplateEntries));
    }
    return _pixelmap.device_pixelmap_template;
}

// FUNCTION: CARMA2_HW 0x00539890
// FUNCTION: CARMA2_SW 0x00534f30
// FUNCTION: CARMA2_CHEAT 0x0053f480
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_validSource(br_device_pixelmap* self, br_boolean* b, br_object* h) {

    return 0;
}

// FUNCTION: CARMA2_HW 0x005398a0
// FUNCTION: CARMA2_SW 0x00534f40
// FUNCTION: CARMA2_CHEAT 0x0053f490
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_resize(br_device_pixelmap* self, br_int_32 width, br_int_32 height) {
    char* pixels;
    pm_type_info* tip;
    br_int_16 old_row_bytes;

    tip = &pmTypeInfo[self->pm_type];
    pixels = self->pm_pixels;
    if (self->pm_row_bytes < 0) {
        pixels += (self->pm_height - 1) * self->pm_row_bytes;
    }
    if (BrResIsChild(self, pixels)) {
        BrResFree(pixels);
    }
    self->pm_width = width;
    self->pm_height = height;
    old_row_bytes = self->pm_row_bytes;
    self->pm_row_bytes = tip->bits * tip->align * ((width + tip->align - 1) / tip->align) / 8;

    if (((8 * self->pm_row_bytes) % tip->bits) == 0) {
        self->pm_flags |= BR_PMF_ROW_WHOLEPIXELS;
    }
    self->pm_pixels = BrResAllocate(self, self->pm_row_bytes * self->pm_height, BR_MEMORY_PIXELS);
    self->pm_pixels_qualifier = GetSysQual();
    if (old_row_bytes < 0) {
        self->pm_pixels = (char *)self->pm_pixels + (self->pm_height - 1) * self->pm_row_bytes;
        self->pm_row_bytes = -self->pm_row_bytes;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00539990
// FUNCTION: CARMA2_SW 0x00535030
// FUNCTION: CARMA2_CHEAT 0x0053f580
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_match(br_device_pixelmap* self, br_device_pixelmap** newpm, br_token_value* tv) {
    match_tokens mt = { BRT_NONE, 0 };
    br_int_32 count;
    br_device_pixelmap* pm;
    br_int_32 bytes;
    br_int_32 r;

    if (_pixelmap.pixelmap_match_template == NULL) {
        _pixelmap.pixelmap_match_template = BrTVTemplateAllocate(_pixelmap.res, matchTemplateEntries, BR_ASIZE(matchTemplateEntries));
        if (_pixelmap.pixelmap_match_template == NULL) {
            return 0x1002;
        }
    }
    mt.pixel_type = self->pm_type;
    mt.width = self->pm_width;
    mt.height = self->pm_height;
    BrTokenValueSetMany(&mt, &count, NULL, tv, _pixelmap.pixelmap_match_template);

    switch(mt.use) {
    case BRT_DEPTH:
        switch (mt.pixel_bits) {
        case 0:
        case 8:
            mt.pixel_type = BR_PMT_DEPTH_8;
            break;
        case 16:
            mt.pixel_type = BR_PMT_DEPTH_16;
            break;
        case 32:
            mt.pixel_type = BR_PMT_DEPTH_32;
            break;
        default:
            return 0x1002;
        }
        break;
    case BRT_CLONE:
    case BRT_OFFSCREEN:
    case BRT_HIDDEN:
    case BRT_HIDDEN_BUFFER:
    case BRT_NO_RENDER:
        break;
    default:
        return 0x1002;
    }
    if (mt.use == BRT_DEPTH) {
        pm = DevicePixelmapMemAllocate(mt.pixel_type, mt.width, mt.height, NULL, ((self->pm_row_bytes < 0) ? BR_PMAF_INVERTED : 0) | BR_PMAF_NO_PIXELS);
        bytes = pmTypeInfo[self->pm_type].bits >> 3;
        r = self->pm_row_bytes;
        if (r < 0) {
            r = -r;
        }
        r = (r + bytes - 1) / bytes;
        pm->pm_row_bytes = r * (pmTypeInfo[pm->pm_type].bits >> 3);

        pm->pm_pixels = BrResAllocate(pm, pm->pm_row_bytes * pm->pm_height, BR_MEMORY_PIXELS);

        if (pm->pm_width * (pmTypeInfo[pm->pm_type].bits >> 3) == pm->pm_row_bytes) {
            pm->pm_flags |= BR_PMF_LINEAR;
        } else {
            pm->pm_flags &= ~BR_PMF_LINEAR;
        }

        if (self->pm_row_bytes < 0) {
            pm->pm_pixels = (char *)pm->pm_pixels + pm->pm_row_bytes * (pm->pm_height - 1);
            pm->pm_row_bytes = -pm->pm_row_bytes;
        }
    } else {
        pm = DevicePixelmapMemAllocate(mt.pixel_type, mt.width, mt.height, NULL, (self->pm_row_bytes < 0) ? BR_PMAF_INVERTED : 0);
    }

    pm->pm_origin_x = self->pm_origin_x;
    pm->pm_origin_y = self->pm_origin_y;

    *newpm = pm;

    return 0;
}

// FUNCTION: CARMA2_HW 0x00539bf0
// FUNCTION: CARMA2_SW 0x00535290
// FUNCTION: CARMA2_CHEAT 0x0053f7e0
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_copyTo(br_device_pixelmap* self, br_device_pixelmap* src) {
    br_int_8 bytes;

    bytes = pmTypeInfo[self->pm_type].bits / 8;
    if (self->pm_row_bytes == src->pm_row_bytes
        && (self->pm_flags & (BR_PMF_LINEAR | BR_PMF_ROW_WHOLEPIXELS)) == (BR_PMF_LINEAR | BR_PMF_ROW_WHOLEPIXELS)
        && (src->pm_flags & (BR_PMF_LINEAR | BR_PMF_ROW_WHOLEPIXELS)) == (BR_PMF_LINEAR | BR_PMF_ROW_WHOLEPIXELS)) {
        if (self->pm_row_bytes > 0) {
            pm_mem_copy_colour(
                (br_uint_8*)self->pm_pixels + self->pm_base_y * self->pm_row_bytes + self->pm_base_x * bytes,
                self->pm_pixels_qualifier,
                (br_uint_8*)src->pm_pixels + src->pm_base_y * src->pm_row_bytes + src->pm_base_x * bytes,
                src->pm_pixels_qualifier,
                self->pm_width * self->pm_height,
                bytes);
        } else {
            pm_mem_copy_colour(
                (br_uint_8*)self->pm_pixels + (self->pm_base_y + (self->pm_height - 1)) * self->pm_row_bytes + self->pm_base_x * bytes,
                self->pm_pixels_qualifier,
                (br_uint_8*)src->pm_pixels + (src->pm_base_y + (src->pm_height - 1)) * src->pm_row_bytes + src->pm_base_x * bytes,
                src->pm_pixels_qualifier,
                self->pm_width * self->pm_height,
                bytes);
        }
    } else {
        if ((self->pm_row_bytes & 0x7) == 0) {
#ifdef BRENDER_FIX_BUGS
            /* Start at the map's base like the linear path does, or a sub-pixelmap writes into its parent's origin. */
            pm_mem_copy_colour_rowbyrow(
                (br_uint_8*)self->pm_pixels + self->pm_base_y * self->pm_row_bytes + self->pm_base_x * bytes, self->pm_pixels_qualifier,
                (br_uint_8*)src->pm_pixels + src->pm_base_y * src->pm_row_bytes + src->pm_base_x * bytes, src->pm_pixels_qualifier,
                self->pm_width, self->pm_height,
                self->pm_row_bytes, src->pm_row_bytes, bytes);
#else
            pm_mem_copy_colour_rowbyrow(
                (br_uint_8*)self->pm_pixels, self->pm_pixels_qualifier,
                (br_uint_8*)src->pm_pixels, src->pm_pixels_qualifier,
                self->pm_width, self->pm_height,
                self->pm_row_bytes, src->pm_row_bytes, bytes);
#endif
        } else {
            br_uint_8 *s, *d;
            br_uint_32 y;

#ifdef BRENDER_FIX_BUGS
            s = (br_uint_8*)src->pm_pixels + src->pm_base_y * src->pm_row_bytes + src->pm_base_x * bytes;
            d = (br_uint_8*)self->pm_pixels + self->pm_base_y * self->pm_row_bytes + self->pm_base_x * bytes;
#else
            s = src->pm_pixels;
            d = self->pm_pixels;
#endif
            for (y = 0; y < self->pm_height; y++) {
                pm_mem_copy_colour(
                    d,
                    self->pm_pixels_qualifier,
                    s,
                    src->pm_pixels_qualifier,
                    self->pm_width,
                    bytes);
                s += src->pm_row_bytes;
                d += self->pm_row_bytes;
            }
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00539dc0
// FUNCTION: CARMA2_SW 0x00535460
// FUNCTION: CARMA2_CHEAT 0x0053f9b0
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_copyFrom(br_device_pixelmap* self, br_device_pixelmap* dest) {
    br_int_8 bytes;

    bytes = pmTypeInfo[self->pm_type].bits / 8;
    if (self->pm_row_bytes == dest->pm_row_bytes
        && (self->pm_flags & (BR_PMF_LINEAR | BR_PMF_ROW_WHOLEPIXELS)) == ((BR_PMF_LINEAR | BR_PMF_ROW_WHOLEPIXELS))
        && (dest->pm_flags & (BR_PMF_LINEAR | BR_PMF_ROW_WHOLEPIXELS)) == ((BR_PMF_LINEAR | BR_PMF_ROW_WHOLEPIXELS))) {
        if (self->pm_row_bytes > 0) {
            pm_mem_copy_colour(
                    (br_uint_8*)dest->pm_pixels + dest->pm_base_y * dest->pm_row_bytes + dest->pm_base_x * bytes,
                    dest->pm_pixels_qualifier,
                    (br_uint_8*)self->pm_pixels + self->pm_base_y * self->pm_row_bytes + self->pm_base_x * bytes,
                    self->pm_pixels_qualifier,
                    self->pm_width * self->pm_height,
                    bytes);
        } else {
            pm_mem_copy_colour(
                    (br_uint_8*)dest->pm_pixels + (dest->pm_base_y + (dest->pm_height - 1)) * dest->pm_row_bytes + dest->pm_base_x * bytes,
                    dest->pm_pixels_qualifier,
                    (br_uint_8*)self->pm_pixels + (self->pm_base_y + (self->pm_height - 1)) * self->pm_row_bytes + self->pm_base_x * bytes,
                    self->pm_pixels_qualifier,
                    self->pm_width * self->pm_height,
                    bytes);
        }
    } else {
        if ((dest->pm_row_bytes & 0x7) == 0) {
#ifdef BRENDER_FIX_BUGS
            /* Start at the map's base like the linear path does, or a sub-pixelmap writes into its parent's origin. */
            pm_mem_copy_colour_rowbyrow(
                    (br_uint_8*)dest->pm_pixels + dest->pm_base_y * dest->pm_row_bytes + dest->pm_base_x * bytes, dest->pm_pixels_qualifier,
                    (br_uint_8*)self->pm_pixels + self->pm_base_y * self->pm_row_bytes + self->pm_base_x * bytes, self->pm_pixels_qualifier,
                    self->pm_width, self->pm_height,
                    dest->pm_row_bytes, self->pm_row_bytes, bytes);
#else
            pm_mem_copy_colour_rowbyrow(
                    (br_uint_8*)dest->pm_pixels, dest->pm_pixels_qualifier,
                    (br_uint_8*)self->pm_pixels, self->pm_pixels_qualifier,
                    self->pm_width, self->pm_height,
                    dest->pm_row_bytes, self->pm_row_bytes, bytes);
#endif
        } else {
            br_uint_8 *s, *d;
            br_uint_32 y;

#ifdef BRENDER_FIX_BUGS
            s = (br_uint_8*)self->pm_pixels + self->pm_base_y * self->pm_row_bytes + self->pm_base_x * bytes;
            d = (br_uint_8*)dest->pm_pixels + dest->pm_base_y * dest->pm_row_bytes + dest->pm_base_x * bytes;
#else
            s = self->pm_pixels;
            d = dest->pm_pixels;
#endif

            for (y = 0; y < self->pm_height; y++) {
                pm_mem_copy_colour(
                        d,
                        dest->pm_pixels_qualifier,
                        s,
                        self->pm_pixels_qualifier,
                        self->pm_width,
                        bytes);
                s += self->pm_row_bytes;
                d += dest->pm_row_bytes;
            }
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00539f90
// FUNCTION: CARMA2_SW 0x00535630
// FUNCTION: CARMA2_CHEAT 0x0053fb80
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_fill(br_device_pixelmap* self, br_uint_32 colour) {
    br_int_8 bytes;

    bytes = pmTypeInfo[self->pm_type].bits / 8;
    if ((self->pm_flags & (BR_PMF_ROW_WHOLEPIXELS | BR_PMF_LINEAR)) == (BR_PMF_ROW_WHOLEPIXELS | BR_PMF_LINEAR)) {
        if (self->pm_row_bytes > 0) {
            pm_mem_fill_colour((br_uint_8*)self->pm_pixels + self->pm_base_y * self->pm_row_bytes + self->pm_base_x * bytes, self->pm_pixels_qualifier,
                               self->pm_width * self->pm_height, bytes, colour);
        } else {
            pm_mem_fill_colour((br_uint_8*)self->pm_pixels + (self->pm_base_y + (self->pm_height - 1)) * self->pm_row_bytes + self->pm_base_x * bytes,
                               self->pm_pixels_qualifier, self->pm_width * self->pm_height, bytes, colour);
        }
    } else if ((self->pm_row_bytes & 7) == 0) {
        pm_mem_fill_colour_rect((br_uint_8*)self->pm_pixels + self->pm_base_y * self->pm_row_bytes + self->pm_base_x * bytes, self->pm_pixels_qualifier,
                                self->pm_width, self->pm_height, self->pm_row_bytes, bytes, colour);
    } else {
        br_uint_8 *d;
        br_uint_32 y;

#ifdef BRENDER_FIX_BUGS
        /* Start at the map's base like the other paths do, or a sub-pixelmap fills its parent's origin. */
        d = (br_uint_8*)self->pm_pixels + self->pm_base_y * self->pm_row_bytes + self->pm_base_x * bytes;
#else
        d = self->pm_pixels;
#endif

        for (y = 0; y < self->pm_height; y++) {
            pm_mem_fill_colour(
                d,
                self->pm_pixels_qualifier,
                self->pm_width,
                bytes,
                colour);

			d += self->pm_row_bytes;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0053a0f0
// FUNCTION: CARMA2_SW 0x00535790
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_doubleBuffer(br_device_pixelmap* self, br_device_pixelmap* src) {

    return 0x1008;
}

// FUNCTION: CARMA2_HW 0x0053a100
// FUNCTION: CARMA2_SW 0x005357a0
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_copyDirty(br_device_pixelmap* self, br_device_pixelmap* src, br_rectangle* dirty, br_int_32 num_rects) {

    return 0x1008;
}

// FUNCTION: CARMA2_HW 0x0053a110
// FUNCTION: CARMA2_SW 0x005357b0
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_copyToDirty(br_device_pixelmap* self, br_device_pixelmap* src, br_rectangle* dirty, br_int_32 num_rects) {

    return 0x1008;
}

// FUNCTION: CARMA2_HW 0x0053a120
// FUNCTION: CARMA2_SW 0x005357c0
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_copyFromDirty(br_device_pixelmap* self, br_device_pixelmap* src, br_rectangle* dirty, br_int_32 num_rects) {

    return 0x1008;
}

// FUNCTION: CARMA2_HW 0x0053a130
// FUNCTION: CARMA2_SW 0x005357d0
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_fillDirty(br_device_pixelmap* self, br_uint_32 colour, br_rectangle* dirty, br_int_32 num_rects) {

    return 0x1008;
}

// FUNCTION: CARMA2_HW 0x0053a140
// FUNCTION: CARMA2_SW 0x005357e0
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_doubleBufferDirty(br_device_pixelmap* self, br_device_pixelmap* src, br_rectangle* dirty, br_int_32 num_rects) {

    return 0x1008;
}

// FUNCTION: CARMA2_HW 0x0053a150
// FUNCTION: CARMA2_SW 0x005357f0
// FUNCTION: CARMA2_CHEAT 0x0053fd40
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_rectangleCopyTo(br_device_pixelmap* self, br_point* p, br_device_pixelmap* src, br_rectangle* r) {
    int bytes;
    br_rectangle ar;
    br_point ap;

    if (PixelmapRectangleClipTwo(&ar, &ap, r, p, (br_pixelmap*)self, (br_pixelmap*)src) == BR_CLIP_REJECT) {
        return 0;
    }
    bytes = pmTypeInfo[self->pm_type].bits / 8;
    if (ar.w == self->pm_width) {
        if (self->pm_row_bytes == src->pm_row_bytes
            && (self->pm_flags & (BR_PMF_LINEAR | BR_PMF_ROW_WHOLEPIXELS)) == (BR_PMF_LINEAR | BR_PMF_ROW_WHOLEPIXELS)
            && (src->pm_flags & (BR_PMF_LINEAR | BR_PMF_ROW_WHOLEPIXELS)) == (BR_PMF_LINEAR | BR_PMF_ROW_WHOLEPIXELS)) {
                if (self->pm_row_bytes > 0) {
                    pm_mem_copy_colour(
                        (br_uint_8*)self->pm_pixels + (self->pm_base_y + ap.y) * self->pm_row_bytes + (self->pm_base_x + ap.x) * bytes,
                        self->pm_pixels_qualifier,
                        (br_uint_8*)src->pm_pixels + (src->pm_base_y + ar.y) * src->pm_row_bytes + (src->pm_base_x + ar.x) * bytes,
                        src->pm_pixels_qualifier,
                        ar.w * ar.h,
                        bytes);
                    return 0;
                } else {
                    pm_mem_copy_colour(
                        (br_uint_8*)self->pm_pixels + (self->pm_base_y + ap.y - 1 + ar.h) * self->pm_row_bytes + (self->pm_base_x + ap.x) * bytes,
                        self->pm_pixels_qualifier,
                        (br_uint_8*)src->pm_pixels + (src->pm_base_y + ar.y - 1 + ar.h) * src->pm_row_bytes + (src->pm_base_x + ar.x) * bytes,
                        src->pm_pixels_qualifier,
                        ar.w * ar.h,
                        bytes);
                return 0;
            }
        }
    }
    if ((self->pm_row_bytes & 0x7) == 0) {
        pm_mem_copy_colour_rowbyrow(
            (br_uint_8*)self->pm_pixels + (self->pm_base_y + ap.y) * self->pm_row_bytes + (self->pm_base_x + ap.x) * bytes,
            self->pm_pixels_qualifier,
            (br_uint_8*)src->pm_pixels + (src->pm_base_y + ar.y) * src->pm_row_bytes + (src->pm_base_x + ar.x) * bytes,
            src->pm_pixels_qualifier,
            ar.w, ar.h,
            self->pm_row_bytes, src->pm_row_bytes,
            bytes);
        return 0;
    } else {
        int i;

        for (i = 0; i < ar.h; i++) {
            pm_mem_copy_colour(
                (br_uint_8*)self->pm_pixels + (self->pm_base_y + ap.y + i) * self->pm_row_bytes + (self->pm_base_x + ap.x) * bytes,
                self->pm_pixels_qualifier,
                (br_uint_8*)src->pm_pixels + (src->pm_base_y + ar.y + i) * src->pm_row_bytes + (src->pm_base_x + ar.x) * bytes,
                self->pm_pixels_qualifier,
                ar.w,
                bytes);
        }
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x0053a3f0
// FUNCTION: CARMA2_SW 0x00535a90
// FUNCTION: CARMA2_CHEAT 0x0053ffe0
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_rectangleCopyFrom(br_device_pixelmap* self, br_point* p, br_device_pixelmap* dest, br_rectangle* r) {
    int bytes;
    br_rectangle ar;
    br_point ap;

    if (PixelmapRectangleClipTwo(&ar, &ap, r, p, (br_pixelmap*)dest, (br_pixelmap*)self) == BR_CLIP_REJECT) {
        return 0;
    }
    bytes = pmTypeInfo[self->pm_type].bits / 8;
    if (ar.w == self->pm_width) {
        if (self->pm_row_bytes == dest->pm_row_bytes
            && (self->pm_flags & (BR_PMF_LINEAR | BR_PMF_ROW_WHOLEPIXELS)) == (BR_PMF_LINEAR | BR_PMF_ROW_WHOLEPIXELS)
            && (dest->pm_flags & (BR_PMF_LINEAR | BR_PMF_ROW_WHOLEPIXELS)) == (BR_PMF_LINEAR | BR_PMF_ROW_WHOLEPIXELS)) {
                if (self->pm_row_bytes > 0) {
                    pm_mem_copy_colour(
                        (br_uint_8*)dest->pm_pixels + (dest->pm_base_y + ap.y) * dest->pm_row_bytes + (dest->pm_base_x + ap.x) * bytes,
                        dest->pm_pixels_qualifier,
                        (br_uint_8*)self->pm_pixels + (self->pm_base_y + ar.y) * self->pm_row_bytes + (self->pm_base_x + ar.x) * bytes,
                        self->pm_pixels_qualifier,
                        ar.w * ar.h,
                        bytes);
                    return 0;
                } else {
                    pm_mem_copy_colour(
                        (br_uint_8*)dest->pm_pixels + (dest->pm_base_y + ap.y - 1 + ar.h) * dest->pm_row_bytes + (dest->pm_base_x + ap.x) * bytes,
                        dest->pm_pixels_qualifier,
                        (br_uint_8*)self->pm_pixels + (self->pm_base_y + ar.y - 1 + ar.h) * self->pm_row_bytes + (self->pm_base_x + ar.x) * bytes,
                        self->pm_pixels_qualifier,
                        ar.w * ar.h,
                        bytes);
                return 0;
            }
        }
    }
    if ((dest->pm_row_bytes & 0x7) == 0) {
        pm_mem_copy_colour_rowbyrow(
            (br_uint_8*)dest->pm_pixels + (dest->pm_base_y + ap.y) * dest->pm_row_bytes + (dest->pm_base_x + ap.x) * bytes,
            dest->pm_pixels_qualifier,
            (br_uint_8*)self->pm_pixels + (self->pm_base_y + ar.y) * self->pm_row_bytes + (self->pm_base_x + ar.x) * bytes,
            self->pm_pixels_qualifier,
            ar.w, ar.h,
            dest->pm_row_bytes, self->pm_row_bytes,
            bytes);
        return 0;
    } else {
        int i;

        for (i = 0; i < ar.h; i++) {
            pm_mem_copy_colour(
                (br_uint_8*)dest->pm_pixels + (dest->pm_base_y + ap.y + i) * dest->pm_row_bytes + (dest->pm_base_x + ap.x) * bytes,
                dest->pm_pixels_qualifier,
                (br_uint_8*)self->pm_pixels + (self->pm_base_y + ar.y + i) * self->pm_row_bytes + (self->pm_base_x + ar.x) * bytes,
                self->pm_pixels_qualifier,
                ar.w,
                bytes);
        }
        return 0;
    }
}

// FUNCTION: CARMA2_HW 0x0053a690
// FUNCTION: CARMA2_SW 0x00535d30
// FUNCTION: CARMA2_CHEAT 0x00540280
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_rectangleStretchCopyTo(br_device_pixelmap* self, br_rectangle* destinationRectangle, br_device_pixelmap* src, br_rectangle* sourceRectangle) {

    return 0x1002;
}

// FUNCTION: CARMA2_HW 0x0053a6a0
// FUNCTION: CARMA2_SW 0x00535d40
// FUNCTION: CARMA2_CHEAT 0x00540290
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_rectangleStretchCopyFrom(br_device_pixelmap* self, br_rectangle* d, br_device_pixelmap* src, br_rectangle* s) {

    return 0x1002;
}


// FUNCTION: CARMA2_HW 0x0053a6b0
// FUNCTION: CARMA2_SW 0x00535d50
// FUNCTION: CARMA2_CHEAT 0x005402a0
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_rectangleFill(br_device_pixelmap* self, br_rectangle* rect, br_uint_32 colour) {
    br_rectangle arect;
    br_int_8 bytes;

    if (PixelmapRectangleClip(&arect, rect, (br_pixelmap*)self) == BR_CLIP_REJECT) {
        return 0;
    }

    bytes = pmTypeInfo[self->pm_type].bits >> 3;
    if (arect.w == self->pm_width
        && (self->pm_flags & (BR_PMF_LINEAR | BR_PMF_ROW_WHOLEPIXELS)) == (BR_PMF_LINEAR | BR_PMF_ROW_WHOLEPIXELS)) {
        if (self->pm_row_bytes > 0) {
            pm_mem_fill_colour(
                (br_uint_8*)self->pm_pixels + (self->pm_base_y + arect.y) * self->pm_row_bytes + (self->pm_base_x + arect.x) * bytes,
                self->pm_pixels_qualifier,
                arect.w * arect.h,
                bytes,
                colour);
            return 0;
        } else {
            pm_mem_fill_colour(
                (br_uint_8*)self->pm_pixels + (self->pm_base_y + (arect.y +  arect.h - 1)) * self->pm_row_bytes + (self->pm_base_x + arect.x) * bytes,
                self->pm_pixels_qualifier,
                arect.w * arect.h,
                bytes,
                colour);
            return 0;
        }
    }
    if ((self->pm_row_bytes & 7) == 0) {
        pm_mem_fill_colour_rect(
            (br_uint_8*)self->pm_pixels + (self->pm_base_y + arect.y) * self->pm_row_bytes + (self->pm_base_x + arect.x) * bytes,
            self->pm_pixels_qualifier,
            arect.w, arect.h,
            self->pm_row_bytes,
            bytes,
            colour);
            return 0;
    } else {
        br_uint_32 y;

        for (y = arect.y; y < (br_uint_32)(arect.y + arect.h); y++) {
            pm_mem_fill_colour(
                (br_uint_8*)self->pm_pixels + (self->pm_base_y + y) * self->pm_row_bytes + (self->pm_base_x + arect.x) * bytes,
                self->pm_pixels_qualifier,
                arect.w,
                bytes,
                colour);
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0053a870
// FUNCTION: CARMA2_SW 0x00535f10
// FUNCTION: CARMA2_CHEAT 0x00540460
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_pixelSet(br_device_pixelmap* self, br_point* p, br_uint_32 colour) {
    br_point ap;
    br_int_8 bytes;

    if (PixelmapPointClip(&ap, p, (br_pixelmap*)self) == BR_CLIP_REJECT) {
        return 0;
    }
    bytes = pmTypeInfo[self->pm_type].bits / 8;
    pm_mem_set_colour((br_uint_8*)self->pm_pixels + (self->pm_base_y + ap.y) * self->pm_row_bytes + (self->pm_base_x + ap.x) * bytes, self->pm_pixels_qualifier, bytes, colour);
    return 0;
}

// FUNCTION: CARMA2_HW 0x0053a8f0
// FUNCTION: CARMA2_SW 0x00535f90
// FUNCTION: CARMA2_CHEAT 0x005404e0
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_line(br_device_pixelmap* self, br_point* s, br_point* e, br_uint_32 colour) {
    int dx;
    int dy;
    int incr1;
    int incr2;
    int D;
    int x;
    int y;
    int xend;
    int c;
    int pixels_left;
    int x1;
    int y1;
    int sign_x;
    int sign_y;
    int step;
    int reverse;
    int i;
    char* dest;
    int bytes;
    br_point as;
    br_point ae;

    if (PixelmapLineClip(&as, &ae, s, e, (br_pixelmap*)self) == BR_CLIP_REJECT) {
        return 0;
    }

    /* Symmetric Double Step Line Algorithm by Brian Wyvill from "Graphics Gems", Academic Press, 1990 */
#define SWAP(A, B) \
    do {           \
        A ^= B;    \
        B ^= A;    \
        A ^= B;    \
    } while (0)
#define ABSOLUTE(I, J, K) (((I) - (J)) * ((K) = ((I) - (J)) < 0 ? -1 : 1))
#define MEM_ADDRESS(X, Y) ((char*)self->pm_pixels + (self->pm_base_y + (Y)) * self->pm_row_bytes + (self->pm_base_x + (X)) * bytes)
#define LINEPLOT(X, Y, FLAG)                                                           \
    do {                                                                               \
        if (FLAG) {                                                                    \
            dest = MEM_ADDRESS(Y, X);                                                  \
        } else {                                                                       \
            dest = MEM_ADDRESS(X, Y);                                                  \
        }                                                                              \
        pm_mem_set_colour((br_uint_8*)dest, self->pm_pixels_qualifier, bytes, colour); \
    } while (0)

    bytes = pmTypeInfo[self->pm_type].bits >> 3;

    dx = ABSOLUTE(ae.x, as.x, sign_x);
    dy = ABSOLUTE(ae.y, as.y, sign_y);

    if (dx == 0 && dy == 0) {
        dest = MEM_ADDRESS(as.x, as.y);
        pm_mem_set_colour((br_uint_8*)dest, self->pm_pixels_qualifier, bytes, colour);
        return 0;
    }

    if (sign_x == sign_y) {
        step = 1;
    } else {
        step = -1;
    }

    if (dy > dx) {
        SWAP(as.x, as.y);
        SWAP(ae.x, ae.y);
        SWAP(dx, dy);
        reverse = 1;
    } else {
        reverse = 0;
    }

    if (as.x > ae.x) {
        x = ae.x;
        y = ae.y;
        x1 = as.x;
        y1 = as.y;
    } else {
        x = as.x;
        y = as.y;
        x1 = ae.x;
        y1 = ae.y;
    }

    xend = (dx - 1) / 4;
    pixels_left = (dx - 1) % 4;
    LINEPLOT(x, y, reverse);
    LINEPLOT(x1, y1, reverse);
    incr2 = 4 * dy - 2 * dx;
    if (incr2 < 0) {
        /* slope less than 1/2 */
        c = 2 * dy;
        incr1 = 2 * c;
        D = incr1 - dx;

        for (i = 0; i < xend; i++) {
            ++x;
            --x1;
            if (D < 0) {
                /* pattern 1 */
                LINEPLOT(x, y, reverse);
                LINEPLOT(++x, y, reverse);
                LINEPLOT(x1, y1, reverse);
                LINEPLOT(--x1, y1, reverse);
                D += incr1;
            } else {
                if (D < c) {
                    /* pattern 2 */
                    LINEPLOT(x, y, reverse);
                    LINEPLOT(++x, y += step, reverse);
                    LINEPLOT(x1, y1, reverse);
                    LINEPLOT(--x1, y1 -= step, reverse);
                } else {
                    /* pattern 3 */
                    LINEPLOT(x, y += step, reverse);
                    LINEPLOT(++x, y, reverse);
                    LINEPLOT(x1, y1 -= step, reverse);
                    LINEPLOT(--x1, y1, reverse);
                }
                D += incr2;
            }
        }

        /* plot the last 0 to 3 pixels */
        if (pixels_left) {
            if (D < 0) {
                LINEPLOT(++x, y, reverse);
                if (pixels_left > 1) {
                    LINEPLOT(++x, y, reverse);
                }
                if (pixels_left > 2) {
                    LINEPLOT(--x1, y1, reverse);
                }
            } else {
                if (D < c) {
                    LINEPLOT(++x, y, reverse);
                    if (pixels_left > 1) {
                        LINEPLOT(++x, y += step, reverse);
                    }
                    if (pixels_left > 2) {
                        LINEPLOT(--x1, y1, reverse);
                    }
                } else {
                    LINEPLOT(++x, y += step, reverse);
                    if (pixels_left > 1) {
                        LINEPLOT(++x, y, reverse);
                    }
                    if (pixels_left > 2) {
                        LINEPLOT(--x1, y1 -= step, reverse);
                    }
                }
            }
        }
    } else {
        /* slope greater than 1/2 */
        c = 2 * (dy - dx);
        incr1 = 2 * c;
        D = incr1 + dx;
        for (i = 0; i < xend; i++) {
            ++x;
            --x1;
            if (D > 0) {
                /* pattern 4 */
                LINEPLOT(x, y += step, reverse);
                LINEPLOT(++x, y += step, reverse);
                LINEPLOT(x1, y1 -= step, reverse);
                LINEPLOT(--x1, y1 -= step, reverse);
                D += incr1;
            } else {
                if (D < c) {
                    /* pattern 2 */
                    LINEPLOT(x, y, reverse);
                    LINEPLOT(++x, y += step, reverse);
                    LINEPLOT(x1, y1, reverse);
                    LINEPLOT(--x1, y1 -= step, reverse);
                } else {
                    /* pattern 3 */
                    LINEPLOT(x, y += step, reverse);
                    LINEPLOT(++x, y, reverse);
                    LINEPLOT(x1, y1 -= step, reverse);
                    LINEPLOT(--x1, y1, reverse);
                }
                D += incr2;
            }
        }

        /* plot the last 0 to 3 pixels */
        if (pixels_left) {
            if (D > 0) {
                LINEPLOT(++x, y += step, reverse);
                if (pixels_left > 1) {
                    LINEPLOT(++x, y += step, reverse);
                }
                if (pixels_left > 2) {
                    LINEPLOT(--x1, y1 -= step, reverse);
                }
            } else {
                if (D < c) {
                    LINEPLOT(++x, y, reverse);
                    if (pixels_left > 1) {
                        LINEPLOT(++x, y += step, reverse);
                    }
                    if (pixels_left > 2) {
                        LINEPLOT(--x1, y1, reverse);
                    }
                } else {
                    LINEPLOT(++x, y += step, reverse);
                    if (pixels_left > 1) {
                        LINEPLOT(++x, y, reverse);
                    }
                    if (pixels_left > 2) {
                        if (D > c) {
                            LINEPLOT(--x1, y1 -= step, reverse);
                        } else {
                            LINEPLOT(--x1, y1, reverse);
                        }
                    }
                }
            }
        }
    }
#undef LINEPLOT
#undef MEM_ADDRESS
#undef SWAP
#undef ABSOLUTE
    return 0;
}

// FUNCTION: CARMA2_HW 0x0053be40
// FUNCTION: CARMA2_SW 0x005374e0
// FUNCTION: CARMA2_CHEAT 0x00541a30
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_copyBits(br_device_pixelmap* self, br_point* point, br_uint_8* src, br_uint_16 s_stride, br_rectangle* bit_rect, br_uint_32 colour) {
    int bytes;
    int bit;
    br_rectangle ar;
    br_point ap;

    if (PixelmapCopyBitsClip(&ar, &ap, bit_rect, point, (br_pixelmap*)self) == BR_CLIP_REJECT) {
        return 0;
    }

    bytes = pmTypeInfo[self->pm_type].bits / 8;
    bit = ar.x & 7;

    pm_mem_copy_bits(
        (br_uint_8*)self->pm_pixels + (self->pm_base_y + ap.y) * self->pm_row_bytes + (self->pm_base_x + ap.x + (ar.x & ~7) - bit) * bytes,
        self->pm_pixels_qualifier,
        self->pm_row_bytes,
        src + ar.y * s_stride,
        s_stride,
        bit,
        bit + ar.w,
        ar.h,
        bytes,
        colour);
    return 0;
}

// FUNCTION: CARMA2_HW 0x0053bf00
// FUNCTION: CARMA2_SW 0x005375a0
// FUNCTION: CARMA2_CHEAT 0x00541af0
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_pixelQuery(br_device_pixelmap* self, br_uint_32* pcolour, br_point* p) {
    br_point ap;
    br_int_8 bytes;

    if (PixelmapPointClip(&ap, p, (br_pixelmap*)self) == BR_CLIP_REJECT) {
        return 0x1002;
    }
    bytes = pmTypeInfo[self->pm_type].bits / 8;
    *pcolour = pm_mem_read_colour((br_uint_8*)self->pm_pixels + (self->pm_base_y + ap.y) * self->pm_row_bytes + (self->pm_base_x + ap.x) * bytes, self->pm_pixels_qualifier, bytes);
    return 0;
}

// FUNCTION: CARMA2_HW 0x0053bf80
// FUNCTION: CARMA2_SW 0x00537620
// FUNCTION: CARMA2_CHEAT 0x00541b70
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_pixelAddressQuery(br_device_pixelmap* self, void** pptr, br_uint_32* pqual, br_point* p) {
    br_int_8 bytes;
    br_point ap;

    if (PixelmapPointClip(&ap, p, (br_pixelmap*)self) == BR_CLIP_REJECT) {
        return 0x1002;
    }
    bytes = pmTypeInfo[self->pm_type].bits >> 3;
    if (pptr != NULL) {
        *pptr = (br_uint_8*)self->pm_pixels
            + (self->pm_base_y + ap.y) * self->pm_row_bytes
            + (self->pm_base_x + ap.x) * bytes;
    }
    if (pqual != NULL) {
        *pqual = self->pm_pixels_qualifier;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0053c010
// FUNCTION: CARMA2_SW 0x005376b0
// FUNCTION: CARMA2_CHEAT 0x00541c00
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_pixelAddressSet(br_device_pixelmap* self, void* ptr, br_uint_32* qual) {

    if (ptr != NULL) {
        self->pm_pixels = ptr;
    }
    if (qual != NULL) {
        self->pm_pixels_qualifier = *qual;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0053c030
// FUNCTION: CARMA2_SW 0x005376d0
// FUNCTION: CARMA2_CHEAT 0x00541c20
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_originSet(br_device_pixelmap* self, br_point* p) {

    self->pm_origin_x = p->x;
    self->pm_origin_y = p->y;
    return 0;
}

// FUNCTION: CARMA2_HW 0x0053c050
// FUNCTION: CARMA2_SW 0x005376f0
// FUNCTION: CARMA2_CHEAT 0x00541c40
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_rowSize(br_device_pixelmap* self, br_size_t* sizep) {

    return 0;
}

// FUNCTION: CARMA2_HW 0x0053c060
// FUNCTION: CARMA2_SW 0x00537700
// FUNCTION: CARMA2_CHEAT 0x00541c50
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_rowQuery(br_device_pixelmap* self, void* buffer, br_size_t buffer_size, br_int_32 row) {

    return 0;
}

// FUNCTION: CARMA2_HW 0x0053c070
// FUNCTION: CARMA2_SW 0x00537710
// FUNCTION: CARMA2_CHEAT 0x00541c60
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_rowSet(br_device_pixelmap* self, void* buffer, br_size_t buffer_size, br_int_32 row) {

    return 0;
}

// FUNCTION: CARMA2_HW 0x0053c080
// FUNCTION: CARMA2_SW 0x00537720
// FUNCTION: CARMA2_CHEAT 0x00541c70
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_flush(br_device_pixelmap* self) {

    return 0;
}

// FUNCTION: CARMA2_HW 0x0053c090
// FUNCTION: CARMA2_SW 0x00537730
// FUNCTION: CARMA2_CHEAT 0x00541c80
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_synchronise(br_device_pixelmap* self, br_token sync_type, br_boolean block) {

    return 0;
}

// FUNCTION: CARMA2_HW 0x0053c0a0
// FUNCTION: CARMA2_SW 0x00537740
// FUNCTION: CARMA2_CHEAT 0x00541c90
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_directLock(br_device_pixelmap* self, br_boolean block) {

    return 0;
}

// FUNCTION: CARMA2_HW 0x0053c0b0
// FUNCTION: CARMA2_SW 0x00537750
// FUNCTION: CARMA2_CHEAT 0x00541ca0
br_error C2_HOOK_CDECL _M_br_device_pixelmap_mem_directUnlock(br_device_pixelmap* self) {

    return 0;
}
