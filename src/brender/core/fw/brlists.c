/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "brlists.h"

#include <stdio.h>

#include <assert.h>

// FUNCTION: CARMA2_HW 0x00529960
// FUNCTION: CARMA2_SW 0x005244d0
// FUNCTION: CARMA2_CHEAT 0x0052f550
void C2_HOOK_CDECL BrNewList(br_list* list) {

    list->head = (br_node*)&list->_null;
    list->_null = NULL;
    list->tail = (br_node*)list;
}

// FUNCTION: CARMA2_HW 0x00529980
// FUNCTION: CARMA2_SW 0x005244f0
// FUNCTION: CARMA2_CHEAT 0x0052f570
void C2_HOOK_CDECL BrAddHead(br_list* list, br_node* node) {

    assert(node != NULL);
    assert(list != NULL);
    assert(list->head != NULL);

    node->prev = (br_node*)list;
    node->next = list->head;
    node->next->prev = node;
    list->head = node;
}

// FUNCTION: CARMA2_HW 0x005299a0
// FUNCTION: CARMA2_SW 0x00524510
// FUNCTION: CARMA2_CHEAT 0x0052f590
void C2_HOOK_CDECL BrAddTail(br_list* list, br_node* node) {
    node->next = (struct br_node *)&(list->_null);
    node->prev = list->tail;
    node->prev->next = node;
    list->tail = node;
}

// FUNCTION: CARMA2_HW 0x005299c0
// FUNCTION: CARMA2_SW 0x00524530
// FUNCTION: CARMA2_CHEAT 0x0052f5b0
br_node* C2_HOOK_CDECL BrRemHead(br_list* list) {
    br_node* n;

    n = list->head;
    if (n == (br_node*)&list->_null) {
        return NULL;
    }
    list->head = n->next;
#ifdef BRENDER_FIX_BUGS
    n->next->prev = (br_node*)&list->head;
#endif
    return n;
}

// FUNCTION: CARMA2_HW 0x005299e0
// FUNCTION: CARMA2_SW 0x00524550
// FUNCTION: CARMA2_CHEAT 0x0052f5d0
br_node* C2_HOOK_CDECL BrRemTail(br_list* list) {
    br_node* n;

    n = list->tail;
    if (n == (br_node*)&list->head) {
        return NULL;
    }
    list->tail = n->prev;
#ifdef BRENDER_FIX_BUGS
    n->prev->next = (br_node*)&list->_null;
#endif
    return n;
}

// FUNCTION: CARMA2_HW 0x00529a00
// FUNCTION: CARMA2_SW 0x00524570
// FUNCTION: CARMA2_CHEAT 0x0052f5f0
void C2_HOOK_CDECL BrInsert(br_list* list, br_node* here, br_node* node) {
    br_node* next;

    next = here->next;
    node->prev = here;
    node->next = next;
    here->next->prev = node;
    here->next = node;
}

// FUNCTION: CARMA2_HW 0x00529a20
// FUNCTION: CARMA2_SW 0x00524590
// FUNCTION: CARMA2_CHEAT 0x0052f610
br_node* C2_HOOK_CDECL BrRemove(br_node* node) {

    node->next->prev = node->prev;
    node->prev->next = node->next;
    return node;
}

// FUNCTION: CARMA2_HW 0x00529a40
// FUNCTION: CARMA2_SW 0x005245b0
// FUNCTION: CARMA2_CHEAT 0x0052f630
void C2_HOOK_CDECL BrSimpleNewList(br_simple_list* list) {

    list->head = NULL;
}

// FUNCTION: CARMA2_HW 0x00529a50
// FUNCTION: CARMA2_SW 0x005245c0
// FUNCTION: CARMA2_CHEAT 0x0052f640
void C2_HOOK_CDECL BrSimpleAddHead(br_simple_list* list, br_simple_node* node) {

    node->next = list->head;
    node->prev = &list->head;

    if(node->next)
        node->next->prev = & node->next;

    list->head = node;
}

// FUNCTION: CARMA2_HW 0x00529a70
// FUNCTION: CARMA2_SW 0x005245e0
// FUNCTION: CARMA2_CHEAT 0x0052f660
br_simple_node* C2_HOOK_CDECL BrSimpleRemHead(br_simple_list* list) {
    br_simple_node* node;

    node = list->head;
    if (node != NULL) {
        BrSimpleRemove(node);
    }
    return node;
}

// FUNCTION: CARMA2_HW 0x00529aa0
// FUNCTION: CARMA2_SW 0x00524610
// FUNCTION: CARMA2_CHEAT 0x0052f690
void C2_HOOK_CDECL BrSimpleInsert(br_simple_list* list, br_simple_node* here, br_simple_node* node) {

    node->next = here->next;
    node->prev = &here->next;
    if (node->next != NULL) {
        node->next->prev = &node->next;
    }
    here->next = node;
}

// FUNCTION: CARMA2_HW 0x00529ac0
// FUNCTION: CARMA2_SW 0x00524630
// FUNCTION: CARMA2_CHEAT 0x0052f6b0
br_simple_node* C2_HOOK_CDECL BrSimpleRemove(br_simple_node* node) {

    *node->prev = node->next;
    if (node->next != NULL) {
        node->next->prev = node->prev;
    }
    node->prev = NULL;
    node->next = NULL;
    return node;
}
