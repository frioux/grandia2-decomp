/* Ninja's loading of textures and texture lists. */
#include "common.h"

typedef struct {
    u32 a;
    u32 b;
} Header;

typedef struct {
    u8 *unk0;
    u32 count;
} List;

typedef struct {
    u8 unk0[0x14];
    s32 size;
    s32 pad18;
    s32 addr;
} Sub;

typedef struct {
    s32 id;
    u8 unk4[0x14];
    Sub sub;
} Texture;

extern char D_003FC670[];
extern void scePrintf(const char *format, ...);
extern char D_003FC680[];
extern char D_003FC698[];
extern char D_003FC6B0[];
extern char D_003FC6C8[];
extern char D_003FC6E0[];
extern char D_003FC6F0[];
extern char D_003FC700[];
extern char D_003FC710[];
extern char D_003FC720[];
extern char D_003FC730[];
extern char D_003FC740[];
extern char D_003FC750[];
extern char D_003FC768[];
extern char D_003FC780[];
extern char D_003FC798[];
extern s32 njTexMemList;
extern s32 thTex_Load_TEXNAME();
extern void *njCurrentTexList;
extern char D_003FC7B0[];
extern char D_003FC7E0[];
extern char D_003FC818[];
Texture *thTexMemListGet(s32);
void thTexInfoCopy(s32 *, s32 *);
void thTexLoadPixels(Texture *, u8 *, s32);
u8 *thTex_Get_Image(Texture *);
void thTex_Load_Conv(Texture *, u8 *, s32, u8 *, s32);
void thTexLoadImage(Texture *, u8 *);
extern char D_003FC848[];
extern char D_003FC860[];
extern char D_003FC878[];
extern char D_003FC890[];
extern char D_003FC8A8[];
extern char D_003FC8C0[];
extern s32 memAlloc();

void njInvertSqrt(void) {
    scePrintf(D_003FC670);
}

void njIsParalellL2L(void) {
    scePrintf(D_003FC680);
}

void njIsParalellL2PL(void) {
    scePrintf(D_003FC698);
}

void njIsParalellPL2PL(void) {
    scePrintf(D_003FC6B0);
}

void njKochanekSpline(void) {
    scePrintf(D_003FC6C8);
}

void njLightAction(void) {
    scePrintf(D_003FC6E0);
}

void njLightAllOff(void) {
    scePrintf(D_003FC6F0);
}

void njLightAllOn(void) {
    scePrintf(D_003FC700);
}

void njLightMotion(void) {
    scePrintf(D_003FC710);
}

void njLightOff(void) {
    scePrintf(D_003FC720);
}

void njLightOn(void) {
    scePrintf(D_003FC730);
}

void njLinear(void) {
    scePrintf(D_003FC740);
}

void njLoadCacheTexture(void) {
    scePrintf(D_003FC750);
}

void njLoadCacheTextureNum(void) {
    scePrintf(D_003FC768);
}

void njLoadCacheTextureNumG(void) {
    scePrintf(D_003FC780);
}

void njLoadPaletteFile(void) {
    scePrintf(D_003FC798);
}

u8 *njLoadPvrHeader(Header *header, u32 *gbix, u8 *p) {
    u32 id;
    u32 len;

    *gbix = -1;
    do {
        id = *(u32 *)p;
        p += 4;
        if (id == 0x54525650) {
            p += 4;
            *header = *(Header *)p;
            p += 8;
        } else if (id == 0x58494247) {
            len = *(u32 *)p;
            p += 4;
            *gbix = *(u32 *)p;
            p += (len >> 2) << 2;
        } else {
            return 0;
        }
    } while (id != 0x54525650);
    return p;
}

s32 njLoadTexture(List *list) {
    u8 *p = list->unk0;
    u32 i;

    if (njTexMemList == 0) {
        return -1;
    }
    for (i = 0; i < list->count; i++) {
        thTex_Load_TEXNAME(p);
        p += 0xC;
    }
    return 1;
}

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

void njLoadTexturePvmFile(void) {
    scePrintf(D_003FC848);
}

void njLoadTexturePvmMemory(void) {
    scePrintf(D_003FC860);
}

void njLoadTextureReq(void) {
    scePrintf(D_003FC878);
}

void njLoadTextureReqStop(void) {
    scePrintf(D_003FC890);
}

void njLoadTextureYUV420Num(void) {
    scePrintf(D_003FC8A8);
}

void njLoadTextureYUV420NumG(void) {
    scePrintf(D_003FC8C0);
}

s32 njMalloc(void) {
    return memAlloc();
}
