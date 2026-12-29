/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "datafile.h"
#include "bswap.h"
#include "diag.h"
#include "file.h"
#include "fwsetup.h"
#include "resource.h"
#include "scratch.h"

#include "core/math/fixed.h"
#include "core/std/brstdlib.h"

#include "c2_stdlib.h"

#define ISSPACE(c) ((c)==' ' || (c)=='\t')

// GLOBAL: CARMA2_HW 0x006673c8
// GLOBAL: CARMA2_SW 0x006619a8
// GLOBAL: CARMA2_CHEAT 0x0066ec80
br_file_primitives _BrFilePrimsNull = {
    "NULL",
    (int (C2_HOOK_STDCALL*)(br_datafile*, br_uint_32)) & BrNullOther,
    (int (C2_HOOK_STDCALL*)(br_datafile*, br_uint_32, br_uint_32)) & BrNullOther,
    (int (C2_HOOK_STDCALL*)(br_datafile*, br_uint_32*)) & BrNullOther,
    (void (C2_HOOK_STDCALL*)(br_datafile*, br_uint_32)) & BrNullOther,
    (br_uint_32(C2_HOOK_STDCALL*)(br_datafile*)) & BrNullOther,
    (int (C2_HOOK_STDCALL*)(br_datafile*)) & BrNullOther,
    (br_uint_32(C2_HOOK_STDCALL*)(br_datafile*, br_file_struct*, void*)) & BrNullOther,
    (br_uint_32(C2_HOOK_STDCALL*)(br_datafile*, br_file_struct*, void*)) & BrNullOther,
    (int (C2_HOOK_STDCALL*)(br_datafile*, br_file_struct*, void*)) & BrNullOther,
    (int (C2_HOOK_STDCALL*)(br_datafile*, void*, int, int, int, int)) & BrNullOther,
    (void* (C2_HOOK_STDCALL*)(br_datafile*, void*, int*, int, int)) & BrNullOther,
    (int (C2_HOOK_STDCALL*)(br_datafile*, void*, int, int, int, int)) & BrNullOther,
    (int (C2_HOOK_STDCALL*)(br_datafile*, const char*)) & BrNullOther,
    (char* (C2_HOOK_STDCALL*)(br_datafile*, char*)) & BrNullOther,
    (int (C2_HOOK_STDCALL*)(br_datafile*, char*)) & BrNullOther,
};

// GLOBAL: CARMA2_HW 0x00667408
// GLOBAL: CARMA2_SW 0x006619e8
// GLOBAL: CARMA2_CHEAT 0x0066ecc0
br_file_primitives _BrFilePrimsReadBinary = {
    "Read Binary",
    &DfSkipBinary,
    (int (C2_HOOK_STDCALL*)(br_datafile*, br_uint_32, br_uint_32)) & BrNullOther,
    &DfChunkReadBinary,
    (void (C2_HOOK_STDCALL*)(br_datafile*, br_uint_32)) & BrNullOther,
    &DfCountReadBinary,
    &DfCountSizeBinary,
    (br_uint_32(C2_HOOK_STDCALL*)(br_datafile*, br_file_struct*, void*)) & BrNullOther,
    &DfStructReadBinary,
    &DfStructSizeBinary,
    (int (C2_HOOK_STDCALL*)(br_datafile*, void*, int, int, int, int)) & BrNullOther,
    &DfBlockReadBinary,
    &DfBlockSizeBinary,
    (int (C2_HOOK_STDCALL*)(br_datafile*, const char*)) & BrNullOther,
    &DfNameReadBinary,
    &DfNameSizeBinary,
};

// GLOBAL: CARMA2_HW 0x00667448
// GLOBAL: CARMA2_SW 0x00661a28
// GLOBAL: CARMA2_CHEAT 0x0066ed00
br_file_primitives _BrFilePrimsWriteBinary = {
    "Write Binary",
    &DfSkipBinary,
    &DfChunkWriteBinary,
    (int (C2_HOOK_STDCALL*)(br_datafile*, br_uint_32*)) & BrNullOther,
    &DfCountWriteBinary,
    (br_uint_32(C2_HOOK_STDCALL*)(br_datafile*)) & BrNullOther,
    &DfCountSizeBinary,
    &DfStructWriteBinary,
    (br_uint_32(C2_HOOK_STDCALL*)(br_datafile*, br_file_struct*, void*)) & BrNullOther,
    &DfStructSizeBinary,
    &DfBlockWriteBinary,
    (void* (C2_HOOK_STDCALL*)(br_datafile*, void*, int*, int, int)) & BrNullOther,
    &DfBlockSizeBinary,
    &DfNameWriteBinary,
    (char* (C2_HOOK_STDCALL*)(br_datafile*, char*)) & BrNullOther,
    &DfNameSizeBinary,
};

// GLOBAL: CARMA2_HW 0x00667488
// GLOBAL: CARMA2_SW 0x00661a68
// GLOBAL: CARMA2_CHEAT 0x0066ed40
br_file_primitives _BrFilePrimsReadText = {
    "Read Text",
    &DfSkipText,
    (int (C2_HOOK_STDCALL*)(br_datafile*, br_uint_32, br_uint_32)) & BrNullOther,
    &DfChunkReadText,
    (void (C2_HOOK_STDCALL*)(br_datafile*, br_uint_32)) & BrNullOther,
    &DfCountReadText,
    &DfCountSizeText,
    (br_uint_32(C2_HOOK_STDCALL*)(br_datafile*, br_file_struct*, void*)) & BrNullOther,
    &DfStructReadText,
    &DfStructSizeText,
    (int (C2_HOOK_STDCALL*)(br_datafile*, void*, int, int, int, int)) & BrNullOther,
    &DfBlockReadText,
    &DfBlockSizeText,
    (int (C2_HOOK_STDCALL*)(br_datafile*, const char*)) & BrNullOther,
    &DfNameReadText,
    &DfNameSizeText,
};

// GLOBAL: CARMA2_HW 0x006674c8
// GLOBAL: CARMA2_SW 0x00661aa8
// GLOBAL: CARMA2_CHEAT 0x0066ed80
br_file_primitives _BrFilePrimsWriteText = {
    "Write Text",
    &DfSkipText,
    &DfChunkWriteText,
    (int (C2_HOOK_STDCALL*)(br_datafile*, br_uint_32*)) & BrNullOther,
    &DfCountWriteText,
    (br_uint_32(C2_HOOK_STDCALL*)(br_datafile*)) & BrNullOther,
    &DfCountSizeText,
    &DfStructWriteText,
    (br_uint_32(C2_HOOK_STDCALL*)(br_datafile*, br_file_struct*, void*)) & BrNullOther,
    &DfStructSizeText,
    &DfBlockWriteText,
    (void* (C2_HOOK_STDCALL*)(br_datafile*, void*, int*, int, int)) & BrNullOther,
    &DfBlockSizeText,
    &DfNameWriteText,
    (char* (C2_HOOK_STDCALL*)(br_datafile*, char*)) & BrNullOther,
    &DfNameSizeText,
};

// GLOBAL: CARMA2_HW 0x00667250
// GLOBAL: CARMA2_SW 0x00661830
// GLOBAL: CARMA2_CHEAT 0x0066eb08
const char* member_type_names[32] = {
    "int_8",
    "uint_8",
    "int_16",
    "uint_16",
    "int_32",
    "uint_32",
    "fixed",
    "angle",
    "float",
    "double",
    "scalar",
    "fraction",
    "ufraction",
    "enum_8",
    "enum_16",
    "enum_32",
    "struct",
    "asciz",
    "colour",
    "vector2",
    "vector3",
    "vector4",
    "fixed_fraction",
    "fixed_ufraction",
    "float_fraction",
    "float_ufraction",
    "fixed_vector2",
    "fixed_vector3",
    "fixed_vector4",
    "float_vector2",
    "float_vector3",
    "float_vector4",
};


// GLOBAL: CARMA2_HW 0x006ad9b0
// GLOBAL: CARMA2_SW 0x006a7138
// GLOBAL: CARMA2_CHEAT 0x006b5040
datafile_stack_t DatafileStack[1024];

