/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "pmdsptch.h"

#include "gencopy.h"
#include "fontptrs.h"
#include "pmmem.h"

#include "core/fw/devsetup.h"
#include "core/fw/scratch.h"
#include "core/std/brstdlib.h"

#include <stdarg.h>

// FUNCTION: CARMA2_HW 0x00537d60
// FUNCTION: CARMA2_SW 0x00533400
// FUNCTION: CARMA2_CHEAT 0x0053d950
br_pixelmap* C2_HOOK_CDECL BrPixelmapAllocateSub(br_pixelmap* src, br_int_32 x, br_int_32 y, br_int_32 w, br_int_32 h) {
    br_pixelmap* new;
    br_rectangle r;

    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    CheckDispatch((br_device_pixelmap*)src);
    if (((br_device_pixelmap*)src)->dispatch->_allocateSub((br_device_pixelmap*)src, (br_device_pixelmap**)&new, &r) != 0) {
        return NULL;
    }
    return new;
}

// FUNCTION: CARMA2_HW 0x00537dc0
// FUNCTION: CARMA2_SW 0x00533460
// FUNCTION: CARMA2_CHEAT 0x0053d9b0
void C2_HOOK_CDECL BrPixelmapFree(br_pixelmap* src) {

    CheckDispatch((br_device_pixelmap*)src);
    if (BrDevLastBeginQuery() == src) {
        BrDevLastBeginSet(NULL);
    }
    ((br_device_pixelmap*)src)->dispatch->_free((br_object*)src);
}

// FUNCTION: CARMA2_HW 0x00537df0
// FUNCTION: CARMA2_SW 0x00533490
// FUNCTION: CARMA2_CHEAT 0x0053d9e0
br_pixelmap* C2_HOOK_CDECL BrPixelmapResize(br_pixelmap* src, br_int_32 width, br_int_32 height) {

    CheckDispatch((br_device_pixelmap*)src);
    if (((br_device_pixelmap*)src)->dispatch->_resize((br_device_pixelmap*)src, width, height) != 0) {
        return NULL;
    }
    return src;
}

// FUNCTION: CARMA2_HW 0x00537e20
// FUNCTION: CARMA2_SW 0x005334c0
// FUNCTION: CARMA2_CHEAT 0x0053da10
br_pixelmap* C2_HOOK_CDECL BrPixelmapMatch(br_pixelmap* src, br_uint_8 match_type) {
    br_pixelmap *new;

    br_token_value tv[] = {
        { BRT_USE_T, { 0 } },
        { 0,         { 0 } },
        { 0 },
    };

    CheckDispatch((br_device_pixelmap*)src);

    switch (match_type) {
    case BR_PMMATCH_OFFSCREEN:
        tv[0].v.t = BRT_OFFSCREEN;
        break;

    case BR_PMMATCH_HIDDEN:
        tv[0].v.t = BRT_HIDDEN;
        break;

    case BR_PMMATCH_HIDDEN_BUFFER:
        tv[0].v.t = BRT_HIDDEN_BUFFER;
        break;

    case BR_PMMATCH_NO_RENDER:
        tv[0].v.t = BRT_NO_RENDER;
        break;

    case BR_PMMATCH_DEPTH_8:
        tv[0].v.t = BRT_DEPTH;
        tv[1].t = BRT_PIXEL_BITS_I32;
        tv[1].v.i32 = 8;
            break;

    case BR_PMMATCH_DEPTH_32:
    case BR_PMMATCH_DEPTH_31:
        tv[0].v.t = BRT_DEPTH;
        tv[1].t = BRT_PIXEL_BITS_I32;
        tv[1].v.i32 = 32;
        break;

    case BR_PMMATCH_DEPTH_16:
    case BR_PMMATCH_DEPTH_15:
    case BR_PMMATCH_DEPTH_FP15:
    case BR_PMMATCH_DEPTH_FP16:
        tv[0].v.t = BRT_DEPTH;
        tv[1].t = BRT_PIXEL_BITS_I32;
        tv[1].v.i32 = 16;
        break;

    case BR_PMMATCH_DEPTH:
        tv[0].v.t = BRT_DEPTH;
        break;
    }

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _match, 0x4c);

    if (((br_device_pixelmap*)src)->dispatch->_match((br_device_pixelmap*)src, (br_device_pixelmap**)&new, tv) != 0) {
        return NULL;
    }

    return new;
}

