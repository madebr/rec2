/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "68-timer.h"

#include "19-font.h"
#include "globvars.h"
#include "platform.h"
#include "rec2_macros.h"

#include "c2_string.h"

// GLOBAL: CARMA2_HW 0x006aaa40
// GLOBAL: CARMA2_SW 0x006a4490
// GLOBAL: CARMA2_CHEAT 0x006b25b8
int gTimers_draw_x;

// GLOBAL: CARMA2_HW 0x006aaa44
// GLOBAL: CARMA2_SW 0x006a4494
// GLOBAL: CARMA2_CHEAT 0x006b25bc
int gTimers_draw_y_stride;

// GLOBAL: CARMA2_HW 0x006aaa48
// GLOBAL: CARMA2_SW 0x006a4498
// GLOBAL: CARMA2_CHEAT 0x006b25c0
int gTimers_enough_samples;

// GLOBAL: CARMA2_HW 0x006aaa4c
// GLOBAL: CARMA2_SW 0x006a449c
// GLOBAL: CARMA2_CHEAT 0x006b25c4
int gTimers_frame_count;

// GLOBAL: CARMA2_HW 0x006aaa50
// GLOBAL: CARMA2_SW 0x006a44a0
// GLOBAL: CARMA2_CHEAT 0x006b25c8
tU32 gTimers_frame_end_time;

// GLOBAL: CARMA2_HW 0x006aaa54
// GLOBAL: CARMA2_SW 0x006a44a4
// GLOBAL: CARMA2_CHEAT 0x006b25cc
int gTimers_draw_y;

// GLOBAL: CARMA2_HW 0x006aaa58
// GLOBAL: CARMA2_SW 0x006a44a8
// GLOBAL: CARMA2_CHEAT 0x006b25d0
tU32 gTimers_frame_start_time;

// GLOBAL: CARMA2_HW 0x006aaa5c
// GLOBAL: CARMA2_SW 0x006a44ac
// GLOBAL: CARMA2_CHEAT 0x006b25d4
tU32 gTimers_tolerance;

#ifdef REC2_MATCHING
// GLOBAL: CARMA2_HW 0x006b75d8
// GLOBAL: CARMA2_SW 0x006ae2b8
// GLOBAL: CARMA2_CHEAT 0x006bec78
int gINT_006b75d8 = 0;

// GLOBAL: CARMA2_HW 0x006b75dc
// GLOBAL: CARMA2_SW 0x006ae2bc
// GLOBAL: CARMA2_CHEAT 0x006bec7c
int gINT_006b75dc = 0;
#endif

// GLOBAL: CARMA2_HW 0x006b75e0
// GLOBAL: CARMA2_SW 0x006ae2c0
// GLOBAL: CARMA2_CHEAT 0x006bec80
int gTimers_stack[8] = { 0 };

// GLOBAL: CARMA2_HW 0x006b7600
// GLOBAL: CARMA2_SW 0x006ae2e0
// GLOBAL: CARMA2_CHEAT 0x006beca0
tTimer gTimers[19] = { 0 };

// GLOBAL: CARMA2_HW 0x006b7814
// GLOBAL: CARMA2_SW 0x006ae4f4
// GLOBAL: CARMA2_CHEAT 0x006beeb4
int gTimers_max_index = 0;

// GLOBAL: CARMA2_HW 0x006b7818
// GLOBAL: CARMA2_SW 0x006ae4f8
// GLOBAL: CARMA2_CHEAT 0x006beeb8
int gTimers_stack_size;

