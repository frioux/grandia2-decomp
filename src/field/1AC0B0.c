#include "common.h"
#include "field_menu_state.h"
#include "field_skill.h"

extern s32 gMenuMembers[];
extern s32 gMenuUpgradeScreenNameText;
extern s32 gMenuSkillBookTexts[];
extern s32 gMenuUpgradeCaptionText;
extern s32 gMenuUpgradeTexts[];
extern u8 gMenuTextTexList[];
extern u8 gMenuHeadingTexList[];
extern u16 gMenuPage;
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
void MenuDrawSkillName(s8 skill, u16 unlock);
void MenuDrawSkills(s32 member, s32 row);
void MenuDrawSetSkillName(s32 member, s32 index);
void MenuDrawSetSkillColumn(s32 member, s32 arg1, s32 arg2);

/* draws the texts of the upgrade screen that is open (0x4000 to 0x4210) */
void MenuUpgradeSetupText(void) {
    s32 part = gMenuState.upgrade.part;
    s32 slot = gMenuState.upgrade.slot;
    s32 set = gMenuState.upgrade.set;
    s32 skill = gMenuState.upgrade.skill;
    s32 item = gMenuState.upgrade.item;
    s32 member = gMenuMembers[gMenuState.upgrade.member];
    MemberSkillSet *row = gMemberSkillTable;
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
        MenuDrawSkillName(row->skill[slot].skill, row->skill[slot].unlock);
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
        MenuDrawItemName(gOwnedSetSkillIds[set], 2);
        MenuDrawItemHelp(gOwnedSetSkillIds[set], 0xE);
        MenuDrawSetSkillColumn(gOwnedSetSkillIds[set], 0, 4);
        MenuDrawSetSkillName(gOwnedSetSkillIds[set], skill);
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
        MenuDrawItemName(gMenuListedItemIds[item], 2);
        MenuDrawItemHelp(gMenuListedItemIds[item], 0xE);
        MenuDrawSlotColumn(gMenuListedItemIds[item], part / 6, 4, -1);
        MenuDrawSlotSkillHelp(gMenuListedItemIds[item], part);
        break;
    }
}
