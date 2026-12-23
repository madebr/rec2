/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "objectc.h"

#include "brender/brender.h"

#include "brlists.h"
#include "../std/brstdlib.h"
#include "fwsetup.h"
#include "pattern.h"
#include "tokenval.h"

// FUNCTION: CARMA2_HW 0x0052d190
// FUNCTION: CARMA2_SW 0x00528830
// FUNCTION: CARMA2_CHEAT 0x00532d80
void* C2_HOOK_CDECL BrObjectListAllocate(void* res) {
    object_list* hl;

    hl = BrResAllocate(res, sizeof(object_list), BR_MEMORY_OBJECT_LIST);
    BrSimpleNewList(&hl->l);
    return hl;
}

// FUNCTION: CARMA2_HW 0x0052d1c0
// FUNCTION: CARMA2_SW 0x00528860
// FUNCTION: CARMA2_CHEAT 0x00532db0
br_error C2_HOOK_CDECL _M_br_object_container_addFront(br_object_container* self, br_object* ph) {

    object_list* hl;
    object_list_entry* he;

    C2_HOOK_STATIC_ASSERT_STRUCT_OFFSET(br_object_container_dispatch, _listQuery, 0x44);
    C2_HOOK_BUG_ON(sizeof(object_list_entry) != 0xc);

    hl = self->dispatch->_listQuery(self);
    if (hl == NULL) {
        return 0x1002;
    }
    he = BrResAllocate(hl, sizeof(object_list_entry), BR_MEMORY_OBJECT_LIST_ENTRY);
    if (he == NULL) {
        return 0x1003;
    }
    he->h = ph;
    BrSimpleAddHead(&hl->l, &he->n);
    return 0;
}

// FUNCTION: CARMA2_HW 0x0052d210
// FUNCTION: CARMA2_SW 0x005288b0
// FUNCTION: CARMA2_CHEAT 0x00532e00
br_error C2_HOOK_CDECL _M_br_object_container_remove(br_object_container* self, br_object* h) {
    object_list* hl;
    object_list_entry* he;

    hl = self->dispatch->_listQuery(self);
    if (hl == NULL) {
        return 0x1002;
    }
    for (he = (object_list_entry*)hl->l.head; he != NULL; he = (object_list_entry*)he->n.next) {
        if (he->h == h) {
            break;
        }
    }
    if (he == NULL || he->h != h) {
        return 0x1002;
    }
    BrSimpleRemove(&he->n);
    BrResFree(he);
    return 0;
}

// FUNCTION: CARMA2_HW 0x0052d260
// FUNCTION: CARMA2_SW 0x00528900
// FUNCTION: CARMA2_CHEAT 0x00532e50
br_error C2_HOOK_CDECL _M_br_object_container_removeFront(br_object_container* self, br_object** ph) {
    object_list* hl;
    object_list_entry* he;

    hl = self->dispatch->_listQuery(self);
    if (hl == NULL) {
        return 0x1002;
    }
    he = (object_list_entry*)BrSimpleRemHead(&hl->l);
    if (he == NULL) {
        *ph = NULL;
        return 0x1002;
    }
    *ph = he->h;
    BrResFree(he);
    return 0;
}

// FUNCTION: CARMA2_HW 0x0052d2b0
// FUNCTION: CARMA2_SW 0x00528950
// FUNCTION: CARMA2_CHEAT 0x00532ea0
br_error C2_HOOK_CDECL _M_br_object_container_find(br_object_container* self, br_object** ph, br_token type, const char* pattern, br_token_value* tv) {
    object_list* hl;
    object_list_entry* he;
    void* tvarg;
    br_error r = 0x1002;

    hl = self->dispatch->_listQuery(self);
    if (hl == NULL) {
        return 0x1002;
    }
#ifdef BRENDER_FIX_BUGS
    tvarg = NULL;
#endif
    if (tv != NULL) {
        tvarg = self->dispatch->_tokensMatchBegin(self, type, tv);
    }
    for (he = (object_list_entry*)hl->l.head; he != NULL; he = (object_list_entry*)he->n.next) {


        if ((type == BR_NULL_TOKEN || type == he->h->dispatch->_type(he->h))
                    && BrNamePatternMatch(pattern, he->h->dispatch->_identifier(he->h))) {
            if (tv != NULL && !self->dispatch->_tokensMatch(self, he->h, tvarg)) {
                continue;
            }
            *ph = he->h;
            r = 0;
        }
    }
    if (tv != NULL) {
        self->dispatch->_tokensMatchEnd(self, tvarg);
    }
    return r;
}

// FUNCTION: CARMA2_HW 0x0052d390
// FUNCTION: CARMA2_SW 0x00528a30
// FUNCTION: CARMA2_CHEAT 0x00532f80
br_error C2_HOOK_CDECL _M_br_object_container_findMany(br_object_container* self, br_object** objects, br_int_32 max_objects, br_int_32* num_objects, br_token type, const char* pattern, br_token_value* tv) {
    object_list* hl;
    object_list_entry* he;
    void* tvarg;
    int n = 0;

    hl = self->dispatch->_listQuery(self);
    if (hl == NULL) {
        return 0x1002;
    }
#ifdef BRENDER_FIX_BUGS
    tvarg = NULL;
#endif
    if (tv != NULL) {
        tvarg = self->dispatch->_tokensMatchBegin(self, type, tv);
    }
    for (he = (object_list_entry*)hl->l.head; he != NULL; he = (object_list_entry*)he->n.next) {
        if ((type == BR_NULL_TOKEN || type == he->h->dispatch->_type(he->h))
                && BrNamePatternMatch(pattern, he->h->dispatch->_identifier(he->h))) {
            if (tv != NULL && !self->dispatch->_tokensMatch(self, he->h, tvarg)) {
                continue;
            }
            if (n < max_objects) {
                *objects++ = he->h;
            }
            n++;
        }
    }
    if (tv != NULL) {
        self->dispatch->_tokensMatchEnd(self, tvarg);
    }
    *num_objects = n;
    if (n <= max_objects) {
        return 0;
    } else {
        return 0x1004;
    }
}