// FUNCTION: CARMA2_HW 0x00504300
// FUNCTION: CARMA2_SW 0x004ffc50
// FUNCTION: CARMA2_CHEAT 0x00509fa0
void C2_HOOK_FASTCALL Timers_Init(void) {
    int i;
    int j;

    gTimers_stack_size = 0;

    for (i = 0; i < (int)REC2_ASIZE(gTimers); i++) {
        for (j = 0; j < (int)REC2_ASIZE(gTimers[i].durations); j++) {
            gTimers[i].durations[j] = 0;
        }
        gTimers[i].longest_duration = 0;
    }

    gTimers_frame_count = 0;
    gTimers_enough_samples = 0;
    gTimers_max_index = REC2_ASIZE(gTimers) - 1;
    gTimers_draw_x = 34;
    gTimers_draw_y = gBack_screen->height > 250 ? 150 : 0;
    gTimers_draw_y_stride = 9;

#ifdef REC2_FIX_BUGS
#define LEN_IDENTIFIER(I) REC2_ASIZE(gTimers[I].identifier)
#else
#define LEN_IDENTIFIER(I) (REC2_ASIZE(gTimers[I].identifier) - 1)
#endif
#ifdef REC2_SW
#define TIMER_COLOUR_NAME(I, NAME, SW_COL, R5, G6, B5)                  \
    do {                                                                \
        gTimers[(I)].colour = (SW_COL);                                 \
        strncpy(gTimers[(I)].identifier, (NAME), LEN_IDENTIFIER(I));    \
    } while (0)
#else
#define TIMER_COLOUR_NAME(I, NAME, SW_COL, R5, G6, B5)                  \
    do {                                                                \
        gTimers[(I)].colour = RGB565_TO_BACKSCREEN_COLOUR(R5, G6, B5);  \
        strncpy(gTimers[(I)].identifier, (NAME), LEN_IDENTIFIER(I));    \
    } while (0)
#endif

    TIMER_COLOUR_NAME(TIMER_MNG, "MNG", 0x04, 0x1f, 0x00, 0x00);
    TIMER_COLOUR_NAME(TIMER_ROB, "ROB", 0xa3, 0x00, 0x00, 0x15);
    TIMER_COLOUR_NAME(TIMER_RWL, "RWL", 0x54, 0x00, 0x3e, 0x00);
    TIMER_COLOUR_NAME(TIMER_RQQ, "R??", 0x04, 0x1f, 0x00, 0x00);
    TIMER_COLOUR_NAME(TIMER_PHS, "PHS", 0x83, 0x00, 0x26, 0x1f);
    TIMER_COLOUR_NAME(TIMER_PED, "PED", 0x34, 0x1f, 0x3e, 0x00);
    TIMER_COLOUR_NAME(TIMER_DRN, "DRN", 0x52, 0x07, 0x2e, 0x07);
    TIMER_COLOUR_NAME(TIMER_OPP, "OPP", 0xff, 0x1f, 0x3e, 0x1f);
    TIMER_COLOUR_NAME(TIMER_CRS, "CRS", 0x04, 0x1f, 0x00, 0x00);
    TIMER_COLOUR_NAME(TIMER_LLR, "LLR", 0x83, 0x00, 0x26, 0x1f);
    TIMER_COLOUR_NAME(TIMER_CRC, "CRC", 0xa3, 0x00, 0x00, 0x15);
    TIMER_COLOUR_NAME(TIMER_SRC, "SRC", 0x54, 0x00, 0x3e, 0x00);
    TIMER_COLOUR_NAME(TIMER_PRC, "PRC", 0x04, 0x1f, 0x00, 0x00);
    TIMER_COLOUR_NAME(TIMER_CHK, "CHK", 0xff, 0x1f, 0x3e, 0x1f);
    TIMER_COLOUR_NAME(TIMER_MAN, "MAN", 0x34, 0x1f, 0x3e, 0x00);
    TIMER_COLOUR_NAME(TIMER_GUA, "GUA", 0xa3, 0x00, 0x00, 0x15);
    TIMER_COLOUR_NAME(TIMER_REC, "REC", 0x83, 0x00, 0x26, 0x1f);
    TIMER_COLOUR_NAME(TIMER_SER, "SER", 0xff, 0x1f, 0x3e, 0x1f);
    TIMER_COLOUR_NAME(TIMER_OQQ, "O??", 0x61, 0x06, 0x2a, 0x06);

#undef TIMER_COLOUR_NAME
#undef LEN_IDENTIFIER
}

// FUNCTION: CARMA2_HW 0x00504700
// FUNCTION: CARMA2_SW 0x004ffef0
// FUNCTION: CARMA2_CHEAT 0x0050a3a0
void C2_HOOK_FASTCALL Timers_StartFrame(void) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gTimers); i++) {
        gTimers[i].durations[gTimers[i].index] = 0;
    }
    gTimers[TIMER_OQQ].start_time = PDGetMicroseconds();
    gTimers_frame_start_time = PDGetMicroseconds();
}

// FUNCTION: CARMA2_HW 0x00504740
// FUNCTION: CARMA2_SW 0x004fff30
// FUNCTION: CARMA2_CHEAT 0x0050a3e0
void C2_HOOK_FASTCALL Timers_EndFrame(void) {
    int i;
    int j;
    tU32 total_duration;

    if (gTimers_stack_size != 0) {
        PDFatalError("Timers_EndFrame(): Timer stack mismatch.");
    }
    gTimers[TIMER_OQQ].durations[gTimers[TIMER_OQQ].index] += PDGetMicroseconds() - gTimers[TIMER_OQQ].start_time;
    gTimers_frame_end_time = PDGetMicroseconds();
    gTimers_frame_count += 1;
    if (!gTimers_enough_samples && gTimers_frame_count > 64) {
        gTimers_enough_samples = 1;
    }

    total_duration = 0;
    for (i = 0; i < (int)REC2_ASIZE(gTimers); i++) {
        gTimers[i].total_duration = 0;
        for (j = 0; j < (int)REC2_ASIZE(gTimers[i].durations); j++) {
            gTimers[i].total_duration += gTimers[i].durations[j];
        }
        total_duration += gTimers[i].total_duration;
        gTimers[i].index = 0;
        if (gTimers_enough_samples && gTimers[i].total_duration > gTimers[i].longest_duration) {
            gTimers[i].longest_duration = gTimers[i].total_duration;
        }
    }
    gTimers_tolerance = abs(total_duration - (gTimers_frame_end_time - gTimers_frame_start_time));
}