#if defined(BRENDER_FIX_BUGS)
#define CHUNKNAMES_NB 62
#else
#define CHUNKNAMES_NB 61
#endif

#ifdef BRENDER_FIX_BUGS
#define PIXELMAP_OLD_STR "PIXELMAP_OLD"
#define MATERIAL_NEW_STR "MATERIAL"
#define PIXELMAP_NEW_STR "PIXELMAP",
#else
#define PIXELMAP_OLD_STR "PIXELMAP"
#define MATERIAL_NEW_STR "MATERIAL_OLD"
#define PIXELMAP_NEW_STR
#endif

// GLOBAL: CARMA2_HW 0x006672d0
// GLOBAL: CARMA2_SW 0x006618b0
const char* ChunkNames[CHUNKNAMES_NB] = {
    "END",
    "IMAGE_PLANE",
    "RLE_IMAGE_PLANE",
    PIXELMAP_OLD_STR,
    "MATERIAL_OLD",
    "ADD_MATERIAL",
    "OLD_ACTOR",
    "OLD_ADD_SIBLING",
    "OLD_ADD_CHILD",
    "OLD_MATERIAL_INDEX",
    "OLD_VERTICES",
    "OLD_VERTICES_UV",
    "OLD_FACES",
    "OLD_MODEL",
    "ADD_MODEL",
    "ANIM",
    "ANIM_TRANSFORM",
    "ANIM_RATE",
    "FILE_INFO",
    "OLD_LIGHT",
    "OLD_CAMERA",
    "PIVOT",
    "MATERIAL_INDEX",
    "VERTICES",
    "VERTEX_UV",
    "OLD_FACES_1",
    "FACE_MATERIAL",
    "OLD_MODEL_1",
    "COLOUR_MAP_REF",
    "OPACITY_MAP_REF",
    "INDEX_BLEND_REF",
    "INDEX_SHADE_REF",
    "SCREENDOOR_REF",
    "PIXELS",
    "ADD_MAP",
    "ACTOR",
    "ACTOR_MODEL",
    "ACTOR_TRANSFORM",
    "ACTOR_MATERIAL",
    "ACTOR_LIGHT",
    "ACTOR_CAMERA",
    "ACTOR_BOUNDS",
    "ACTOR_ADD_CHILD",
    "TRANSFORM_MATRIX34",
    "TRANSFORM_MATRIX34_LP",
    "TRANSFORM_QUAT",
    "TRANSFORM_EULER",
    "TRANSFORM_LOOK_UP",
    "TRANSFORM_TRANSLATION",
    "TRANSFORM_IDENTITY",
    "BOUNDS",
    "LIGHT",
    "CAMERA",
    "FACES",
    "MODEL",
    "ACTOR_CLIP_PLANE",
    "PLANE",
    "SATURN_FACES",
    "SATURN_MODEL",
    "INDEX_FOG_REF",
    MATERIAL_NEW_STR,
    PIXELMAP_NEW_STR
};

// GLOBAL: CARMA2_HW 0x006b09b0
// GLOBAL: CARMA2_SW 0x006aa138
// GLOBAL: CARMA2_CHEAT 0x006b8040
int DatafileStackTop;

// FUNCTION: CARMA2_HW 0x00529ff0
// FUNCTION: CARMA2_SW 0x00524b80
// FUNCTION: CARMA2_CHEAT 0x0052fbe0
void C2_HOOK_STDCALL DfPush(int type, void* value, unsigned int count) {

    if (DatafileStackTop >= (int)BR_ASIZE(DatafileStack)) {
        BrFailure("DatafileStack Overflow");
    }
    DatafileStack[DatafileStackTop].type = type;
    DatafileStack[DatafileStackTop].value = value;
    DatafileStack[DatafileStackTop].count = count;
    DatafileStackTop++;
}

// FUNCTION: CARMA2_HW 0x0052a040
// FUNCTION: CARMA2_SW 0x00524bd0
// FUNCTION: CARMA2_CHEAT 0x0052fc30
void* C2_HOOK_STDCALL DfPop(int type, int* countp) {

    if (DatafileStackTop <= 0) {
        BrFailure("DatafileStack Underflow");
    }
    DatafileStackTop--;
    if (type != DatafileStack[DatafileStackTop].type) {
        BrFailure("DatafileStack type mismatch, wanted %d, got %d", type, DatafileStack[DatafileStackTop].type);
    }
    if (countp != NULL) {
        *countp = DatafileStack[DatafileStackTop].count;
    }
    return DatafileStack[DatafileStackTop].value;
}

// FUNCTION: CARMA2_HW 0x0052a0b0
// FUNCTION: CARMA2_SW 0x00524c40
// FUNCTION: CARMA2_CHEAT 0x0052fca0
void* C2_HOOK_STDCALL DfTop(int type, int* countp) {
    if (DatafileStackTop <= 0)
        BrFailure("DatafileStack Underflow");
    if (type != DatafileStack[DatafileStackTop - 1].type)
        BrFailure("DatafileStack type mismatch, wanted %d, got %d", type, DatafileStack[DatafileStackTop].type);
    if (countp != NULL)
        *countp = DatafileStack[DatafileStackTop - 1].count;
    return DatafileStack[DatafileStackTop - 1].value;
}

// FUNCTION: CARMA2_HW 0x0052a120
// FUNCTION: CARMA2_SW 0x00524cb0
// FUNCTION: CARMA2_CHEAT 0x0052fd10
int C2_HOOK_STDCALL DfTopType(void) {
    if (DatafileStackTop <= 0) {
        return 0;
    }
    return DatafileStack[DatafileStackTop - 1].type;
}

// FUNCTION: CARMA2_HW 0x0052b630
// FUNCTION: CARMA2_SW 0x005261c0
// FUNCTION: CARMA2_CHEAT 0x00531220
int C2_HOOK_STDCALL TextReadLine(br_datafile* df, char** ident, char** data) {
    char *cp;

    do {
        BrFileGetLine(BrScratchString(), 256, df->h);
        if (BrFileEof(df->h)) {
            return 0;
        }
        cp = BrScratchString();
        while(ISSPACE(*cp))	cp++;
    } while (*cp == '\0');
    *ident = cp;
    while (!ISSPACE(*cp) && *cp != '\0') {
        cp++;
    }
    *cp++ = '\0';
    while (ISSPACE(*cp)) {
        cp++;
    }
    *data = cp;
    if(*cp == '"') {
        cp++;
        while (*cp != '"' && *cp != '\0') {
            cp++;
        }
    } else {
        while (!ISSPACE(*cp) && *cp != '\0') {
            cp++;
        }
    }
    *cp = '\0';
    return 1;
}

br_uint_16 C2_HOOK_STDCALL scalarTypeConvert(br_datafile* df, br_uint_16 t) {

    switch (df->scalar_type) {
    case BRT_FLOAT:
        switch (t) {
        case DF_TYPE_BR_SCALAR:
            return DF_TYPE_FLOAT;
        case DF_TYPE_BR_FRACTION:
            return DF_TYPE_BR_FRACTION_F;
        case DF_TYPE_BR_UFRACTION:
            return DF_TYPE_BR_UFRACTION_F;
        case DF_TYPE_BR_VECTOR2:
            return DF_TYPE_BR_VECTOR2_F;
        case DF_TYPE_BR_VECTOR3:
            return DF_TYPE_BR_VECTOR3_F;
        case DF_TYPE_BR_VECTOR4:
            return DF_TYPE_BR_VECTOR4_F;
        default:
            return t;
        }
        break;
    case BRT_FIXED:
        switch (t) {
        case DF_TYPE_BR_SCALAR:
            return DF_TYPE_BR_FIXED;
        case DF_TYPE_BR_FRACTION:
            return DF_TYPE_BR_FRACTION_X;
        case DF_TYPE_BR_UFRACTION:
            return DF_TYPE_BR_UFRACTION_X;
        case DF_TYPE_BR_VECTOR2:
            return DF_TYPE_BR_VECTOR2_X;
        case DF_TYPE_BR_VECTOR3:
            return DF_TYPE_BR_VECTOR3_X;
        case DF_TYPE_BR_VECTOR4:
            return DF_TYPE_BR_VECTOR4_X;
        default:
            return t;
        }
        break;
    default:
        switch (t) {
        case DF_TYPE_BR_SCALAR:
        case DF_TYPE_BR_VECTOR2:
        case DF_TYPE_BR_VECTOR3:
        case DF_TYPE_BR_VECTOR4:
            BrFailure("Incorrect scalar type");
        default:
            return t;
        }
    }
}