// FUNCTION: CARMA2_HW 0x0052d490
// FUNCTION: CARMA2_SW 0x00528b30
// FUNCTION: CARMA2_CHEAT 0x00533080
br_error C2_HOOK_CDECL _M_br_object_container_count(br_object_container* self, br_uint_32* pcount, br_token type, const char* pattern, br_token_value* tv) {
    object_list* hl;
    object_list_entry* he;
    void* tvarg;
    int n = 0;

    hl = self->dispatch->_listQuery(self);
    if (hl == NULL) {
        return 0x1002;
    }
#ifdef BRENDER_FIX_BUGS
    tvarg = NULL;
#endif
    if (tv != NULL) {
        tvarg = self->dispatch->_tokensMatchBegin(self, type, tv);
    }
    n = 0;
    for (he = (object_list_entry*)hl->l.head; he != NULL; he = (object_list_entry*)he->n.next) {
        if ((type == BR_NULL_TOKEN || type == he->h->dispatch->_type(he->h))
                && BrNamePatternMatch(pattern, he->h->dispatch->_identifier(he->h))) {
            if (tv != NULL && !self->dispatch->_tokensMatch(self, he->h, tvarg)) {
                continue;
            }
            n++;
        }
    }
    if (tv != NULL) {
        self->dispatch->_tokensMatchEnd(self, tvarg);
    }
    *pcount = n;
    return 0;
}

// FUNCTION: CARMA2_HW 0x0052d560
// FUNCTION: CARMA2_SW 0x00528c00
// FUNCTION: CARMA2_CHEAT 0x00533150
void* C2_HOOK_CDECL _M_br_object_container_tokensMatchBegin(br_object_container* self, br_token t, br_token_value* tv) {
    token_match* tm;
    br_int_32 i;

    C2_HOOK_BUG_ON(sizeof(token_match) != 20);

    if (tv == NULL) {
        return 0;
    }
    tm = BrResAllocate(fw.res, sizeof(token_match), BR_MEMORY_APPLICATION);
    tm->original = tv;
    for (i = 0; tv[i].t != BR_NULL_TOKEN; i++) {
    }
    tm->n = i + 1;
    tm->query = BrResAllocate(tm, tm->n * sizeof(br_token_value), BR_MEMORY_APPLICATION);
    BrMemCpy(tm->query, tv, i * sizeof(br_token_value));
    return tm;
}

// FUNCTION: CARMA2_HW 0x0052d5e0
// FUNCTION: CARMA2_SW 0x00528c80
// FUNCTION: CARMA2_CHEAT 0x005331d0
br_boolean C2_HOOK_CDECL _M_br_object_container_tokensMatch(br_object_container* self, br_object* h, void* arg) {
    token_match* tm;
    br_size_t s;
    br_int_32 n;

    tm = arg;
    if (arg == NULL) {
        return 1;
    }
    h->dispatch->_queryManySize(h, &s, tm->query);
    if (s > tm->extra_size) {
        if (tm->extra != NULL) {
            BrResFree(tm->extra);
        }
        tm->extra = BrResAllocate(tm, s, BR_MEMORY_APPLICATION);
        tm->extra_size = s;
    }
    h->dispatch->_queryMany(h, tm->query, tm->extra, tm->extra_size, &n);
    return BrTokenValueCompare(tm->original, tm->query);
}

// FUNCTION: CARMA2_HW 0x0052d670
// FUNCTION: CARMA2_SW 0x00528d10
// FUNCTION: CARMA2_CHEAT 0x00533260
void C2_HOOK_CDECL _M_br_object_container_tokensMatchEnd(br_object_container* self, void* arg) {

    if (arg != NULL) {
        BrResFree(arg);
    }
}

// FUNCTION: CARMA2_HW 0x0052d690
// FUNCTION: CARMA2_SW 0x00528d30
// FUNCTION: CARMA2_CHEAT 0x00533280
br_error C2_HOOK_CDECL BrObjectContainerFree(br_object_container* self, br_token type, const char* pattern, br_token_value* tv) {
    br_error r;
    br_object** handles;
    br_uint_32 count;
    br_int_32 n;
    br_int_32 i;

    r = self->dispatch->_count(self, &count, type, pattern, tv);
    if (r != 0) {
        return r;
    }
    if (count == 0) {
        return 0;
    }
    handles = BrMemAllocate(count * sizeof(br_object*), BR_MEMORY_DRIVER);
    self->dispatch->_findMany(self, handles, count, &n, type, pattern, tv);
    for (i = 0; i < n; i++) {
        self->dispatch->_remove(self, handles[i]);
        handles[i]->dispatch->_free(handles[i]);
    }
    BrMemFree(handles);
    return 0;
}