// FUNCTION: CARMA2_HW 0x00537f40
// FUNCTION: CARMA2_SW 0x005335e0
// FUNCTION: CARMA2_CHEAT 0x0053db30
br_pixelmap* C2_HOOK_CDECL BrPixelmapMatchSized(br_pixelmap* src, br_uint_8 match_type, br_int_32 width, br_int_32 height) {
    br_pixelmap *new;

    br_token_value tv[] = {
        { BRT_USE_T,         { 0 } },
        { BRT_WIDTH_I32,     { 0 } },
        { BRT_HEIGHT_I32,    { 0 } },
        { 0,                 { 0 } },
        { 0 }
    };

    CheckDispatch((br_device_pixelmap*)src);

    tv[1].v.i32 = width;
    tv[2].v.i32 = height;

    switch (match_type) {
    case BR_PMMATCH_OFFSCREEN:
        tv[0].v.t = BRT_OFFSCREEN;
        break;

    case BR_PMMATCH_HIDDEN:
        tv[0].v.t = BRT_HIDDEN;
        break;

    case BR_PMMATCH_HIDDEN_BUFFER:
        tv[0].v.t = BRT_HIDDEN_BUFFER;
        break;

    case BR_PMMATCH_NO_RENDER:
        tv[0].v.t = BRT_NO_RENDER;
        break;

    case BR_PMMATCH_DEPTH_16:
        tv[3].t = BRT_PIXEL_BITS_I32;
        tv[3].v.i32 = 16;
        /* FALL THROUGH */

    case BR_PMMATCH_DEPTH:
        tv[0].v.t = BRT_DEPTH;
        break;
    }

    if (((br_device_pixelmap*)src)->dispatch->_match((br_device_pixelmap*)src, (br_device_pixelmap**)&new, tv) != 0) {
        return NULL;
    }

    if (new->width != width || new->height != height) {
        BrPixelmapFree(new);
        return NULL;
    }

    return new;
}

// FUNCTION: CARMA2_HW 0x00538060
// FUNCTION: CARMA2_SW 0x00533700
// FUNCTION: CARMA2_CHEAT 0x0053dc50
br_pixelmap* C2_HOOK_CDECL BrPixelmapMatchTyped(br_pixelmap* src, br_uint_8 match_type, br_uint_8 pixelmap_type) {
    br_pixelmap *new;

    br_token_value tv[] = {
        { BRT_USE_T,         { 0 } },
        { BRT_PIXEL_TYPE_U8, { 0 } },
        { 0,                 { 0 } },
        { 0 },
    };

    CheckDispatch((br_device_pixelmap*)src);

    tv[1].v.u8 = pixelmap_type;

    switch (match_type) {
    case BR_PMMATCH_OFFSCREEN:
        tv[0].v.t = BRT_OFFSCREEN;
        break;

    case BR_PMMATCH_HIDDEN:
        tv[0].v.t = BRT_HIDDEN;
        break;

    case BR_PMMATCH_HIDDEN_BUFFER:
        tv[0].v.t = BRT_HIDDEN_BUFFER;
        break;

    case BR_PMMATCH_NO_RENDER:
        tv[0].v.t = BRT_NO_RENDER;
        break;

    case BR_PMMATCH_DEPTH_16:
        tv[2].t = BRT_PIXEL_BITS_I32;
        tv[2].v.i32 = 16;

        /* FALL THROUGH */

    case BR_PMMATCH_DEPTH:
        tv[0].v.t = BRT_DEPTH;

        break;
    }

    if (((br_device_pixelmap*)src)->dispatch->_match((br_device_pixelmap*)src, (br_device_pixelmap**)&new, tv) != 0) {
         return NULL;
    }

    if (new->type != pixelmap_type) {
        BrPixelmapFree(new);
        return NULL;
    }

    return new;
}

