#include "common.h"
#include "field_draw.h"
#include "field_shop.h"

typedef struct {
    u8 unk0[0x40];
    s32 price;
    u8 unk44[4];
    s32 unk48;
    u8 unk4C[4];
} Item;

typedef struct {
    u8 unk0[0x24];
    s8 count[0x400];
} SaveItems;

extern s32 *gMenuItemLists;
extern s32 gShopScreen;
extern SaveItems *gSaveData;
extern Item *gItemTable;
extern MovingWindow *gMovingWindows;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern NJS_TEXANIM gShopTextAnim[];
extern NJS_TEXANIM gMenuDigitAnim[];
extern void MenuDrawItemLine(s32 item, s32 count, f32 x, f32 y);
extern void MenuDrawSkillKindIcon(s32 n, f32 x, f32 y);
extern void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);

/* the chosen item of the shop: its name, what it costs or fetches, its text */
void ShopDrawPriceLine(void) {
    NJS_SPRITE sprite;
    s32 busy = gShopCursor.busy;
    s32 category = gShopCursor.category;
    s32 selected = gShopCursor.selected;
    s32 multiple = gShopCursor.multiple;
    s32 sellCategory = gShopCursor.sellCategory;
    s32 sellSelected = gShopCursor.sellSelected;
    s32 stack = gShopCursor.stack;
    SaveItems *save = gSaveData;
    Item *item = gItemTable;
    MovingWindow *panel = gMovingWindows;
    u32 price;
    s32 id;
    f32 x;
    f32 y;

    if (busy != 0) {
        return;
    }
    if ((gShopScreen & 0xF00) == 0x100) {
        id = gMenuItemLists[(category << 8) + selected];
    } else {
        id = gMenuItemLists[(sellCategory << 8) + sellSelected];
    }
    item = &item[id];
    if ((gShopScreen & 0xF00) == 0x100) {
        if ((u32)category < 2) {
            price = item->price;
        } else if (multiple != 0) {
            price = item->price * 5;
        } else {
            price = item->price;
        }
    } else {
        if (stack != 0) {
            price = (u32)(item->price * save->count[id]) >> 1;
        } else {
            price = (u32)item->price >> 1;
        }
    }
    x = panel[2].window.x;
    y = panel[2].window.y;
    MenuDrawItemLine(id, 9, x + 48.0f, y);
    sprite.tlist = &gMenuTextTexList;
    sprite.tanim = gShopTextAnim;
    sprite.sy = sprite.sx = 1.0f;
    sprite.p.x = x + 336.0f;
    sprite.p.y = y;
    DrawSprite2D(&sprite, 10, -16.0f, 0x22);
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuDigitAnim;
    sprite.p.x = x + 384.0f + 12.0f;
    MenuDrawNumber(price, &sprite, -16.0f, 1, 7);
    DrawSprite2D(&sprite, 24, -16.0f, 0x22);
    if (item->unk48 != 0xFFFFFFFF) {
        MenuDrawSkillKindIcon(*((s8 *)gItemTable + item->unk48 + 1), x, y + 24.0f);
    } else {
        MenuDrawSkillKindIcon(0, x, y + 24.0f);
    }
}