// FUNCTION: CARMA2_HW 0x00504810
// FUNCTION: CARMA2_SW 0x00500000
void C2_HOOK_FASTCALL Timers_Draw(br_pixelmap* pScreen) {
    tU32 longest_duration;
    int longest_duration_timer;
    tU32 total_duration;
    float draw_factor;
    char duration_str[16];
    char tolerance_str[64];
    int i;

    total_duration = 0;
    longest_duration_timer = -1;
    longest_duration = 0;
    for (i = 0; i < (int)REC2_ASIZE(gTimers); i++) {
        total_duration += gTimers[i].total_duration;
    }

    draw_factor = (float)(pScreen->width - 2 *  gTimers_draw_x) / (float)total_duration;
    for (i = 0; i < (int)REC2_ASIZE(gTimers); i++) {

        DRPixelmapText(pScreen,
            10,
            i * gTimers_draw_y_stride - 3 + gTimers_draw_y,
            &gFonts[1],
            gTimers[i].identifier,
            0);

        BrPixelmapLine(pScreen,
            gTimers_draw_x,
            i * gTimers_draw_y_stride + gTimers_draw_y + 0,
            (int)(gTimers[i].total_duration * draw_factor + (float)gTimers_draw_x),
            i * gTimers_draw_y_stride + gTimers_draw_y + 0,
            // LINE: CARMA2_HW 0x00504897
            gTimers[i].colour);
        BrPixelmapLine(pScreen,
            gTimers_draw_x,
            i * gTimers_draw_y_stride + gTimers_draw_y + 1,
            (int)(gTimers[i].total_duration * draw_factor + (float)gTimers_draw_x),
            i * gTimers_draw_y_stride + gTimers_draw_y + 1,
            // LINE: CARMA2_HW 0x005048de
            gTimers[i].colour);
        BrPixelmapLine(pScreen,
            gTimers_draw_x,
            i * gTimers_draw_y_stride + gTimers_draw_y + 2,
            (int)(gTimers[i].total_duration * draw_factor + (float)gTimers_draw_x),
            i * gTimers_draw_y_stride + gTimers_draw_y + 2,
            // LINE: CARMA2_HW 0x00504929
            gTimers[i].colour);

        sprintf(duration_str, "%i", gTimers[i].total_duration);
        DRPixelmapText(pScreen,
            (int)(gTimers[i].total_duration * draw_factor + (float)gTimers_draw_x + 4.0f),
            i * gTimers_draw_y_stride - 3 + gTimers_draw_y,
            &gFonts[1],
            duration_str,
            0);
        if (gTimers[i].total_duration > longest_duration) {
            longest_duration = gTimers[i].total_duration;
            longest_duration_timer = i;
        }
    }
    if (longest_duration_timer != -1) {
        BrPixelmapRectangle(pScreen,
            gTimers_draw_x - 2,
            gTimers_draw_y + longest_duration_timer * gTimers_draw_y_stride - 2,
            (int)(gTimers[longest_duration_timer].total_duration * draw_factor + 5.0f),
            6,
#ifdef REC2_HW
            RGB565_TO_BACKSCREEN_COLOUR(0x1f, 0x3e, 0x1f));
#else
            0xff);
#endif
    }
    BrPixelmapLine(pScreen,
        (int)(gTimers_draw_x + (draw_factor * 10000.0)),
        gTimers_draw_y - 1,
        (int)(gTimers_draw_x + (draw_factor * 10000.0)),
        gTimers_draw_y + (REC2_ASIZE(gTimers) - 1) * gTimers_draw_y_stride + 3,
#ifdef REC2_HW
        RGB565_TO_BACKSCREEN_COLOUR(0x1f, 0x00, 0x00));
#else
        0x04);
#endif
    sprintf(tolerance_str, "8.38ms, tollerance = %i", gTimers_tolerance);
    DRPixelmapText(pScreen,
        (int)(((double)gTimers_draw_x + (draw_factor * 10000.0)) - 13.0),
        gTimers_draw_y + 7 + gTimers_draw_y_stride * (REC2_ASIZE(gTimers) - 1),
        &gFonts[1],
        tolerance_str,
        0);
}
