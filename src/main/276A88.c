#include "common.h"

typedef struct {
    s32 x, y, w, h;
} Rect;
extern u32 *gsSetPrim(u32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u32 *gsSetXyz(u32 *, s32, s32, s32);
extern u32 *gsSetUv(u32 *, s32, s32);
extern u32 *gsSetRgbaq(u32 *, s32, s32, s32, s32, s32);

u32 *func_00276A88(u32 *dst, Rect *r, u32 color) {
    u32 *p = gsSetPrim(dst, 6, 0, 0, 0, 0, 0, 1, 0, 0);

    p = gsSetXyz(p, r->x, r->y, 0);
    p = gsSetRgbaq(p, color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, color >> 24, 0);
    p = gsSetXyz(p, r->x + r->w, r->y + r->h, 0);
    return p;
}
