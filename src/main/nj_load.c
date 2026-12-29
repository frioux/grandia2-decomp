/* Ninja's loading of textures and texture lists. */
#include "ninja.h"

/* the PVRT chunk's two words after its length */
typedef struct {
    u32 format;
    u32 size;
} PvrtHeader;

/* a PVR file's chunk names */
#define PVR_CHUNK_GBIX 0x58494247
#define PVR_CHUNK_PVRT 0x54525650

extern void scePrintf(const char *format, ...);
extern NJS_TEXMEMLIST *njTexMemList;
extern s32 thTex_Load_TEXNAME();
extern NJS_TEXLIST *njCurrentTexList;
NJS_TEXMEMLIST *thTexMemListGet(u32 globalIndex);
void thTexInfoCopy(NJS_TEXINFO *from, NJS_TEXINFO *to);
void thTexLoadPixels(NJS_TEXMEMLIST *texture, u8 *data, s32 offset);
u8 *thTex_Get_Image(NJS_TEXMEMLIST *texture);
void thTex_Load_Conv(NJS_TEXMEMLIST *texture, u8 *data, s32 offset, u8 *image, s32 flags);
void thTexLoadImage(NJS_TEXMEMLIST *texture, u8 *image);
extern void *memAlloc(s32 size);

void njInvertSqrt(void) {
    scePrintf(STR_003FC670);
}

void njIsParalellL2L(void) {
    scePrintf(STR_003FC680);
}

void njIsParalellL2PL(void) {
    scePrintf(STR_003FC698);
}

void njIsParalellPL2PL(void) {
    scePrintf(STR_003FC6B0);
}

void njKochanekSpline(void) {
    scePrintf(STR_003FC6C8);
}

void njLightAction(void) {
    scePrintf(STR_003FC6E0);
}

void njLightAllOff(void) {
    scePrintf(STR_003FC6F0);
}

void njLightAllOn(void) {
    scePrintf(STR_003FC700);
}

void njLightMotion(void) {
    scePrintf(STR_003FC710);
}

void njLightOff(void) {
    scePrintf(STR_003FC720);
}

void njLightOn(void) {
    scePrintf(STR_003FC730);
}

void njLinear(void) {
    scePrintf(STR_003FC740);
}

void njLoadCacheTexture(void) {
    scePrintf(STR_003FC750);
}

void njLoadCacheTextureNum(void) {
    scePrintf(STR_003FC768);
}

void njLoadCacheTextureNumG(void) {
    scePrintf(STR_003FC780);
}

void njLoadPaletteFile(void) {
    scePrintf(STR_003FC798);
}

/* reads a PVR file's chunks: the format and size, the global index; returns
 * the pixels, or 0 if it is not one */
u8 *njLoadPvrHeader(PvrtHeader *header, u32 *globalIndex, u8 *p) {
    u32 id;
    u32 len;

    *globalIndex = -1;
    do {
        id = *(u32 *)p;
        p += 4;
        if (id == PVR_CHUNK_PVRT) {
            p += 4;
            *header = *(PvrtHeader *)p;
            p += 8;
        } else if (id == PVR_CHUNK_GBIX) {
            len = *(u32 *)p;
            p += 4;
            *globalIndex = *(u32 *)p;
            p += (len >> 2) << 2;
        } else {
            return 0;
        }
    } while (id != PVR_CHUNK_PVRT);
    return p;
}

s32 njLoadTexture(NJS_TEXLIST *texlist) {
    NJS_TEXNAME *p = texlist->textures;
    u32 i;

    if (njTexMemList == 0) {
        return -1;
    }
    for (i = 0; i < texlist->nbTexture; i++) {
        thTex_Load_TEXNAME(p);
        p++;
    }
    return 1;
}

s32 thTexLoadIsDone(void) {
    return 1;
}

s32 njLoadTextureNum(u32 n) {
    if (njCurrentTexList == 0) {
        return -1;
    }
    if (n >= njCurrentTexList->nbTexture) {
        return -1;
    }
    return thTex_Load_TEXNAME(&njCurrentTexList->textures[n], n);
}

/* replace part of a texture's pixels */
s32 njLoadTexturePartLow(NJS_TEXMEMLIST *texture, u8 *data, s32 offset) {
    NJS_TEXMEMLIST *entry;
    u8 *image;
    NJS_TEXSURFACE *surface;
    entry = thTexMemListGet(texture->globalIndex);
    if (entry == 0) {
        scePrintf(STR_003FC7B0, texture->globalIndex);
        for (;;) {
        }
    }
    if (texture != entry) {
        thTexInfoCopy(&texture->texinfo, &entry->texinfo);
    }
    if (offset == 0) {
        thTexLoadPixels(entry, data, 0);
    } else {
        surface = &entry->texinfo.texsurface;
        /* the format byte of the surface's type */
        switch (((u16 *)&entry->texinfo.texsurface.type)[1] & 0x7F00) {
            case 0x300:
                offset += 0x800;
                data += offset;
                offset = 0;
                break;
            case 0x1000:
            {
                s32 size = entry->texinfo.texsurface.textureSize;
                if (size == 0x840) {
                    offset -= 0x80;
                } else if (size == 0x900) {
                    offset -= 0x100;
                } else if (size == 0xC00) {
                    offset -= 0x400;
                } else {
                    scePrintf(STR_003FC7E0, size, 0x840, 0x900, 0xC00);
                }
            }
            break;
        }
        if (surface->pSurface == 0) {
            scePrintf(STR_003FC818, offset);
            for (;;) {
            }
        }
        image = thTex_Get_Image(entry);
        thTex_Load_Conv(entry, data - offset, offset, image, 0);
        thTexLoadImage(entry, image);
    }
    if (texture != entry) {
        thTexInfoCopy(&entry->texinfo, &texture->texinfo);
    }
    return 1;
}

void njLoadTexturePvmFile(void) {
    scePrintf(STR_003FC848);
}

void njLoadTexturePvmMemory(void) {
    scePrintf(STR_003FC860);
}

void njLoadTextureReq(void) {
    scePrintf(STR_003FC878);
}

void njLoadTextureReqStop(void) {
    scePrintf(STR_003FC890);
}

void njLoadTextureYUV420Num(void) {
    scePrintf(STR_003FC8A8);
}

void njLoadTextureYUV420NumG(void) {
    scePrintf(STR_003FC8C0);
}

void *njMalloc(s32 size) {
    return memAlloc(size);
}
