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

    if (item != 0) {
        sprite.tlist = &D_002397D0;
        sprite.tanim = &D_00241848;
        sprite.p.x = x;
        sprite.ang = 0;
        sprite.sx = 1.0f;
        sprite.sy = 1.0f;
        sprite.p.z = 0.0f;
        sprite.p.y = y;
        DrawSprite2D(&sprite, items[item].icon, -16.0f, 0x22);
        D_00237A60[1].texid = value;
        sprite.p.x += 24.0f;
        sprite.tlist = &D_002397D8;
        sprite.tanim = D_00237A60;
        DrawSprite2D(&sprite, 1, -16.0f, 0x22);
    }
}
