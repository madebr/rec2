/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "70-packfile.h"

#include "08-loading1.h"
#include "41-utility.h"
#include "52-errors.h"
#include "69-sound.h"
#include "platform.h"
#include "rec2_macros.h"

#include <string.h>

// GLOBAL: CARMA2_HW 0x00691b40
// GLOBAL: CARMA2_SW 0x0068bb98
// GLOBAL: CARMA2_CHEAT 0x00699528
tTwatVfsMountPoint gTwatVfsMountPoints[5] = { 0 };

// GLOBAL: CARMA2_HW 0x00692068
// GLOBAL: CARMA2_SW 0x0068c0c0
// GLOBAL: CARMA2_CHEAT 0x00699a50
int gDisableTiffConversionStack[2] = { 0 };

// GLOBAL: CARMA2_HW 0x00692070
// GLOBAL: CARMA2_SW 0x0068c0c8
// GLOBAL: CARMA2_CHEAT 0x00699a58
tTwatVfsFile gTwatVfsFiles[51] = { 0 };

// GLOBAL: CARMA2_HW 0x006923a0
// GLOBAL: CARMA2_SW 0x0068c3f8
// GLOBAL: CARMA2_CHEAT 0x00699d88
int gDisableTiffConversionStackPos = 0;

// GLOBAL: CARMA2_HW 0x0068c724
// GLOBAL: CARMA2_SW 0x00686774
// GLOBAL: CARMA2_CHEAT 0x00693fc4
int gDisableTiffConversion;

// FUNCTION: CARMA2_HW 0x004b4570
// FUNCTION: CARMA2_SW 0x004b06e0
// FUNCTION: CARMA2_CHEAT 0x004b9e40
void C2_HOOK_FASTCALL InitPackFiles(void) {
    int i;

    C2_HOOK_BUG_ON(sizeof(tTwatVfsMountPoint) != 264);

    for (i = 1; i < (int)REC2_ASIZE(gTwatVfsFiles); i++) {
        gTwatVfsFiles[i].start = NULL;
    }
    for (i = 0; i < (int)REC2_ASIZE(gTwatVfsMountPoints); i++) {
        gTwatVfsMountPoints[i].header = NULL;
    }

    gDisableTiffConversionStackPos = 0;
}

// FUNCTION: CARMA2_HW 0x004b45b0
// FUNCTION: CARMA2_SW 0x004b0720
// FUNCTION: CARMA2_CHEAT 0x004b9e80
tTWTVFS C2_HOOK_FASTCALL OpenPackFile(const char* path) {
    tPath_name twatFilePath;
    FILE* f;
    tTWTVFS twt;
    tU32 fileSize;
    tU8* fileData;
    int i;
    tTwatHeader* header;

    // file header must be 56 bytes for compatibility with .TWT files
    REC2_BUG_ON(sizeof(tTwatFileHeader) != 56);

    strcpy(twatFilePath, path);
    strcat(twatFilePath, ".TWT");

    f = fopen(twatFilePath, "rb");
    if (f != NULL) {
        for (twt = 0; twt < (int)REC2_ASIZE(gTwatVfsMountPoints); twt++) {
            if (gTwatVfsMountPoints[twt].header == NULL) {
                strcpy(gTwatVfsMountPoints[twt].path, path);
                fileSize = ReadU32(f);
                rewind(f);

                gTwatVfsMountPoints[twt].header = BrMemAllocate(fileSize, kMem_packed_file);
                fread(gTwatVfsMountPoints[twt].header, fileSize, 1, f);
                SplungeSomeData(gTwatVfsMountPoints[twt].header, fileSize);
                header = gTwatVfsMountPoints[twt].header;
                gTwatVfsMountPoints[twt].data = (tU8*)header;
                fclose(f);

                fileData = (tU8*)&gTwatVfsMountPoints[twt].header->fileHeaders[header->nbFiles];
                for (i = 0; i < header->nbFiles; i++) {
                    header->fileHeaders[i].data = fileData;
                    fileData += (header->fileHeaders[i].fileSize + 3u) & ~3u;
                }
                return twt;
            }
        }
        fclose(f);
    }
    return -1;
}

// FUNCTION: CARMA2_HW 0x004b4730
// FUNCTION: CARMA2_SW 0x004b08a0
// FUNCTION: CARMA2_CHEAT 0x004ba000
void C2_HOOK_FASTCALL ClosePackFile(tTWTVFS twt) {

    if (twt >= 0) {
        BrMemFree(gTwatVfsMountPoints[twt].header);
        gTwatVfsMountPoints[twt].header = NULL;
    }
}

