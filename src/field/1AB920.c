#include "common.h"

typedef struct {
    u8 pad0[0x40];
    s16 item[6]; /* equipment */
    u8 pad4C[0x20];
} Member;

typedef struct {
    s8 unk0;
    u8 pad1;
    u16 unk2;
} Slot;

typedef struct {
    Slot slots[6];
} Row;

extern s32 D_002372C0[];
extern s32 D_002373A0[];
extern s32 D_0023877C;
extern s32 D_002387CC;
extern s32 D_002387D0;
extern s32 D_00238800;
extern s32 D_00238818[];
extern s32 D_002387A0[];
extern s32 D_002387D4;
extern s32 D_00238828[];
extern s32 D_002388F0;
extern u8 D_00236DF9; /* text colour */
extern u8 D_002397D8[];
extern u16 D_002397EC;
extern Member *D_0023A360;
extern Row *D_0023A380;

void TextDrawSjisProportional(s32 text, u8 *window, s32 line, s32 flags);
void TextDrawSjis(s32 text, u8 *window, s32 line, s32 flags);
void MenuDrawHelp(void);
void MenuDrawItemList(s32 start, s32 count, s32 page, s32 row);
void MenuDrawItemDescription(s32 row, s32 page);
void MenuDrawListedItemDescription(s32 page, s32 row);
void MenuBuildItemLists(s32 flag);
void MenuDrawEquipment(s32 member, s32 row);
void MenuDrawItemName(s32 id, s32 arg);
void MenuDrawSlotEntry(s16 id, s32 index, s32 arg, s32 member);
void func_001A4E50(s16 id, s32 index);
void MenuDrawSlotColumn(s16 id, s32 page, s32 count, s32 member);
void MenuDrawSkillName(s8 arg0, u16 arg1);
void MenuDrawSkills(s32 member, s32 row);

void func_001AB920(void) {
    s32 index = D_002372C0[0x1C / 4];
    s32 member = D_002373A0[D_002372C0[0x18 / 4]];
    Member *m = D_0023A360;
    Row *row = D_0023A380;

    m += member;
    row += member + 1;
    switch (D_002397EC) {
    case 0x1000:
        TextDrawSjisProportional(D_0023877C, D_002397D8, 0, 0x100);
        TextDrawSjisProportional(D_002387CC, D_002397D8, 1, 0x100);
        MenuDrawHelp();
        break;
    case 0x1100:
        if (index >= 6) {
            MenuDrawSlotColumn(m->item[5], index / 6 - 1, 3, member);
            func_001A4E50(m->item[5], index - 6);
        } else {
            MenuDrawSkills(member, 3);
            do {
                MenuDrawSkillName(row->slots[index].unk0, row->slots[index].unk2);
            } while (0);
        }
        TextDrawSjisProportional(D_00238800, D_002397D8, 1, 0x100);
        MenuDrawItemName(m->item[5], 2);
        break;
    case 0x1110:
        TextDrawSjisProportional(D_002387D0, D_002397D8, 1, 0x100);
        MenuDrawSlotEntry(m->item[5], index - 6, 2, member);
        func_001A4E50(m->item[5], index - 6);
        break;
    case 0x1120:
        TextDrawSjisProportional(D_002387D0, D_002397D8, 1, 0x100);
        MenuDrawSlotEntry(m->item[5], index - 6, 2, member);
        func_001A4E50(m->item[5], index - 6);
        break;
    }
}

/* Draws the equipment screen that is open (0x2000 member list, 0x2100 choosing
 * what to equip, 0x2200 the change). The cursor's four values are written back
 * unchanged. */
void func_001ABB90(void) {
    s32 who = D_002372C0[0x30 / 4];
    s32 slot = D_002372C0[0x34 / 4];
    s32 row = D_002372C0[0x38 / 4];
    s32 top = D_002372C0[0x3C / 4];
    s32 member = D_002373A0[who];
    Member *m = D_0023A360;
    s32 i;
    s32 item;

    m += member;
    switch (D_002397EC) {
    case 0x2000:
        TextDrawSjisProportional(D_00238818[0], D_002397D8, 0, 0x40);
        TextDrawSjisProportional(D_002387D4, D_002397D8, 6, 0x100);
        MenuDrawHelp();
        MenuDrawEquipment(member, 0xE);
        break;
    case 0x2100:
        for (i = 0; i < 4; i++) {
            TextDrawSjisProportional(D_002387A0[i + 6], D_002397D8, i + 1, 0x40);
        }
        for (i = 0; i < 6; i++) {
            D_00236DF9 = 0xC;
            TextDrawSjisProportional(D_00238828[i], D_002397D8, i + 8, 0x100);
        }
        D_00236DF9 = 0xF;
        TextDrawSjis(D_00238818[1], D_002397D8, 6, 0x100);
        MenuDrawEquipment(member, 0xE);
        MenuBuildItemLists(member + 1);
        switch (slot) {
        case 0:
            MenuDrawItemDescription(m->item[0], 0);
            break;
        case 1:
            MenuDrawItemDescription(m->item[1], 0);
            break;
        case 2:
            MenuDrawItemDescription(m->item[2], 0);
            break;
        case 3:
            MenuDrawItemDescription(m->item[3], 0);
            break;
        case 4:
            MenuDrawItemDescription(m->item[4], 0);
            break;
        case 5:
            MenuDrawItemDescription(m->item[5], 0);
            break;
        }
        break;
    case 0x2200:
        TextDrawSjisProportional(D_002388F0, D_002397D8, 5, 0x40);
        for (i = 0; i < 4; i++) {
            TextDrawSjisProportional(D_002387A0[i + 6], D_002397D8, i + 1, 0x40);
        }
        switch (slot) {
        case 0:
            item = m->item[0];
            break;
        case 1:
            item = m->item[1];
            break;
        case 2:
            item = m->item[2];
            break;
        case 3:
            item = m->item[3];
            break;
        case 4:
            item = m->item[4];
            break;
        case 5:
            item = m->item[5];
            break;
        }
        MenuDrawItemName(item, 7);
        MenuDrawItemList(0, 8, slot, 0xE);
        MenuDrawListedItemDescription(slot, row);
        break;
    }
    D_002372C0[0x30 / 4] = who;
    D_002372C0[0x34 / 4] = slot;
    D_002372C0[0x38 / 4] = row;
    D_002372C0[0x3C / 4] = top;
}