// FUNCTION: CARMA2_HW 0x00538160
// FUNCTION: CARMA2_SW 0x00533800
// FUNCTION: CARMA2_CHEAT 0x0053dd50
br_pixelmap* C2_HOOK_CDECL BrPixelmapMatchTypedSized(br_pixelmap* src, br_uint_8 match_type, br_uint_8 pixelmap_type, br_int_32 width, br_int_32 height) {
    br_pixelmap *new;

    br_token_value tv[] = {
        { BRT_USE_T,         { 0 } },
        { BRT_WIDTH_I32,     { 0 } },
        { BRT_HEIGHT_I32,    { 0 } },
        { BRT_PIXEL_TYPE_U8, { 0 } },
        { 0,                 { 0 } },
        { 0 }
    };

    CheckDispatch((br_device_pixelmap*)src);

    tv[3].v.u8 = pixelmap_type;
    tv[1].v.i32 = width;
    tv[2].v.i32 = height;

    switch(match_type) {
        case BR_PMMATCH_OFFSCREEN:
            tv[0].v.t = BRT_OFFSCREEN;
            break;

        case BR_PMMATCH_HIDDEN:
            tv[0].v.t = BRT_HIDDEN;
            break;

        case BR_PMMATCH_HIDDEN_BUFFER:
            tv[0].v.t = BRT_HIDDEN_BUFFER;
            break;

        case BR_PMMATCH_NO_RENDER:
            tv[0].v.t = BRT_NO_RENDER;
            break;

        case BR_PMMATCH_DEPTH_16:
            tv[4].t = BRT_PIXEL_BITS_I32;
            tv[4].v.i32 = 16;

            /* FALL THROUGH */

        case BR_PMMATCH_DEPTH:
            tv[0].v.t = BRT_DEPTH;
            break;
    }

    if (((br_device_pixelmap*)src)->dispatch->_match((br_device_pixelmap*)src, (br_device_pixelmap**)&new, tv) != 0) {
        return NULL;
    }

    if (new->type != pixelmap_type || new->width != width || new->height != height) {
        BrPixelmapFree(new);
        return NULL;
    }
    return new;
}

// FUNCTION: CARMA2_HW 0x005382a0
// FUNCTION: CARMA2_SW 0x00533940
// FUNCTION: CARMA2_CHEAT 0x0053de90
br_pixelmap* C2_HOOK_CDECL BrPixelmapClone(br_pixelmap* src) {
    br_pixelmap *new;

    br_token_value tv[] = {
        { BRT_USE_T,    { BRT_CLONE } },
        { 0 },
    };

    CheckDispatch((br_device_pixelmap*)src);

    if (((br_device_pixelmap*)src)->dispatch->_match((br_device_pixelmap*)src, (br_device_pixelmap **)&new, tv) != 0) {
        return NULL;
    }

    return new;
}

// FUNCTION: CARMA2_HW 0x005382f0
// FUNCTION: CARMA2_SW 0x00533990
// FUNCTION: CARMA2_CHEAT 0x0053dee0
void C2_HOOK_CDECL BrPixelmapFill(br_pixelmap* dst, br_uint_32 colour) {

    CheckDispatch((br_device_pixelmap*)dst);
    (*(br_device_pixelmap_dispatch**)dst)->_fill((br_device_pixelmap*)dst, colour);
}

// FUNCTION: CARMA2_HW 0x00538310
// FUNCTION: CARMA2_SW 0x005339b0
void C2_HOOK_CDECL BrPixelmapRectangle(br_pixelmap* dst, br_int_32 x, br_int_32 y, br_int_32 w, br_int_32 h, br_uint_32 colour) {
    br_rectangle r;

    CheckDispatch((br_device_pixelmap*)dst);
    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    (*(br_device_pixelmap_dispatch**)dst)->_rectangle((br_device_pixelmap*)dst, &r, colour);
}

// FUNCTION: CARMA2_HW 0x00538360
// FUNCTION: CARMA2_SW 0x00533a00
// FUNCTION: CARMA2_CHEAT 0x0053df50
void C2_HOOK_CDECL BrPixelmapRectangle2(br_pixelmap* dst, br_int_32 x, br_int_32 y, br_int_32 w, br_int_32 h, br_uint_32 colour_tl, br_uint_32 colour_br) {
    br_rectangle r;

    CheckDispatch((br_device_pixelmap*)dst);
    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    (*(br_device_pixelmap_dispatch**)dst)->_rectangle2((br_device_pixelmap*)dst, &r, colour_tl, colour_br);
}