// FUNCTION: CARMA2_HW 0x0052a140
// FUNCTION: CARMA2_SW 0x00524cd0
// FUNCTION: CARMA2_CHEAT 0x0052fd30
br_uint_32 C2_HOOK_STDCALL DfStructWriteBinary(br_datafile* df, br_file_struct* str, void* base) {
    unsigned int m;
    int i;
    int n;
    unsigned char* mp;
    br_file_struct_member* sm;
    union {
        unsigned char b[8];
        float f;
    } conv;

    for (m = 0, sm = str->members; m < str->nmembers; m++, sm++) {
        mp = (unsigned char*)base + sm->offset;

        switch (scalarTypeConvert(df, sm->type)) {
        case DF_TYPE_BR_INT_8:
        case DF_TYPE_BR_UINT_8:
        case DF_TYPE_ENUM_8:
            BrFilePutChar(mp[0], df->h);
            break;
        case DF_TYPE_BR_INT_16:
        case DF_TYPE_BR_UINT_16:
        case DF_TYPE_ENUM_16:
        case DF_TYPE_BR_ANGLE:
            BrFilePutChar(mp[1], df->h);
            BrFilePutChar(mp[0], df->h);
            break;
        case DF_TYPE_FLOAT:
        case DF_TYPE_BR_FRACTION_F:
        case DF_TYPE_BR_UFRACTION_F:
        case DF_TYPE_BR_INT_32:
        case DF_TYPE_BR_UINT_32:
        case DF_TYPE_ENUM_32:
            BrFilePutChar(mp[3], df->h);
            /* fall through */
        case DF_TYPE_BR_COLOUR:
            BrFilePutChar(mp[2], df->h);
            BrFilePutChar(mp[1], df->h);
            BrFilePutChar(mp[0], df->h);
            break;
        case DF_TYPE_DOUBLE:
            BrFilePutChar(mp[7], df->h);
            BrFilePutChar(mp[6], df->h);
            BrFilePutChar(mp[5], df->h);
            BrFilePutChar(mp[4], df->h);
            BrFilePutChar(mp[3], df->h);
            BrFilePutChar(mp[2], df->h);
            BrFilePutChar(mp[1], df->h);
            BrFilePutChar(mp[0], df->h);
            break;
        case DF_TYPE_BR_FIXED:
            conv.f = (float)(*(br_fixed_ls*)mp * (1.0 / 65536.0));
        put_four:
            BrFilePutChar(conv.b[3], df->h);
            BrFilePutChar(conv.b[2], df->h);
            BrFilePutChar(conv.b[1], df->h);
            BrFilePutChar(conv.b[0], df->h);
            break;
        case DF_TYPE_BR_FRACTION_X:
            conv.f = (float)((*(br_fraction_x*)mp << 1) * (2.0 / 65536.0));
            goto put_four;
        case DF_TYPE_BR_UFRACTION_X:
            conv.f = (float)((*(br_ufraction_x*)mp << 1) * (1.0 / 65536.0));
            goto put_four;
        case DF_TYPE_BR_VECTOR2_X:
            n = 2;
            goto put_fixed_vector;
        case DF_TYPE_BR_VECTOR3_X:
            n = 3;
            goto put_fixed_vector;
        case DF_TYPE_BR_VECTOR4_X:
            n = 4;
        put_fixed_vector:
            for (i = 0; i < n; i++) {
                conv.f = (float)(((br_fixed_ls*)mp)[i] * (1.0 / 65536.0));
                BrFilePutChar(conv.b[3], df->h);
                BrFilePutChar(conv.b[2], df->h);
                BrFilePutChar(conv.b[1], df->h);
                BrFilePutChar(conv.b[0], df->h);
            }
            break;
        case DF_TYPE_BR_VECTOR2_F:
            n = 2;
            goto put_float_vector;
        case DF_TYPE_BR_VECTOR3_F:
            n = 3;
            goto put_float_vector;
        case DF_TYPE_BR_VECTOR4_F:
            n = 4;
        put_float_vector:
            for (i = 0; i < n; i++) {
                conv.f = ((float*)mp)[i];
                BrFilePutChar(conv.b[3], df->h);
                BrFilePutChar(conv.b[2], df->h);
                BrFilePutChar(conv.b[1], df->h);
                BrFilePutChar(conv.b[0], df->h);
            }
            break;
        case DF_TYPE_STRUCT:
            DfStructWriteBinary(df, sm->extra, mp);
            break;
        case DF_TYPE_ASCIZ:
            if (*(char**)mp != NULL) {
                BrFileWrite(*(char**)mp, 1, BrStrLen(*(char**)mp), df->h);
            }
            BrFilePutChar('\0', df->h);
            break;
        }
    }
    return 1;
}

// FUNCTION: CARMA2_HW 0x0052a610
// FUNCTION: CARMA2_SW 0x005251a0
// FUNCTION: CARMA2_CHEAT 0x00530200
br_uint_32 C2_HOOK_STDCALL DfStructReadBinary(br_datafile* df, br_file_struct* str, void* base) {
    char tmp_string[256];
    unsigned int m;
    int i;
    int c;
    int n;
    unsigned char* mp;
    br_file_struct_member* sm;
    union {
        unsigned char b[8];
        float f;
    } conv;

    for (m = 0, sm = str->members; m < str->nmembers; m++, sm++) {
        mp = (unsigned char*)base + sm->offset;

        switch (scalarTypeConvert(df, sm->type)) {
        case DF_TYPE_BR_INT_8:
        case DF_TYPE_BR_UINT_8:
        case DF_TYPE_ENUM_8:
            mp[0] = BrFileGetChar(df->h);
            break;
        case DF_TYPE_BR_ANGLE:
        case DF_TYPE_BR_UINT_16:
        case DF_TYPE_BR_INT_16:
        case DF_TYPE_ENUM_16:
            mp[1] = BrFileGetChar(df->h);
            mp[0] = BrFileGetChar(df->h);
            break;
        case DF_TYPE_FLOAT:
        case DF_TYPE_BR_FRACTION_F:
        case DF_TYPE_BR_UFRACTION_F:
        case DF_TYPE_BR_INT_32:
        case DF_TYPE_BR_UINT_32:
        case DF_TYPE_ENUM_32:
            mp[3] = BrFileGetChar(df->h);
            /* fall through */
        case DF_TYPE_BR_COLOUR:
            mp[2] = BrFileGetChar(df->h);
            mp[1] = BrFileGetChar(df->h);
            mp[0] = BrFileGetChar(df->h);
            break;
        case DF_TYPE_BR_FIXED:
            conv.b[3] = BrFileGetChar(df->h);
            conv.b[2] = BrFileGetChar(df->h);
            conv.b[1] = BrFileGetChar(df->h);
            conv.b[0] = BrFileGetChar(df->h);
            *(br_fixed_ls*)mp = BrFloatToFixed(conv.f);
            break;
        case DF_TYPE_BR_FRACTION_X:
            conv.b[3] = BrFileGetChar(df->h);
            conv.b[2] = BrFileGetChar(df->h);
            conv.b[1] = BrFileGetChar(df->h);
            conv.b[0] = BrFileGetChar(df->h);
            *(br_fraction_x*)mp = BrFloatToFixedFraction(conv.f);
            break;
        case DF_TYPE_BR_UFRACTION_X:
            conv.b[3] = BrFileGetChar(df->h);
            conv.b[2] = BrFileGetChar(df->h);
            conv.b[1] = BrFileGetChar(df->h);
            conv.b[0] = BrFileGetChar(df->h);
            *(br_ufraction_x*)mp = BrFloatToFixedUFraction(conv.f);
            break;
        case DF_TYPE_DOUBLE:
            mp[7] = BrFileGetChar(df->h);
            mp[6] = BrFileGetChar(df->h);
            mp[5] = BrFileGetChar(df->h);
            mp[4] = BrFileGetChar(df->h);
            mp[3] = BrFileGetChar(df->h);
            mp[2] = BrFileGetChar(df->h);
            mp[1] = BrFileGetChar(df->h);
            mp[0] = BrFileGetChar(df->h);
            break;
        case DF_TYPE_BR_VECTOR2_X:
            n = 2;
            goto get_fixed_vector;
        case DF_TYPE_BR_VECTOR3_X:
            n = 3;
            goto get_fixed_vector;
        case DF_TYPE_BR_VECTOR4_X:
            n = 4;
        get_fixed_vector:
            for (i = 0; i < n; i++) {
                conv.b[3] = BrFileGetChar(df->h);
                conv.b[2] = BrFileGetChar(df->h);
                conv.b[1] = BrFileGetChar(df->h);
                conv.b[0] = BrFileGetChar(df->h);
                ((br_fixed_ls*)mp)[i] = BrFloatToFixed(conv.f);
            }
            break;
        case DF_TYPE_BR_VECTOR2_F:
            n = 2;
            goto get_float_vector;
        case DF_TYPE_BR_VECTOR3_F:
            n = 3;
            goto get_float_vector;
        case DF_TYPE_BR_VECTOR4_F:
            n = 4;
        get_float_vector:
            for (i = 0; i < n; i++) {
                conv.b[3] = BrFileGetChar(df->h);
                conv.b[2] = BrFileGetChar(df->h);
                conv.b[1] = BrFileGetChar(df->h);
                conv.b[0] = BrFileGetChar(df->h);
                ((float*)mp)[i] = conv.f;
            }
            break;
        case DF_TYPE_STRUCT:
            DfStructReadBinary(df, sm->extra, mp);
            break;
        case DF_TYPE_ASCIZ:
            for (i = 0; i < 255; i++) {
                c = BrFileGetChar(df->h);
                if (c == '\0' || c == -1) {
                    break;
                }
                tmp_string[i] = c;
            }
            tmp_string[i] = '\0';
            *(char**)mp = BrResStrDup(df->res != NULL ? df->res : fw.res, tmp_string);
            break;
        }
    }

    return 1;
}