// FUNCTION: CARMA2_HW 0x004b4760
// FUNCTION: CARMA2_SW 0x004b08d0
// FUNCTION: CARMA2_CHEAT 0x004ba030
int C2_HOOK_FASTCALL PFfclose(FILE* pFile) {

    if ((uintptr_t)pFile >= REC2_ASIZE(gTwatVfsFiles)) {
        return fclose(pFile);
    } else {
        gTwatVfsFiles[(uintptr_t)pFile].start = NULL;
    }
#ifndef REC2_MATCHING
    return 0;
#endif
}

// FUNCTION: CARMA2_HW 0x004b4780
// FUNCTION: CARMA2_SW 0x004b08f0
// FUNCTION: CARMA2_CHEAT 0x004ba050
FILE* C2_HOOK_FASTCALL PFfopen(const char* pPath, const char* mode) {
    int twt;
    int i;
    int file_index;
    tTwatVfsMountPoint* mount;
    const char* name;

    for (twt = 0; twt < (int)REC2_ASIZE(gTwatVfsMountPoints); twt++) {
        mount = &gTwatVfsMountPoints[twt];
        if (mount->header != NULL && strstr(pPath, mount->path) == pPath) {
            name = &pPath[strlen(mount->path) + 1];
            for (i = 0; i < ((tTwatHeader*)mount->data)->nbFiles; i++) {
                if (DRStricmp(((tTwatHeader*)mount->data)->fileHeaders[i].filename, name) == 0) {
                    for (file_index = 0; file_index < (int)REC2_ASIZE(gTwatVfsFiles) - 1; file_index++) {
                        if (gTwatVfsFiles[file_index + 1].start != NULL) {
                            continue;
                        }
                        gTwatVfsFiles[file_index + 1].pos = gTwatVfsFiles[file_index + 1].start = ((tTwatHeader*)mount->data)->fileHeaders[i].data;
                        gTwatVfsFiles[file_index + 1].end = gTwatVfsFiles[file_index + 1].start + ((tTwatHeader*)mount->data)->fileHeaders[i].fileSize;
                        gTwatVfsFiles[file_index + 1].error = 0;
                        return (FILE*)(file_index + 1);
                    }
                    return NULL;
                }
            }
        }
    }
    return fopen(pPath, mode);
}

// FUNCTION: CARMA2_HW 0x004b4880
// FUNCTION: CARMA2_SW 0x004b09f0
// FUNCTION: CARMA2_CHEAT 0x004ba150
int C2_HOOK_FASTCALL PFfgetc(FILE* pFile) {
    tTwatVfsFile* twtFile;
    int result;

    if ((uintptr_t)pFile >= REC2_ASIZE(gTwatVfsFiles)) {
        return fgetc(pFile);
    }
    twtFile = &gTwatVfsFiles[(uintptr_t)pFile];
    if (twtFile->pos >= twtFile->end) {
        twtFile->error = -1;
        return EOF;
    }
    twtFile->error = 0;
    result = (tS8)*twtFile->pos;
    twtFile->pos++;
    return result;
}

// FUNCTION: CARMA2_HW 0x004b48c0
// FUNCTION: CARMA2_SW 0x004b0a30
// FUNCTION: CARMA2_CHEAT 0x004ba190
int C2_HOOK_FASTCALL PFgetc(FILE* pFile) {
    tTwatVfsFile* twtFile;
    int result;

    if ((intptr_t)pFile >= REC2_ASIZE(gTwatVfsFiles)) {
        return fgetc(pFile);
    }
    twtFile = &gTwatVfsFiles[(uintptr_t)pFile];
    if (twtFile->pos >= twtFile->end) {
        twtFile->error = -1;
        return EOF;
    }
    twtFile->error = 0;
    result = (tS8)*twtFile->pos;
    twtFile->pos++;
    return result;
}

