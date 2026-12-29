/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "file.h"

#include "fwsetup.h"
#include "resource.h"
#include "scratch.h"

#include "core/std/brstdlib.h"

#include <stdarg.h>
#include <stddef.h>

// FUNCTION: CARMA2_HW 0x0052cc60
// FUNCTION: CARMA2_SW 0x005277f0
void C2_HOOK_CDECL _BrFileFree(void* res, br_uint_8 res_class, br_size_t size) {
    br_file* file;

    file = (br_file*)res;
    fw.fsys->close(file->raw_file);
}

// FUNCTION: CARMA2_HW 0x0052cc80
// FUNCTION: CARMA2_SW 0x00527810
br_uint_32 C2_HOOK_CDECL BrFileAttributes(void) {

    return fw.fsys->attributes();
}

// FUNCTION: CARMA2_HW 0x0052cc90
// FUNCTION: CARMA2_SW 0x00527820
// FUNCTION: CARMA2_CHEAT 0x00532880
void* C2_HOOK_CDECL BrFileOpenRead(const char* name, br_size_t n_magics, br_mode_test_cbfn* mode_test, int* mode_result) {
    void* raw_file;
    br_file* file;
    int bin_mode;

    bin_mode = 0;
    if (mode_result != NULL) {
        raw_file = fw.fsys->open_read(name, n_magics, mode_test, mode_result);
    } else {
        raw_file = fw.fsys->open_read(name, n_magics, mode_test, &bin_mode);
    }

    if (raw_file == NULL) {
        return NULL;
    }
    file = BrResAllocate(fw.res, sizeof(br_file) + BrStrLen(name) + 1, BR_MEMORY_FILE);

    file->writing = 0;
    if (mode_result != 0) {
        file->mode = *mode_result;
    } else {
        file->mode = 0;
    }
    file->raw_file = raw_file;
    BrStrCpy(file->name, name);
    return file;
}

// FUNCTION: CARMA2_HW 0x0052cd40
// FUNCTION: CARMA2_SW 0x005278d0
// FUNCTION: CARMA2_CHEAT 0x00532930
void* C2_HOOK_CDECL BrFileOpenWrite(const char* name, int mode) {
    void* raw_file;
    br_file* file;

    raw_file = fw.fsys->open_write(name, mode);
    if (raw_file == NULL) {
        return NULL;
    }
    file = BrResAllocate(fw.res, sizeof(br_file) + BrStrLen(name) + 1, BR_MEMORY_FILE);
    file->writing = 1;
    file->mode = mode;
    file->raw_file = raw_file;
    BrStrCpy(file->name, name);
    return file;
}

// FUNCTION: CARMA2_HW 0x0052cdb0
// FUNCTION: CARMA2_SW 0x00527940
// FUNCTION: CARMA2_CHEAT 0x005329a0
void C2_HOOK_CDECL BrFileClose(void* f) {
    BrResFree(f);
}

// FUNCTION: CARMA2_HW 0x0052cdc0
// FUNCTION: CARMA2_SW 0x00527950
// FUNCTION: CARMA2_CHEAT 0x005329b0
int C2_HOOK_CDECL BrFileEof(void* f) {
    return fw.fsys->eof(((br_file*)f)->raw_file);
}

// FUNCTION: CARMA2_HW 0x0052cde0
// FUNCTION: CARMA2_SW 0x00527970
// FUNCTION: CARMA2_CHEAT 0x005329d0
int C2_HOOK_CDECL BrFileGetChar(void* f) {
    return fw.fsys->getchr(((br_file*)f)->raw_file);
}

// FUNCTION: CARMA2_HW 0x0052ce00
// FUNCTION: CARMA2_SW 0x00527990
// FUNCTION: CARMA2_CHEAT 0x005329f0
void C2_HOOK_CDECL BrFilePutChar(int c, void* f) {
    fw.fsys->putchr(c, ((br_file*)f)->raw_file);
}

// FUNCTION: CARMA2_HW 0x0052ce20
// FUNCTION: CARMA2_SW 0x005279b0
// FUNCTION: CARMA2_CHEAT 0x00532a10
int C2_HOOK_CDECL BrFileRead(void* buf, int size, int n, void* f) {
    return fw.fsys->read(buf, size, n, ((br_file*)f)->raw_file);
}

// FUNCTION: CARMA2_HW 0x0052ce50
// FUNCTION: CARMA2_SW 0x005279e0
// FUNCTION: CARMA2_CHEAT 0x00532a40
int C2_HOOK_CDECL BrFileWrite(const void* buf, int size, int n, void* f) {
    return fw.fsys->write(buf, size, n, ((br_file*)f)->raw_file);
}

// FUNCTION: CARMA2_HW 0x0052ce80
// FUNCTION: CARMA2_SW 0x00527a10
// FUNCTION: CARMA2_CHEAT 0x00532a70
int C2_HOOK_CDECL BrFileGetLine(char* buf, br_size_t buf_len, void* f) {
    return fw.fsys->getline(buf, buf_len, ((br_file*)f)->raw_file);
}

// FUNCTION: CARMA2_HW 0x0052cea0
// FUNCTION: CARMA2_SW 0x00527a30
// FUNCTION: CARMA2_CHEAT 0x00532a90
void C2_HOOK_CDECL BrFilePutLine(char* buf, void* f) {
    fw.fsys->putline(buf, ((br_file*)f)->raw_file);
}

// FUNCTION: CARMA2_HW 0x0052cec0
// FUNCTION: CARMA2_SW 0x00527a50
// FUNCTION: CARMA2_CHEAT 0x00532ab0
void C2_HOOK_CDECL BrFileAdvance(long count, void* f) {
    fw.fsys->advance(count, ((br_file*)f)->raw_file);
}

// FUNCTION: CARMA2_HW 0x0052cee0
// FUNCTION: CARMA2_SW 0x00527a70
// FUNCTION: CARMA2_CHEAT 0x00532ad0
int C2_HOOK_CDECL BrFilePrintf(void* f, char* fmt, ...) {
    int n;
    va_list args;

    va_start(args, fmt);
    n = BrVSprintf(BrScratchString(), fmt, args);
    va_end(args);
    fw.fsys->write(BrScratchString(), 1, n, ((br_file*)f)->raw_file);
    return n;
}