// FUNCTION: CARMA2_HW 0x005383b0
// FUNCTION: CARMA2_SW 0x00533a50
// FUNCTION: CARMA2_CHEAT 0x0053dfa0
br_error C2_HOOK_STDCALL DispatchCopy(br_device_pixelmap* self, br_device_pixelmap* src) {

    CheckDispatch((br_device_pixelmap*)self);
    CheckDispatch((br_device_pixelmap*)src);

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _device, 0x20);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _copy, 0x54);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _copyTo, 0x58);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _copyFrom, 0x5c);

    if (((br_device_pixelmap*)self)->dispatch->_device((br_object*)self) == ((br_device_pixelmap*)src)->dispatch->_device((br_object*)src)) {
        return ((br_device_pixelmap*)self)->dispatch->_copy(self, src);
    } else if (!(src->pm_flags & BR_PMF_NO_ACCESS))
        return ((br_device_pixelmap*)self)->dispatch->_copyTo(self, src);
    else if (!(self->pm_flags & BR_PMF_NO_ACCESS)) {
        return ((br_device_pixelmap*)src)->dispatch->_copyFrom(src, self);
    } else {
        return GeneralCopy((br_device_pixelmap*)self, (br_device_pixelmap*)src);
    }
}

// FUNCTION: CARMA2_HW 0x00538430
// FUNCTION: CARMA2_SW 0x00533ad0
br_error C2_HOOK_STDCALL DispatchRectangleCopy(br_device_pixelmap* self, br_point* p, br_device_pixelmap* src, br_rectangle* r) {

    CheckDispatch((br_device_pixelmap*)self);
    CheckDispatch((br_device_pixelmap*)src);

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _device, 0x20);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _rectangleCopy, 0x84);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _rectangleCopyTo, 0x88);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _rectangleCopyFrom, 0x8c);

    if (((br_device_pixelmap*)self)->dispatch->_device((br_object*)self) == ((br_device_pixelmap*)src)->dispatch->_device((br_object*)src)) {
        return ((br_device_pixelmap*)self)->dispatch->_rectangleCopy(self, p, (br_device_pixelmap*)src, r);
    } else if (!(src->pm_flags & BR_PMF_NO_ACCESS)) {
        return ((br_device_pixelmap*)self)->dispatch->_rectangleCopyTo(self, p, (br_device_pixelmap*)src, r);
    } else if (!(self->pm_flags & BR_PMF_NO_ACCESS)) {
        return ((br_device_pixelmap*)src)->dispatch->_rectangleCopyFrom(src, p, (br_device_pixelmap*)self, r);
    } else {
        return GeneralRectangleCopy((br_device_pixelmap*)self, p, (br_device_pixelmap*)src, r);
    }
}

// FUNCTION: CARMA2_HW 0x005384e0
// FUNCTION: CARMA2_SW 0x00533b80
// FUNCTION: CARMA2_CHEAT 0x0053e0d0
br_error C2_HOOK_STDCALL DispatchRectangleStretchCopy(br_device_pixelmap* self, br_rectangle* r, br_device_pixelmap* src, br_rectangle* s) {

    CheckDispatch((br_device_pixelmap*)self);
    CheckDispatch((br_device_pixelmap*)src);

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _device, 0x20);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _rectangleStretchCopy, 0x90);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _rectangleStretchCopyTo, 0x94);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _rectangleStretchCopyFrom, 0x98);

    if (((br_device_pixelmap*)self)->dispatch->_device((br_object*)self) == ((br_device_pixelmap*)src)->dispatch->_device((br_object*)src)) {
        return ((br_device_pixelmap*)self)->dispatch->_rectangleStretchCopy(self, r, (br_device_pixelmap*)src, s);
    } else if(!(src->pm_flags & BR_PMF_NO_ACCESS)) {
        return ((br_device_pixelmap*)self)->dispatch->_rectangleStretchCopyTo(self, r, (br_device_pixelmap*)src, s);
    } else if(!(self->pm_flags & BR_PMF_NO_ACCESS)) {
        return ((br_device_pixelmap*)src)->dispatch->_rectangleStretchCopyFrom(src, r, (br_device_pixelmap*)self, s);
        } else {
        return GeneralRectangleStretchCopy((br_device_pixelmap*)self, r, (br_device_pixelmap*)src, s);
    }
}

