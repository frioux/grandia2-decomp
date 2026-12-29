/* Textures: converting them and loading them and their palettes into GS memory. */
#include "common.h"

typedef struct {
    u32 *name;
    s32 unk4;
    u32 *entry;
} TexEntry;

typedef struct {
    TexEntry *entries;
    u32 count;
} TexList;

typedef struct {
    s32 id;
    s32 unk4[16];
} E;

typedef struct {
    s32 w[11];
} S;

typedef struct {
    s32 unk0;
    s32 group;
    s32 unk8;
    u32 width;
    u32 height;
    u32 handle;
} Entry;

typedef struct {
    u8 pad0[0x14];
    u32 image;
    u8 pad18[2];
    u16 format;
} PvrData;

typedef struct {
    u32 kind;
} Head;

typedef struct {
    s32 unk0;
    u32 *info;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u32 head;
    u16 unk1C;
    u16 format;
} Tex;

/* the GS ALPHA register and its pixel-adding constant, as an A+D packet quadword */
typedef struct {
    u32 alpha;
    s32 fix;
    u64 address;
} __attribute__((aligned(8))) GsAlphaPacket;

extern TexList *njCurrentTexList;
extern E *njTexMemList;
extern u32 njTexMemCount;
extern u32 thTexDataSize(Entry *);
extern u8 *thTexReadCodebook(PvrData *, u8 *, s32 *);
extern s32 thTexIsFullSize(u32 *);
extern void pvrConvTextureFullSize(void *, s32, u8 *, u8 *, s32, s32);
extern void pvrConvTexture(void *, s32, u8 *, u8 *, s32);
extern void scePrintf(char *, ...);
extern char D_003FE5C8[];
extern u8 thTexWorkBuffer[];
extern u8 D_BBB3F0[];
extern u32 thTexByteSize(u32 *);
extern s32 thTexRowsByteSize(u32 *, s32);
extern void thBitBlt_Entry(u32 *, s32);
extern void sceGsSetDefLoadImage(u8 *, s16, s16, s16, s16, s16, s16, s16);
extern void FlushCache(s32);
extern void sceGsExecLoadImage(u8 *, u8 *);
extern void sceGsSyncPath(s32, s32);
extern s32 gsMemAllocTexture(s32, s32, u32);
extern u32 thTexClutGsAddr[];
extern char D_003FE610[];
extern s32 thPaletteBankLoaded[];
extern s8 thPaletteBankMode[];
extern u8 thPaletteData[][0x40];
extern u8 thPaletteUploadBuffer[];
extern u8 D_BBB450[];
extern void pvpConv(u8 *, s32, s32, u8 *);
extern s32 njBlendSrcMode;
extern s32 njBlendDstMode;
extern char D_003FE640[];
extern char D_003FE670[];
extern char D_003FE6A8[];
extern s32 pvrIsPaletted(u32);

s32 thTexTypeToPsm(s32 arg0);
u32 thTexPixelBytes(u32 arg0, s32 arg1);
u32 thTexWidth(u32 *t);
u32 thTexHeight(u32 *t);

u32 *thTexListFind(u32 id) {
    u32 i;

    if (njCurrentTexList == 0) {
        return 0;
    }
    for (i = 0; i < njCurrentTexList->count; i++) {
        if (*njCurrentTexList->entries[i].entry == id) {
            return njCurrentTexList->entries[i].entry;
        }
    }
    return 0;
}

E *thTexMemListFind(s32 id) {
    u32 i;

    if (njTexMemList == 0) {
        return 0;
    }
    for (i = 0; i < njTexMemCount; i++) {
        if (njTexMemList[i].id == id) {
            return &njTexMemList[i];
        }
    }
    return 0;
}

void thTexInfoCopy(S *src, S *dst) {
    *dst = *src;
}

/* Convert a texture's pixels to the form the GS takes, in a work buffer if the
 * caller gives none. */
u8 *thTex_Load_Conv(PvrData *tex, u8 *data, s32 a2, u8 *out, s32 a4) {
    void *image = &tex->image;
    Entry *entry = (Entry *)&tex->pad18;
    s32 flag;
    s32 size;

    thTexTypeToPsm(entry->group);
    entry->handle = thTexDataSize(entry);
    if (out == 0) {
        size = thTexPixelBytes(entry->width * entry->height, entry->group);
        if (size > 0x200040) {
            scePrintf(D_003FE5C8, size, 0x200040);
            for (;;) {
            }
        }
        out = thTexWorkBuffer;
    }
    switch ((u32)(tex->format & 0x7F00)) {
    case 0x300:
    case 0x400:
    case 0x1000:
    case 0x1100:
        data = thTexReadCodebook(tex, data, &flag);
        if (thTexIsFullSize((u32 *)entry)) {
            pvrConvTextureFullSize(image, flag, data, out, a2, a4);
        } else {
            pvrConvTexture(image, flag, data, out, a2);
        }
        break;
    default:
        if (thTexIsFullSize((u32 *)entry)) {
            pvrConvTextureFullSize(image, 0, data, out, a2, a4);
        } else {
            pvrConvTexture(image, 0, data, out, a2);
        }
        break;
    }
    return out;
}

