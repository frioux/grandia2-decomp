/* Score 20: the order of two loads and stores in the sprite set-up. */
#include "common.h"
#include "field_draw.h"

typedef struct {
    u8 unk0[0x3E];
    u8 icon;
    u8 unk3F;
    s32 price;
    u8 unk44[0xC];
} Item;

typedef struct {
    u8 unk0[0x24];
    s8 count[0x400];
} SaveItems;

typedef struct {
    u8 unk0[0xC];
    u16 stock[16][16];
} ShopData;

typedef struct {
    s32 value;
    s32 unk4;
    s32 unk8;
    f32 pri;
    s32 unk10;
    s32 wide;
    s32 unk18;
} Number;

#define sysMemcpy (((void *(**)(void *, void *, s32))0x1019A0)[0])

extern SaveItems *D_0023A358;
extern Item *D_0023A368;
extern ShopData *D_0023A388;
extern u8 D_00239830;
extern NJS_TEXLIST D_002397D0;
extern NJS_TEXLIST D_002397D8;
extern NJS_TEXANIM D_00238370[];
extern NJS_TEXANIM D_002410E0[];
extern NJS_TEXANIM D_00241848;
extern void *FieldHeapAlloc(s32 size);
extern void FieldHeapFree(void *block);
extern void func_001BE838(NJS_SPRITE *sprite, Number *number);

/* one line of the shop's list: icon, name, price and how many are held */
void func_001C4630(NJS_POINT2 pos, u16 category, s16 index, s16 row) {
    NJS_SPRITE sprite;
    Number number;
    SaveItems *save = D_0023A358;
    ShopData *shop = D_0023A388;
    Item *items = D_0023A368;
    s8 *held = FieldHeapAlloc(0x400);
    s8 *count;

    sysMemcpy(held, save->count, 0x400);
    if (category & 0x80) {
        count = &held[index];
        items = &items[index];
    } else {
        s32 id = shop->stock[category & 0xF][index] & 0x7FF;

        items = &items[id];
        count = &held[id];
    }
    sprite.tanim = &D_00241848;
    sprite.ang = 0;
    sprite.tlist = &D_002397D0;
    sprite.sy = sprite.sx = 1.0f;
    sprite.p.x = pos.x;
    sprite.p.y = pos.y;
    sprite.p.z = 0.0f;
    DrawSprite2D(&sprite, items->icon, -16.0f, 0x22);
    sprite.p.x = pos.x + 24.0f;
    sprite.tanim = D_00238370;
    D_00238370[7].texid = row;
    sprite.tlist = &D_002397D8;
    sprite.p.y = pos.y;
    DrawSprite2D(&sprite, 7, -16.0f, 0x22);
    sprite.p.x = pos.x + 216.0f + 12.0f;
    if (D_00239830 == 0) {
        number.unk10 = 4;
    } else {
        number.unk10 = 0;
    }
    number.unk8 = 1;
    number.pri = -16.0f;
    number.wide = 0;
    number.unk18 = 0;
    if (category & 0x80) {
        number.value = (u32)items->price >> 1;
    } else {
        number.value = items->price;
    }
    number.unk4 = 7;
    func_001BE838(&sprite, &number);
    sprite.tlist = &D_002397D0;
    sprite.tanim = D_002410E0;
    DrawSprite2D(&sprite, 24, -16.0f, 0x22);
    sprite.p.x += 48.0f;
    number.value = *count;
    number.unk4 = 2;
    number.unk18 = 3;
    func_001BE838(&sprite, &number);
    FieldHeapFree(held);
}
