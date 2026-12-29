#include "common.h"

typedef struct {
    u32 id;
    u8 pad[0x30];
    s32 vram;
    u8 pad38[8];
    u16 refs;
} T;
extern s32 thTexBufferFindIndex(u32);
extern void thTexBufferRemove(s32);
extern void gsMemFree(s32);
extern u32 *thTexMan_Find(u32);
extern void thTexMan_Delete(u32 *);
extern void thTexMemListDelete(u32);

s32 thTexRelease(T *t, s32 force) {
    s32 i;
    u32 *e;

    if (t->id == 0xFFFFFFFF) {
        return 0;
    }
    if (force == 0 && t->refs != 0 && --t->refs != 0) {
        return 1;
    }
    if (t->vram == 0) {
        i = thTexBufferFindIndex(t->id);
        if (i != -1) {
            thTexBufferRemove(i);
        }
    } else {
        gsMemFree(t->vram);
    }
    e = thTexMan_Find(t->id);
    if (e != 0) {
        thTexMan_Delete(e);
    }
    thTexMemListDelete(t->id);
    return 1;
}

typedef struct {
    u32 flags;
    s32 unk4;
    u32 wrap;
    s32 width;
    s32 height;
    u32 size;
    s32 bits;
} Texture;

extern u32 thTexDataSize(Texture *);

/* Describe a texture from its format code. */
void thTexSetFormat(Texture *t, u32 format, s32 width, s32 height) {
    s32 type;
    u32 mode;
    s32 bits;

    t->width = width;
    t->height = height;
    t->flags = format << 16;
    if (format & 0x1000) {
        t->flags |= 3;
    } else {
        t->flags |= 2;
    }
    bits = 0;
    switch (format & 0xFF) {
    case 1:
        type = 1;
        mode = 0x08000000;
        break;
    case 0:
    case 5:
        type = 1;
        mode = 0;
        break;
    case 2:
    case 6:
        type = 3;
        mode = 0x10000000;
        break;
    case 3:
        type = 2;
        mode = 0x18000000;
        break;
    case 4:
        type = 2;
        mode = 0x20000000;
        break;
    }
    switch (format & 0x7F00) {
    case 0x100:
        bits = 4;
        break;
    case 0x200:
        bits = 5;
        break;
    case 0x300:
        bits = 8;
        break;
    case 0x600:
        bits = 0x21;
        mode = 0x28000000;
        type = 5;
        break;
    case 0x500:
        bits = 0x20;
        mode = 0x28000000;
        type = 5;
        break;
    case 0x800:
        bits = 0x21;
        mode = 0x30000000;
        type = 4;
        break;
    case 0x700:
        bits = 0x20;
        mode = 0x30000000;
        type = 4;
        break;
    case 0x900:
        break;
    case 0xB00:
        bits = 0x10;
        break;
    case 0x1000:
        bits = 8;
        break;
    case 0x400:
        bits = 9;
        break;
    case 0xD00:
        bits = 4;
        break;
    case 0xE00:
        break;
    case 0xF00:
        bits = 1;
        break;
    case 0x1100:
        bits = 9;
        break;
    }
    t->unk4 = type;
    t->wrap = mode;
    t->bits = bits;
    t->size = thTexDataSize(t);
}
