/* Parked: score 51. Store order of the rectangle's fields and the register of w + 32. */
#include "common.h"
#include "slots.h"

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
    s32 rem = w % 32;
    s32 next = w + 32;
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
    rect.y = r->y;
    rect.x = r->x;
    rect.y2 = r->y;
    do {
    }
    while (0);
    rect.x2 = r->x;
    do {
        (*((s32 (**)()) njSetTextureSlot))(r->unk0);
    }
    while (0);
    if (D_0017FAD2 & 2) {
        (*((s32 (**)(s32, s32, s32, Box179D18 *)) njReLoadRectangleTexturePartNumSlot))(r->unk4, D_00182878, 0x40000000, &rect);
    } else {
        (*((s32 (**)(s32, s32, s32, Box179D18 *)) njReLoadRectangleTexturePartNumSlot))(r->unk4, D_00182870, 0x40000000, &rect);
    }
}
