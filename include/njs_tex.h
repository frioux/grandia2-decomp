/* Ninja's textures as a program makes them from memory: the texture, its name
 * entry, and the list njSetTexture takes. */
#ifndef NJS_TEX_H
#define NJS_TEX_H

#include "common.h"

typedef struct {
    u8 data[0x2C];
} NJS_TEXINFO;

typedef struct {
    u8 data[0xC];
} NJS_TEXNAME;

struct NJS_TEXLIST {
    NJS_TEXNAME *textures;
    s32 nbTexture;
};

#endif