// FUNCTION: CARMA2_HW 0x0052ab30
// FUNCTION: CARMA2_SW 0x005256c0
// FUNCTION: CARMA2_CHEAT 0x00530720
int C2_HOOK_STDCALL DfStructSizeBinary(br_datafile* df, br_file_struct* str, void* base) {
    unsigned char* mp;
    unsigned int m;
    br_file_struct_member* sm;
    int bytes;

    bytes = 0;
    for (m = 0, sm = str->members; m < str->nmembers; m++, sm++) {

        switch (scalarTypeConvert(df, sm->type)) {
        case DF_TYPE_BR_INT_8:
        case DF_TYPE_BR_UINT_8:
        case DF_TYPE_ENUM_8:
            bytes += 1;
            break;
        case DF_TYPE_BR_ANGLE:
        case DF_TYPE_BR_INT_16:
        case DF_TYPE_BR_UINT_16:
        case DF_TYPE_ENUM_16:
            bytes += 2;
            break;
        case DF_TYPE_BR_COLOUR:
            bytes += 4;
            break;
        case DF_TYPE_BR_FIXED:
        case DF_TYPE_BR_FRACTION_X:
        case DF_TYPE_BR_UFRACTION_X:
        case DF_TYPE_BR_INT_32:
        case DF_TYPE_BR_UINT_32:
        case DF_TYPE_ENUM_32:
        case DF_TYPE_FLOAT:
        case DF_TYPE_BR_FRACTION_F:
        case DF_TYPE_BR_UFRACTION_F:
            bytes += 4;
            break;
        case DF_TYPE_DOUBLE:
        case DF_TYPE_BR_VECTOR2_F:
        case DF_TYPE_BR_VECTOR2_X:
            bytes += 8;
            break;
        case DF_TYPE_BR_VECTOR3_F:
        case DF_TYPE_BR_VECTOR3_X:
            bytes += 12;
            break;
        case DF_TYPE_BR_VECTOR4_F:
        case DF_TYPE_BR_VECTOR4_X:
            bytes += 16;
            break;
        case DF_TYPE_STRUCT:
            bytes += DfStructSizeBinary(df, sm->extra, base != NULL ? (char*)base + sm->offset : NULL);
            break;
        case DF_TYPE_ASCIZ:
            mp = (unsigned char*)base + sm->offset;
            if (*(char**)mp != NULL) {
                bytes += BrStrLen(*(char**)mp);
            }
            bytes += 1;
            break;
        }
    }

    return bytes;
}

int C2_HOOK_STDCALL EnumFromString(br_file_enum* e, char* str) {
    unsigned int m;

    for (m = 0; m < e->nmembers; m++) {
        if (e->members[m].name[0] == *str && BrStrCmp(e->members[m].name, str) == 0) {
            return e->members[m].value;
        }
    }
    BrFailure("Unknown enum string: %s", str);
    return 0;
}

char* C2_HOOK_STDCALL EnumToString(br_file_enum* e, int num) {
    unsigned int m;

    if (e == NULL) {
        goto fail;
    }
    for (m = 0; m < e->nmembers; m++) {
        if (e->members[m].value == num) {
            return e->members[m].name;
        }
    }
fail:
    BrFailure("Unknown enum %d", num);
    return NULL;
}

// FUNCTION: CARMA2_HW 0x0052ada0
// FUNCTION: CARMA2_SW 0x00525930
// FUNCTION: CARMA2_CHEAT 0x00530990
br_uint_32 C2_HOOK_STDCALL DfStructWriteText(br_datafile* df, br_file_struct* str, void* base) {

    BrFilePrintf(df->h, "  struct    %s\n", str->name);
    StructWriteTextSub(df, str, base, 4);
    return 1;
}

