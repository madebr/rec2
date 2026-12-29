/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "farmem.h"

#include "c2_stdlib.h"

// Win32 uses protected mode. No need to support segmented memory.


#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x005403a0
// FUNCTION: CARMA2_SW 0x0053ba40
// FUNCTION: CARMA2_CHEAT 0x00545f90
C2_MATCHING_NAKED void C2_HOOK_CDECL HostFarBlockWrite(br_uint_32 offset, br_uint_16 sel, void *block, br_uint_32 count) {
    __asm {
        push ebp
        mov ebp, esp
        push es
        push esi
        push edi
        les edi, fword ptr [ebp+8]
        mov esi, [ebp+0x10]
        mov ecx, [ebp+0x14]
        shr ecx, 1
        rep movsw
        adc ecx, ecx
        rep movsb
        pop edi
        pop esi
        pop es
        leave
        ret
    }
}
#else
void C2_HOOK_CDECL HostFarBlockWrite(br_uint_32 offset, br_uint_16 sel, void *block, br_uint_32 count) {
    NOT_IMPLEMENTED();
}
#endif

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x005403bd
// FUNCTION: CARMA2_SW 0x0053ba5d
// FUNCTION: CARMA2_CHEAT 0x00545fad
C2_MATCHING_NAKED void C2_HOOK_CDECL HostFarBlockFill(br_uint_32 offset, br_uint_16 sel, br_uint_8 value, br_uint_32 count) {
    __asm {
        push ebp
        mov ebp, esp
        push es
        push esi
        push edi
        les edi, fword ptr [ebp+8]
        mov al, [ebp+0x10]
        mov ecx, [ebp+0x14]
        mov ah, al
        shr ecx, 1
        rep stosw
        adc ecx, ecx
        rep stosb
        pop edi
        pop esi
        pop es
        leave
        ret
    }
}
#else
void C2_HOOK_CDECL HostFarBlockFill(br_uint_32 offset, br_uint_16 sel, br_uint_8 value, br_uint_32 count) {

    NOT_IMPLEMENTED();
}
#endif

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x005403dc
// FUNCTION: CARMA2_SW 0x0053ba7c
// FUNCTION: CARMA2_CHEAT 0x00545fcc
C2_MATCHING_NAKED void C2_HOOK_CDECL HostFarBlockRead(br_uint_32 offset, br_uint_16 sel, void *block, br_uint_32 count) {
    __asm {
        push ebp
        mov ebp, esp
        push ds
        push esi
        push edi
        lds esi, fword ptr [ebp+8]
        mov edi, [ebp+0x10]
        mov ecx, [ebp+0x14]
        shr ecx, 1
        rep movsw
        adc ecx, ecx
        rep movsb
        pop edi
        pop esi
        pop ds
        leave
        ret
    }
}
#else
void C2_HOOK_CDECL HostFarBlockRead(br_uint_32 offset, br_uint_16 sel, void *block, br_uint_32 count) {
    NOT_IMPLEMENTED();
}
#endif

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x005403f9
// FUNCTION: CARMA2_SW 0x0053ba99
// FUNCTION: CARMA2_CHEAT 0x00545fe9
C2_MATCHING_NAKED br_uint_32 C2_HOOK_CDECL HostFarStringWrite(br_uint_32 offset, br_uint_16 sel, br_uint_8 *string, br_uint_32 max) {
    __asm {
        push ebp
        mov ebp, esp
        push es
        push esi
        push edi
        les edi, fword ptr [ebp+8]
        mov esi, [ebp+0x10]
        mov ecx, [ebp+0x14]
        xor eax, eax
        and ecx, ecx
        je done
    loop_top:
        mov dl, [esi]
        mov es:[edi], dl
        inc eax
        and dl, dl
        je done
        inc esi
        inc edi
        dec ecx
        jne loop_top
        mov byte ptr es:[edi-1], 0
    done:
        pop edi
        pop esi
        pop es
        leave
        ret
    }
}
#else
br_uint_32 C2_HOOK_CDECL HostFarStringWrite(br_uint_32 offset, br_uint_16 sel, br_uint_8 *string, br_uint_32 max) {
    NOT_IMPLEMENTED();
    return 0;
}
#endif

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x00540427
// FUNCTION: CARMA2_SW 0x0053bac7
// FUNCTION: CARMA2_CHEAT 0x00546017
C2_MATCHING_NAKED br_uint_32 C2_HOOK_CDECL HostFarStringRead(br_uint_32 offset, br_uint_16 sel, br_uint_8 *string, br_uint_32 max) {
    __asm {
        push ebp
        mov ebp, esp
        push es
        push esi
        push edi
        les edi, fword ptr [ebp+8]
        mov esi, [ebp+0x10]
        mov ecx, [ebp+0x14]
        xor eax, eax
        and ecx, ecx
        je done
    loop_top:
        mov dl, es:[edi]
        mov [esi], dl
        inc eax
        and dl, dl
        je done
        inc esi
        inc edi
        dec ecx
        jne loop_top
        mov byte ptr [esi-1], 0
    done:
        pop edi
        pop esi
        pop es
        leave
        ret
    }
}
#else
br_uint_32 C2_HOOK_CDECL HostFarStringRead(br_uint_32 offset, br_uint_16 sel, br_uint_8 *string, br_uint_32 max) {
    NOT_IMPLEMENTED();
    return 0;
}
#endif

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x00540454
// FUNCTION: CARMA2_SW 0x0053baf4
// FUNCTION: CARMA2_CHEAT 0x00546044
C2_MATCHING_NAKED void C2_HOOK_CDECL HostFarByteWrite(br_uint_32 offset, br_uint_16 sel, br_uint_8 value) {
    __asm {
        push ebp
        mov ebp, esp
        push ds
        lds edx, fword ptr [ebp+8]
        mov al, [ebp+0x10]
        mov [edx], al
        pop ds
        leave
        ret
    }
}
#else
void C2_HOOK_CDECL HostFarByteWrite(br_uint_32 offset, br_uint_16 sel, br_uint_8 value) {
    NOT_IMPLEMENTED();
}
#endif

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x00540463
// FUNCTION: CARMA2_SW 0x0053bb03
// FUNCTION: CARMA2_CHEAT 0x00546053
C2_MATCHING_NAKED br_uint_8 C2_HOOK_CDECL HostFarByteRead(br_uint_32 offset, br_uint_16 sel) {
    __asm {
        push ebp
        mov ebp, esp
        push ds
        lds eax, fword ptr [ebp+8]
        mov al, [eax]
        pop ds
        leave
        ret
    }
}
#else
br_uint_8 C2_HOOK_CDECL HostFarByteRead(br_uint_32 offset, br_uint_16 sel) {
    NOT_IMPLEMENTED();
    return 0;
}
#endif

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x0054046f
// FUNCTION: CARMA2_SW 0x0053bb0f
// FUNCTION: CARMA2_CHEAT 0x0054605f
C2_MATCHING_NAKED void C2_HOOK_CDECL HostFarWordWrite(br_uint_32 offset, br_uint_16 sel, br_uint_16 value) {
    __asm {
        push ebp
        mov ebp, esp
        push ds
        lds edx, fword ptr [ebp+8]
        mov ax, [ebp+0x10]
        mov [edx], ax
        pop ds
        leave
        ret
    }
}
#else
void C2_HOOK_CDECL HostFarWordWrite(br_uint_32 offset, br_uint_16 sel, br_uint_16 value) {
    NOT_IMPLEMENTED();
}
#endif

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x00540480
// FUNCTION: CARMA2_SW 0x0053bb20
// FUNCTION: CARMA2_CHEAT 0x00546070
C2_MATCHING_NAKED br_uint_16 C2_HOOK_CDECL HostFarWordRead(br_uint_32 offset, br_uint_16 sel) {
    __asm {
        push ebp
        mov ebp, esp
        push ds
        lds eax, fword ptr [ebp+8]
        mov ax, [eax]
        pop ds
        leave
        ret
    }
}
#else
br_uint_16 C2_HOOK_CDECL HostFarWordRead(br_uint_32 offset, br_uint_16 sel) {
    NOT_IMPLEMENTED();
    return 0;
}
#endif

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x0054048d
// FUNCTION: CARMA2_SW 0x0053bb2d
// FUNCTION: CARMA2_CHEAT 0x0054607d
C2_MATCHING_NAKED void C2_HOOK_CDECL HostFarDWordWrite(br_uint_32 offset, br_uint_16 sel, br_uint_32 value) {
    __asm {
        push ebp
        mov ebp, esp
        push ds
        lds edx, fword ptr [ebp+8]
        mov eax, [ebp+0x10]
        mov [edx], eax
        pop ds
        leave
        ret
    }
}
#else
void C2_HOOK_CDECL HostFarDWordWrite(br_uint_32 offset, br_uint_16 sel, br_uint_32 value) {
    NOT_IMPLEMENTED();
}
#endif

#ifdef REC2_MATCHING
// FUNCTION: CARMA2_HW 0x0054049c
// FUNCTION: CARMA2_SW 0x0053bb3c
// FUNCTION: CARMA2_CHEAT 0x0054608c
C2_MATCHING_NAKED br_uint_32 C2_HOOK_CDECL HostFarDWordRead(br_uint_32 offset, br_uint_16 sel) {
    __asm {
        push ebp
        mov ebp, esp
        push ds
        lds eax, fword ptr [ebp+8]
        mov eax, [eax]
        pop ds
        leave
        ret
    }
}
#else
br_uint_32 C2_HOOK_CDECL HostFarDWordRead(br_uint_32 offset, br_uint_16 sel) {
    NOT_IMPLEMENTED();
    return 0;
}
#endif
