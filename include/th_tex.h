/* The renderer's records of textures (src/main/th_tex_*.c). */
#ifndef TH_TEX_H
#define TH_TEX_H

#include "common.h"

/* a copy of a texture's data in main memory, by global index */
typedef struct {
    u32 gbix;
    void *data;
    s32 size;
} ThTexBuffer;

/* one texture in texture memory: what Ninja calls NJS_TEXMEMLIST */
typedef struct {
    u32 gbix;    /* -1: free */
    u8 unk4[0x30];
    s32 vram;    /* GS memory block, 0 while only in main memory */
    u8 unk38[0x8];
    u16 refs;
    u8 unk42[0x2];
} ThTexMemList; /* size 0x44 */

#endif