// FUNCTION: CARMA2_HW 0x0052ade0
// FUNCTION: CARMA2_SW 0x00525970
// FUNCTION: CARMA2_CHEAT 0x005309d0
br_uint_32 C2_HOOK_STDCALL StructWriteTextSub(br_datafile* df, br_file_struct* str, void* base, int indent) {
    unsigned int m;
    int i;
    int w;
    int add_comment;
    void* mp;
    br_file_struct_member* sm;

    for (m = 0, sm = str->members; m < str->nmembers; m++, sm++) {
        mp = (char*)base + sm->offset;

        for (i = 0; i < indent; i++) {
            BrFilePutChar(' ', df->h);
        }

#ifdef BRENDER_FIX_BUGS
        /* Leave a space after type names of 10 characters or more */
        BrFilePrintf(df->h, "%-9s ", member_type_names[sm->type]);
#else
        BrFilePrintf(df->h, "%-10s", member_type_names[sm->type]);
#endif

        add_comment = 1;

        switch (scalarTypeConvert(df, sm->type)) {
        case DF_TYPE_BR_INT_8:
            w = BrFilePrintf(df->h, "%d", *(br_int_8*)mp);
            break;
        case DF_TYPE_BR_UINT_8:
            w = BrFilePrintf(df->h, "%u", *(br_uint_8*)mp);
            break;
        case DF_TYPE_BR_INT_16:
            w = BrFilePrintf(df->h, "%d", *(br_int_16*)mp);
            break;
        case DF_TYPE_BR_UINT_16:
            w = BrFilePrintf(df->h, "%u", *(br_uint_16*)mp);
            break;
        case DF_TYPE_BR_INT_32:
            w = BrFilePrintf(df->h, "%d", *(br_int_32*)mp);
            break;
        case DF_TYPE_BR_UINT_32:
            w = BrFilePrintf(df->h, "%u", *(br_uint_32*)mp);
            break;
        case DF_TYPE_BR_FIXED:
            w = BrFilePrintf(df->h, "%g", BrFixedToFloat(*(br_fixed_ls*)mp));
            break;
        case DF_TYPE_BR_ANGLE:
            w = BrFilePrintf(df->h, "%g", BrFixedToFloat(BrFixedMul(*(br_angle*)mp, BrIntToFixed(360))));
            break;
        case DF_TYPE_FLOAT:
        case DF_TYPE_BR_FRACTION_F:
        case DF_TYPE_BR_UFRACTION_F:
            w = BrFilePrintf(df->h, "%g", (double)*(float*)mp);
            break;
        case DF_TYPE_DOUBLE:
            w = BrFilePrintf(df->h, "%g", *(double*)mp);
            break;
        case DF_TYPE_ENUM_8:
            w = BrFilePrintf(df->h, "%s", EnumToString(sm->extra, *(br_uint_8*)mp));
            break;
        case DF_TYPE_ENUM_16:
            w = BrFilePrintf(df->h, "%s", EnumToString(sm->extra, *(br_uint_16*)mp));
            break;
        case DF_TYPE_ENUM_32:
            w = BrFilePrintf(df->h, "%s", EnumToString(sm->extra, *(br_uint_32*)mp));
            break;
        case DF_TYPE_STRUCT:
            w = BrFilePrintf(df->h, "%s", ((br_file_struct*)sm->extra)->name);
            add_comment = 0;
            if (sm->name != NULL) {
                for (i = w; i < 40; i++) {
                    BrFilePutChar(' ', df->h);
                }
                BrFilePrintf(df->h, " # %s", sm->name);
            }
            BrFilePutChar('\n', df->h);
            StructWriteTextSub(df, sm->extra, mp, indent + 2);
            break;
        case DF_TYPE_ASCIZ:
            if (*(char**)mp != NULL) {
                w = BrFilePrintf(df->h, "\"%s\"", *(char**)mp);
            } else {
                w = BrFilePrintf(df->h, "NULL");
            }
            break;
        case DF_TYPE_BR_COLOUR:
            w = BrFilePrintf(df->h, "%d,%d,%d", (br_uint_8)((*(br_uint_32*)mp) >> 16), (br_uint_8)((*(br_uint_32*)mp) >> 8), (br_uint_8)((*(br_uint_32*)mp)));
            break;
        case DF_TYPE_BR_FRACTION_X:
            w = BrFilePrintf(df->h, "%g", (double)BrFixedFractionToFloat(*(br_fraction_x*)mp));
            break;
        case DF_TYPE_BR_UFRACTION_X:
            w = BrFilePrintf(df->h, "%g", (double)BrFixedUFractionToFloat(*(br_fraction_x*)mp));
            break;
        case DF_TYPE_BR_VECTOR2_X:
            w = BrFilePrintf(df->h, "%g,%g", BrFixedToFloat(((br_fixed_ls*)mp)[0]), BrFixedToFloat(((br_fixed_ls*)mp)[1]));
            break;
        case DF_TYPE_BR_VECTOR3_X:
            w = BrFilePrintf(df->h, "%g,%g,%g", BrFixedToFloat(((br_fixed_ls*)mp)[0]), BrFixedToFloat(((br_fixed_ls*)mp)[1]), BrFixedToFloat(((br_fixed_ls*)mp)[2]));
            break;
        case DF_TYPE_BR_VECTOR4_X:
            w = BrFilePrintf(df->h, "%g,%g,%g,%g", BrFixedToFloat(((br_fixed_ls*)mp)[0]), BrFixedToFloat(((br_fixed_ls*)mp)[1]), BrFixedToFloat(((br_fixed_ls*)mp)[2]), BrFixedToFloat(((br_fixed_ls*)mp)[3]));
            break;
        case DF_TYPE_BR_VECTOR2_F:
            w = BrFilePrintf(df->h, "%g,%g", ((float*)mp)[0], ((float*)mp)[1]);
            break;
        case DF_TYPE_BR_VECTOR3_F:
            w = BrFilePrintf(df->h, "%g,%g,%g", ((float*)mp)[0], ((float*)mp)[1], ((float*)mp)[2]);
            break;
        case DF_TYPE_BR_VECTOR4_F:
            w = BrFilePrintf(df->h, "%g,%g,%g,%g", ((float*)mp)[0], ((float*)mp)[1], ((float*)mp)[2], ((float*)mp)[3]);
            break;
        }
        if (add_comment && sm->name != NULL) {
            for (i = w; i < 40; i++) {
                BrFilePutChar(' ', df->h);
            }
            BrFilePrintf(df->h, " # %s\n", sm->name);
        }
    }
    return 1;
}

// FUNCTION: CARMA2_HW 0x0052b5b0
// FUNCTION: CARMA2_CHEAT 0x005311a0
br_uint_32 C2_HOOK_STDCALL DfStructReadText(br_datafile* df, br_file_struct* str, void* base) {
    char* id;
    char* data;

    TextReadLine(df, &id, &data);
    if (BrStrCmp(id, "struct") != 0) {
        BrFailure("Unknown text identifer \"%s\"", id);
    }
    if (BrStrCmp(data, str->name) != 0) {
        BrFailure("Incorrect structure name \"%s\"", data);
    }
    StructReadTextSub(df, str, base);
    return 1;
}

// FUNCTION: CARMA2_HW 0x0052b720
// FUNCTION: CARMA2_SW 0x005262b0
// FUNCTION: CARMA2_CHEAT 0x00531310
br_uint_32 C2_HOOK_STDCALL StructReadTextSub(br_datafile* df, br_file_struct* str, void* base) {
    unsigned int m, r, g, b;
    int i, n;
    void* mp;
    br_file_struct_member* sm;
    char *id, *data, *ep;

    for (m = 0, sm = str->members; m < str->nmembers; m++, sm++) {
        mp = (char*)base + sm->offset;

        if (!TextReadLine(df, &id, &data)) {
            BrFailure("Unexpected EOF in strructure");
        }
        if (BrStrCmp(id, member_type_names[sm->type]) != 0) {
            BrFailure("Unknown member identifer \"%s\"", id);
        }

        switch (scalarTypeConvert(df, sm->type)) {
        case DF_TYPE_BR_INT_8:
            *(br_int_8*)mp = (br_int_8)BrStrToL(data, NULL, 0);
            break;
        case DF_TYPE_BR_UINT_8:
            *(br_uint_8*)mp = (br_uint_8)BrStrToUL(data, NULL, 0);
            break;
        case DF_TYPE_BR_INT_16:
            *(br_int_16*)mp = (br_int_16)BrStrToL(data, NULL, 0);
            break;
        case DF_TYPE_BR_UINT_16:
            *(br_uint_16*)mp = (br_uint_16)BrStrToUL(data, NULL, 0);
            break;
        case DF_TYPE_BR_COLOUR:
            r = BrStrToUL(data, &ep, 0);
            if (*ep != ',') {
                BrFailure("Incorrect colour");
            }
            g = BrStrToUL(ep + 1, &ep, 0);
            if (*ep != ',') {
                BrFailure("Incorrect colour");
            }
            b = BrStrToUL(ep + 1, &ep, 0);
            *(br_colour*)mp = BR_COLOUR_RGB(r, g, b);
            break;
        case DF_TYPE_BR_INT_32:
            *(br_int_32*)mp = (br_int_32)BrStrToL(data, NULL, 0);
            break;
        case DF_TYPE_BR_UINT_32:
            *(br_uint_32*)mp = (br_uint_32)BrStrToUL(data, NULL, 0);
            break;
        case DF_TYPE_BR_FIXED:
            *(br_fixed_ls*)mp = BrFloatToFixed(BrStrToD(data, NULL));
            break;
        case DF_TYPE_BR_FRACTION_X:
            *(br_fixed_ss*)mp = BrFloatToFixedFraction(BrStrToD(data, NULL));
            break;
        case DF_TYPE_BR_UFRACTION_X:
            *(br_fixed_su*)mp = BrFloatToFixedUFraction(BrStrToD(data, NULL));
            break;
        case DF_TYPE_BR_ANGLE:
            *(br_angle*)mp = BrFixedMulDiv(BrFloatToFixed(BrStrToF(data, NULL)), BrIntToFixed(1), BrIntToFixed(360));
            break;
        case DF_TYPE_FLOAT:
        case DF_TYPE_BR_FRACTION_F:
        case DF_TYPE_BR_UFRACTION_F:
            *(float*)mp = BrStrToF(data, NULL);
            break;
        case DF_TYPE_DOUBLE:
            *(double*)mp = BrStrToD(data, NULL);
            break;
        case DF_TYPE_ENUM_8:
            *(br_uint_8*)mp = EnumFromString(sm->extra, data);
            break;
        case DF_TYPE_ENUM_16:
            *(br_uint_16*)mp = EnumFromString(sm->extra, data);
            break;
        case DF_TYPE_ENUM_32:
            *(br_uint_32*)mp = EnumFromString(sm->extra, data);
            break;
        case DF_TYPE_BR_VECTOR2_X:
            n = 2;
            goto get_fixed_vector;
        case DF_TYPE_BR_VECTOR3_X:
            n = 3;
            goto get_fixed_vector;
        case DF_TYPE_BR_VECTOR4_X:
            n = 4;
        get_fixed_vector:
            for (i = 0; i < n; i++) {
                while (*data == ',' || ISSPACE(*data)) {
                    data++;
                }
                if (*data == '\0') {
                    BrFailure("Incorrect vector");
                }
                ((br_vector4_x*)mp)->v[i] = BrFloatToFixed(BrStrToF(data, NULL));
                while (*data != '\0' && *data != ',' && !ISSPACE(*data)) {
                    data++;
                }
            }
            break;
        case DF_TYPE_BR_VECTOR2_F:
            n = 2;
            goto get_float_vector;
        case DF_TYPE_BR_VECTOR3_F:
            n = 3;
            goto get_float_vector;
        case DF_TYPE_BR_VECTOR4_F:
            n = 4;
        get_float_vector:
            for (i = 0; i < n; i++) {
                while (*data == ',' || ISSPACE(*data)) {
                    data++;
                }
                if (*data == '\0') {
                    BrFailure("Incorrect vector");
                }
                ((br_vector4_f*)mp)->v[i] = BrStrToF(data, NULL);
                while (*data != '\0' && *data != ',' && !ISSPACE(*data)) {
                    data++;
                }
            }
            break;
        case DF_TYPE_STRUCT:
            if (BrStrCmp(data, ((br_file_struct*)sm->extra)->name) != 0) {
                BrFailure("Incorrect structure name \"%s\"", data);
            }
            StructReadTextSub(df, sm->extra, mp);
            break;
        case DF_TYPE_ASCIZ:
            if (BrStrCmp(data, "NULL") == 0 || *data != '"') {
                *(char**)mp = NULL;
            } else {
                *(char**)mp = BrResStrDup(df->res != NULL ? df->res : fw.res, data + 1);
            }
            break;
        }
    }

    return 1;
}

