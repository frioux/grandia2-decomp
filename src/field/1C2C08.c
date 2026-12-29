#include "common.h"
#include "field_draw.h"
#include "field_shop.h"
#include "field_text.h"
#include "slots.h"

typedef struct {
    u8 unk0[2];
    u8 lists;
    u8 unk3;
    u8 names[5][0x20];
} ShopNames;

typedef struct {
    u8 unk0[0xC];
    u16 stock[16][16];
} ShopData;

/* the pointer is read as a word, which loads it ahead of the arguments */
#define sysMemset ((void *(*)(void *, s32, s32))*(s32 *)memsetSlot)

extern s32 D_002388F8[];
extern s32 D_00238948[];
extern s32 D_00238968[];
extern NJS_TEXLIST gMenuTextTexList;
extern s32 D_00238268;
extern u8 *D_0023A388;
extern s32 *gMenuItemLists;
extern void TextDrawSjis(s32 file, void *list, s32 page, s32 size);
extern void TextDrawSjisProportional(s32 file, void *list, s32 page, s32 size);
extern void func_0019FE38(TextRender *render, s32 length);
extern void MenuDrawItemName(s32 item, s32 page);
extern void MenuDrawItemDescription(s32 item, s32 page);
extern void func_001C2A88(void);
extern void func_001C3DC0(s32 first, s32 group);

