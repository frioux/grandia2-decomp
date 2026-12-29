#include "common.h"
#include "field_menu_state.h"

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

extern s32 gMenuMembers[];
extern s32 gMenuSkillScreenNameText;
extern s32 gMenuSkillTitleText;
extern s32 gMenuSkillBookTitleText;
extern s32 gMenuSkillBookTexts;
extern s32 gMenuEquipTexts[];
extern s32 gMenuStatTexts[];
extern s32 gMenuEquipTitleText;
extern s32 gMenuEquipSlotTexts[];
extern s32 gMenuEquipChangeText;
extern u8 gMsgTextColor; /* text colour */
extern u8 gMenuTextTexList[];
extern u16 gMenuPage;
extern Member *gMembers;
extern Row *gMemberSkillTable;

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
void MenuDrawSlotSkillHelp(s16 id, s32 index);
void MenuDrawSlotColumn(s16 id, s32 page, s32 count, s32 member);
void MenuDrawSkillName(s8 arg0, u16 arg1);
void MenuDrawSkills(s32 member, s32 row);

void MenuSkillSetupText(void) {
    s32 index = gMenuState.skill.index;
    s32 member = gMenuMembers[gMenuState.skill.member];
    Member *m = gMembers;
    Row *row = gMemberSkillTable;

    m += member;
    row += member + 1;
    switch (gMenuPage) {
    case 0x1000:
        TextDrawSjisProportional(gMenuSkillScreenNameText, gMenuTextTexList, 0, 0x100);
        TextDrawSjisProportional(gMenuSkillTitleText, gMenuTextTexList, 1, 0x100);
        MenuDrawHelp();
        break;
    case 0x1100:
        if (index >= 6) {
            MenuDrawSlotColumn(m->item[5], index / 6 - 1, 3, member);
            MenuDrawSlotSkillHelp(m->item[5], index - 6);
        } else {
            MenuDrawSkills(member, 3);
            MenuDrawSkillName(row->slots[index].unk0, row->slots[index].unk2);
        }
        TextDrawSjisProportional(gMenuSkillBookTexts, gMenuTextTexList, 1, 0x100);
        MenuDrawItemName(m->item[5], 2);
        break;
    case 0x1110:
        TextDrawSjisProportional(gMenuSkillBookTitleText, gMenuTextTexList, 1, 0x100);
        MenuDrawSlotEntry(m->item[5], index - 6, 2, member);
        MenuDrawSlotSkillHelp(m->item[5], index - 6);
        break;
    case 0x1120:
        TextDrawSjisProportional(gMenuSkillBookTitleText, gMenuTextTexList, 1, 0x100);
        MenuDrawSlotEntry(m->item[5], index - 6, 2, member);
        MenuDrawSlotSkillHelp(m->item[5], index - 6);
        break;
    }
}

/* Draws the equipment screen that is open (0x2000 member list, 0x2100 choosing
 * what to equip, 0x2200 the change). The cursor's four values are written back
 * unchanged. */
void MenuEquipSetupText(void) {
    s32 who = gMenuState.equip.who;
    s32 slot = gMenuState.equip.slot;
    s32 row = gMenuState.equip.row;
    s32 top = gMenuState.equip.command;
    s32 member = gMenuMembers[who];
    Member *m = gMembers;
    s32 i;
    s32 item;

    m += member;
    switch (gMenuPage) {
    case 0x2000:
        TextDrawSjisProportional(gMenuEquipTexts[0], gMenuTextTexList, 0, 0x40);
        TextDrawSjisProportional(gMenuEquipTitleText, gMenuTextTexList, 6, 0x100);
        MenuDrawHelp();
        MenuDrawEquipment(member, 0xE);
        break;
    case 0x2100:
        for (i = 0; i < 4; i++) {
            TextDrawSjisProportional(gMenuStatTexts[i + 6], gMenuTextTexList, i + 1, 0x40);
        }
        for (i = 0; i < 6; i++) {
            gMsgTextColor = 0xC;
            TextDrawSjisProportional(gMenuEquipSlotTexts[i], gMenuTextTexList, i + 8, 0x100);
        }
        gMsgTextColor = 0xF;
        TextDrawSjis(gMenuEquipTexts[1], gMenuTextTexList, 6, 0x100);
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
        TextDrawSjisProportional(gMenuEquipChangeText, gMenuTextTexList, 5, 0x40);
        for (i = 0; i < 4; i++) {
            TextDrawSjisProportional(gMenuStatTexts[i + 6], gMenuTextTexList, i + 1, 0x40);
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
    gMenuState.equip.who = who;
    gMenuState.equip.slot = slot;
    gMenuState.equip.row = row;
    gMenuState.equip.command = top;
}
