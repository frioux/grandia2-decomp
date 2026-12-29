#include "common.h"

typedef struct {
    s32 x, y, w, h;
} Rect;
extern u32 *gsSetPrim(u32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u32 *gsSetXyz(u32 *, s32, s32, s32);
extern u32 *gsSetUv(u32 *, s32, s32);
extern u32 *gsSetRgbaq(u32 *, s32, s32, s32, s32, s32);

u32 *MovGsSpriteFlat(u32 *dst, Rect *r, u32 color) {
    u32 *p = gsSetPrim(dst, 6, 0, 0, 0, 0, 0, 1, 0, 0);

    p = gsSetXyz(p, r->x, r->y, 0);
    p = gsSetRgbaq(p, color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, color >> 24, 0);
    p = gsSetXyz(p, r->x + r->w, r->y + r->h, 0);
    return p;
}

/* Writes a DMA tag; gives where the data after it goes. */
u32 *gsDmaTag(u64 *p, u32 spr, u32 addr, u32 irq, u32 id, u32 pce, u32 qwc) {
    p[0] = ((u64)spr << 63) | ((u64)(addr & 0xFFFFFFF0) << 32) | ((u64)irq << 31) | ((u64)id << 28) | ((u64)pce << 26) | (u64)qwc;
    return ((u32 *)p) + 4;
}
