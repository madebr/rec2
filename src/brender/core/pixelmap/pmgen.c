/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "pmgen.h"

#include "genclip.h"
#include "pmdsptch.h"

#include "core/std/brstdlib.h"

// FUNCTION: CARMA2_HW 0x0053c230
br_error C2_HOOK_CDECL _M_br_device_pixelmap_gen_match(br_device_pixelmap* self, br_device_pixelmap** newpm, br_token_value* tv) {

    return 0;
}

// FUNCTION: CARMA2_HW 0x0053c240
// FUNCTION: CARMA2_SW 0x005378e0
br_error C2_HOOK_CDECL _M_br_device_pixelmap_gen_copy(br_device_pixelmap* self, br_device_pixelmap* src) {
    br_rectangle r;
    br_point p;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _rectangleCopy, 0x84);

    p.x = -self->pm_origin_x;
    p.y = -self->pm_origin_y;
    r.x = -src->pm_origin_x;
    r.y = -src->pm_origin_y;
    r.w = src->pm_width;
    r.h = src->pm_height;
    return self->dispatch->_rectangleCopy(self, &p, src, &r);
}

// FUNCTION: CARMA2_HW 0x0053c2b0
// FUNCTION: CARMA2_SW 0x00537950
br_error C2_HOOK_CDECL _M_br_device_pixelmap_gen_copyTo(br_device_pixelmap* self, br_device_pixelmap* src) {
    br_rectangle r;
    br_point p;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _rectangleCopyTo, 0x88);

    p.x = -self->pm_origin_x;
    p.y = -self->pm_origin_y;
    r.x = -src->pm_origin_x;
    r.y = -src->pm_origin_y;
    r.w = src->pm_width;
    r.h = src->pm_height;
    return self->dispatch->_rectangleCopyTo(self, &p, src, &r);
}

// FUNCTION: CARMA2_HW 0x0053c320
// FUNCTION: CARMA2_SW 0x005379c0
br_error C2_HOOK_CDECL _M_br_device_pixelmap_gen_copyFrom(br_device_pixelmap* self, br_device_pixelmap* src) {
    br_rectangle r;
    br_point p;

    p.x = -self->pm_origin_x;
    p.y = -self->pm_origin_y;
    r.x = -src->pm_origin_x;
    r.y = -src->pm_origin_y;
    r.w = src->pm_width;
    r.h = src->pm_height;
    return self->dispatch->_rectangleCopyFrom(self, &p, src, &r);
}

// FUNCTION: CARMA2_HW 0x0053c390
// FUNCTION: CARMA2_SW 0x00537a30
br_error C2_HOOK_CDECL _M_br_device_pixelmap_gen_fill(br_device_pixelmap* self, br_uint_32 colour) {
    br_rectangle r;

    r.x = -self->pm_origin_x;
    r.y = -self->pm_origin_y;
    r.w = self->pm_width;
    r.h = self->pm_height;
    return self->dispatch->_rectangleFill(self, &r, colour);
}

// FUNCTION: CARMA2_HW 0x0053c3e0
// FUNCTION: CARMA2_SW 0x00537a80
// FUNCTION: CARMA2_CHEAT 0x00541fd0
br_error C2_HOOK_CDECL _M_br_device_pixelmap_gen_doubleBuffer(br_device_pixelmap* self, br_device_pixelmap* src) {
    br_rectangle s;
    br_rectangle d;

    if (self->pm_width == src->pm_width && self->pm_height == src->pm_height) {
        return DispatchCopy(self,src);
    } else {
        s.x = -src->pm_origin_x;
        s.y = -src->pm_origin_y;
        s.w = src->pm_width;
        s.h = src->pm_height;
        d.x = -self->pm_origin_x;
        d.y = -self->pm_origin_y;
        d.w = self->pm_width;
        d.h = self->pm_height;
        return DispatchRectangleStretchCopy(self, &d, src, &s);
    }
}

