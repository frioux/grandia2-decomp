#include "common.h"

extern s32 njTexShadingMode;
extern s32 njMipmapAdjustValue;
extern s32 thTexBufferCount;
extern s32 thTexManCount;
extern s32 njTexFilterMode;
extern s32 njTexClamp;
extern s32 njTexFlip;
extern s32 D_002E8470;
extern s32 njSuperSample;

void thTexStateReset(void) {
    thTexBufferCount = 0;
    thTexManCount = 0;
    njTexFilterMode = 0;
    njTexClamp = 0;
    njTexFlip = 0;
    D_002E8470 = 0;
    njTexShadingMode = 2;
    njMipmapAdjustValue = 4;
    njSuperSample = 0;
}

static __inline__ s32 bit(u32 x) { return x != 0; }
#define BIT(x) bit(x)

s32 thCnkSetTextureAttr(u16 flags, s32 mode) {
    s32 v;

    if (flags & 0x8000) {
        v = (flags & 0x4000) ? 3 : 2;
    } else {
        v = BIT(flags & 0x4000);
    }
    njTexFlip = v;
    if (flags & 0x2000) {
        v = (flags & 0x1000) ? 3 : 2;
    } else {
        v = BIT(flags & 0x1000);
    }
    njMipmapAdjustValue = (flags >> 8) & 0xF;
    njTexClamp = v;
    switch (mode & 0xC000) {
    case 0:
        v = 0;
        break;
    case 0x4000:
        v = 1;
        break;
    case 0x8000:
    case 0xC000:
        v = 2;
        break;
    }
    {
        u32 bit13 = mode & 0x2000;

        njTexFilterMode = v;
        v = bit13 != 0;
        njSuperSample = v;
    }
    return 1;
}

typedef struct {
    s32 pad0;
    s32 format;
    s32 pad8[3];
    u32 size;
    s32 pad18;
    s32 addr;
} Texture;

typedef struct {
    void *file;
    s32 pad4[5];
    Texture sub;
} Handle;

typedef struct {
    s32 pad0;
    void *data;
    s32 size;
} Image;

extern char D_003FE360[];
extern char D_003FE3A0[];
extern char D_003FE3E8[];
extern u8 thTexStoreImage[];
extern u8 thTexWorkBuffer[];
extern u8 thTexConvBuffer[];
void scePrintf(const char *, ...);
Image *thTexBufferFind(void *);
void *memcpy(void *, const void *, u32);
s32 thTexTypeToPsm(s32);
u32 thTexWidth(Texture *);
u32 thTexHeight(Texture *);
void sceGsSetDefStoreImage(void *, s16, s16, s16, s16, s16, s16, s16);
void sceGsExecStoreImage(void *, void *);
void FlushCache(s32);
void sceGsSyncPath(s32, s32);
s32 pvrUnswizzle4(s32, s32, u8 *, u8 *);

static inline void disable(void) {
    u32 status;

    do {
        __asm__ volatile("di");
        __asm__ volatile("sync.p");
        __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
}

/* the pixels of a texture: from its file, or read back from the GS */
u8 *thTex_Get_Image(Handle *handle) {
    Texture *t;
    Image *image;
    s16 psm;
    u32 w;
    u32 h;
    u8 *out;

    t = &handle->sub;
    if (t->size * 2 > 0x100020) {
        scePrintf(D_003FE360, t->size * 2, 0x100020);
        for (;;) {
        }
    }
    if (t->addr == 0) {
        image = thTexBufferFind(handle->file);
        if (image->size > 0x200040) {
            scePrintf(D_003FE3A0, image->size, 0x200040);
            for (;;) {
            }
        }
        memcpy(thTexWorkBuffer, image->data, image->size);
        return thTexWorkBuffer;
    } else {
        psm = thTexTypeToPsm(t->format);
        if (psm == 0x14) {
            w = thTexWidth(t) >> 1;
            h = thTexHeight(t) >> 2;
            if (t->size * 2 <= 0x100020) {
                out = thTexConvBuffer;
            } else {
                scePrintf(D_003FE3E8, t->size * 2, 0x100020);
                for (;;) {
                }
            }
            sceGsSetDefStoreImage(thTexStoreImage, t->addr, (w + 0x3F) >> 6, 0, 0, 0, w, h);
            FlushCache(0);
            disable();
            sceGsExecStoreImage(thTexStoreImage, out);
            sceGsSyncPath(0, 0);
            __asm__ volatile("ei");
            w = thTexWidth(t);
            h = thTexHeight(t);
            pvrUnswizzle4(w, h, thTexWorkBuffer, out);
        } else {
            sceGsSetDefStoreImage(thTexStoreImage, t->addr, (thTexWidth(t) + 0x3F) >> 6, psm, 0, 0,
                                  thTexWidth(t), thTexHeight(t));
            FlushCache(0);
            disable();
            sceGsExecStoreImage(thTexStoreImage, thTexWorkBuffer);
            sceGsSyncPath(0, 0);
            __asm__ volatile("ei");
        }
    }
    return thTexWorkBuffer;
}
