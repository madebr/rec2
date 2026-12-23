/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "assocarr.h"

#include "fwsetup.h"
#include "mem.h"
#include "resource.h"
#include "token.h"

#include "core/std/brstdlib.h"

#include "c2_stdlib.h"

// FUNCTION: CARMA2_HW 0x00531500
// FUNCTION: CARMA2_SW 0x0052cba0
// FUNCTION: CARMA2_CHEAT 0x005370f0
br_associative_array* C2_HOOK_CDECL BrAssociativeArrayAllocate(void) {
    br_associative_array* pArray;

    pArray = BrResAllocate(fw.res, sizeof(br_associative_array), BR_MEMORY_SCRATCH);
    if (pArray == NULL) {
        return NULL;
    }
    pArray->tv = BrResAllocate(pArray, 10 * sizeof(br_token_value), BR_MEMORY_SCRATCH);
    if (pArray->tv == NULL) {
        return NULL;
    }
    pArray->max_elements = 10;
    pArray->num_elements = 0;
    return pArray;
}

br_error C2_HOOK_CDECL Set_Associative_Array_Value(br_associative_array* pArray, int index, br_value v) {

    switch (BrTokenType(pArray->tv[index].t)) {
    case BRT_STRING:
        if (pArray->tv[index].v.str != NULL) {
            BrResFree(pArray->tv[index].v.str);
        }
        if (v.str != NULL) {
            pArray->tv[index].v.str = BrResStrDup(pArray, v.str);
        } else {
            pArray->tv[index].v.str = NULL;
        }
        break;
    default:
        pArray->tv[index].v = v;
        break;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x00531540
// FUNCTION: CARMA2_SW 0x0052cbe0
// FUNCTION: CARMA2_CHEAT 0x00537130
br_error C2_HOOK_STDCALL BrAssociativeArraySetEntry(br_associative_array* pArray, br_token t, br_value v) {
    br_uint_16 i = 0;
    br_token_value* temp;

    for (i = 0; i < pArray->num_elements; i++) {
        if (pArray->tv[i].t == t) {
            Set_Associative_Array_Value(pArray, i, v);
            return 0;
        }
    }

    if (pArray->num_elements < pArray->max_elements) {
        pArray->tv[pArray->num_elements].t = t;
        pArray->tv[pArray->num_elements].v.u32 = 0;

        Set_Associative_Array_Value(pArray, pArray->num_elements++, v);

        return 0;
    }

    temp = BrResAllocate(pArray, sizeof(br_token_value) * (pArray->max_elements + 10), BR_MEMORY_APPLICATION);

    BrMemCpy(temp, pArray->tv, pArray->max_elements * sizeof(br_token_value));
    BrMemFree(pArray->tv);
    pArray->tv = temp;
    temp = NULL;

    if (pArray->tv == NULL) {
        return 0x1002;
    }

    pArray->max_elements += 10;

    pArray->tv[pArray->num_elements].t = t;
    pArray->tv[pArray->num_elements].v.u32 = 0;

    Set_Associative_Array_Value(pArray, pArray->num_elements++, v);

    return 0;
}

// FUNCTION: CARMA2_HW 0x00531750
// FUNCTION: CARMA2_SW 0x0052cdf0
br_error C2_HOOK_STDCALL BrAssociativeArrayRemoveEntry(br_associative_array* pArray, br_token t) {
    br_uint_16 i;
    br_boolean bFound;

    bFound = 0;
    for (i = 0; i < pArray->num_elements; i++) {
        if (pArray->tv[i].t == t) {
            bFound = 1;
            break;
        }
    }
    if (!bFound) {
        return 0x1002;
    }
    if (BrTokenType(t) == BRT_STRING && pArray->tv[i].v.str != NULL) {
        BrResFree(pArray->tv[i].v.str);
    }
    for (; i < pArray->num_elements - 1; i++) {
        BrMemCpy(&pArray->tv[i], &pArray->tv[i + 1], sizeof(br_token_value));
    }
    pArray->num_elements -= 1;
    return 0; // BRE_OK
}

// FUNCTION: CARMA2_HW 0x00531810
// FUNCTION: CARMA2_SW 0x0052ceb0
// FUNCTION: CARMA2_CHEAT 0x00537400
br_error C2_HOOK_STDCALL BrAssociativeArrayQuery(br_associative_array* pArray, br_token t, br_value* pValue) {
    br_uint_16 i;

    for (i = 0; i < pArray->num_elements; i++) {
        if (pArray->tv[i].t == t) {
            *pValue = pArray->tv[i].v;
            return 0;
        }
    }
    return 0x1002;
}
