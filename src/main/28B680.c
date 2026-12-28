#include "common.h"

extern s32 D_003F8D6C;
extern s32 D_003F8D70;

typedef struct {
    s32 x0, y0, x1, y1;
} Rect;
typedef struct {
    s32 x, y;
} Pt;
void func_0028B680(Rect *r, Pt *p, s32 w, s32 h) {
    if (D_003F8D6C == 3) {
        if (D_003F8D70 != 0) {
            r->x0 = ((w) > 0 ? ((w) + 1) >> 1 : (w) >> 1) + p->x;
            r->y0 = ((h) > 0 ? ((h) + 1) >> 1 : (h) >> 1) + p->y - 1;
            r->x1 = (((w) * 3 + ((w) > 0 ? 1 : 0)) >> 1) + p->x;
            r->y1 = (((h) * 3 + ((h) > 0 ? 1 : 0)) >> 1) + p->y + 1;
        } else {
            r->x0 = (((w) * 3 + ((w) > 0 ? 1 : 0)) >> 1) + p->x;
            r->y0 = (((h) * 3 + ((h) > 0 ? 1 : 0)) >> 1) + p->y - 1;
            r->x1 = ((w) > 0 ? ((w) + 1) >> 1 : (w) >> 1) + p->x;
            r->y1 = ((h) > 0 ? ((h) + 1) >> 1 : (h) >> 1) + p->y + 1;
        }
        return;
    }
    r->x0 = ((w) > 0 ? ((w) + 1) >> 1 : (w) >> 1) + p->x;
    r->y0 = ((h) > 0 ? ((h) + 1) >> 1 : (h) >> 1) + p->y;
    if (D_003F8D6C == 1) {
        r->y0 = r->y0 - 1;
    } else {
        r->y0 = r->y0 + 1;
    }
}
