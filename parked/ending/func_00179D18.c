#include "common.h"

typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 w;
    s32 h;
    s32 x;
    s32 y;
    s32 unk18;
} Rect179D18;
typedef struct  {
    s32 w;
    s32 h;
    s32 x;
    s32 y;
    s32 x2;
    s32 y2;
    s32 unk18;
} Box179D18;
extern u16 D_0017FAD2;
extern s32 D_00182870;
extern s32 D_00182878;

void func_00179D18(Rect179D18 *r) {
    Box179D18 rect;
    s32 w = r->w;
    s32 new_var3;
    s32 rem = w % 32;
    s32 next = w + 32;
    int new_var;
    Rect179D18 *new_var2;
    if (rem != 0) {
        if (r->unk18 < (next - rem)) {
            rect.w = w;
        } else {
            rect.w = next - rem;
        }
    } else {
        rect.w = w;
    }
    rect.h = r->h;
    rect.unk18 = r->unk18;
    rect.y2 = r->y;
    rect.x2 = r->x;
    new_var2 = r;
    rect.x = new_var3;
    rect.y = new_var2->y;
    new_var3 = r->x;
    do {
        (*((s32 (**)(s32, s32)) 0x100A14))(new_var2->unk0, r->unk18);
    }
    while (0);
    new_var = D_0017FAD2 & 2;
    if (new_var) {
        (*((s32 (**)(s32, s32, s32, Box179D18 *)) 0x1008C0))(r->unk4, D_00182878, 0x40000000, &rect);
    } else {
        (*((s32 (**)(s32, s32, s32, Box179D18 *)) 0x1008C0))(r->unk4, D_00182870, 0x40000000, &rect);
    }
}