// FUNCTION: CARMA2_HW 0x004b4900
// FUNCTION: CARMA2_SW 0x004b0a70
// FUNCTION: CARMA2_CHEAT 0x004ba1d0
char* C2_HOOK_FASTCALL PFfgets(char* buffer, br_size_t size, FILE* pFile) {
    tTwatVfsFile* twtFile;
    int c;
    char* writePtr;
    int i;

    if ((intptr_t)pFile >= REC2_ASIZE(gTwatVfsFiles)) {
        return fgets(buffer, size, pFile);
    }
    twtFile = &gTwatVfsFiles[(uintptr_t)pFile];
    writePtr = buffer;
    for (i = 0; i < (int)size - 1; i++) {
        c = (int)*twtFile->pos++;
        if (c == -1) {
            *writePtr = '\0';
            twtFile->error = -1;
            return NULL;
        }
        *writePtr++ = c;
        if (c == '\n') {
            break;
        }
        if (twtFile->pos >= twtFile->end) {
            break;
        }
    }
    *writePtr = '\0';
    twtFile->error = 0;
    return buffer;
}

// FUNCTION: CARMA2_HW 0x004b49a0
// FUNCTION: CARMA2_SW 0x004b0b10
// FUNCTION: CARMA2_CHEAT 0x004ba270
int C2_HOOK_FASTCALL PFungetc(int ch, FILE* pFile) {
    tTwatVfsFile* twtFile;

    if ((uintptr_t)pFile >= REC2_ASIZE(gTwatVfsFiles)) {
        return ungetc(ch, pFile);
    }
    twtFile = &gTwatVfsFiles[(intptr_t)pFile];
    if (twtFile->pos > gTwatVfsFiles[(intptr_t)pFile].start && ch != -1) {
        twtFile->pos--;
        *twtFile->pos = ch;
        twtFile->error = 0;
        return ch;
    } else {
        twtFile->error = -1;
        return -1;
    }
}

// FUNCTION: CARMA2_HW 0x004b49f0
// FUNCTION: CARMA2_SW 0x004b0b60
// FUNCTION: CARMA2_CHEAT 0x004ba2c0
br_size_t C2_HOOK_FASTCALL PFfread(void* buf, br_size_t size, unsigned int n, void* f) {
    tU8* end;
    tTwatVfsFile* twtFile;
    int read_size;

    if ((uintptr_t)f >= REC2_ASIZE(gTwatVfsFiles)) {
        return fread(buf, size, n, f);
    }
    twtFile = &gTwatVfsFiles[(uintptr_t)f];
    read_size = size * n;
    if (twtFile->end - twtFile->pos >= read_size) {
        end = twtFile->pos + read_size;
    } else {
        n = ((twtFile->end - twtFile->pos) / size) * size;
        read_size = size * n;
        end = twtFile->end;
    }
    memcpy(buf, twtFile->pos, read_size);
    twtFile->pos = end;
    twtFile->error = 0;
    return n;
}

// FUNCTION: CARMA2_HW 0x004b4a80
// FUNCTION: CARMA2_SW 0x004b0bf0
// FUNCTION: CARMA2_CHEAT 0x004ba350
int C2_HOOK_FASTCALL PFfwrite(const void* buf, br_size_t size, unsigned int n, void* f) {

    if ((uintptr_t)f >= REC2_ASIZE(gTwatVfsFiles)) {
        return fwrite(buf, size, n, f);
    }
    FatalError(kFatalError_WriteAttemptToPackedFile_S, "unknown");
}

// FUNCTION: CARMA2_HW 0x004b4ac0
// FUNCTION: CARMA2_SW 0x004b0c30
// FUNCTION: CARMA2_CHEAT 0x004ba390
int C2_HOOK_FASTCALL PFfgetpos(FILE* pF, fpos_t* pPos) {

    if ((uintptr_t)pF >= REC2_ASIZE(gTwatVfsFiles)) {
        return fgetpos(pF, pPos);
    }
#ifdef REC2_MATCHING
    *(br_uint_64*)pPos = (br_uint_64)gTwatVfsFiles[(uintptr_t)pF].pos;
#else
    *pPos = (fpos_t)(uintptr_t)gTwatVfsFiles[(uintptr_t)pF].pos;
#endif
    gTwatVfsFiles[(uintptr_t)pF].error = 0;
    return 0;
}

// FUNCTION: CARMA2_HW 0x004b4b00
// FUNCTION: CARMA2_SW 0x004b0c70
// FUNCTION: CARMA2_CHEAT 0x004ba3d0
int C2_HOOK_FASTCALL PFftell(FILE* pF) {
    tTwatVfsFile* twtFile;
    int pos;

    if ((uintptr_t)pF >= REC2_ASIZE(gTwatVfsFiles)) {
        return ftell(pF);
    }
    twtFile = &gTwatVfsFiles[(uintptr_t)pF];
    pos = twtFile->pos - gTwatVfsFiles[(uintptr_t)pF].start;
    twtFile->error = 0;
    return pos;
}

