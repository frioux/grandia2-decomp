#include "common.h"

typedef struct {
    s8 unk0;
    u8 pad1;
    u16 unk2;
} Slot;

typedef struct {
    Slot slots[6];
} Row;

extern s32 gMenuState[]; /* the menu's cursors */
extern s32 gMenuMembers[];
extern s32 gMenuUpgradeScreenNameText;
extern s32 gMenuSkillBookTexts[];
extern s32 gMenuUpgradeCaptionText;
extern s32 gMenuUpgradeTexts[];
extern u8 gMenuTextTexList[];
extern u8 gMenuHeadingTexList[];
extern u16 gMenuPage;
extern Row *gMemberSkillTable;
extern s32 gMenuListedItemIds[];
extern s32 gOwnedSetSkillIds[];
extern s32 gMenuListedItemCount; /* entries in gMenuListedItemIds */
extern s32 gOwnedSetSkillCount; /* entries in gOwnedSetSkillIds */

void TextDrawSjisProportional(s32 text, u8 *window, s32 line, s32 flags);
void TextDrawSjis(s32 text, u8 *window, s32 line, s32 flags);
void MenuDrawItemName(s32 member, s32 row);
void MenuDrawItemHelp(s32 member, s32 row);
void MenuDrawSlotSkillHelp(s32 member, s32 index);
void MenuDrawSlotColumn(s32 member, s32 page, s32 count, s32 arg);
void MenuDrawSkillName(s8 arg0, u16 arg1);
void MenuDrawSkills(s32 member, s32 row);
void MenuDrawSetSkillName(s32 member, s32 index);
void MenuDrawSetSkillColumn(s32 member, s32 arg1, s32 arg2);

void MenuUpgradeSetupText(void) {
    s32 offset = gMenuState[0x74 / 4];
    s32 slot = gMenuState[0x64 / 4];
    s32 first = gMenuState[0x68 / 4];
    s32 index = gMenuState[0x6C / 4];
    s32 second = gMenuState[0x70 / 4];
    s32 member = gMenuMembers[gMenuState[0x60 / 4]];
    Row *row = gMemberSkillTable;
    s32 i;

    row += member + 1;
    switch (gMenuPage) {
    case 0x4000:
        TextDrawSjisProportional(gMenuUpgradeScreenNameText, gMenuTextTexList, 0, 0x100);
        TextDrawSjisProportional(gMenuUpgradeTexts[0], gMenuTextTexList, 1, 0x100);
        TextDrawSjisProportional(gMenuUpgradeTexts[3], gMenuHeadingTexList, 0, 0x200);
        break;
    case 0x4010:
        TextDrawSjisProportional(gMenuUpgradeTexts[0], gMenuTextTexList, 1, 0x100);
        TextDrawSjisProportional(gMenuSkillBookTexts[0], gMenuTextTexList, 0xF, 0x80);
        MenuDrawSkills(member, 4);
        MenuDrawSkillName(row->slots[slot].unk0, row->slots[slot].unk2);
        break;
    case 0x4100:
        TextDrawSjisProportional(gMenuUpgradeScreenNameText, gMenuTextTexList, 0, 0x100);
        TextDrawSjisProportional(gMenuUpgradeTexts[1], gMenuTextTexList, 1, 0x100);
        TextDrawSjisProportional(gMenuUpgradeTexts[4], gMenuHeadingTexList, 0, 0x200);
        for (i = 0; i < gOwnedSetSkillCount; i++) {
            if (gOwnedSetSkillIds[i] != 0) {
                MenuDrawItemName(gOwnedSetSkillIds[i], i + 4);
            }
        }
        break;
    case 0x4110:
        TextDrawSjisProportional(gMenuUpgradeTexts[1], gMenuTextTexList, 1, 0x100);
        TextDrawSjisProportional(gMenuUpgradeTexts[6], gMenuTextTexList, 3, 0x100);
        TextDrawSjisProportional(gMenuUpgradeCaptionText, gMenuTextTexList, 0xF, 0x80);
        MenuDrawItemName(gOwnedSetSkillIds[first], 2);
        MenuDrawItemHelp(gOwnedSetSkillIds[first], 0xE);
        MenuDrawSetSkillColumn(gOwnedSetSkillIds[first], 0, 4);
        MenuDrawSetSkillName(gOwnedSetSkillIds[first], index);
        break;
    case 0x4200:
        TextDrawSjisProportional(gMenuUpgradeScreenNameText, gMenuTextTexList, 0, 0x100);
        TextDrawSjisProportional(gMenuUpgradeTexts[2], gMenuTextTexList, 1, 0x100);
        TextDrawSjisProportional(gMenuUpgradeTexts[5], gMenuHeadingTexList, 0, 0x200);
        for (i = 0; i < gMenuListedItemCount; i++) {
            if (gMenuListedItemIds[i] != 0) {
                MenuDrawItemName(gMenuListedItemIds[i], i + 4);
            }
        }
        break;
    case 0x4210:
        TextDrawSjisProportional(gMenuUpgradeTexts[2], gMenuTextTexList, 1, 0x100);
        TextDrawSjisProportional(gMenuUpgradeTexts[6], gMenuTextTexList, 3, 0x100);
        TextDrawSjis(gMenuSkillBookTexts[3], gMenuTextTexList, 0xF, 0x80);
        TextDrawSjis(gMenuSkillBookTexts[4], gMenuTextTexList, 0x10, 0x80);
        TextDrawSjis(gMenuSkillBookTexts[5], gMenuTextTexList, 0x11, 0x80);
        MenuDrawItemName(gMenuListedItemIds[second], 2);
        MenuDrawItemHelp(gMenuListedItemIds[second], 0xE);
        MenuDrawSlotColumn(gMenuListedItemIds[second], offset / 6, 4, -1);
        MenuDrawSlotSkillHelp(gMenuListedItemIds[second], offset);
        break;
    }
}