// FUNCTION: CARMA2_HW 0x0052be60
// FUNCTION: CARMA2_SW 0x005269f0
// FUNCTION: CARMA2_CHEAT 0x00531a50
int C2_HOOK_STDCALL DfStructSizeText(br_datafile* df, br_file_struct* str, void* base) {
    unsigned int m;
    br_file_struct_member* sm;
    int lines;

    lines = 1;
    for (m = 0, sm = str->members; m < str->nmembers; m++, sm++) {
        if (sm->type == DF_TYPE_STRUCT) {
            lines += DfStructSizeText(df, sm->extra, (br_uint_8*)base + sm->offset);
        } else {
            lines++;
        }
    }
    return lines;
}

// FUNCTION: CARMA2_HW 0x0052beb0
// FUNCTION: CARMA2_SW 0x00526a40
// FUNCTION: CARMA2_CHEAT 0x00531aa0
br_uint_32 C2_HOOK_STDCALL DfStructWriteArray(br_datafile* df, br_file_struct* str, void* base, int n) {
    char* cp;
    int i;

    cp = (char*)base;
    for (i = 0; i < n; i++) {
        df->prims->struct_write(df, str, cp);
        cp += str->mem_size;
    }
    return i;
}

// FUNCTION: CARMA2_HW 0x0052bef0
// FUNCTION: CARMA2_SW 0x00526a80
// FUNCTION: CARMA2_CHEAT 0x00531ae0
br_uint_32 C2_HOOK_STDCALL DfStructReadArray(br_datafile* df, br_file_struct* str, void* base, int n) {
    char* cp;
    int i;

    for (cp = base, i = 0; i < n; i++, cp += str->mem_size) {
        if (BrFileEof(df->h) != 0) {
            break;
        }
        df->prims->struct_read(df, str, cp);
    }
    return i;
}

