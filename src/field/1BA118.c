#include "common.h"
#include "field_draw.h"

typedef struct {
    u8 unk0[0x3A];
    s8 type;
    u8 unk3B[3];
    u8 icon;
    u8 unk3F[9];
    s32 unk48;
    u8 unk4C[4];
} Item;
extern Item *gItemTable;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern NJS_TEXANIM gMenuItemNameAnim[];
extern NJS_TEXANIM gMenuItemIconAnim;

typedef struct {
    u8 unk0[0x24];
    s8 count[0x400];
} SaveItems;

typedef struct {
    s32 value;
    s32 unk4;
    s32 unk8;
    f32 pri;
    s32 unk10;
    s32 wide;
    s32 unk18;
} Number;
extern SaveItems *gSaveData;
extern u16 gMenuPage;
extern void MenuDrawCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawNumberEx(NJS_SPRITE *sprite, Number *number);

void MenuDrawItemLine(s32 item, s32 count, f32 x, f32 y) {
    NJS_SPRITE sprite;
    Item *items = gItemTable;
    s32 index = item;

    if (index != 0) {
        sprite.tlist = &gMenuTexList;
        sprite.tanim = &gMenuItemIconAnim;
        sprite.ang = 0;
        sprite.sx = 1.0f;
        sprite.sy = 1.0f;
        items = &items[item];
        sprite.p.z = 0.0f;
        sprite.p.x = x;
        sprite.p.y = y;
        DrawSprite2D(&sprite, items->icon, -16.0f, 0x22);
        sprite.p.x = x + 32.0f;
        gMenuItemNameAnim[1].texid = count;
        sprite.tlist = &gMenuTextTexList;
        sprite.p.y = y;
        sprite.tanim = gMenuItemNameAnim;
        DrawSprite2D(&sprite, 1, -16.0f, 0x22);
    }
}

/* one line of the item list: icon, how many are held, the count of a stack */
void MenuDrawItemRow(s32 item, s32 value, f32 x, f32 y) {
    NJS_SPRITE sprite;
    Number number;
    SaveItems *save = gSaveData;
    Item *items = gItemTable;
    s8 *count;
    Item *entry;

    if (item != 0) {
        count = save->count;
        number.value = count[item];
        number.unk4 = 2;
        number.pri = -16.0f;
        number.unk8 = 1;
        number.wide = 0;
        number.unk18 = 3;
        entry = &items[item];
        if (gMenuPage == 0) {
            if (items[item].unk48 != 0xFFFFFFFF) {
                if (items[item].type == 1) {
                    number.unk10 = 0;
                } else if (3 == items[item].type || items[item].type == 0xD) {
                    number.unk10 = 0;
                } else {
                    number.unk10 = 4;
                }
            } else {
                number.unk10 = 4;
            }
        } else {
            number.unk10 = 0;
        }
        sprite.tlist = &gMenuTexList;
        sprite.ang = 0;
        sprite.sx = 1.0f;
        sprite.sy = 1.0f;
        sprite.p.z = 0.0f;
        MenuDrawCell(&gMenuItemIconAnim, entry->icon, x, y);
        if (save->count[item] >= 2) {
            sprite.p.y = y;
            sprite.p.x = x + 216.0f + 12.0f;
            MenuDrawNumberEx(&sprite, &number);
        }
        gMenuItemNameAnim[1].texid = value;
        MenuDrawTextCell(gMenuItemNameAnim, 1, x + 24.0f, y);
    }
}
