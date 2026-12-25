#include "common.h"
#include "field_draw.h"

typedef struct {
    u8 unk0[0x3E];
    u8 icon;
    u8 unk3F[0x11];
} Item;

extern Item *D_0023A368;
extern NJS_TEXLIST D_002397D0;
extern NJS_TEXLIST D_002397D8;
extern NJS_TEXANIM D_00237A60[];
extern NJS_TEXANIM D_00241848;

void func_001BB378(s32 item, s32 value, f32 x, f32 y) {
    NJS_SPRITE sprite;
    Item *items = D_0023A368;
    s32 index = item;

    if (index != 0) {
//P
        sprite.tlist = &D_002397D0;
        sprite.tanim = &D_00241848;
        sprite.ang = 0;
        sprite.sx = 1.0f;
        sprite.sy = 1.0f;
        items = &items[item];
        sprite.p.z = 0.0f;
        sprite.p.x = x;
        sprite.p.y = y;
//E
        DrawSprite2D(&sprite, items->icon, -16.0f, 0x22);
        sprite.p.x += 24.0f;
        D_00237A60[1].texid = value;
        sprite.tlist = &D_002397D8;
        sprite.tanim = D_00237A60;
        DrawSprite2D(&sprite, 1, -16.0f, 0x22);
    }
}
