#include "common.h"

extern void TextDrawSjisProportional();
extern s32 MenuSetupScreenLabels();
extern s32 MenuDrawHelp();
extern s32 func_001BD380();
extern s32 func_001BD3F0(s32, s32, s32);
extern s32 D_00238778;
extern s32 D_002397D8;

void func_001AB5B0(void) {
    s32 *var_s1;
    s32 var_s0;

    var_s0 = 0;
    MenuSetupScreenLabels();
    func_001BD380();
    func_001BD3F0(4, 0x10, 1);
    var_s1 = &D_00238778;
    do {
        TextDrawSjisProportional(*var_s1, &D_002397D8, var_s0, 0x100);
        var_s0 += 1;
        var_s1 += 1;
    } while (var_s0 < 8);
    MenuDrawHelp();
}

extern u8 *D_00238798;
extern u8 *D_002387C8;
extern u8 *D_002387E0;
extern u8 *D_002388E8;
extern s32 D_002372C0[]; /* the list's page and row */
extern s32 *D_00237398;  /* the items listed, 256 to a page */
extern u8 *D_002387A0[];
extern u16 D_002397EC; /* which screen is open */
extern s32 D_00246834[];

void MenuDrawItemName(s32 item, s32 page);
void MenuDrawItemList(s32 start, s32 count, s32 page, s32 row);
void MenuDrawItemDescription(s32 row, s32 page);
void MenuDrawLabel(s32 index, s32 arg1);
void MenuBuildItemLists(s32 arg0);
s32 func_001C0000(s32 a, s32 b, s32 c);

/* Draws the item screen that is open, with the description of the item under
 * the cursor. */
void func_001AB630(void) {
    s32 page = D_002372C0[0];
    s32 row = D_002372C0[1];

    switch (D_002397EC) {
    case 0:
        MenuBuildItemLists(0);
        TextDrawSjisProportional(D_00238798, &D_002397D8, 0x13, 0x40);
        TextDrawSjisProportional(D_002388E8, &D_002397D8, 0, 0x100);
        MenuDrawLabel(page, 1);
        MenuDrawItemList(D_00246834[0], 0x10, page, 3);
        MenuDrawItemDescription(D_00237398[(page << 8) + row], 0);
        break;
    case 0x100:
    case 0x110:
        func_001C0000(0, 2, 1);
        TextDrawSjisProportional(D_002387C8, &D_002397D8, 1, 0x100);
        MenuDrawItemName(D_00237398[(page << 8) + row], 2);
        MenuDrawItemDescription(D_00237398[(page << 8) + row], 0);
        break;
    case 0x120: {
        s32 i;

        func_001C0000(0, 2, 1);
        for (i = 0; i < 6; i++) {
            TextDrawSjisProportional(D_002387A0[i], &D_002397D8, i + 0x14, 0x40);
        }
        TextDrawSjisProportional(D_002387C8, &D_002397D8, 1, 0x100);
        MenuDrawItemName(D_00237398[(page << 8) + row], 2);
        MenuDrawItemDescription(D_00237398[(page << 8) + row], 0);
        break;
    }
    case 0x130:
        TextDrawSjisProportional(D_002387E0, &D_002397D8, 1, 0x100);
        MenuDrawItemName(D_00237398[(page << 8) + row], 2);
        MenuDrawItemDescription(D_00237398[(page << 8) + row], 0);
        break;
    }
    do {
    } while (0);
}
