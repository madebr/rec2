/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "42-input.h"

#include "globvars.h"

#include "41-utility.h"
#include "25-grafdata.h"
#include "platform.h"
#include "rec2_macros.h"

#include "c2_string.h"

#define NBR_ROLLING_LETTERS 500
#define ROLLING_LETTER_LOOP_RANDOM 96

// GLOBAL: CARMA2_HW 0x0074b5e0
// GLOBAL: CARMA2_SW 0x00741ca0
// GLOBAL: CARMA2_CHEAT 0x00752c80
int gKey_mapping[77] = { 0 };

// GLOBAL: CARMA2_HW 0x0074b714
// GLOBAL: CARMA2_SW 0x00741dd4
int gINT_0074b714 = 0;

// GLOBAL: CARMA2_HW 0x0068c1c4
// GLOBAL: CARMA2_SW 0x0068620c
// GLOBAL: CARMA2_CHEAT 0x00693a64
int gEdge_trigger_mode;

// GLOBAL: CARMA2_HW 0x00657200
// GLOBAL: CARMA2_SW 0x00651bb8
int gGo_ahead_keys[3] = { 51, 52, 106 };

// GLOBAL: CARMA2_HW 0x0074b5c0
// GLOBAL: CARMA2_SW 0x00741c80
// GLOBAL: CARMA2_CHEAT 0x00752c60
tJoy_array gJoy_array;

// GLOBAL: CARMA2_HW 0x0068bee0
// GLOBAL: CARMA2_SW 0x00685f28
// GLOBAL: CARMA2_CHEAT 0x00693780
tKey_array gKey_array;

// GLOBAL: CARMA2_HW 0x0068bed4
// GLOBAL: CARMA2_SW 0x00685f1c
// GLOBAL: CARMA2_CHEAT 0x00693774
int gKey_poll_counter;

// GLOBAL: CARMA2_HW 0x006571f8
// GLOBAL: CARMA2_SW 0x00651bb0
// GLOBAL: CARMA2_CHEAT 0x0065da88
tMouse_coord gCurrent_mouse_position = {-1, -1};

// GLOBAL: CARMA2_HW 0x0068c144
// GLOBAL: CARMA2_SW 0x0068618c
// GLOBAL: CARMA2_CHEAT 0x006939e4
tU32 gLast_roll;

// GLOBAL: CARMA2_HW 0x0068c140
// GLOBAL: CARMA2_SW 0x00686188
// GLOBAL: CARMA2_CHEAT 0x006939e0
int gCurrent_cursor;

// GLOBAL: CARMA2_HW 0x0068be88
// GLOBAL: CARMA2_SW 0x00685ed0
// GLOBAL: CARMA2_CHEAT 0x00693728
tRolling_letter* gRolling_letters;

// GLOBAL: CARMA2_HW 0x0068be90
// GLOBAL: CARMA2_SW 0x00685ed8
// GLOBAL: CARMA2_CHEAT 0x00693730
int gLetter_x_coords[15];

// GLOBAL: CARMA2_HW 0x0068bed0
// GLOBAL: CARMA2_SW 0x00685f18
// GLOBAL: CARMA2_CHEAT 0x00693770
int gVisible_length;

// GLOBAL: CARMA2_HW 0x0068be48
// GLOBAL: CARMA2_SW 0x00685e90
// GLOBAL: CARMA2_CHEAT 0x006936e8
int gLetter_y_coords[15];

// GLOBAL: CARMA2_HW 0x0068be84
// GLOBAL: CARMA2_SW 0x00685ecc
int gThe_length;

// GLOBAL: CARMA2_HW 0x0068c150
// GLOBAL: CARMA2_SW 0x00686198
char gCurrent_typing[110];

// GLOBAL: CARMA2_HW 0x0068c1c0
// GLOBAL: CARMA2_SW 0x00686208
int gCurrent_position;

// GLOBAL: CARMA2_HW 0x0068c1c8
// GLOBAL: CARMA2_SW 0x00686210
// GLOBAL: CARMA2_CHEAT 0x00693a68
tU32 gLast_poll_keys;

