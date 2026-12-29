#include "common.h"

extern s32 thTex_Load_TEXNAME(s32, u32);
extern void *njCurrentTexList;

s32 thTexLoadIsDone(void) {
    return 0x1;
}

s32 njLoadTextureNum(u32 arg0) {
    s32 var_v0;
    if (njCurrentTexList) {
        var_v0 = -1;
    } else {
        var_v0 = -1;
    }
    if (njCurrentTexList != 0) {
        if (arg0 >= ((u32) (*((u32 *) (((u8 *) njCurrentTexList) + 4))))) {
            return -1;
        }
        var_v0 = thTex_Load_TEXNAME((*((s32 *) (((u8 *) njCurrentTexList) + 0))) + (arg0 * 0xC), arg0);
        return var_v0;
    }
    return var_v0;
}

typedef struct  {
    u8 pad0[0x14];
    s32 size;
    s32 pad18;
    s32 addr;
} Sub;
typedef struct  {
    s32 id;
    u8 pad4[0x14];
    Sub sub;
} Texture;
extern char D_003FC7B0[];
extern char D_003FC7E0[];
extern char D_003FC818[];

void scePrintf();
Texture *thTexMemListGet(s32);
void thTexInfoCopy(s32 *, s32 *);
void thTexLoadPixels(Texture *, u8 *, s32);
u8 *thTex_Get_Image(Texture *);
void thTex_Load_Conv(Texture *, u8 *, s32, u8 *, s32);
void thTexLoadImage(Texture *, u8 *);

/* replace part of a texture's pixels */
s32 njLoadTexturePartLow(Texture *texture, u8 *data, s32 offset) {
    Texture *entry;
    u8 *image;
    Sub *sub;
    entry = thTexMemListGet(texture->id);
    if (entry == ((void *) 0)) {
        scePrintf(D_003FC7B0, texture->id);
        for (;;) {
        }
    }
    if (texture != entry) {
        thTexInfoCopy((s32 *) (((u8 *) texture) + 0x14), (s32 *) (((u8 *) entry) + 0x14));
    }
    if (offset == 0) {
        thTexLoadPixels(entry, data, 0);
    } else {
        sub = &entry->sub;
        switch ((*((u16 *) (((u8 *) entry) + 0x1A))) & 0x7F00) {
            case 0x300:
                offset += 0x800;
                data += offset;
                offset = 0;
                break;
            case 0x1000:
            {
                s32 size = entry->sub.size;
                if (size == 0x840) {
                    offset -= 0x80;
                } else if (size == 0x900) {
                    offset -= 0x100;
                } else if (size == 0xC00) {
                    offset -= 0x400;
                } else {
                    scePrintf(D_003FC7E0, size, 0x840, 0x900, 0xC00);
                }
            }
            break;
        }
        if (sub->addr == 0) {
            scePrintf(D_003FC818, offset);
            for (;;) {
            }
        }
        image = thTex_Get_Image(entry);
        thTex_Load_Conv(entry, data - offset, offset, image, 0);
        thTexLoadImage(entry, image);
    }
    if (texture != entry) {
        thTexInfoCopy((s32 *) (((u8 *) entry) + 0x14), (s32 *) (((u8 *) texture) + 0x14));
    }
    return 1;
}