static inline void disable(void) {
    u32 status;
    do {
        asm volatile("di");
        asm volatile("sync.p");
        asm volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
}

void thTexLoadImage(u32 *tex, s32 data) {
    const u32 *info = tex + 6;
    s32 psm = thTexTypeToPsm(info[1]);
    s32 bw = (thTexWidth(info) + 0x3F) >> 6;
    s32 dbp;
    s32 rest;
    s32 format;
    s32 lines;
    s32 height;
    s32 step;
    s32 y;
    s32 addr;
    if (info[7] == 0) {
        thBitBlt_Entry(tex, data);
        return;
    }
    format = ((u16 *) tex)[13] & 0x7F00;
    switch (format) {
        case 0x500:
            psm = 0x14;
            break;
        case 0x600:
        case 0x700:
        case 0x800:
            if (format == 0x500 || format == 0x600) {
                psm = 0x14;
            } else {
                psm = 0x13;
            }
            break;
    }
    addr = data;
    lines = (thTexByteSize(tex) + 0x7FFFE) / 0x7FFFF;
    y = 0;
    height = thTexHeight(info);
    step = height / lines;
    dbp = info[7];
    while (height > 0) {
        sceGsSetDefLoadImage(D_BBB3F0, dbp, bw, psm, 0, y, thTexWidth(info), (height < step) ? height : step);
        rest = height - step;
        FlushCache(0);
        disable();
        sceGsExecLoadImage(D_BBB3F0, (u8 *)addr);
        sceGsSyncPath(0, 0);
        asm volatile("ei");
        addr += thTexRowsByteSize(tex, step);

        height = rest;
        y += step;
    }
}

void thTexAllocGsMem(u32 *tex) {
    u32 *info = tex + 6;
    s32 psm = thTexTypeToPsm(info[1]);

    if (((u16 *)tex)[13] == 0x500 || ((u16 *)tex)[13] == 0x600) {
        psm = 0x14;
    } else if (((u16 *)tex)[13] == 0x700 || ((u16 *)tex)[13] == 0x800) {
        psm = 0x13;
    }
    if (tex[0] == 0x88000001 || (thTexByteSize(tex) >= 0x100 && (tex[0] & 0xFF000000) != 0x89000000 && (tex[0] & 0xFF000000) != 0x88000000)) {
        u32 w = thTexWidth(info);
        u32 h = thTexHeight(info);

        info[7] = gsMemAllocTexture(w, h, psm);
    } else {
        info[7] = 0xFFFFFFFD;
    }
    if ((s32)info[7] == -3)
    {
        info[7] = 0;
    }
}

void thTexLoadPixels(s32 a, s32 b, s32 c) {
    s32 t = thTex_Load_Conv(a, b, 0, c, 0);

    thTexAllocGsMem(a);
    thTexLoadImage(a, t);
}

u32 thTex_Get_ClutPt(s32 bits, u32 i) {
    u32 r;
    if (bits == 0x14) {
        scePrintf(D_003FE610);
        r = thTexClutGsAddr[0];
    } else {
        r = thTexClutGsAddr[(s32)i >> 4];
    }
    return r;
}

void thPaletteUpload(s32 format, s32 bank) {
    s32 clut;
    s32 width;
    s32 height;
    s32 count;
    s32 pal;

    if (thPaletteBankLoaded[bank] == 0) {
        thPaletteBankLoaded[bank] = 1;
        clut = thTex_Get_ClutPt(format, bank);
        pal = thPaletteBankMode[bank];
        if (format == 20) {
            width = 8;
            height = 2;
            count = 16;
        } else {
            width = 16;
            height = 16;
            count = 256;
        }
        pvpConv(thPaletteData[bank], pal, count, thPaletteUploadBuffer);
        sceGsSetDefLoadImage(D_BBB450, clut, 1, 0, 0, 0, width, height);
        FlushCache(0);
        disable();
        sceGsExecLoadImage(D_BBB450, thPaletteUploadBuffer);
        sceGsSyncPath(0, 0);
        __asm__ volatile("ei");
    }
}

void th_alphablend(GsAlphaPacket *packet) {
    s32 a = 0;
    u32 d = 1;
    s32 c = 0;
    s32 b = 1;
    s32 fix = 0x80;

    if (njBlendSrcMode == 8) {
        switch (njBlendDstMode) {
        case 6:
            do { /* matching quirk */
            } while (0);
            break;
        case 10:
            a = 0;
            b = 2;
            break;
        }
    } else if (njBlendSrcMode == 10) {
        if (njBlendDstMode == 10) {
            a = 0;
            b = 2;
            c = 2;
        } else {
            scePrintf(D_003FE640, njBlendDstMode);
        }
    } else if (njBlendSrcMode == 11) {
        if (njBlendDstMode == 9) {
            a = 2;
            b = 2;
            c = 2;
            d = 0;
        } else {
            scePrintf(D_003FE670, njBlendDstMode);
        }
    } else {
        scePrintf(D_003FE6A8, njBlendSrcMode);
    }
    packet->address = 0x42; /* ALPHA_1 */
    packet->fix = fix;
    packet->alpha = a;
    packet->alpha = ((d << 6) | packet->alpha) | ((b << 2) | (c << 4));
}

u32 thTexWidth(u32 *t) {
    u32 size = t[0xC / 4];

    if (thTexIsFullSize(t) != 0) {
        return size;
    }
    if (pvrIsPaletted(t[0]) != 0) {
        return size;
    }
    return size >> 1;
}

u32 thTexHeight(u32 *t) {
    u32 size = t[0x10 / 4];

    if (thTexIsFullSize(t) != 0) {
        return size;
    }
    if (pvrIsPaletted(t[0]) != 0) {
        return size;
    }
    return size >> 1;
}

u32 thTexPixelBytes(u32 arg0, s32 arg1) {
    switch (arg1) {
    case 3:
        return arg0 * 4;
    case 1:
    case 2:
        return arg0 * 2;
    case 4:
        return arg0;
    case 5:
        return arg0 >> 1;
    default:
        return arg0 * 2;
    }
}

s32 thTexTypeToPsm(s32 arg0) {
    switch (arg0) {
    case 3:
        return 0;
    case 1:
    case 2:
        return 2;
    case 4:
        return 0x13;
    case 5:
        return 0x14;
    default:
        return 2;
    }
}