// FUNCTION: CARMA2_HW 0x00538590
// FUNCTION: CARMA2_SW 0x00533c30
// FUNCTION: CARMA2_CHEAT 0x0053e180
void C2_HOOK_CDECL BrPixelmapRectangleCopy(br_pixelmap* dst, br_int_32 dx, br_int_32 dy, br_pixelmap* src, br_int_32 sx, br_int_32 sy, br_int_32 w, br_int_32 h) {
    br_rectangle r;
    br_point p;

    r.x = sx;
    r.y = sy;
    r.w = w;
    r.h = h;
    p.x = dx;
    p.y = dy;
    DispatchRectangleCopy((br_device_pixelmap*)dst, &p, (br_device_pixelmap*)src, &r);
}

// FUNCTION: CARMA2_HW 0x005385e0
// FUNCTION: CARMA2_SW 0x00533c80
// FUNCTION: CARMA2_CHEAT 0x0053e1d0
void C2_HOOK_CDECL BrPixelmapRectangleStretchCopy(br_pixelmap* dst, br_int_32 dx, br_int_32 dy, br_int_32 dw, br_int_32 dh, br_pixelmap* src, br_int_32 sx, br_int_32 sy, br_int_32 sw, br_int_32 sh) {
    br_rectangle s;
    br_rectangle d;

    s.x = sx;
    s.y = sy;
    s.w = sw;
    s.h = sh;

    d.x = dx;
    d.y = dy;
    d.w = dw;
    d.h = dh;

    DispatchRectangleStretchCopy((br_device_pixelmap *)dst, &d, (br_device_pixelmap *)src, &s);
}

// FUNCTION: CARMA2_HW 0x00538640
// FUNCTION: CARMA2_SW 0x00533ce0
// FUNCTION: CARMA2_CHEAT 0x0053e230
void C2_HOOK_CDECL BrPixelmapRectangleFill(br_pixelmap* dst, br_int_32 x, br_int_32 y, br_int_32 w, br_int_32 h, br_uint_32 colour) {
    br_rectangle r;

    CheckDispatch((br_device_pixelmap*)dst);
    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    (*(br_device_pixelmap_dispatch**)dst)->_rectangleFill((br_device_pixelmap*)dst, &r, colour);
}

// FUNCTION: CARMA2_HW 0x00538690
// FUNCTION: CARMA2_SW 0x00533d30
// FUNCTION: CARMA2_CHEAT 0x0053e280
void C2_HOOK_CDECL BrPixelmapDirtyRectangleCopy(br_pixelmap* dst, br_pixelmap* src, br_int_32 x, br_int_32 y, br_int_32 w, br_int_32 h) {
    br_rectangle r;
    br_point p;

    CheckDispatch((br_device_pixelmap*)dst);
    CheckDispatch((br_device_pixelmap*)src);

    p.x = x; p.y = y;
    r.x = x; r.y = y;
    r.w = w; r.h = h;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _device, 0x20);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _copyDirty, 0x68);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _copyToDirty, 0x6c);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _copyFromDirty, 0x70);

    if (((br_device_pixelmap*)dst)->dispatch->_device((br_object*)dst) == ((br_device_pixelmap*)src)->dispatch->_device((br_object*)src)) {
        ((br_device_pixelmap*)dst)->dispatch->_copyDirty((br_device_pixelmap*)dst, (br_device_pixelmap*)src, &r, 1);
    } else if(!(src->flags & BR_PMF_NO_ACCESS)) {
        ((br_device_pixelmap*)dst)->dispatch->_copyToDirty((br_device_pixelmap*)dst, (br_device_pixelmap*)src, &r, 1);
    } else if(!(dst->flags & BR_PMF_NO_ACCESS)) {
        ((br_device_pixelmap*)src)->dispatch->_copyFromDirty((br_device_pixelmap*)src, (br_device_pixelmap*)dst, &r, 1);
    } else {
        GeneralRectangleCopy((br_device_pixelmap*)dst, &p, (br_device_pixelmap*)src, &r);
    }
}