/* draws into textures the words the screen the shop is opening needs */
void func_001C2C08(s32 screen) {
    TextRender render;
    s32 category = D_00246BC8.category;
    s32 selected = D_00246BC8.selected;
    s32 sellCategory = D_00246BC8.sellCategory;
    s32 sellSelected = D_00246BC8.sellSelected;
    u8 *shop = D_0023A388;
    s32 i;
    s32 j;

    TextDrawSjisProportional(D_002388F8[1], &gMenuTextTexList, 0xD, 0x80);
    TextDrawSjisProportional(D_002388F8[3], &gMenuTextTexList, 2, 0x100);
    TextDrawSjisProportional(D_002388F8[4], &gMenuTextTexList, 0x1B, 0x40);
    switch (screen) {
    case 0xA000:
        TextDrawSjisProportional(D_002388F8[0], &gMenuTextTexList, 0xC, 0x80);
        for (i = 0; i < 3; i++) {
            TextDrawSjisProportional(D_002388F8[5 + i], &gMenuTextTexList, 0xF + i, 0x80);
        }
        TextDrawSjisProportional(D_002388F8[8], &gMenuTextTexList, 0, 0x200);
        break;
    case 0xA100:
        TextDrawSjisProportional(D_002388F8[5], &gMenuTextTexList, 0xC, 0x80);
        D_00246BC8.multiple = 0;
        gMenuItemListCounts[0] = 0;
        gMenuItemListCounts[4] = 0;
        gMenuItemListCounts[3] = 0;
        gMenuItemListCounts[2] = 0;
        gMenuItemListCounts[1] = 0;
        sysMemset(gMenuItemLists, 0, 0x1400);
        for (i = 0; i < ((ShopNames *)shop)->lists; i++) {
            for (j = 0; j < 12; j++) {
                if (((ShopData *)shop)->stock[i][j] != 0) {
                    switch (i) {
                    case 0:
                        gMenuItemLists[gMenuItemListCounts[0]++] = ((ShopData *)shop)->stock[i][j] & 0x7FF;
                        break;
                    case 1:
                        gMenuItemLists[0x100 + gMenuItemListCounts[1]++] = ((ShopData *)shop)->stock[i][j] & 0x7FF;
                        break;
                    case 2:
                        gMenuItemLists[0x200 + gMenuItemListCounts[2]++] = ((ShopData *)shop)->stock[i][j] & 0x7FF;
                        break;
                    case 3:
                        gMenuItemLists[0x300 + gMenuItemListCounts[3]++] = ((ShopData *)shop)->stock[i][j] & 0x7FF;
                        break;
                    case 4:
                        gMenuItemLists[0x400 + gMenuItemListCounts[4]++] = ((ShopData *)shop)->stock[i][j] & 0x7FF;
                        break;
                    }
                }
            }
        }
        render.texture = &gMenuTextTexList;
        render.page = 0xF;
        render.width = 0x60;
        render.height = 0x18;
        render.stride = 0x80;
        render.x = 0;
        render.y = 0;
        for (i = 0; i < 5; i++, render.page++) {
            render.text = ((ShopNames *)shop)->names[i];
            func_0019FE38(&render, 8);
        }
        TextDrawSjisProportional(D_002388F8[9], &gMenuTextTexList, 0x14, 0x80);
        TextDrawSjisProportional(D_002388F8[10], &gMenuTextTexList, 0, 0x200);
        func_001C3DC0(D_00238268, category);
        break;
    case 0xA110:
        render.texture = &gMenuTextTexList;
        render.page = 0xF;
        render.width = 0x60;
        render.height = 0x18;
        render.stride = 0x80;
        render.x = 0;
        render.y = 0;
        for (i = 0; i < 5; i++, render.page++) {
            render.text = ((ShopNames *)shop)->names[i];
            func_0019FE38(&render, 8);
        }
        func_001C3DC0(D_00238268, category);
        MenuDrawItemName(gMenuItemLists[(category << 8) + selected], 9);
        MenuDrawItemDescription(gMenuItemLists[(category << 8) + selected], 0);
        break;
    case 0xA115:
    case 0xA120: {
        s32 first = (u32)category < 2;

        render.texture = &gMenuTextTexList;
        render.page = 0xF;
        render.width = 0x60;
        render.height = 0x18;
        render.stride = 0x80;
        render.x = 0;
        render.y = 0;
        for (i = 0; i < 5; i++, render.page++) {
            render.text = ((ShopNames *)shop)->names[i];
            func_0019FE38(&render, 8);
        }
        if (first) {
            TextDrawSjisProportional(D_002388F8[11], &gMenuTextTexList, 0x19, 0x40);
            TextDrawSjisProportional(D_002388F8[5], &gMenuTextTexList, 0x1A, 0x40);
        } else {
            TextDrawSjisProportional(D_002388F8[5], &gMenuTextTexList, 0x19, 0x40);
            TextDrawSjisProportional(D_002388F8[18], &gMenuTextTexList, 0x1A, 0x40);
        }
        TextDrawSjisProportional(D_002388F8[5], &gMenuTextTexList, 0xC, 0x80);
        break;
    }
    case 0xA130:
        TextDrawSjisProportional(D_002388F8[11], &gMenuTextTexList, 0xC, 0x80);
        for (i = 0; i < 4; i++) {
            TextDrawSjisProportional(D_002388F8[12 + i], &gMenuTextTexList, 0xF + i, 0x80);
        }
        TextDrawSjisProportional(D_002388F8[16], &gMenuTextTexList, 1, 0x200);
        TextDrawSjisProportional(D_002388F8[17], &gMenuTextTexList, 0x15, 0x40);
        TextDrawSjisProportional(D_002388F8[19], &gMenuTextTexList, 0xB, 0x100);
        break;
    case 0xA200:
        TextDrawSjisProportional(D_002388F8[6], &gMenuTextTexList, 0xC, 0x80);
        func_001C2A88();
        for (i = 0; i < 6; i++) {
            if (i == 0) {
                TextDrawSjis(D_00238948[0], &gMenuTextTexList, 0xF, 0x80);
            } else {
                TextDrawSjisProportional(D_00238948[i], &gMenuTextTexList, 0xF + i, 0x80);
            }
        }
        TextDrawSjisProportional(D_00238948[6], &gMenuTextTexList, 0, 0x200);
        func_001C3DC0(D_00238268, sellCategory);
        break;
    case 0xA210:
        func_001C3DC0(D_00238268, sellCategory);
        MenuDrawItemName(gMenuItemLists[(sellCategory << 8) + sellSelected], 9);
        MenuDrawItemDescription(gMenuItemLists[(sellCategory << 8) + sellSelected], 0);
        break;
    case 0xA220:
        TextDrawSjisProportional(D_00238968[0], &gMenuTextTexList, 0x19, 0x40);
        TextDrawSjisProportional(D_00238968[1], &gMenuTextTexList, 0x1A, 0x40);
        break;
    }
}
