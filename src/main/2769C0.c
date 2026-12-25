#include "common.h"
/* G: 8 */

typedef struct {
    s32 x, y, w, h;
} Rect;
extern u32 *gsSetPrim(u32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u32 *gsSetXyz(u32 *, s32, s32, s32);
extern u32 *gsSetUv(u32 *, s32, s32);
extern u32 *gsSetRgbaq(u32 *, s32, s32, s32, s32, s32);
extern f32 D_00401884;

u32 *func_002769C0(u32 *dst, Rect *r, Rect *uv) {
    u32 *p = gsSetPrim(dst, 6, 0, 1, 0, 0, 0, 1, 0, 0);

    p = gsSetUv(p, uv->x, uv->y);
    p = gsSetXyz(p, r->x, r->y, 0);
    p = gsSetUv(p, uv->x + uv->w, uv->y + uv->h);
    p = gsSetXyz(p, r->x + r->w, r->y + r->h, (s32)D_00401884);
    return p;
}
