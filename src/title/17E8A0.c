#include "common.h"
#include "slots.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 w;
    s32 h;
    s32 x;
    s32 y;
    s32 unk18;
} Rect17E8A0;

typedef struct {
    s32 w;
    s32 h;
    s32 x;
    s32 y;
    s32 x2;
    s32 y2;
    s32 unk18;
} Box17E8A0;

extern u16 D_00187B76;
extern s32 titleTextWork;
extern s32 D_0018BA94;

void TextUploadRect(Rect17E8A0 *r) {
    Box17E8A0 rect;
    s32 w = r->w;
    s32 rem = w % 32;

    if (rem != 0) {
        s32 next = w + (32 - rem);
        if (r->unk18 < next) {
            rect.w = w;
        } else {
            rect.w = next;
        }
    } else {
        rect.w = w;
    }
    rect.h = r->h;
    rect.x2 = rect.x = r->x;
    rect.y2 = rect.y = r->y;
    rect.unk18 = r->unk18;
    ((s32 (*)(s32))*(s32 *)njSetTextureSlot)(r->unk0);
    if (D_00187B76 & 2) {
        (*((s32 (**)(s32, s32, s32, Box17E8A0 *)) njReLoadRectangleTexturePartNumSlot))(r->unk4, D_0018BA94, 0x40000000, &rect);
    } else {
        (*((s32 (**)(s32, s32, s32, Box17E8A0 *)) njReLoadRectangleTexturePartNumSlot))(r->unk4, titleTextWork, 0x40000000, &rect);
    }
}