// FUNCTION: CARMA2_HW 0x00538760
// FUNCTION: CARMA2_SW 0x00533e00
// FUNCTION: CARMA2_CHEAT 0x0053e350
void C2_HOOK_CDECL BrPixelmapDirtyRectangleClear(br_pixelmap* dst, br_int_32 x, br_int_32 y, br_int_32 w, br_int_32 h, br_uint_32 colour) {
    br_rectangle r;

    CheckDispatch((br_device_pixelmap*)dst);

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _fillDirty, 0x74);

    r.x = x; r.y = y;
    r.w = w; r.h = h;

    ((br_device_pixelmap*)dst)->dispatch->_fillDirty((br_device_pixelmap*)dst, colour, &r, 1);
}

// FUNCTION: CARMA2_HW 0x005387b0
// FUNCTION: CARMA2_SW 0x00533e50
// FUNCTION: CARMA2_CHEAT 0x0053e3a0
void C2_HOOK_CDECL BrPixelmapDirtyRectangleDoubleBuffer(br_pixelmap* dst, br_pixelmap* src, br_int_32 x, br_int_32 y, br_int_32 w, br_int_32 h) {
    br_rectangle r;

    CheckDispatch((br_device_pixelmap*)dst);
    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    (*(br_device_pixelmap_dispatch**)dst)->_doubleBufferDirty((br_device_pixelmap*)dst, (br_device_pixelmap*)src, &r, 1);
}

// FUNCTION: CARMA2_HW 0x00538800
// FUNCTION: CARMA2_SW 0x00533ea0
// FUNCTION: CARMA2_CHEAT 0x0053e3f0
void C2_HOOK_CDECL BrPixelmapPixelSet(br_pixelmap* dst, br_int_32 x, br_int_32 y, br_uint_32 colour) {
    br_point p;

    CheckDispatch((br_device_pixelmap*)dst);
    p.x = x;
    p.y = y;
    (*(br_device_pixelmap_dispatch**)dst)->_pixelSet((br_device_pixelmap*)dst, &p, colour);
}

// FUNCTION: CARMA2_HW 0x00538840
// FUNCTION: CARMA2_SW 0x00533ee0
// FUNCTION: CARMA2_CHEAT 0x0053e430
br_uint_32 C2_HOOK_CDECL BrPixelmapPixelGet(br_pixelmap* dst, br_int_32 x, br_int_32 y) {
    br_point p;
    br_uint_32 colour;

#ifdef BRENDER_FIX_BUGS
    /* A driver without pixelQuery leaves colour untouched: return black, not stack garbage. */
    colour = 0;
#endif
    CheckDispatch((br_device_pixelmap*)dst);
    p.x = x;
    p.y = y;

    (*(br_device_pixelmap_dispatch**)dst)->_pixelQuery((br_device_pixelmap*)dst, &colour, &p);
    return colour;
}

// FUNCTION: CARMA2_HW 0x00538880
// FUNCTION: CARMA2_SW 0x00533f20
// FUNCTION: CARMA2_CHEAT 0x0053e470
void C2_HOOK_CDECL BrPixelmapCopy(br_pixelmap* dst, br_pixelmap* src) {

    br_rectangle s;
    br_rectangle d;

    CheckDispatch((br_device_pixelmap*)dst);
    CheckDispatch((br_device_pixelmap*)src);

    if (dst->width != src->width || dst->height != src->height) {

        s.x = -src->origin_x;
        s.y = -src->origin_y;
        s.w = src->width;
        s.h = src->height;

        d.x = -dst->origin_x;
        d.y = -dst->origin_y;
        d.w = dst->width;
        d.h = dst->height;

        DispatchRectangleStretchCopy((br_device_pixelmap*)dst, &d, (br_device_pixelmap*)src, &s);
        return;
    }

    DispatchCopy((br_device_pixelmap*)dst, (br_device_pixelmap*)src);
}

// FUNCTION: CARMA2_HW 0x00538990
// FUNCTION: CARMA2_SW 0x00534030
// FUNCTION: CARMA2_CHEAT 0x0053e580
void C2_HOOK_CDECL BrPixelmapLine(br_pixelmap* dst, br_int_32 x1, br_int_32 y1, br_int_32 x2, br_int_32 y2, br_uint_32 colour) {
    br_point s;
    br_point e;

    CheckDispatch((br_device_pixelmap*)dst);
    s.x = x1;
    s.y = y1;
    e.x = x2;
    e.y = y2;
    ((br_device_pixelmap*)dst)->dispatch->_line((br_device_pixelmap*)dst, &s, &e, colour);
}