// FUNCTION: CARMA2_HW 0x004b4b30
// FUNCTION: CARMA2_SW 0x004b0ca0
// FUNCTION: CARMA2_CHEAT 0x004ba400
int C2_HOOK_FASTCALL PFfsetpos(FILE* pFile, fpos_t* pPos) {
    tTwatVfsFile* twtFile;
    tU8* newpos;
    tU8* start;

    C2_HOOK_BUG_ON(REC2_ASIZE(gTwatVfsFiles) != 51);

    if ((uintptr_t)pFile >= REC2_ASIZE(gTwatVfsFiles)) {
        return fsetpos(pFile, pPos);
    }
    start = gTwatVfsFiles[(uintptr_t)pFile].start;
    twtFile = &gTwatVfsFiles[(uintptr_t)pFile];
    newpos = (tU8*)pPos;
    if (newpos >= start && newpos <= twtFile->end) {
        twtFile->pos = newpos;
        twtFile->error = 0;
        return 0;
    } else {
        twtFile->error = -1;
        return -1;
    }
}

// FUNCTION: CARMA2_HW 0x004b4b70
// FUNCTION: CARMA2_SW 0x004b0ce0
// FUNCTION: CARMA2_CHEAT 0x004ba440
int C2_HOOK_FASTCALL PFfseek(FILE* pF, int offset, int whence) {
    tTwatVfsFile* twtFile;
    tU8 *newpos;

    if ((intptr_t)pF >= REC2_ASIZE(gTwatVfsFiles)) {
        return fseek(pF, offset, whence);
    }
    twtFile = &gTwatVfsFiles[(uintptr_t)pF];
    switch (whence) {
    case SEEK_SET:
        newpos = gTwatVfsFiles[(uintptr_t)pF].start + offset;
        break;
    case SEEK_END:
        newpos = twtFile->end + offset;
        break;
    case SEEK_CUR:
        newpos = twtFile->pos + offset;
        break;
    }
    if (newpos >= twtFile->start && newpos <= twtFile->end) {
        twtFile->pos = newpos;
        twtFile->error = 0;
        return 0;
    } else {
        twtFile->error = -1;
        return -1;
    }
}

// FUNCTION: CARMA2_HW 0x004b4be0
// FUNCTION: CARMA2_SW 0x004b0d50
// FUNCTION: CARMA2_CHEAT 0x004ba4b0
void C2_HOOK_FASTCALL PFrewind(FILE* pF) {
    tTwatVfsFile* twtFile;

    if ((int)pF >= REC2_ASIZE(gTwatVfsFiles)) {
        rewind(pF);
    } else {
        twtFile = &gTwatVfsFiles[(uintptr_t)pF];
        twtFile->pos = gTwatVfsFiles[(uintptr_t)pF].start;
        twtFile->error = 0;
    }
}

// FUNCTION: CARMA2_HW 0x004b4c10
// FUNCTION: CARMA2_SW 0x004b0d80
// FUNCTION: CARMA2_CHEAT 0x004ba4e0
int C2_HOOK_FASTCALL PFfeof(FILE* pFile) {
    if ((uintptr_t)pFile >= REC2_ASIZE(gTwatVfsFiles)) {
        return feof(pFile);
    } else {
        return gTwatVfsFiles[(uintptr_t)pFile].pos >= gTwatVfsFiles[(uintptr_t)pFile].end;
    }
}

// FUNCTION: CARMA2_HW 0x004b4c40
// FUNCTION: CARMA2_SW 0x004b0db0
int C2_HOOK_FASTCALL DRferror(FILE* pFile) {

    if ((uintptr_t)pFile >= REC2_ASIZE(gTwatVfsFiles)) {
        return ferror(pFile);
    } else {
        return gTwatVfsFiles[(uintptr_t)pFile].error;
    }
}

