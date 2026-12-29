/* score 1470 */
/* 2060: structure right, register allocation and the loop-invariant shifts differ. */
#include "common.h"

extern u8 D_BBB3F0[];
extern s32 thTexTypeToPsm(s32);
extern u32 thTexWidth(u32 *);
extern u32 thTexHeight(u32 *);
extern u32 thTexByteSize(u32 *);
extern s32 thTexRowsByteSize(u32 *, s32);
extern void thBitBlt_Entry(u32 *, s32);
extern void sceGsSetDefLoadImage(u8 *, s16, s16, s16, s16, s16, s16, s16);
extern void FlushCache(s32);
extern void sceGsExecLoadImage(u8 *, s32);
extern void sceGsSyncPath(s32, s32);

inline static void disable(void) {
    u32 status;
    do {
        asm volatile("di");
        asm volatile("sync.p");
        asm volatile("mfc0 %0, $12" : "=r"(status));
    }
    while (status & 0x10000);
}

void thTexLoadImage(u32 *tex, s32 data) {
    u32 *info = tex + 6;
    s32 psm = thTexTypeToPsm(info[1]);
    s32 bw = (thTexWidth(info) + 0x3F) >> 6;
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
            if ((format == 0x500) || (format == 0x600)) {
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
    while (height > 0) {
        s32 h = (step < height) ? (step) : (height);
        sceGsSetDefLoadImage(D_BBB3F0, info[7], bw, psm, 0, y, thTexWidth(info), h);
        height -= step;
        FlushCache(0);
        disable();
        sceGsExecLoadImage(D_BBB3F0, addr);
        sceGsSyncPath(0, 0);
        asm volatile("ei");
        addr += thTexRowsByteSize(tex, step);
        do {
        }
        while (0);
        y += step;
    }
}