// FUNCTION: CARMA2_HW 0x005389e0
// FUNCTION: CARMA2_SW 0x00534080
// FUNCTION: CARMA2_CHEAT 0x0053e5d0
void C2_HOOK_CDECL BrPixelmapDoubleBuffer(br_pixelmap* dst, br_pixelmap* src) {

    CheckDispatch((br_device_pixelmap*)dst);
    CheckDispatch((br_device_pixelmap*)src);

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _doubleBuffer, 0x64);

    ((br_device_pixelmap*)dst)->dispatch->_doubleBuffer((br_device_pixelmap*)dst, (br_device_pixelmap*)src);
}

// FUNCTION: CARMA2_HW 0x00538a10
// FUNCTION: CARMA2_SW 0x005340b0
// FUNCTION: CARMA2_CHEAT 0x0053e600
void C2_HOOK_CDECL BrPixelmapText(br_pixelmap* dst, br_int_32 x, br_int_32 y, br_uint_32 colour, br_font* font, char* text) {
    br_point p;

    CheckDispatch((br_device_pixelmap*)dst);
    if (font == NULL) {
        font = BrFontProp7x9;
    }
    p.x = x;
    p.y = y;
    ((br_device_pixelmap*)dst)->dispatch->_text((br_device_pixelmap*)dst, &p, font, text, colour);
}

// FUNCTION: CARMA2_HW 0x00538a60
// FUNCTION: CARMA2_SW 0x00534100
// FUNCTION: CARMA2_CHEAT 0x0053e650
void C2_HOOK_CDECL BrPixelmapTextF(br_pixelmap* dst, br_int_32 x, br_int_32 y, br_uint_32 colour, br_font* font, char* fmt, ...) {
    char* ss;
    br_point p;
    va_list args;

    ss = BrScratchString();
    CheckDispatch((br_device_pixelmap*)dst);
    if (font == NULL) {
        font = BrFontProp7x9;
    }
    va_start(args, fmt);
    BrVSprintfN(ss, BrScratchStringSize(), fmt, args);
    va_end(args);
    p.x = x;
    p.y = y;
    (*(br_device_pixelmap_dispatch**)dst)->_text((br_device_pixelmap*)dst, &p, font, ss, colour);
}

// FUNCTION: CARMA2_HW 0x00538ad0
// FUNCTION: CARMA2_SW 0x00534170
// FUNCTION: CARMA2_CHEAT 0x0053e6c0
br_uint_16 C2_HOOK_CDECL BrPixelmapTextWidth(br_pixelmap* dst, br_font* font, char* text) {
    int i;
    int j;
    int w;

    CheckDispatch((br_device_pixelmap*)dst);
    if (text == NULL) {
        return font->glyph_x;
    }
    if (BrStrLen(text) == 0) {
        return 0;
    }
    if (font->flags & BR_FONTF_PROPORTIONAL) {
        for (i = 0, w = 0, j = BrStrLen(text); i < j; i++, text++) {
            w += font->width[(int)*text] + 1;
        }
        w -= 1;
        return w;
    } else {
        return (br_uint_16)((font->glyph_x + 1) * BrStrLen(text) - 1);
    }
}

// FUNCTION: CARMA2_HW 0x00538b50
// FUNCTION: CARMA2_SW 0x005341f0
// FUNCTION: CARMA2_CHEAT 0x0053e740
br_uint_16 C2_HOOK_CDECL BrPixelmapTextHeight(br_pixelmap* dst, br_font* font) {

    CheckDispatch((br_device_pixelmap*)dst);
    return font->glyph_y;
}

// FUNCTION: CARMA2_HW 0x00538b70
// FUNCTION: CARMA2_SW 0x00534210
// FUNCTION: CARMA2_CHEAT 0x0053e760
void C2_HOOK_CDECL BrPixelmapCopyBits(br_pixelmap* dst, br_int_32 x, br_int_32 y, br_uint_8* src, br_int_32 s_stride, br_int_32 start_bit, br_int_32 end_bit, br_int_32 nrows, br_uint_32 colour) {
    br_point p;
    br_rectangle r;

    CheckDispatch((br_device_pixelmap*)dst);
    p.x = x;
    p.y = y;
    r.x = start_bit;
    r.y = 0;
    r.w = end_bit - start_bit;
    r.h = nrows;
    (*(br_device_pixelmap_dispatch**)dst)->_copyBits((br_device_pixelmap*)dst, &p, src, s_stride, &r, colour);
}