// FUNCTION: CARMA2_HW 0x0053c480
// FUNCTION: CARMA2_SW 0x00537b20
// FUNCTION: CARMA2_CHEAT 0x00542070
br_error C2_HOOK_CDECL _M_br_device_pixelmap_gen_copyDirty(br_device_pixelmap* self, br_device_pixelmap* src, br_rectangle* dirty, br_int_32 num_rects) {
    int i;
    br_point p;
    br_error e;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _rectangleCopy, 0x84);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _copy, 0x54);

    if (self->pm_width == src->pm_width && self->pm_height == src->pm_height) {
        for (i = 0; i < num_rects; i++) {
            p.x = dirty[i].x;
            p.y = dirty[i].y;
            e = self->dispatch->_rectangleCopy(self, &p, src, &dirty[i]);
            if (e != 0) {
                return e;
            }
        }
        return 0;
    } else {
        return self->dispatch->_copy(self, src);
    }
}

// FUNCTION: CARMA2_HW 0x0053c500
// FUNCTION: CARMA2_SW 0x00537ba0
// FUNCTION: CARMA2_CHEAT 0x005420f0
br_error C2_HOOK_CDECL _M_br_device_pixelmap_gen_copyToDirty(br_device_pixelmap* self, br_device_pixelmap* src, br_rectangle* dirty, br_int_32 num_rects) {
    int i;
    br_point p;
    br_error e;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _rectangleCopyTo, 0x88);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _copyTo, 0x58);

    if (self->pm_width == src->pm_width && self->pm_height == src->pm_height) {
        for (i = 0; i < num_rects; i++) {
            p.x = dirty[i].x;
            p.y = dirty[i].y;
            e = self->dispatch->_rectangleCopyTo(self, &p, src, &dirty[i]);
            if (e != 0) {
                return e;
            }
        }
        return 0;
    } else {
        return self->dispatch->_copyTo(self, src);
    }
}

// FUNCTION: CARMA2_HW 0x0053c580
// FUNCTION: CARMA2_CHEAT 0x00542170
br_error C2_HOOK_CDECL _M_br_device_pixelmap_gen_copyFromDirty(br_device_pixelmap* self, br_device_pixelmap* src, br_rectangle* dirty, br_int_32 num_rects) {
    int i;
    br_point p;
    br_error e;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _rectangleCopyFrom, 0x8c);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _copyFrom, 0x5c);

    if (self->pm_width == src->pm_width && self->pm_height == src->pm_height) {
        for (i = 0; i < num_rects; i++) {
            p.x = dirty[i].x;
            p.y = dirty[i].y;
            e = self->dispatch->_rectangleCopyFrom(self, &p, src, &dirty[i]);
            if (e != 0) {
                return e;
            }
        }
        return 0;
    } else {
        return self->dispatch->_copyFrom(self, src);
    }
}

