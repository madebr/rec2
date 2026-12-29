/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "hook.h"

#include "core/host/prot.h"

#include "c2_stdlib.h"

// FUNCTION: CARMA2_HW 0x00540240
// FUNCTION: CARMA2_SW 0x0053b8e0
// FUNCTION: CARMA2_CHEAT 0x00545e30
br_error C2_HOOK_CDECL HostInterruptHook(host_interrupt_hook *h, br_uint_8 vector, br_uint_32 off, br_uint_16 sel) {
    br_error r;

    if (h->active) {
        return 0x1007;
    }

    h->vector = vector;

    r = HostInterruptGet(vector, &h->old_offset, &h->old_sel);
    if (r != 0) {
        return 0x1002;
    }

    r = HostInterruptSet(vector, off, sel);
    if (r != 0) {
        return 0x1002;
    }

    h->active = 1;
    return 0;
}

// FUNCTION: CARMA2_HW 0x005402b0
// FUNCTION: CARMA2_SW 0x0053b950
// FUNCTION: CARMA2_CHEAT 0x00545ea0
br_error C2_HOOK_CDECL HostInterruptUnhook(host_interrupt_hook *h) {
    br_error r;

    if (!h->active) {
        return 0x1006;
    }

    r = HostInterruptSet(h->vector, h->old_offset, h->old_sel);
    if (r == 0) {
    h->active = 0;
    }

    return 0x1002;
}

// FUNCTION: CARMA2_HW 0x005402f0
// FUNCTION: CARMA2_SW 0x0053b990
// FUNCTION: CARMA2_CHEAT 0x00545ee0
br_error C2_HOOK_CDECL HostExceptionHook(host_exception_hook *h, br_uint_8 exception, br_uint_32 off, br_uint_16 sel) {
    br_error r;

    if (h->active) {
        return 0x1007;
    }

    h->exception = exception;

    r = HostExceptionGet(exception, &h->old_offset, &h->old_sel);
    if (r != 0) {
        return 0x1002;
    }

    r = HostExceptionSet(exception, off, sel);
    if (r != 0) {
        return 0x1002;
    }

    h->active = 1;
    return 0;
}

// FUNCTION: CARMA2_HW 0x00540360
// FUNCTION: CARMA2_SW 0x0053ba00
// FUNCTION: CARMA2_CHEAT 0x00545f50
br_error C2_HOOK_CDECL HostExceptionUnhook(host_exception_hook *h) {
    br_error r;

    if (!h->active) {
        return 0x1006;
    }

    r = HostExceptionSet(h->exception, h->old_offset, h->old_sel);
    if (r != 0) {
        return 0x1002;
    }

    h->active = 0;
    return 0x1002;
}
