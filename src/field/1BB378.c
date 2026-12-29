#include "common.h"
#include "field_draw.h"

typedef struct {
    u8 unk0[0x3E];
    u8 icon;
    u8 unk3F[0x11];
} Item;
extern Item *mapModelTable;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern NJS_TEXANIM D_00237A60[];
extern NJS_TEXANIM D_00241848;

void MenuDrawEquipRow(s32 item, s32 value, f32 x, f32 y) {
    NJS_SPRITE sprite;
    Item *items = mapModelTable;
    s32 index = item;
    NJS_TEXLIST *list;

    if (index != 0) {
        sprite.tlist = &gMenuTexList;
        sprite.ang = 0;
        sprite.sx = 1.0f;
        sprite.sy = 1.0f;
        sprite.tanim = &D_00241848;
        items = &items[item];
        sprite.p.x = x;
        sprite.p.z = 0.0f;
        sprite.p.y = y;
        DrawSprite2D(&sprite, items->icon, -16.0f, 0x22);
        list = &gMenuTextTexList;
        sprite.p.x += 24.0f;
        D_00237A60[1].texid = value;
        sprite.tlist = list;
        sprite.tanim = D_00237A60;
        DrawSprite2D(&sprite, 1, -16.0f, 0x22);
    }
}