// GLOBAL: CARMA2_HW 0x006621e4
// GLOBAL: CARMA2_SW 0x0065cadc
// GLOBAL: CARMA2_CHEAT 0x00669a50
int gINT_006621e4 = 1;

// GLOBAL: CARMA2_HW 0x006621e8
// GLOBAL: CARMA2_SW 0x0065cae0
// GLOBAL: CARMA2_CHEAT 0x00669a54
int gINT_006621e8 = 1;

// GLOBAL: CARMA2_HW 0x006621ec
// GLOBAL: CARMA2_SW 0x0065cae4
// GLOBAL: CARMA2_CHEAT 0x00669a58
int gINT_006621ec = 1;

// GLOBAL: CARMA2_HW 0x006621f0
// GLOBAL: CARMA2_SW 0x0065cae8
// GLOBAL: CARMA2_CHEAT 0x00669a5c
int gINT_006621f0 = 1;

// GLOBAL: CARMA2_HW 0x0068be44
// GLOBAL: CARMA2_SW 0x00685e8c
// GLOBAL: CARMA2_CHEAT 0x006936e4
int gJoy1_x;

// GLOBAL: CARMA2_HW 0x0068c13c
// GLOBAL: CARMA2_SW 0x00686184
// GLOBAL: CARMA2_CHEAT 0x006939dc
int gJoy1_y;

// GLOBAL: CARMA2_HW 0x0068be40
// GLOBAL: CARMA2_SW 0x00685e88
// GLOBAL: CARMA2_CHEAT 0x006936e0
int gJoy2_x;

// GLOBAL: CARMA2_HW 0x0068becc
// GLOBAL: CARMA2_SW 0x00685f14
// GLOBAL: CARMA2_CHEAT 0x0069376c
int gJoy2_y;

// GLOBAL: CARMA2_HW 0x0065720c
// GLOBAL: CARMA2_SW 0x00651bc4
// GLOBAL: CARMA2_CHEAT 0x0065da9c
int gLast_key_down = -1000;

// GLOBAL: CARMA2_HW 0x0068c1d0
// GLOBAL: CARMA2_SW 0x00686218
// GLOBAL: CARMA2_CHEAT 0x00693a70
tU32 gLast_key_down_time;

// GLOBAL: CARMA2_HW 0x0068bed8
// GLOBAL: CARMA2_SW 0x00685f20
// GLOBAL: CARMA2_CHEAT 0x00693778
int gModifiers_down;