// FUNCTION: CARMA2_HW 0x004b4c80
// FUNCTION: CARMA2_SW 0x004b0df0
// FUNCTION: CARMA2_CHEAT 0x004ba550
void C2_HOOK_FASTCALL PFForEveryFile(const char* pThe_path, tPDForEveryFileRecurse_cbfn pAction_routine) {
    int twt;
    int i;
    char buffer[256];
    tTwatVfsMountPoint* mp;

    for (twt = 0; twt < (int)REC2_ASIZE(gTwatVfsMountPoints); twt++) {
        if (gTwatVfsMountPoints[twt].header == NULL) {
            continue;
        }
        if (DRStricmp(pThe_path, gTwatVfsMountPoints[twt].path) != 0) {
            continue;
        }
        mp = &gTwatVfsMountPoints[twt];
        for (i = 0; i < ((tTwatHeader*)mp->data)->nbFiles; i++) {
            PathCat(buffer, pThe_path, ((tTwatHeader*)mp->data)->fileHeaders[i].filename);
            pAction_routine(buffer);
        }
        return;
    }
    PDForEveryFile(pThe_path, pAction_routine);
}

// FUNCTION: CARMA2_HW 0x004b4d30
// FUNCTION: CARMA2_SW 0x004b0ea0
// FUNCTION: CARMA2_CHEAT 0x004ba600
int C2_HOOK_FASTCALL PFForEveryFile2(const char* path, tEnumPathCallback pCallback, void* data) {
    int twt;
    int i;
    tPath_name twt_filePath;
    tTwatVfsMountPoint* mp;

    for (twt = 0; twt < (int)REC2_ASIZE(gTwatVfsMountPoints); twt++) {
        if (gTwatVfsMountPoints[twt].header != NULL && DRStricmp(path, gTwatVfsMountPoints[twt].path) == 0) {
            mp = &gTwatVfsMountPoints[twt];
            for (i = 0; i < ((tTwatHeader*)mp->data)->nbFiles; i++) {
                PathCat(twt_filePath, path, ((tTwatHeader*)mp->data)->fileHeaders[i].filename);
                pCallback(twt_filePath, data);
            }
            return 0;
        }
    }
    return PDEnumPath(path, pCallback, data);
}

// FUNCTION: CARMA2_HW 0x004b4df0
// FUNCTION: CARMA2_SW 0x004b0f60
// FUNCTION: CARMA2_CHEAT 0x004ba6c0
tTWTVFS C2_HOOK_FASTCALL OpenPackFileAndSetTiffLoading(const char* path) {
    tTWTVFS res;

    res = OpenPackFile(path);
    if (res >= 0) {
        gDisableTiffConversionStack[gDisableTiffConversionStackPos] = gDisableTiffConversion;
        gDisableTiffConversionStackPos++;
        gDisableTiffConversion = 1;
    }
    return res;
}

// FUNCTION: CARMA2_HW 0x004b4e20
// FUNCTION: CARMA2_SW 0x004b0f90
// FUNCTION: CARMA2_CHEAT 0x004ba6f0
void C2_HOOK_FASTCALL ClosePackFileAndSetTiffLoading(tTWTVFS twt) {

    if (twt >= 0) {
        gDisableTiffConversionStackPos -= 1;
        gDisableTiffConversion = gDisableTiffConversionStack[gDisableTiffConversionStackPos];
        ClosePackFile(twt);
    }
}

// FUNCTION: CARMA2_HW 0x004b4e60
// FUNCTION: CARMA2_SW 0x004b0fd0
// FUNCTION: CARMA2_CHEAT 0x004ba730
void C2_HOOK_FASTCALL PackFileRevertTiffLoading(void) {
    int count;

    count = gDisableTiffConversionStackPos;
    if (count != 0) { // or > 0 if it is unsigned
        gDisableTiffConversionStack[count] = gDisableTiffConversion;
        gDisableTiffConversion = gDisableTiffConversionStack[count - 1];
    }
}

// FUNCTION: CARMA2_HW 0x004b4e90
// FUNCTION: CARMA2_SW 0x004b1000
// FUNCTION: CARMA2_CHEAT 0x004ba760
void C2_HOOK_FASTCALL PackFileRerevertTiffLoading(void) {

    if (gDisableTiffConversionStackPos != 0) {
        gDisableTiffConversion = gDisableTiffConversionStack[gDisableTiffConversionStackPos];
    }
}

// FUNCTION: CARMA2_HW 0x004b4eb0
// FUNCTION: CARMA2_SW 0x004b1020
// FUNCTION: CARMA2_CHEAT 0x004ba780
void C2_HOOK_FASTCALL TurnOnPaletteConversion(void) {
}
