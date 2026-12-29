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
extern s32 D_00239830;
extern SaveItems *gSaveData;
extern Item *mapModelTable;
extern MovingWindow *gMovingWindows;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern NJS_TEXANIM D_00238370[];
extern NJS_TEXANIM D_002410E0[];
extern void func_001BA118(s32 item, s32 count, f32 x, f32 y);
extern void func_001BBBC8(s32 n, f32 x, f32 y);
extern void func_001BE7E0(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);

/* the chosen item of the shop: its name, what it costs or fetches, its text */
void func_001C43D8(void) {
    NJS_SPRITE sprite;
    s32 busy = D_00246BC8.busy;
    s32 category = D_00246BC8.category;
    s32 selected = D_00246BC8.selected;
    s32 multiple = D_00246BC8.multiple;
    s32 sellCategory = D_00246BC8.sellCategory;
    s32 sellSelected = D_00246BC8.sellSelected;
    s32 stack = D_00246BC8.stack;
    SaveItems *save = gSaveData;
    Item *item = mapModelTable;
    MovingWindow *panel = gMovingWindows;
    u32 price;
    s32 id;
    f32 x;
    f32 y;

    if (busy != 0) {
        return;
    }
    if ((D_00239830 & 0xF00) == 0x100) {
        id = gMenuItemLists[(category << 8) + selected];
    } else {
        id = gMenuItemLists[(sellCategory << 8) + sellSelected];
    }
    item = &item[id];
    if ((D_00239830 & 0xF00) == 0x100) {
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
    func_001BA118(id, 9, x + 48.0f, y);
    sprite.tlist = &gMenuTextTexList;
    sprite.tanim = D_00238370;
    sprite.sy = sprite.sx = 1.0f;
    sprite.p.x = x + 336.0f;
    sprite.p.y = y;
    DrawSprite2D(&sprite, 10, -16.0f, 0x22);
    sprite.tlist = &gMenuTexList;
    sprite.tanim = D_002410E0;
    sprite.p.x = x + 384.0f + 12.0f;
    func_001BE7E0(price, &sprite, -16.0f, 1, 7);
    DrawSprite2D(&sprite, 24, -16.0f, 0x22);
    if (item->unk48 != 0xFFFFFFFF) {
        func_001BBBC8(*((s8 *)mapModelTable + item->unk48 + 1), x, y + 24.0f);
    } else {
        func_001BBBC8(0, x, y + 24.0f);
    }
}