// FUNCTION: CARMA2_HW 0x00482770
// FUNCTION: CARMA2_SW 0x0047f8b0
// FUNCTION: CARMA2_CHEAT 0x00482a90
inline void C2_HOOK_FASTCALL SetJoystickArrays(int* pKeys, int pMark) {
    int i;

    for (i = 0; i < 44; i++) {
        pKeys[107 + i] = 0;
    }
    PDReadJoysticks();
    for (i = 0; i < 8; i++) {
        gJoy_array[i] = -1;
    }
    for (i = 0; i < 36; i++) {
        pKeys[107 + i] = 0;
    }
    if (gINT_006621e4 || gINT_006621e8) {
        if (PDGetJoy1Button1()) {
            pKeys[107] = pMark;
        }
        if (PDGetJoy1Button2()) {
            pKeys[108] = pMark;
        }
        if (PDGetJoy1Button3()) {
            pKeys[109] = pMark;
        }
        if (PDGetJoy1Button4()) {
            pKeys[110] = pMark;
        }
    }
    if (gINT_006621ec || gINT_006621f0) {
        if (PDGetJoy2Button1()) {
            pKeys[139] = pMark;
        }
        if (PDGetJoy2Button2()) {
            pKeys[140] = pMark;
        }
        if (PDGetJoy2Button3()) {
            pKeys[141] = pMark;
        }
        if (PDGetJoy2Button4()) {
            pKeys[142] = pMark;
        }
    }
    if (gINT_006621e4) {
        int new_joy1_x = PDGetJoy1X();
        if (new_joy1_x != -1) {
            if (new_joy1_x < 0x8000) {
                if (new_joy1_x < 0x4000 && gJoy1_x >= 0x4000) {
                    pKeys[143] = pMark;
                }
                gJoy_array[0] = 2 * (0x8000 - new_joy1_x);
            } else {
                if (new_joy1_x > 0xc000 && gJoy1_x <= 0xc000) {
                    pKeys[144] = pMark;
                }
                gJoy_array[1] = 2 * (new_joy1_x - 0x8000);
            }
        }
        gJoy1_x = new_joy1_x;
    }
    if (gINT_006621e8) {
        int new_joy1_y = PDGetJoy1Y();
        if (new_joy1_y != -1) {
            if (new_joy1_y < 0x8000) {
                if (new_joy1_y < 0x4000 && gJoy1_y >= 0x4000) {
                    pKeys[145] = pMark;
                }
                gJoy_array[2] = 2 * (0x8000 - new_joy1_y);
            }
            else {
                if (new_joy1_y > 0xc000 && gJoy1_y <= 0xc000) {
                    pKeys[146] = pMark;
                }
                gJoy_array[3] = 2 * (new_joy1_y - 0x8000);
            }
        }
        gJoy1_y = new_joy1_y;
    }
    if (gINT_006621ec) {
        int new_joy2_x = PDGetJoy2X();
        if (new_joy2_x != -1) {
            if (new_joy2_x < 0x8000) {
                if (new_joy2_x < 0x4000 && gJoy2_x >= 0x4000) {
                    pKeys[147] = pMark;
                }
                gJoy_array[4] = 2 * (0x8000 - new_joy2_x);
            } else {
                if (new_joy2_x > 0xc000 && gJoy2_x <= 0xc000) {
                    pKeys[148] = pMark;
                }
                gJoy_array[5] = 2 * (new_joy2_x - 0x8000);
            }
        }
        gJoy2_x = new_joy2_x;
    }
    if (gINT_006621f0) {
        int new_joy2_y = PDGetJoy2Y();
        if (new_joy2_y != -1) {
            if (new_joy2_y < 0x8000) {
                if (new_joy2_y < 0x4000 && gJoy2_y >= 0x4000) {
                    pKeys[149] = pMark;
                }
                gJoy_array[6] = 2 * (0x8000 - new_joy2_y);
            } else {
                if (new_joy2_y > gJoystick_deadzone + 0x8000) {
                    if (new_joy2_y > 0xc000 && gJoy2_y <= 0xc000) {
                        pKeys[150] = pMark;
                    }
                    gJoy_array[7] = 2 * (new_joy2_y - 0x8000);
                }
            }
        }
        gJoy2_y = new_joy2_y;
    }
}

// FUNCTION: CARMA2_HW 0x00481eb0
// FUNCTION: CARMA2_SW 0x0047eff0
// FUNCTION: CARMA2_CHEAT 0x004821d0
void C2_HOOK_FASTCALL PollKeys(void) {

    gKey_poll_counter += 1;
    PDSetKeyArray(gKey_array, gKey_poll_counter);
    SetJoystickArrays(gKey_array, gKey_poll_counter);
    PDSetKeysFromJoystick(gKey_array);
    gLast_poll_keys = PDGetTotalTime();
}

// FUNCTION: CARMA2_HW 0x00482160
// FUNCTION: CARMA2_SW 0x0047f2a0
// FUNCTION: CARMA2_CHEAT 0x00482480
void C2_HOOK_FASTCALL CyclePollKeys(void) {
    int i;

    for (i = 0; i < (int)REC2_ASIZE(gKey_array); i++) {
        if (gKey_array[i] > gKey_poll_counter) {
            gKey_array[i] = 0;
            if (i > 143) {
                gJoy_array[i - 143] = -1; // yes this is a little weird I know...
            }
        }
    }
    gKey_poll_counter = 0;
}