// FUNCTION: CARMA2_HW 0x0052bf40
// FUNCTION: CARMA2_SW 0x00526ad0
// FUNCTION: CARMA2_CHEAT 0x00531b30
int C2_HOOK_STDCALL DfChunkWriteText(br_datafile* df, br_uint_32 id, br_uint_32 length) {

    if (id < BR_ASIZE(ChunkNames)) {
        BrFilePrintf(df->h, "*%-16s %d\n", ChunkNames[id], length);
    } else {
        BrFilePrintf(df->h, "*0x%08x %d\n", id, length);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0052bf90
// FUNCTION: CARMA2_SW 0x00526b20
// FUNCTION: CARMA2_CHEAT 0x00531b80
int C2_HOOK_STDCALL DfChunkReadText(br_datafile* df, br_uint_32* plength) {
    int i;
    char* id;
    char* data;

    if (TextReadLine(df, &id, &data) == 0) {
        return -1;
    }
    if (*id != '*') {
        BrFailure("Chunk ID not found");
    }
    id++;
    if (*id == '0') {
        i = BrStrToUL(id, NULL, 0);
    } else {
        for (i = 0; i < BR_ASIZE(ChunkNames); i++) {
            if (BrStrCmp(ChunkNames[i], id) == 0) {
                break;
            }
        }
        if (i >= BR_ASIZE(ChunkNames)) {
            BrFailure("Chunk ID not known: %s", id);
        }
    }
    if (plength != NULL) {
        *plength = BrStrToUL(data, NULL, 0);
    }
    return i;
}

// FUNCTION: CARMA2_HW 0x0052c050
// FUNCTION: CARMA2_SW 0x00526be0
// FUNCTION: CARMA2_CHEAT 0x00531c40
int C2_HOOK_STDCALL DfChunkWriteBinary(br_datafile* df, br_uint_32 id, br_uint_32 length) {
    br_uint_32 l;

    l = BrSwap32(id);
    BrFileWrite(&l, sizeof(br_uint_32), 1, df->h);
    l = BrSwap32(length);
    BrFileWrite(&l, sizeof(br_uint_32), 1, df->h);
    return 0;
}

// FUNCTION: CARMA2_HW 0x0052c0b0
// FUNCTION: CARMA2_SW 0x00526c40
// FUNCTION: CARMA2_CHEAT 0x00531ca0
int C2_HOOK_STDCALL DfChunkReadBinary(br_datafile* df, br_uint_32* plength) {
    br_uint_32 id;
    br_uint_32 l;

    if (BrFileEof(df->h) != 0) {
        return -1;
    }
    BrFileRead(&id, sizeof(br_uint_32), 1, df->h);
    if (BrFileEof(df->h) != 0) {
        return -1;
    }
    id = BrSwap32(id);
    BrFileRead(&l, sizeof(br_uint_32), 1, df->h);
    if (BrFileEof(df->h) != 0) {
        return -1;
    }
    if (plength != NULL) {
        *plength = BrSwap32(l);
    }
    return id;
}

// FUNCTION: CARMA2_HW 0x0052c160
// FUNCTION: CARMA2_SW 0x00526cf0
// FUNCTION: CARMA2_CHEAT 0x00531d50
void C2_HOOK_STDCALL DfCountWriteText(br_datafile* df, br_uint_32 count) {

    BrFilePrintf(df->h, " count %d\n", count);
}

// FUNCTION: CARMA2_HW 0x0052c180
// FUNCTION: CARMA2_SW 0x00526d10
// FUNCTION: CARMA2_CHEAT 0x00531d70
br_uint_32 C2_HOOK_STDCALL DfCountReadText(br_datafile* df) {
    char* id;
    char* data;

    TextReadLine(df, &id, &data);
    if (BrStrCmp(id, "count") != 0) {
        BrFailure("no element count for chunk");
    }
    return BrStrToUL(data, NULL, 0);
}

// FUNCTION: CARMA2_HW 0x0052c1d0
// FUNCTION: CARMA2_SW 0x00526d60
// FUNCTION: CARMA2_CHEAT 0x00531dc0
void C2_HOOK_STDCALL DfCountWriteBinary(br_datafile* df, br_uint_32 count) {
    br_uint_32 l;

    l = BrSwap32(count);
    BrFileWrite(&l, sizeof(l), 1, df->h);
}

// FUNCTION: CARMA2_HW 0x0052c200
// FUNCTION: CARMA2_SW 0x00526d90
// FUNCTION: CARMA2_CHEAT 0x00531df0
br_uint_32 C2_HOOK_STDCALL DfCountReadBinary(br_datafile* df) {
    br_uint_32 l;

    BrFileRead(&l, sizeof(br_uint_32), 1, df->h);
    return BrSwap32(l);
}

// FUNCTION: CARMA2_HW 0x0052c230
// FUNCTION: CARMA2_SW 0x00526dc0
// FUNCTION: CARMA2_CHEAT 0x00531e20
int C2_HOOK_STDCALL DfCountSizeText(br_datafile* df) {

    return 1;
}

// FUNCTION: CARMA2_HW 0x0052c240
// FUNCTION: CARMA2_SW 0x00526dd0
// FUNCTION: CARMA2_CHEAT 0x00531e30
int C2_HOOK_STDCALL DfCountSizeBinary(br_datafile* df) {

    return sizeof(br_uint_32);
}

br_uint_8* C2_HOOK_STDCALL BlockWriteSetup(void* base, int block_size, int block_stride, int block_count, int size) {
    int b;
    br_uint_8* block;
    br_uint_8* sp;
    br_uint_8* dp;

    if (block_stride == block_size) {
        block_size *= block_count;
        block_count = 1;
    }
    if (size == 1 && block_count == 1) {
        return base;
    }
    block = BrScratchAllocate(block_count * block_size * size);
    sp = base;
    dp = block;
    for (b = 0; b < block_count; b++) {
        BrMemCpy(dp, sp, block_size * size);
        sp += block_stride;
        dp += block_size * size;
    }
    BrSwapBlock(block, block_size * block_count, size);
    return block;
}

// FUNCTION: CARMA2_HW 0x0052c250
// FUNCTION: CARMA2_SW 0x00526de0
// FUNCTION: CARMA2_CHEAT 0x00531e40
int C2_HOOK_STDCALL DfBlockWriteText(br_datafile* df, void* base, int block_size, int block_stride, int block_count, int size) {
    int i;
    br_uint_8* cp;
    br_uint_8* block;
    int count;

    count = block_count * block_size;
    block = BlockWriteSetup(base, block_size, block_stride, block_count, size);
    BrFilePrintf(df->h, "  block %d\n", count);
    BrFilePrintf(df->h, "  size %d\n", size);
    for (i = 0, cp = block; i < size * count; i++, cp++) {
        if ((i % 32) == 0) {
            BrFilePrintf(df->h, "    %08x: %02x", i, *cp);
        } else {
            BrFilePrintf(df->h, "%02x", *cp);
        }
        if ((i % 32) == 31) {
            BrFilePutChar('\n', df->h);
        }
    }
    if ((i % 32) != 0) {
        BrFilePutChar('\n', df->h);
    }
    if (block != base) {
        BrScratchFree(block);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0052c3d0
// FUNCTION: CARMA2_SW 0x00526f60
// FUNCTION: CARMA2_CHEAT 0x00531fc0
void* C2_HOOK_STDCALL DfBlockReadText(br_datafile* df, void* base, int* count, int size, int mtype) {
    char* id;
    char* data;
    int l;
    int s;
    int a;
    char b[3];

    TextReadLine(df, &id, &data);
    if (BrStrCmp(id, "block") != 0) {
        BrFailure("no block");
    }
    l = BrStrToUL(data, NULL, 0);
    TextReadLine(df, &id, &data);
    if (BrStrCmp(id, "size") != 0) {
        BrFailure("no size");
    }
    s = BrStrToUL(data, NULL, 0);
    if (s != size) {
        BrFailure("block size mismatch");
    }
    if (base == NULL) {
        base = BrResAllocate(df->res ? df->res : fw.res, l * size, mtype);
    } else {
        if (*count < l) {
            BrFailure("DfBlockReadText: block too long: %d", l);
        }
    }
    *count = l;
    for (a = 0; a < l * size;) {
        TextReadLine(df, &id, &data);
        if (a != BrStrToL(id, NULL, 16)) {
            BrFailure("block address mismatch");
        }
        while ((data[0] != '\0') && (data[1] != '\0')) {
            b[0] = data[0];
            b[1] = data[1];
            b[2] = '\0';
            ((br_uint_8*)base)[a] = (br_uint_8)BrStrToUL(b, NULL, 16);
            data += 2;
            a++;
        }
    }
    BrSwapBlock(base, l, size);
    return base;
}

// FUNCTION: CARMA2_HW 0x0052c570
// FUNCTION: CARMA2_SW 0x00527100
// FUNCTION: CARMA2_CHEAT 0x00532160
int C2_HOOK_STDCALL DfBlockWriteBinary(br_datafile* df, void* base, int block_size, int block_stride, int block_count, int size) {
    int count;
    br_uint_32 l;
    br_uint_32 s;
    void* block;

    count = block_size * block_count;
    l = BrSwap32(count);
    s = BrSwap32(size);
    block = BlockWriteSetup(base, block_size, block_stride, block_count, size);
    BrFileWrite(&l, sizeof(l), 1, df->h);
    BrFileWrite(&s, sizeof(s), 1, df->h);
    BrFileWrite(block, count, size, df->h);
    if (block != base) {
        BrScratchFree(block);
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0052c690
// FUNCTION: CARMA2_SW 0x00527220
// FUNCTION: CARMA2_CHEAT 0x00532280
void* C2_HOOK_STDCALL DfBlockReadBinary(br_datafile* df, void* base, int* count, int size, int mtype) {
    int l;
    int s;

    BrFileRead(&l, 4, 1, df->h);
    l = BrSwap32(l);
    BrFileRead(&s, 4, 1, df->h);
    s = BrSwap32(s);
    if (s != size) {
        BrFailure("block size mismatch");
    }
    if (base == NULL) {
        base = BrResAllocate(df->res != NULL ? df->res : fw.res, size * l, mtype);
    } else if (*count < l) {
        BrFailure("DfBlockReadBinary: block too long: %d", l);
    }
    *count = l;
    BrFileRead(base, l, size, df->h);
    BrSwapBlock(base, l, size);
    return base;
}

// FUNCTION: CARMA2_HW 0x0052c780
// FUNCTION: CARMA2_SW 0x00527310
// FUNCTION: CARMA2_CHEAT 0x00532370
int C2_HOOK_STDCALL DfBlockSizeText(br_datafile* df, void* base, int block_size, int block_stride, int block_count, int size) {

    return ((size * block_count * block_size + (32 - 1)) / 32) + 2;
}

// FUNCTION: CARMA2_HW 0x0052c7a0
// FUNCTION: CARMA2_SW 0x00527330
// FUNCTION: CARMA2_CHEAT 0x00532390
int C2_HOOK_STDCALL DfBlockSizeBinary(br_datafile* df, void* base, int block_size, int block_stride, int block_count, int size) {

    return size * block_count * block_size + 8;
}

// FUNCTION: CARMA2_HW 0x0052c7c0
// FUNCTION: CARMA2_SW 0x00527350
// FUNCTION: CARMA2_CHEAT 0x005323b0
char* C2_HOOK_STDCALL DfNameReadText(br_datafile* df, char* name) {
    char* data;
    char* id;

    TextReadLine(df, &id, &data);
    if (BrStrCmp(id, "name") != 0) {
        BrFailure("no name");
    }
    if (data == NULL || *data != '"') {
        BrFailure("no name string");
    }
    BrStrNCpy(name, data + 1, 0xff);
    name[0xff] = '\0';
    return name;
}

// FUNCTION: CARMA2_HW 0x0052c840
// FUNCTION: CARMA2_SW 0x005273d0
// FUNCTION: CARMA2_CHEAT 0x00532430
int C2_HOOK_STDCALL DfNameWriteText(br_datafile* df, const char* name) {

    if (name == NULL) {
        name = "NULL";
    }
    BrFilePrintf(df->h, "  name \"%s\"\n", name);
    return 0;
}

// FUNCTION: CARMA2_HW 0x0052c870
// FUNCTION: CARMA2_SW 0x00527400
// FUNCTION: CARMA2_CHEAT 0x00532460
int C2_HOOK_STDCALL DfNameSizeText(br_datafile* df, char* name) {

    return 1;
}

// FUNCTION: CARMA2_HW 0x0052c880
// FUNCTION: CARMA2_SW 0x00527410
// FUNCTION: CARMA2_CHEAT 0x00532470
char* C2_HOOK_STDCALL DfNameReadBinary(br_datafile* df, char* name) {
    int c;
    int i;

    for (i = 0; i < 255; i++) {
        c = BrFileGetChar(df->h);
        if ((c == 0) || (c == -1)) {
            break;
        }
        name[i] = c;
    }
    name[i] = '\0';
    return name;
}

// FUNCTION: CARMA2_HW 0x0052c8c0
// FUNCTION: CARMA2_SW 0x00527450
// FUNCTION: CARMA2_CHEAT 0x005324b0
int C2_HOOK_STDCALL DfNameWriteBinary(br_datafile* df, const char* name) {

    if (name != NULL) {
        BrFileWrite(name, 1, BrStrLen(name), df->h);
    }
    BrFilePutChar('\0', df->h);
    return 0;
}

// FUNCTION: CARMA2_HW 0x0052c900
// FUNCTION: CARMA2_SW 0x00527490
// FUNCTION: CARMA2_CHEAT 0x005324f0
int C2_HOOK_STDCALL DfNameSizeBinary(br_datafile* df, char* name) {

    if (name != NULL) {
        return BrStrLen(name) + 1;
    }
    return 1;
}

// FUNCTION: CARMA2_HW 0x0052c920
// FUNCTION: CARMA2_SW 0x005274b0
// FUNCTION: CARMA2_CHEAT 0x00532510
int C2_HOOK_STDCALL DfSkipText(br_datafile* df, br_uint_32 length) {
    char* id;
    char* data;

    while ((BrFileEof(df->h) == 0) && (length != 0)) {
        TextReadLine(df, &data, &id);
        length--;
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0052c970
// FUNCTION: CARMA2_SW 0x00527500
// FUNCTION: CARMA2_CHEAT 0x00532560
int C2_HOOK_STDCALL DfSkipBinary(br_datafile* df, br_uint_32 length) {
    BrFileAdvance(length, df->h);
    return 0;
}

// FUNCTION: CARMA2_HW 0x0052c990
// FUNCTION: CARMA2_SW 0x00527520
// FUNCTION: CARMA2_CHEAT 0x00532580
int C2_HOOK_STDCALL DfChunksInterpret(br_datafile* df, br_chunks_table* table) {
    br_uint_32 length;
    br_uint_32 count;
    br_uint_32 id;
    int r;
    int i;

    while (1) {
        id = df->prims->chunk_read(df, &length);
        // LOG_DEBUG("chunk id=%d, len=%d", id, length);
        if (id == (br_uint_32)-1) {
            break;
        }
        for (i = 0; i < table->nentries; i++) {
            if (table->entries[i].id == id) {
                break;
            }
        }
        if (i >= table->nentries) {
            df->prims->skip(df, length);
        } else {
            if (table->entries[i].has_count != 0) {
                count = df->prims->count_read(df);
            } else {
                count = 0;
            }
            r = table->entries[i].handler(df, id, length, count);
            if (r != 0) {
                return r;
            }
        }
    }
    return 0;
}

// FUNCTION: CARMA2_HW 0x0052ca30
// FUNCTION: CARMA2_SW 0x005275c0
// FUNCTION: CARMA2_CHEAT 0x00532620
void C2_HOOK_STDCALL BrNullOther(void) {

    // Yes, "invalid" is misspelled.
    BrFatal("datafile.c", 1825, "Invald file primitive call");
}

// FUNCTION: CARMA2_HW 0x0052cb40
// FUNCTION: CARMA2_SW 0x005276d0
int C2_HOOK_CDECL DfFileIdentify(const br_uint_8* magics, br_size_t n_magics) {
    // GLOBAL: CARMA2_HW 0x00667508
    // GLOBAL: CARMA2_SW 0x00661ae8
    static const char text_magics[8] = { '*', 'F', 'I', 'L', 'E', '_', 'I', 'N' };
    // GLOBAL: CARMA2_HW 0x00667510
    // GLOBAL: CARMA2_SW 0x00661af0
    static const char binary_magics[8] = { '\0', '\0', '\0', '\x12', '\0', '\0', '\0', '\b' };

    if (BrMemCmp(magics, text_magics, sizeof(text_magics)) == 0) {
        return BR_FS_MODE_TEXT;
    }
    if (BrMemCmp(magics, binary_magics, sizeof(binary_magics)) == 0) {
        return BR_FS_MODE_BINARY;
    }
    // file does not match magics
    return BR_FS_MODE_UNKNOWN;
}

// FUNCTION: CARMA2_HW 0x0052ca50
// FUNCTION: CARMA2_SW 0x005275e0
// FUNCTION: CARMA2_CHEAT 0x00532640
br_datafile* C2_HOOK_STDCALL DfOpen(const char* name, int write, br_token scalar_type) {
    int mode;
    void* h;
    br_datafile* df;
    br_file_primitives* prims;

    mode = fw.open_mode;
    if (write != 0) {
        h = BrFileOpenWrite(name, fw.open_mode);
    } else {
        h = BrFileOpenRead(name, 8u, DfFileIdentify, &mode);
    }
    if (h == NULL) {
        return NULL;
    }
    df = BrResAllocate(fw.res, sizeof(br_datafile), BR_MEMORY_DATAFILE);
    df->h = h;
    df->prims = &_BrFilePrimsNull;
    df->scalar_type = scalar_type;

    switch (mode) {
    case BR_FS_MODE_BINARY:
        if (write) {
            prims = &_BrFilePrimsWriteBinary;
        } else {
            prims = &_BrFilePrimsReadBinary;
        }
        df->prims = prims;
        break;
    case BR_FS_MODE_TEXT:
        if (write) {
            prims = &_BrFilePrimsWriteText;
        } else {
            prims = &_BrFilePrimsReadText;
        }
        df->prims = prims;
        break;
    }
    if (DatafileStackTop >= (int)BR_ASIZE(DatafileStack)) {
        BrFailure("DatafileStack Overflow");
    }
    DatafileStack[DatafileStackTop].type = BR_MEMORY_FILE;
    DatafileStack[DatafileStackTop].value = df;
    DatafileStack[DatafileStackTop].count = 1;
    DatafileStackTop++;
    return df;
}

// FUNCTION: CARMA2_HW 0x0052cb80
// FUNCTION: CARMA2_SW 0x00527710
// FUNCTION: CARMA2_CHEAT 0x00532770
void C2_HOOK_STDCALL DfClose(br_datafile* df) {

    while (DfTopType() != BR_MEMORY_FILE) {
        DfPop(DfTopType(), NULL);
    }
    DfPop(BR_MEMORY_FILE, NULL);
    BrFileClose(df->h);
    BrResFree(df);
}

// FUNCTION: CARMA2_HW 0x0052cc50
// FUNCTION: CARMA2_SW 0x005277e0
int C2_HOOK_CDECL BrWriteModeSet(int mode) {
    int old;

    old = fw.open_mode;
    fw.open_mode = mode;
    return old;
}
