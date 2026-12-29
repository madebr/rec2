/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "image.h"

#include "loader.h"
#include "brlists.h"
#include "fwsetup.h"
#include "pattern.h"
#include "resource.h"
#include "scratch.h"

#include "core/host/himage.h"
#include "core/std/brstdlib.h"

#include "br_platform.h"

// FUNCTION: CARMA2_HW 0x0052fed0
// FUNCTION: CARMA2_SW 0x0052b570
// FUNCTION: CARMA2_CHEAT 0x00535ac0
br_boolean C2_HOOK_CDECL BrImageAdd(br_image* img) {
    BrAddHead(&fw.images, &img->node);
    return 1;
}

// FUNCTION: CARMA2_HW 0x0052fef0
// FUNCTION: CARMA2_SW 0x0052b590
// FUNCTION: CARMA2_CHEAT 0x00535ae0
br_boolean C2_HOOK_CDECL BrImageRemove(br_image* img) {
    BrRemove(&img->node);
    return 1;
}

// FUNCTION: CARMA2_HW 0x0052ff10
// FUNCTION: CARMA2_SW 0x0052b5b0
// FUNCTION: CARMA2_CHEAT 0x00535b00
br_image* C2_HOOK_CDECL BrImageFind(const char* pattern) {
    char* c;
    br_image* img;

    c = BrStrRChr(pattern, '.');
    if (c != NULL && (BrStrICmp(c, ".dll") == 0 || BrStrICmp(c, ".bdd") == 0 || BrStrICmp(c, ".bed") == 0)) {
        *c = '\0';
    }
    for (img = (br_image*)fw.images.head; img->node.next != NULL; img = (br_image*)img->node.next) {
        if (BrNamePatternMatch(pattern, img->identifier) != 0) {
            return img;
        }
    }
    return NULL;
}

br_image* C2_HOOK_STDCALL imageLoadHost(const char* name) {
    br_image* img;
    void* host_image;

    host_image = HostImageLoad(name);
    if (host_image != NULL) {
        img = BrResAllocate(NULL, sizeof(br_image), BR_MEMORY_IMAGE);
        img->identifier = BrResStrDup(img, name);
        img->type = 3;
        img->type_pointer = host_image;
    } else {
        img = NULL;
    }
    return img;
}

// FUNCTION: CARMA2_HW 0x0052ffa0
// FUNCTION: CARMA2_SW 0x0052b640
// FUNCTION: CARMA2_CHEAT 0x00535b90
br_image* C2_HOOK_CDECL BrImageReference(const char* name) {
    const char* suffix;
    char* suffix2;
    char* scratch;
    br_image* img;

    scratch = BrScratchString();
    img = BrImageFind(name);
    if (img != NULL) {
        img->ref_count++;
        return img;
    }
    for (suffix = name; *suffix != '\0' && *suffix != '.'; suffix++) {
    }
    if (*suffix == '\0') {
        if (img == NULL) {
            BrStrCpy(scratch, name);
            BrStrCat(scratch, ".BDD");
            img = ImageLoad(scratch);
        }
        if (img == NULL) {
            img = imageLoadHost(name);
        }
        if (img == NULL) {
            BrStrCpy(scratch, name);
            BrStrCat(scratch, ".DLL");
            img = ImageLoad(scratch);
        }
    } else if (BrStrICmp(suffix, ".bdd") == 0 || BrStrICmp(suffix, ".bed") == 0) {
        if (img == NULL) {
            img = ImageLoad(name);
        }
        if (img == NULL) {
            img = imageLoadHost(name);
        }
    } else {
        if (img == NULL) {
            img = imageLoadHost(name);
        }
        if (img == NULL) {
            img = ImageLoad(name);
        }
    }

    if (img != NULL) {
        for (suffix2 = img->identifier; *suffix != '\0' && *suffix != '.'; suffix++) {
        }
        if (suffix2 != NULL) {
            *suffix2 = '\0';
        }
        BrResAdd(fw.res, img);
        BrAddHead(&fw.images, &img->node);
    }
    return img;
}

// FUNCTION: CARMA2_HW 0x00530260
void* C2_HOOK_STDCALL imageLookupName(br_image* img, const char* name, br_uint_32 hint) {
    int c;
    int limit;
    int base;

    if (hint < img->n_names && BrStrCmp(name, img->names[hint]) == 0) {
        return img->functions[img->name_ordinals[hint]];
    }
    limit = img->n_names;
    base = 0;
    while (limit != 0) {
        c = BrStrCmp(name, img->names[base + limit / 2]);
        if (c < 0) {
            limit = limit / 2;
        } else if (c > 0) {
            base += limit / 2 + 1;
            limit = limit - (limit / 2 + 1);
        } else {
            return img->functions[img->name_ordinals[base + limit / 2]];
        }
    }
    return NULL;
}

// FUNCTION: CARMA2_HW 0x005301e0
// FUNCTION: CARMA2_SW 0x0052b880
// FUNCTION: CARMA2_CHEAT 0x00535dd0
void* C2_HOOK_CDECL BrImageLookupName(br_image* img, const char* name, br_uint_32 hint) {
    char* scratch;
    void* p;

    scratch = BrScratchString();
    if (img->type == 3) {
        return HostImageLookupName(img->type_pointer, name, hint);
    }
    p = imageLookupName(img, name, hint);
    if (p != NULL) {
        return p;
    }
    if (*name == '_') {
        p = imageLookupName(img, &name[1], hint);
        if (p != NULL) {
            return p;
        }
    }
    scratch[0] = '_';
    BrStrCpy(&scratch[1], name);
    return imageLookupName(img, scratch, hint);
}

// FUNCTION: CARMA2_HW 0x00530320
// FUNCTION: CARMA2_SW 0x0052b9c0
// FUNCTION: CARMA2_CHEAT 0x00535f10
void* C2_HOOK_CDECL BrImageLookupOrdinal(br_image* img, br_uint_32 ordinal) {

    if (img->type == 3) {
        return HostImageLookupOrdinal(img->type_pointer, ordinal);
    }
    if (ordinal - img->ordinal_base > img->n_functions) {
        return NULL;
    }
    return img->functions[ordinal - img->ordinal_base];
}

// FUNCTION: CARMA2_HW 0x00530360
// FUNCTION: CARMA2_SW 0x0052ba00
// FUNCTION: CARMA2_CHEAT 0x00535f50
void C2_HOOK_CDECL BrImageDereference(br_image* image) {
    int i;
    image->ref_count--;

    if (image->ref_count > 0) {
        return;
    }
    switch (image->type) {
        case 2:
            return;
        case 3:
            HostImageUnload(image->type_pointer);
            break;
        case 1:
            break;
    }
#ifdef BRENDER_FIX_BUGS
    /* Added by rec2: fixes DEP */
    for (i = 0; i < image->n_sections; i++) {
        PDMapImageSection(image->sections[i].base, image->sections[i].mem_size,
                          kMemory_section_read | kMemory_section_write);
    }
#endif
    BrRemove(&image->node);
    BrResFree(image);
}

// FUNCTION: CARMA2_HW 0x005303a0
// FUNCTION: CARMA2_SW 0x0052ba40
// FUNCTION: CARMA2_CHEAT 0x00535f90
void C2_HOOK_CDECL BrImageFree(br_image* image) {
    int i;

    for (i = 0; i < image->n_imports; i++) {
        BrImageDereference(image->imports[i]);
    }
}

// FUNCTION: CARMA2_HW 0x00530400
void C2_HOOK_CDECL _BrImageFree(void* res, br_uint_8 res_class, br_size_t size) {

    BrImageFree(res);
}
