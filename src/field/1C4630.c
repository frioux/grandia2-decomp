#include "common.h"
#include "field_draw.h"
#include "slots.h"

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

#define sysMemcpy (((void *(**)(void *, void *, s32))memcpySlot)[0])

extern SaveItems *gSaveData;
extern Item *gItemTable;
extern ShopData *gShopData;
extern u8 gShopScreen;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern NJS_TEXANIM gShopTextAnim[];
extern NJS_TEXANIM gMenuDigitAnim[];
extern NJS_TEXANIM gMenuItemIconAnim;
extern void *FieldHeapAlloc(s32 size);
extern void FieldHeapFree(void *block);
extern void MenuDrawNumberEx(NJS_SPRITE *sprite, Number *number);

/* one line of the shop's list: icon, name, price and how many are held */
void ShopDrawItemRow(NJS_POINT2 pos, u16 category, s16 index, s16 row) {
    NJS_SPRITE sprite;
    Number number;
    SaveItems *save = gSaveData;
    Item *items = gItemTable;
    ShopData *shop = gShopData;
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
    sprite.ang = 0;
    sprite.tlist = &gMenuTexList;
    sprite.tanim = &gMenuItemIconAnim;
    sprite.sy = sprite.sx = 1.0f;
    sprite.p.x = pos.x;
    sprite.p.y = pos.y;
    sprite.p.z = 0.0f;
    DrawSprite2D(&sprite, items->icon, -16.0f, 0x22);
    sprite.p.x = pos.x + 24.0f;
    sprite.tanim = gShopTextAnim;
    gShopTextAnim[7].texid = row;
    sprite.tlist = &gMenuTextTexList;
    sprite.p.y = pos.y;
    DrawSprite2D(&sprite, 7, -16.0f, 0x22);
    sprite.p.x = pos.x + 216.0f + 12.0f;
    if (gShopScreen == 0) {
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
    MenuDrawNumberEx(&sprite, &number);
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuDigitAnim;
    DrawSprite2D(&sprite, 24, -16.0f, 0x22);
    sprite.p.x += 48.0f;
    number.value = *count;
    number.unk4 = 2;
    number.unk18 = 3;
    MenuDrawNumberEx(&sprite, &number);
    FieldHeapFree(held);
}
