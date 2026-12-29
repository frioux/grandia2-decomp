/* The renderer: texture buffers and the record of loaded textures. */
#include "common.h"

#define BIT(x) bit(x)

/* a buffer of texture data in main memory */
typedef struct {
    u32 id;
    s32 unk4;
    s32 unk8;
} ThTexBuffer;

/* which texture is where, by its global index */
typedef struct {
    u32 id;
    u32 unk4;
} ThTexManEntry;

extern s32 thPaletteBankLoaded[];
extern ThTexBuffer thTexBuffers[];
extern ThTexManEntry thTexManEntries[];
extern u32 thTexManCount;
extern char D_003FE2F0[];
extern char D_003FE318[];
extern void scePrintf(char *, ...);
extern u32 thTexBoundId;
extern s32 thTexClutGsAddr[];
extern u32 thTexWorkGsAddr;
extern char D_003FE338[];
extern s32 gsMemAllocTexture(s32, s32, s32);
extern s32 njTexShadingMode;
extern s32 njMipmapAdjustValue;
extern s32 thTexBufferCount;
extern s32 njTexFilterMode;
extern s32 njTexClamp;
extern s32 njTexFlip;
extern s32 njSystemAttr18;
extern s32 njSuperSample;

void thTexBufferInit(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        thPaletteBankLoaded[i] = 0;
    }
    for (i = 0; i < 0x14F; i++) {
        thTexBuffers[i].id = -1;
        thTexBuffers[i].unk4 = 0;
        thTexBuffers[i].unk8 = 0;
    }
}

ThTexManEntry *thTexMan_Find(u32 key) {
    u32 used = 0;
    s32 i;
    ThTexManEntry *e = thTexManEntries;

    for (i = 0; i < 0x12C; i++, e++) {
        if (e->id == key) {
            return e;
        }
        if (e->id != 0xFFFFFFFF) {
            used++;
        }
        if (thTexManCount < used) {
            break;
        }
    }
    return 0;
}

s32 thTexIsFullSize(s32 *value) {
    if (*value < 0) {
        return 1;
    }
    return 0;
}

void thTexMan_Delete(u32 *key) {
    u32 n;

    if (key != 0 && *key != 0xFFFFFFFF && (n = thTexManCount) != 0) {
        *key = 0xFFFFFFFF;
        thTexManCount = n - 1;
    }
}

ThTexManEntry *thTexMan_Entry(u32 key) {
    ThTexManEntry *e;
    ThTexManEntry *slot;

    if (key == 0xFFFFFFFF) {
        scePrintf(D_003FE2F0, 0xFFFFFFFF);
        return 0;
    }
    e = thTexMan_Find(key);
    if (e != 0) {
        return e;
    }
    slot = thTexMan_Find(0xFFFFFFFF);
    if (slot == 0) {
        scePrintf(D_003FE318, thTexManCount);
        return thTexManEntries;
    }
    slot->id = key;
    thTexManCount++;
    return slot;
}

void thTexMan_Init(void) {
    s32 i;
    u32 *p;

    for (i = 0, p = (u32 *)thTexManEntries; i < 300; i++, p += 2) {
        *p = 0xFFFFFFFF;
    }
}

void thTexResetBound(void) {
    thTexBoundId = 0xFFFFFFFF;
}

void thTexInit(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        thTexClutGsAddr[i] = gsMemAllocTexture(0x10, 0x10, 0);
    }
    thTexBufferInit();
    thTexWorkGsAddr = gsMemAllocTexture(0x200, 0x200, 0);
    if (thTexWorkGsAddr == 0xFFFFFFFD) {
        scePrintf(D_003FE338, 0xFFFFFFFD, 0xFFFFFFFD);
        for (;;) {
        }
    }
    thTexMan_Init();
}

void thTexStateReset(void) {
    thTexBufferCount = 0;
    thTexManCount = 0;
    njTexFilterMode = 0;
    njTexClamp = 0;
    njTexFlip = 0;
    njSystemAttr18 = 0;
    njTexShadingMode = 2;
    njMipmapAdjustValue = 4;
    njSuperSample = 0;
}

static __inline__ s32 bit(u32 x) { return x != 0; }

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
} ThTexture;

typedef struct {
    void *file;
    s32 pad4[5];
    ThTexture sub;
} ThTexHandle;

typedef struct {
    s32 pad0;
    void *data;
    s32 size;
} ThTexImage;

extern char D_003FE360[];
extern char D_003FE3A0[];
extern char D_003FE3E8[];
extern u8 thTexStoreImage[];
extern u8 thTexWorkBuffer[];
extern u8 thTexConvBuffer[];
ThTexImage *thTexBufferFind(void *);
void *memcpy(void *, const void *, u32);
s32 thTexTypeToPsm(s32);
u32 thTexWidth(ThTexture *);
u32 thTexHeight(ThTexture *);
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
u8 *thTex_Get_Image(ThTexHandle *handle) {
    ThTexture *t;
    ThTexImage *image;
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