// FUNCTION: CARMA2_HW 0x004821a0
void C2_HOOK_FASTCALL ResetPollKeys(void) {
    size_t i;

    C2_HOOK_BUG_ON(REC2_ASIZE(gKey_array) != 151);
    C2_HOOK_BUG_ON(REC2_ASIZE(gJoy_array) != 8);

    for (i = 0; i < REC2_ASIZE(gKey_array); i++) {
        gKey_array[i] = 0;
    }
    for (i = 0; i < REC2_ASIZE(gJoy_array); i++) {
        gJoy_array[i] = -1;
    }
}

// FUNCTION: CARMA2_HW 0x004821c0
// FUNCTION: CARMA2_SW 0x0047f300
// FUNCTION: CARMA2_CHEAT 0x004824e0
void C2_HOOK_FASTCALL CheckKeysForMouldiness(void) {

    if (PDGetTotalTime() - gLast_poll_keys > 500) {
        ResetPollKeys();
        CyclePollKeys();
        PollKeys();
    }
}

// FUNCTION: CARMA2_HW 0x004824c0
// FUNCTION: CARMA2_SW 0x0047f600
// FUNCTION: CARMA2_CHEAT 0x004827e0
int C2_HOOK_FASTCALL EitherMouseButtonDown(void) {
    tMouse_coord prev_pos;
    int x;
    int y;
    int click_x;
    int click_y;
    int left;
    int right;

    prev_pos = gCurrent_mouse_position;
    GetMousePosition(&x, &y);
    if (prev_pos.x == x && prev_pos.y == y) {
        if (PDGetMouseClickPosition(&click_x, &click_y) && x == click_x && y == click_y) {
            return 2;
        }
    }
    PDMouseButtons(&left, &right);
    if (left || right) {
        return 1;
    }
    return 0;
}