// FUNCTION: CARMA2_HW 0x00538be0
// FUNCTION: CARMA2_SW 0x00534280
// FUNCTION: CARMA2_CHEAT 0x0053e7d0
br_uint_16 C2_HOOK_CDECL BrPixelmapFileSize(br_pixelmap* pm) {

    return pmTypeInfo[pm->type].file_size;
}

// FUNCTION: CARMA2_HW 0x00538c00
// FUNCTION: CARMA2_SW 0x005342a0
br_uint_16 C2_HOOK_CDECL BrPixelmapPixelSize(br_pixelmap* pm) {

    return pmTypeInfo[pm->type].bits;
}

// FUNCTION: CARMA2_HW 0x00538c20
// FUNCTION: CARMA2_SW 0x005342c0
// FUNCTION: CARMA2_CHEAT 0x0053e810
br_uint_16 C2_HOOK_CDECL BrPixelmapChannels(br_pixelmap* pm) {

    return pmTypeInfo[pm->type].channels;
}

// FUNCTION: CARMA2_HW 0x00538c40
// FUNCTION: CARMA2_SW 0x005342e0
// FUNCTION: CARMA2_CHEAT 0x0053e830
void C2_HOOK_CDECL BrPixelmapPaletteSet(br_pixelmap* pm, br_pixelmap* pal) {

    CheckDispatch((br_device_pixelmap*)pm);

    BrPixelmapPaletteEntrySetMany(pm, 0, pal->height, (br_colour *)pal->pixels);
}

// FUNCTION: CARMA2_HW 0x00538c90
// FUNCTION: CARMA2_SW 0x00534330
// FUNCTION: CARMA2_CHEAT 0x0053e880
void C2_HOOK_CDECL BrPixelmapPaletteEntrySet(br_pixelmap* pm, br_int_32 index, br_colour colour) {
    br_device_clut* clut;

    CheckDispatch((br_device_pixelmap*)pm);
    if (((br_device_pixelmap*)pm)->dispatch->_query((br_object*)pm, (br_uint_32 *)&clut, BRT_CLUT_O) != 0) {
        return;
    }
    if (clut == NULL) {
        return;
    }
    clut->dispatch->_entrySet(clut, index, colour);
}

// FUNCTION: CARMA2_HW 0x00538cd0
// FUNCTION: CARMA2_SW 0x00534370
// FUNCTION: CARMA2_CHEAT 0x0053e8c0
void C2_HOOK_CDECL BrPixelmapPaletteEntrySetMany(br_pixelmap* pm, br_int_32 index, br_int_32 ncolours, br_colour* colours) {
    br_device_clut* clut;

    CheckDispatch((br_device_pixelmap*)pm);
    if (((br_device_pixelmap*)pm)->dispatch->_query((br_object*)pm, (br_uint_32*)&clut, BRT_CLUT_O) != 0) {
        return;
    }
    if (clut == NULL) {
        return;
    }
    clut->dispatch->_entrySetMany(clut, index, ncolours, colours);
}

// FUNCTION: CARMA2_HW 0x00538d20
// FUNCTION: CARMA2_SW 0x005343c0
// FUNCTION: CARMA2_CHEAT 0x0053e910
br_pixelmap* C2_HOOK_CDECL BrPixelmapDirectLock(br_pixelmap* src, br_boolean block) {

    CheckDispatch((br_device_pixelmap*)src);
    if (((br_device_pixelmap*)(src))->dispatch->_directLock((br_device_pixelmap*)src, block) == 0) {
        return src;
    } else {
        return NULL;
    }
}

// FUNCTION: CARMA2_HW 0x00538d50
// FUNCTION: CARMA2_SW 0x005343f0
// FUNCTION: CARMA2_CHEAT 0x0053e940
br_pixelmap* C2_HOOK_CDECL BrPixelmapDirectUnlock(br_pixelmap* src) {

    CheckDispatch((br_device_pixelmap*)src);
    if (((br_device_pixelmap*)(src))->dispatch->_directUnlock((br_device_pixelmap*)src) == 0) {
        return src;
    } else {
        return NULL;
    }
}
