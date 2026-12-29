#include "common.h"

typedef struct {
    s32 w[11];
} S;

void thTexInfoCopy(S *src, S *dst) {
    *dst = *src;
}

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
} Tex;

extern s32 thTexTypeToPsm(s32);
extern u32 thTexDataSize(Entry *);
extern u32 thTexPixelBytes(u32, s32);
extern u8 *thTexReadCodebook(Tex *, u8 *, s32 *);
extern s32 thTexIsFullSize(Entry *);
extern void pvrConvTextureFullSize(void *, s32, u8 *, u8 *, s32, s32);
extern void pvrConvTexture(void *, s32, u8 *, u8 *, s32);
extern void scePrintf(char *, ...);
extern char D_003FE5C8[];
extern u8 thTexWorkBuffer[];

/* Convert a texture's pixels to the form the GS takes, in a work buffer if the
 * caller gives none. */
u8 *thTex_Load_Conv(Tex *tex, u8 *data, s32 a2, u8 *out, s32 a4) {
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
        if (thTexIsFullSize(entry)) {
            pvrConvTextureFullSize(image, flag, data, out, a2, a4);
        } else {
            pvrConvTexture(image, flag, data, out, a2);
        }
        break;
    default:
        if (thTexIsFullSize(entry)) {
            pvrConvTextureFullSize(image, 0, data, out, a2, a4);
        } else {
            pvrConvTexture(image, 0, data, out, a2);
        }
        break;
    }
    return out;
}

extern u8 D_BBB3F0[];
extern s32 thTexTypeToPsm(s32);
extern u32 thTexWidth(const u32 *);
extern u32 thTexHeight(const u32 *);
extern u32 thTexByteSize(const u32 *);
extern s32 thTexRowsByteSize(u32 *, s32);
extern void thBitBlt_Entry(u32 *, s32);
extern void sceGsSetDefLoadImage(u8 *, s16, s16, s16, s16, s16, s16, s16);
extern void FlushCache(s32);
extern void sceGsExecLoadImage(u8 *, s32);
extern void sceGsSyncPath(s32, s32);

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
        sceGsExecLoadImage(D_BBB3F0, addr);
        sceGsSyncPath(0, 0);
        asm volatile("ei");
        addr += thTexRowsByteSize(tex, step);

        height = rest;
        y += step;
    }
}