// FUNCTION: CARMA2_HW 0x0053c600
// FUNCTION: CARMA2_SW 0x00537ca0
// FUNCTION: CARMA2_CHEAT 0x005421f0
br_error C2_HOOK_CDECL _M_br_device_pixelmap_gen_fillDirty(br_device_pixelmap* self, br_uint_32 colour, br_rectangle* dirty, br_int_32 num_rects) {
    int i;
    br_error e;

    for (i = 0; i < num_rects; i++) {
        e = self->dispatch->_rectangleFill(self, &dirty[i], colour);
        if (e != 0) {
            return e;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0053c640
// FUNCTION: CARMA2_SW 0x00537ce0
// FUNCTION: CARMA2_CHEAT 0x00542230
br_error C2_HOOK_CDECL _M_br_device_pixelmap_gen_doubleBufferDirty(br_device_pixelmap* self, br_device_pixelmap* src, br_rectangle* dirty, br_int_32 num_rects) {
    int i;
    br_point p;
    br_error e;

    if (self->pm_width == src->pm_width && self->pm_height == src->pm_height) {
        for (i = 0; i < num_rects; i++) {
            p.x = dirty[i].x;
            p.y = dirty[i].y;
            e = self->dispatch->_rectangleCopy(self, &p, src, &dirty[i]);
            if (e != 0) {
                return e;
            }
        }
        return 0;
    } else {
        return self->dispatch->_doubleBuffer(self, src);
    }
}

// FUNCTION: CARMA2_HW 0x0053c6c0
// FUNCTION: CARMA2_SW 0x00537d60
// FUNCTION: CARMA2_CHEAT 0x005422b0
br_error C2_HOOK_CDECL _M_br_device_pixelmap_gen_rectangle(br_device_pixelmap* self, br_rectangle* rect, br_uint_32 colour) {
    br_point tl;
    br_point tr;
    br_point bl;
    br_point br;
    br_error e;

    tl.x = bl.x = rect->x;
    tr.y = tl.y = rect->y;
    tr.x = br.x = rect->x + rect->w - 1;
    bl.y = br.y = rect->y + rect->h - 1;

    e = self->dispatch->_line(self, &tl, &tr, colour);
    if (e != 0) {
        return e;
    }
    e = self->dispatch->_line(self, &tl, &bl, colour);
    if (e != 0) {
        return e;
    }
    e = self->dispatch->_line(self, &bl, &br, colour);
    if (e != 0) {
        return e;
    }
    e = self->dispatch->_line(self, &tr, &br, colour);
    return e;
}

// FUNCTION: CARMA2_HW 0x0053c780
// FUNCTION: CARMA2_SW 0x00537e20
// FUNCTION: CARMA2_CHEAT 0x00542370
br_error C2_HOOK_CDECL _M_br_device_pixelmap_gen_rectangle2(br_device_pixelmap* self, br_rectangle* rect, br_uint_32 colour_tl, br_uint_32 colour_br) {
    br_point tl;
    br_point tr;
    br_point bl;
    br_point br;
    br_error e;

    tl.x = bl.x = rect->x;
    tl.y = tr.y = rect->y;
    tr.x = br.x = rect->x + rect->w - 1;
    bl.y = br.y = rect->y + rect->h - 1;

    e = self->dispatch->_line(self, &tl, &tr, colour_tl);
    if (e != 0) {
        return e;
    }
    e = self->dispatch->_line(self, &tl, &bl, colour_tl);
    if (e != 0) {
        return e;
    }
    e = self->dispatch->_line(self, &bl, &br, colour_br);
    if (e != 0) {
        return e;
    }
    e = self->dispatch->_line(self, &tr, &br, colour_br);
    return e;
}

// FUNCTION: CARMA2_HW 0x0053c840
// FUNCTION: CARMA2_SW 0x00537ee0
// FUNCTION: CARMA2_CHEAT 0x00542430
br_error C2_HOOK_CDECL _M_br_device_pixelmap_gen_line(br_device_pixelmap* self, br_point* s, br_point* e, br_uint_32 colour) {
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
    br_point as;
    br_point ae;
    br_point p;

    if (PixelmapLineClip(&as, &ae, s, e, (br_pixelmap*)self) == BR_CLIP_REJECT) {
        return 0;
    }
    as.x -= self->pm_origin_x;
    as.y -= self->pm_origin_y;
    ae.x -= self->pm_origin_x;
    ae.y -= self->pm_origin_y;

    /* Symmetric Double Step Line Algorithm by Brian Wyvill from "Graphics Gems", Academic Press, 1990 */
#define SWAP(A, B) \
    do {           \
        A ^= B;    \
        B ^= A;    \
        A ^= B;    \
    } while (0)
#define ABSOLUTE(I, J, K) (((I) - (J)) * ((K) = ((I) - (J)) < 0 ? -1 : 1))
#define LINEPLOT(X, Y, FLAG)                         \
    do {                                             \
        if (FLAG) {                                  \
            p.x = (Y);                               \
            p.y = (X);                               \
        } else {                                     \
            p.x = (X);                               \
            p.y = (Y);                               \
        }                                            \
        self->dispatch->_pixelSet(self, &p, colour); \
    } while (0)

    dx = ABSOLUTE(ae.x, as.x, sign_x);
    dy = ABSOLUTE(ae.y, as.y, sign_y);

    if (dx == 0 && dy == 0) {
        self->dispatch->_pixelSet(self, &as, colour);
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
#undef SWAP
#undef ABSOLUTE
    return 0;
}

// FUNCTION: CARMA2_HW 0x0053d660
// FUNCTION: CARMA2_SW 0x00538d00
// FUNCTION: CARMA2_CHEAT 0x00543250
br_error C2_HOOK_CDECL _M_br_device_pixelmap_gen_text(br_device_pixelmap* self, br_point* point, br_font* font, const char* text, br_uint_32 colour) {
    br_rectangle r;
    br_point p;
    br_int_32 x;
    br_int_32 y;
    br_int_32 s_stride;

    x = point->x + self->pm_origin_x;
    y = point->y + self->pm_origin_y;

    if (y <= -font->glyph_y || y >= self->pm_height || x >= self->pm_width) {
        return 0;
    }

    p = *point;

    r.x = 0;
    r.y = 0;
    r.h = font->glyph_y;

    if (font->flags & BR_FONTF_VARIABLE_WIDTH) {
        for (; *text != '\0'; text++) {
            r.w = font->width[(br_int_8)*text];
            s_stride = (r.w + 7) / 8;
            if (x + r.w > 0) {
                self->dispatch->_copyBits(self, &p, &font->glyphs[font->encoding[(br_int_8)*text]], s_stride, &r, colour);
            }
            x += r.w + 1;
            p.x += r.w + 1;
            if (x > self->pm_width) {
                break;
            }
        }
    } else {
        r.w = font->glyph_x;
        s_stride = (r.w + 7) / 8;
        for (; *text != '\0'; text++) {
            if (x + r.w > 0) {
                self->dispatch->_copyBits(self, &p, &font->glyphs[font->encoding[(br_int_8)*text]], s_stride, &r, colour);
            }
            x += r.w + 1;
            p.x += r.w + 1;
            if (x > self->pm_width) {
                break;
            }
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0053d810
// FUNCTION: CARMA2_SW 0x00538eb0
// FUNCTION: CARMA2_CHEAT 0x00543400
br_error C2_HOOK_CDECL _M_br_device_pixelmap_gen_textBounds(br_device_pixelmap* self, br_rectangle* rect, br_font* font, const char* text) {
    int i;
    int j;

    rect->x = 0;
    rect->y = 0;
    rect->w = 0;
    rect->h = font->glyph_y;

    if (text != NULL) {
        if (font->flags & BR_FONTF_VARIABLE_WIDTH) {
            for (i = 0, j = BrStrLen(text); i < j; i++, text++) {
                rect->w += font->width[(br_int_8)*text] + 1;
            }
            rect->w -= 1;
        } else {
            rect->w = (font->glyph_x + 1) * BrStrLen(text) - 1;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0053d8a0
// FUNCTION: CARMA2_SW 0x00538f40
// FUNCTION: CARMA2_CHEAT 0x00543490
br_error C2_HOOK_CDECL _M_br_device_pixelmap_gen_copyBits(br_device_pixelmap* self, br_point* point, br_uint_8* src, br_uint_16 s_stride, br_rectangle* bit_rect, br_uint_32 colour) {
    br_int_32 x;
    br_int_32 y;
    br_point p;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_device_pixelmap_dispatch, _pixelSet, 0xa0);

    for (y = bit_rect->y; y < bit_rect->y + bit_rect->h; y++) {
        for (x = bit_rect->x; x < bit_rect->x + bit_rect->w; x++) {
            if (src[y * s_stride + x / 8] & (br_uint_8)(0x80 >> (x % 8))) {
                p.x = point->x + x;
                p.y = point->y + y;
                self->dispatch->_pixelSet(self, &p, colour);
            }
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0053d970
// FUNCTION: CARMA2_SW 0x00539010
br_error C2_HOOK_CDECL _M_br_device_pixelmap_gen_flush(br_device_pixelmap* self) {

    return 0;
}

// FUNCTION: CARMA2_HW 0x0053d980
// FUNCTION: CARMA2_SW 0x00539020
br_error C2_HOOK_CDECL _M_br_device_pixelmap_gen_synchronise(br_device_pixelmap* self, br_token sync_type, br_boolean block) {

    return 0;
}

// FUNCTION: CARMA2_HW 0x0053d990
// FUNCTION: CARMA2_SW 0x00539030
br_error C2_HOOK_CDECL _M_br_device_pixelmap_gen_directLock(br_device_pixelmap* self, br_boolean block) {

    return 0;
}

// FUNCTION: CARMA2_HW 0x0053d9a0
// FUNCTION: CARMA2_SW 0x00539040
br_error C2_HOOK_CDECL _M_br_device_pixelmap_gen_directUnlock(br_device_pixelmap* self) {

    return 0;
}
