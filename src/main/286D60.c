/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u64 frame;
    u64 frameaddr;
    u64 zbuf;
    u64 zbufaddr;
    u64 xyoffset;
    u64 xyoffsetaddr;
    u64 scissor;
    u64 scissoraddr;
    u64 prmodecont;
    u64 prmodecontaddr;
    u64 colclamp;
    u64 colclampaddr;
    u64 dthe;
    u64 dtheaddr;
    u64 test;
    u64 testaddr;
} DrawEnv;

s16 func_00286C98(s16, s16, s16);

s32 sceGsSetDefDrawEnv(DrawEnv *draw, s16 psm, s16 w, s16 h, s16 ztest, s16 zpsm) {
    draw->frameaddr = 0x4C;
    draw->frame = ((u64)(((w + 63) >> 6) & 0x3F) << 16) | ((u64)(psm & 0xF) << 24);
    draw->zbufaddr = 0x4E;
    if (ztest == 0) {
        draw->zbuf = (u64)func_00286C98(psm, w, h) | ((u64)(zpsm & 0xF) << 24) | ((u64)1 << 32);
    } else {
        draw->zbuf = (u64)func_00286C98(psm, w, h) | ((u64)(zpsm & 0xF) << 24);
    }
    draw->xyoffsetaddr = 0x18;
    draw->xyoffset = (((u64)2048 - (s16)(w >> 1)) << 4) | (((u64)2048 - (s16)(h >> 1)) << 36);
    draw->scissoraddr = 0x40;
    draw->scissor = ((u64)(w - 1) << 16) | ((u64)(h - 1) << 48);
    draw->prmodecontaddr = 0x1A;
    draw->prmodecont |= 1;
    draw->colclampaddr = 0x46;
    draw->colclamp |= 1;
    draw->dtheaddr = 0x45;
    if (psm & 2) {
        draw->dthe |= 1;
    } else {
        draw->dthe &= ~1;
    }
    draw->testaddr = 0x47;
    draw->test = ztest ? ((u64)(ztest & 3) << 17) | 0x10000 : 0x30000;
    __asm__ volatile("sync");
    return 8;
}