static int C2_HOOK_FASTCALL AnyModifiersDown(void) {
    int i;

    for (i = 0; i <= 10; i++) {
        if (gKey_array[i] != 0) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00482590
// FUNCTION: CARMA2_SW 0x0047f6d0
// FUNCTION: CARMA2_CHEAT 0x004828b0
tKey_down_result C2_HOOK_FASTCALL EdgeTriggeryKey(int pKey_index, int pReset) {
    tU32 now;

    if (pReset) {
        gLast_key_down = -1;
        gLast_key_down_time = 0;
        return tKey_down_no;
    }
    CheckKeysForMouldiness();
    if (!gEdge_trigger_mode) {
        return gKey_array[pKey_index];
    }
    if (gKey_array[pKey_index] != 0) {
        now = PDGetTotalTime();
        if (pKey_index == gLast_key_down) {
            if (gModifiers_down != AnyModifiersDown()) {
                gLast_key_down = -gLast_key_down;
                gLast_key_down_time = 0;
                return tKey_down_no;
            } else if (now - gLast_key_down_time >= 300) {
                gLast_key_down_time = now;
                return tKey_down_repeat;
            } else {
                return tKey_down_still;
            }
        }
        if (pKey_index == -gLast_key_down) {
            return tKey_down_no;
        }
        if (pKey_index > 10) {
            gLast_key_down_time = now;
            gLast_key_down = pKey_index;
            gModifiers_down = AnyModifiersDown();
            return tKey_down_yes;
        } else {
            gLast_key_down_time = 0;
            gLast_key_down = -1000;
            return tKey_down_yes;
        }
    } else {
        if (pKey_index == gLast_key_down) {
            gLast_key_down_time = 0;
            gLast_key_down = -1000;
        }
        return tKey_down_no;
    }
}

// FUNCTION: CARMA2_HW 0x00482550
// FUNCTION: CARMA2_SW 0x0047f690
// FUNCTION: CARMA2_CHEAT 0x00482870
int C2_HOOK_FASTCALL PDKeyDown(int pKey_index) {
    tKey_down_result result;

    result = EdgeTriggeryKey(pKey_index, 0);
    if (!gEdge_trigger_mode || pKey_index <= 10) {
        return result != tKey_down_no;
    }
    return result == tKey_down_yes || result == tKey_down_repeat;
}

// FUNCTION: CARMA2_HW 0x004829f0
// FUNCTION: CARMA2_CHEAT 0x00482d10
int C2_HOOK_FASTCALL PDKeyDown3(int pIndex) {

    return gKey_array[pIndex];
}

// FUNCTION: CARMA2_HW 0x00482a00
// FUNCTION: CARMA2_SW 0x0047fb40
// FUNCTION: CARMA2_CHEAT 0x00482d20
int C2_HOOK_FASTCALL PDAnyKeyDown(void) {
    int i;

    CheckKeysForMouldiness();
    for (i = 142; i >= 0; --i) {
        if (gKey_array[i] && i != 4) {
            if (!gEdge_trigger_mode) {
                return i;
            }
            switch (EdgeTriggeryKey(i, 0)) {
                case tKey_down_no:
                case tKey_down_still:
                    return -1;
                case tKey_down_yes:
                case tKey_down_repeat:
                    return i;
            }
        }
    }
    if (gEdge_trigger_mode) {
        EdgeTriggeryKey(0, 1);
    }
    return -1;
}

// FUNCTION: CARMA2_HW 0x00482d70
// FUNCTION: CARMA2_SW 0x0047feb0
// FUNCTION: CARMA2_CHEAT 0x00483090
int C2_HOOK_FASTCALL AnyKeyDown(void) {
    int the_key;

    the_key = PDAnyKeyDown();
    return (the_key != -1 && the_key != 4) || EitherMouseButtonDown();
}

// FUNCTION: CARMA2_HW 0x00482f10
// FUNCTION: CARMA2_SW 0x00480050
// FUNCTION: CARMA2_CHEAT 0x00483230
tU32* C2_HOOK_FASTCALL KevKeyService(void) {
    // GLOBAL: CARMA2_HW 0x00657210
    // GLOBAL: CARMA2_SW 0x00651bc8
    // GLOBAL: CARMA2_CHEAT 0x0065daa0
    static tU32 last_key = -1;
    // GLOBAL: CARMA2_HW 0x00657214
    // GLOBAL: CARMA2_SW 0x00651bcc
    // GLOBAL: CARMA2_CHEAT 0x0065daa4
    static tU32 last_single_key = -1;
    // GLOBAL: CARMA2_HW 0x0068be8c
    // GLOBAL: CARMA2_SW 0x00685ed4
    // GLOBAL: CARMA2_CHEAT 0x0069372c
    static tU32 last_time;
    // GLOBAL: CARMA2_HW 0x0068c1d4
    // GLOBAL: CARMA2_SW 0x0068621c
    // GLOBAL: CARMA2_CHEAT 0x00693a74
    static tU32 sum;
    // GLOBAL: CARMA2_HW 0x0068c1d8
    // GLOBAL: CARMA2_SW 0x00686220
    // GLOBAL: CARMA2_CHEAT 0x00693a78
    static tU32 code;
    // GLOBAL: CARMA2_HW 0x0068c1dc
    // GLOBAL: CARMA2_SW 0x00686224
    // GLOBAL: CARMA2_CHEAT 0x00693a7c
    static tU32 code2;
    // GLOBAL: CARMA2_HW 0x0068c1e0
    // GLOBAL: CARMA2_SW 0x00686228
    // GLOBAL: CARMA2_CHEAT 0x00693a80
    static tU32 return_val[2];
    tU32 keys;

    return_val[0] = 0;
    return_val[1] = 0;
    keys = gKeys_pressed;
    if (keys >= 0x6b) {
        if (keys > 0x6b00 || (last_single_key != (keys & 0xff) && last_single_key != keys >> 8)) {
            sum = 0;
            code = 0;
            return return_val;
        }
        if (last_single_key == (keys & 0xff)) {
            keys = keys >> 8;
        } else if (last_single_key == keys >> 8) {
            keys = keys & 0xff;
        } else {
            sum = 0;
            code = 0;
            return return_val;
        }
    } else {
        last_single_key = keys;
    }
    if (keys != last_key && keys > 0) {
        sum += keys;
        code += keys << 11;
        code = (code >> 17) + (code << 4);
        code2 = keys * keys + (code2 << 3) + (code2 >> 29);
        last_time = PDGetTotalTime();
    } else if (PDGetTotalTime() > last_time + 1000) {
        return_val[0] = (sum << 21) + (code >> 11);
        return_val[1] = code2;
        code = 0;
        code2 = 0;
        sum = 0;
    }
    last_key = keys;
    return return_val;
}

// FUNCTION: CARMA2_HW 0x00483040
// FUNCTION: CARMA2_SW 0x00480180
// FUNCTION: CARMA2_CHEAT 0x00483360
int C2_HOOK_FASTCALL KeyIsDown(int pKey_index) {
    int i;

    CheckKeysForMouldiness();
    if (pKey_index == -2) {
        return 1;
    } else if (pKey_index == -1) {
        for (i = 0; i < REC2_ASIZE(gGo_ahead_keys); i++) {
            if (gKey_array[gGo_ahead_keys[i]]) {
                return 1;
            }
        }
        return 0;
    } else {
        return gKey_array[gKey_mapping[pKey_index]];
    }
}

// FUNCTION: CARMA2_HW 0x004833a0
// FUNCTION: CARMA2_SW 0x004804e0
// FUNCTION: CARMA2_CHEAT 0x004836c0
int C2_HOOK_FASTCALL KeyIsDownNoMouldiness(int pKey_index) {

    return gKey_array[gKey_mapping[pKey_index]];
}

// FUNCTION: CARMA2_HW 0x004833b0
// FUNCTION: CARMA2_SW 0x004804f0
// FUNCTION: CARMA2_CHEAT 0x004836d0
void C2_HOOK_FASTCALL WaitForNoKeys(void) {

    do {
        CheckQuit();
    } while (AnyKeyDown() || EitherMouseButtonDown());
    CheckQuit();
}

#ifdef REC2_MATCHING
#pragma auto_inline(off)
#endif

// FUNCTION: CARMA2_HW 0x00483c10
// FUNCTION: CARMA2_SW 0x00480d50
// FUNCTION: CARMA2_CHEAT 0x00483f30
void C2_HOOK_FASTCALL GetMousePosition(int *pX, int *pY) {

    PDGetMousePosition(pX, pY);
    if (*pX < 0) {
        *pX = 0;
    } else if (*pX > gGraf_specs[gGraf_spec_index].total_width) {
        *pX = gGraf_specs[gGraf_spec_index].total_width;
    }
    if (*pY < 0) {
        *pY = 0;
    } else if (*pY > gGraf_specs[gGraf_spec_index].total_height) {
        *pY = gGraf_specs[gGraf_spec_index].total_height;
    }
    gCurrent_mouse_position.x = *pX;
    gCurrent_mouse_position.y = *pY;
}

#ifdef REC2_MATCHING
#pragma auto_inline(on)
#endif

// FUNCTION: CARMA2_HW 0x00483c90
// FUNCTION: CARMA2_SW 0x00480dd0
// FUNCTION: CARMA2_CHEAT 0x00483fb0
void C2_HOOK_FASTCALL InitRollingLetters(void) {
    int i;

    C2_HOOK_BUG_ON(sizeof(tRolling_letter) != 0x38);
    C2_HOOK_BUG_ON(NBR_ROLLING_LETTERS != 500);
    C2_HOOK_BUG_ON(NBR_ROLLING_LETTERS * sizeof(tRolling_letter) != 28000);

    gLast_roll = 0;
    gCurrent_cursor = -1;
    gRolling_letters = BrMemAllocate(NBR_ROLLING_LETTERS * sizeof(tRolling_letter), kMem_misc);
    for (i = 0; i < NBR_ROLLING_LETTERS; i++) {
        gRolling_letters[i].number_of_letters = -1;
    }
}

// FUNCTION: CARMA2_HW 0x00483ce0
// FUNCTION: CARMA2_SW 0x00480e20
// FUNCTION: CARMA2_CHEAT 0x00484000
void C2_HOOK_FASTCALL EndRollingLetters(void) {

    BrMemFree(gRolling_letters);
}

// FUNCTION: CARMA2_HW 0x00483cf0
// FUNCTION: CARMA2_SW 0x00480e30
// FUNCTION: CARMA2_CHEAT 0x00484010
int C2_HOOK_FASTCALL AddRollingLetter(char pChar, int pX, int pY, tRolling_type rolling_type) {
    tRolling_letter* let;
    int i;

    for (let = gRolling_letters, i = 0; i < NBR_ROLLING_LETTERS; i++, let++) {
        if (let->number_of_letters < 0) {
            let->rolling_type = rolling_type;
            let->x_coord = pX;
            let->y_coord = pY;
            if (rolling_type == eRT_looping_random) {
                let->number_of_letters = 9;
            } else if (rolling_type == eRT_looping_single) {
                let->number_of_letters = 2;
            } else {
                let->number_of_letters = IRandomBetween(3, 9);
            }
            let->current_offset = (float)(let->number_of_letters * gCurrent_graf_data->save_slot_letter_height);
            for (i = let->number_of_letters - 1; i > (rolling_type != eRT_looping_random ? 0 : -1); i--) {
                if (rolling_type != eRT_numeric) {
                    let->letters[i] = IRandomBetween('A', 'Z' + 1);
                } else {
                    let->letters[i] = (tS8)pChar;
                }
            }
            if (rolling_type != eRT_looping_random) {
                let->letters[0] = (tS8)pChar;
            }
            return i;
        }
    }
    return -1;
}

// FUNCTION: CARMA2_HW 0x00483dd0
// FUNCTION: CARMA2_SW 0x00480f10
// FUNCTION: CARMA2_CHEAT 0x004840f0
void C2_HOOK_FASTCALL AddRollingString(char* pStr, int pX, int pY, tRolling_type pRolling_type) {
    int i;

    for (i = 0; (size_t)i < strlen(pStr); i++) {
        AddRollingLetter(pStr[i], pX + gCurrent_graf_data->rolling_letter_x_pitch * i, pY, pRolling_type);
    }
}

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x00483e90
void C2_HOOK_FASTCALL FUN_00483e90(void) {
    /* Unused */
}
#endif

// FUNCTION: CARMA2_HW 0x00483fd0
void C2_HOOK_FASTCALL BlankSlot(int pIndex, int pName_length, int pVisible_length) {
    int i;

    gVisible_length = pVisible_length;
    for (i = 0; i < pName_length; i++) {
        ChangeCharTo(pIndex, i, ' ');
    }
}

// FUNCTION: CARMA2_HW 0x00484000
// FUNCTION: CARMA2_SW 0x00481140
// FUNCTION: CARMA2_CHEAT 0x00484320
int C2_HOOK_FASTCALL ChangeCharTo(int pSlot_index, int pChar_index, char pNew_char) {
    int x_coord;
    int y_coord;
    int i;
    tRolling_letter* let;
    tRolling_type new_type;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tGraf_data, save_slot_letter_height, 0x24);
    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(tGraf_data, rolling_letter_x_pitch, 0x10);

    if (pChar_index >= gVisible_length || pChar_index < 0) {
        return -1;
    }
    y_coord = gLetter_y_coords[pSlot_index];
    x_coord = gLetter_x_coords[pSlot_index] + pChar_index * gCurrent_graf_data->rolling_letter_x_pitch;
    if (pNew_char == ROLLING_LETTER_LOOP_RANDOM) {
        new_type = eRT_looping_random;
    } else if (pNew_char >= '0' && pNew_char <= '9') {
        new_type = eRT_numeric;
    } else {
        new_type = eRT_alpha;
    }
    for (let = gRolling_letters, i = 0; i < NBR_ROLLING_LETTERS; i++, let++) {
        if (let->number_of_letters >= 0 && x_coord == let->x_coord && y_coord == let->y_coord) {
            if (pNew_char != ROLLING_LETTER_LOOP_RANDOM) {
                let->letters[0] = (tS8)pNew_char;
            }
            if (pNew_char == ' ') {
                let->letters[0] = ' ';
            }
            let->current_offset = (float)(gCurrent_graf_data->save_slot_letter_height * let->number_of_letters);
            let->rolling_type = new_type;
            return i;
        }
    }
    return AddRollingLetter(pNew_char, x_coord, y_coord, new_type);
}

// FUNCTION: CARMA2_HW 0x004840d0
// FUNCTION: CARMA2_SW 0x00481210
void C2_HOOK_FASTCALL StopTyping(int pSlot_index) {
    int i;

    for (i = 0; i < gThe_length; i++) {
        ChangeCharTo(pSlot_index, i, (char)((size_t)i < strlen(gCurrent_typing) ? gCurrent_typing[i] : ' '));
    }
}

// FUNCTION: CARMA2_HW 0x00484120
// FUNCTION: CARMA2_SW 0x00481260
// FUNCTION: CARMA2_CHEAT 0x00484440
void C2_HOOK_FASTCALL RevertTyping(int pSlot_index, char* pRevert_str) {
    int i;

    for (i = 0; i < gThe_length; i++) {
        ChangeCharTo(pSlot_index, i, (char)((size_t)i < strlen(pRevert_str) ? pRevert_str[i] : ' '));
    }
}

// FUNCTION: CARMA2_HW 0x00484170
void C2_HOOK_FASTCALL StartTyping(int pSlot_index, char* pText, int pVisible_length) {

    gThe_length = pVisible_length;
    strcpy(gCurrent_typing, pText);
    gCurrent_position = (int)strlen(gCurrent_typing);
    gVisible_length = pVisible_length;
    gCurrent_cursor = ChangeCharTo(pSlot_index, gCurrent_position, ROLLING_LETTER_LOOP_RANDOM);
}

// FUNCTION: CARMA2_HW 0x00484510
// FUNCTION: CARMA2_SW 0x00481650
void C2_HOOK_FASTCALL SetSlotXY(int pSlot_index, int pX_coord, int pY_coord) {
    gLetter_x_coords[pSlot_index] = pX_coord;
    gLetter_y_coords[pSlot_index] = pY_coord;
}

// FUNCTION: CARMA2_HW 0x00484530
// FUNCTION: CARMA2_SW 0x00481670
void C2_HOOK_FASTCALL GetTypedName(char* pDestn, int pMax_length) {

    if (strlen(gCurrent_typing) > (size_t)pMax_length) {
        memcpy(pDestn, gCurrent_typing, pMax_length);
        pDestn[pMax_length] = '\0';
    } else {
        strcpy(pDestn, gCurrent_typing);
    }
}

// FUNCTION: CARMA2_HW 0x00484590
// FUNCTION: CARMA2_SW 0x004816d0
void C2_HOOK_FASTCALL KillCursor(int pSlot_index) {
    int x_coord;
    int y_coord;
    int j;
    tRolling_letter* let;

    if (gCurrent_position < gVisible_length && gCurrent_position >= 0) {
        y_coord = gLetter_y_coords[pSlot_index];
        x_coord = gCurrent_graf_data->rolling_letter_x_pitch * gCurrent_position + gLetter_x_coords[pSlot_index];
        for (let = gRolling_letters, j = 0; j < NBR_ROLLING_LETTERS; j++, let++) {
            if (let->number_of_letters >= 0 && x_coord == let->x_coord && y_coord == let->y_coord) {
                gRolling_letters[j].number_of_letters = -1;
                break;
            }
        }
    }
}

// FUNCTION: CARMA2_HW 0x00484600
// FUNCTION: CARMA2_SW 0x00481740
// FUNCTION: CARMA2_CHEAT 0x00484920
void C2_HOOK_FASTCALL EdgeTriggerModeOn(void) {

    gEdge_trigger_mode = 1;
}


// FUNCTION: CARMA2_HW 0x00484610
// FUNCTION: CARMA2_SW 0x00481750
// FUNCTION: CARMA2_CHEAT 0x00484930
void C2_HOOK_FASTCALL EdgeTriggerModeOff(void) {

    gEdge_trigger_mode = 0;
}

