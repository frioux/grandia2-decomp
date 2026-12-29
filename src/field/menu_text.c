/*
 * Setting up the text of each menu page.
 */
#include "common.h"
#include "field_menu_state.h"
#include "field_skill.h"
#include "field_member.h"
#include "field_save.h"
#include "field_card.h"

/* What the menu knows of a memory card, past its first 0x14 bytes. */
typedef struct {
    u8 pad0[0x26];
    u16 free; /* room left; a new save needs 0x82 */
} CardSpace;

extern s32 gMenuScreenNameTexts[];
extern u8 gMenuTextTexList[];
extern u8 *gMenuItemHeadingText;
extern u8 *gMenuItemUseTitleText;
extern u8 *gMenuItemPage130TitleText;
extern u8 *gMenuItemTitleText;
extern s32 *gMenuEntryLists;  /* the items listed, 256 to a page */
extern s32 gMenuStatTexts[];
extern u16 gMenuPage; /* which screen is open */
extern s32 gMenuListTop[];
extern s32 gMenuMembers[];
extern s32 gMenuSkillScreenNameText;
extern s32 gMenuSkillTitleText;
extern s32 gMenuSkillBookTitleText;
extern s32 gMenuSkillBookTexts[];
extern s32 gMenuEquipTexts[];
extern s32 gMenuEquipTitleText;
extern s32 gMenuEquipSlotTexts[];
extern s32 gMenuEquipChangeText;
extern u8 gMsgTextColor; /* text colour */
extern s32 gMenuStatusScreenNameText;
extern s32 gMenuStatusTitleText;
extern s32 gMenuStatusElementText;
extern s32 gMenuStatusTexts[];
extern s32 gMenuEmptySkillTexts[];
extern u8 gMenuHeadingTexList[];
extern s32 gMenuUpgradeScreenNameText;
extern s32 gMenuUpgradeCaptionText;
extern s32 gMenuUpgradeTexts[];
extern s32 gMenuListedItemIds[];
extern s32 gOwnedSetSkillIds[];
extern s32 gMenuListedItemCount; /* entries in gMenuListedItemIds */
extern s32 gOwnedSetSkillCount; /* entries in gOwnedSetSkillIds */
extern s32 gMenuSetSkillScreenNameText;
extern s32 gMenuSetSkillTitleText;
extern s32 gMenuNoHelpText;
extern s32 gMenuTacticsScreenNameText;
extern s32 gMenuOptionsScreenNameText;
extern s32 gMenuOptionTexts[];
extern s32 gMenuOptionsCursor;
extern s32 gMenuOptionValues[];
extern s32 gMenuOptionOldValues[];
extern s32 gMenuCardSaveEmpty;
extern s32 gMenuCardSlotTexts[];
extern s32 gMenuCardText[];
extern volatile s32 gMenuFrame; /* cleared before the page draws */
extern u8 gFieldMenuOpen;

extern void TextDrawSjisProportional();
void MenuSetupScreenLabels(void);
void MenuDrawHelp(void);
void MenuMemberPanelsInit(void);
s32 MenuMemberPanelSetState(s32 a, s32 b, s32 c);
void MenuDrawItemName(s32 item, s32 page);
void MenuDrawItemList(s32 start, s32 count, s32 page, s32 row);
void MenuDrawItemDescription(s32 row, s32 page);
void MenuDrawLabel(s32 label, s32 line);
void MenuBuildItemLists(s32 flag);
s32 MenuWindowSlide(s32 a, s32 b, s32 c);
void TextDrawSjis(s32 text, u8 *window, s32 line, s32 flags);
void MenuDrawListedItemDescription(s32 page, s32 row);
void MenuDrawEquipment(s32 member, s32 row);
void MenuDrawSlotEntry(s16 id, s32 index, s32 arg, s32 member);
void MenuDrawSlotSkillHelp(s32 item, s32 row);
void MenuDrawSlotColumn(s32 id, s32 member, s32 line, s32 other);
void MenuDrawSkillName(s8 skill, u16 unlock);
void MenuDrawSkills(s32 member, s32 row);
void MenuDrawMemberSets(s32 id, s32 line, s32 kind);
void MenuDrawItemHelp(s32 member, s32 row);
void MenuDrawSetSkillName(s32 member, s32 index);
void MenuDrawSetSkillColumn(s32 item, s32 group, s32 first);
void MenuDrawSetSkill(s8 item, s8 index, s32 line);
void MenuDrawTacticHelp(s32 kind);
void MenuDrawOptionHelp(s32 who);
void MenuDrawEntryName(CardSummary *entry, CardSpace *card);
u8 *McGetWork(s32 id);
void MenuWindowsSetup(void);

void MenuTopSetupText(void);
void MenuCardSetupText(void);
void MenuItemSetupText(void);
void MenuSkillSetupText(void);
void MenuEquipSetupText(void);
void MenuStatusSetupText(void);
void MenuUpgradeSetupText(void);
void MenuSetSkillSetupText(void);
void MenuTacticsSetupText(void);
void MenuOptionsSetupText(void);

/* draws the names of the eight screens on the menu's first page */
void MenuTopSetupText(void) {
    s32 i;

    MenuSetupScreenLabels();
    MenuMemberPanelsInit();
    MenuMemberPanelSetState(4, 0x10, 1);
    for (i = 0; i < 8; i++) {
        TextDrawSjisProportional(gMenuScreenNameTexts[i], &gMenuTextTexList, i, 0x100);
    }
    MenuDrawHelp();
}

/* Draws the item screen that is open, with the description of the item under
 * the cursor. */
void MenuItemSetupText(void) {
    s32 page = gMenuState.item.page;
    s32 row = gMenuState.item.row;

    switch (gMenuPage) {
    case 0:
        MenuBuildItemLists(0);
        TextDrawSjisProportional(gMenuItemHeadingText, &gMenuTextTexList, 0x13, 0x40);
        TextDrawSjisProportional(gMenuItemTitleText, &gMenuTextTexList, 0, 0x100);
        MenuDrawLabel(page, 1);
        MenuDrawItemList(gMenuListTop[0], 0x10, page, 3);
        MenuDrawItemDescription(gMenuEntryLists[(page << 8) + row], 0);
        break;
    case 0x100:
    case 0x110:
        MenuWindowSlide(0, 2, 1);
        TextDrawSjisProportional(gMenuItemUseTitleText, &gMenuTextTexList, 1, 0x100);
        MenuDrawItemName(gMenuEntryLists[(page << 8) + row], 2);
        MenuDrawItemDescription(gMenuEntryLists[(page << 8) + row], 0);
        break;
    case 0x120: {
        s32 i;

        MenuWindowSlide(0, 2, 1);
        for (i = 0; i < 6; i++) {
            TextDrawSjisProportional(gMenuStatTexts[i], &gMenuTextTexList, i + 0x14, 0x40);
        }
        TextDrawSjisProportional(gMenuItemUseTitleText, &gMenuTextTexList, 1, 0x100);
        MenuDrawItemName(gMenuEntryLists[(page << 8) + row], 2);
        MenuDrawItemDescription(gMenuEntryLists[(page << 8) + row], 0);
        break;
    }
    case 0x130:
        TextDrawSjisProportional(gMenuItemPage130TitleText, &gMenuTextTexList, 1, 0x100);
        MenuDrawItemName(gMenuEntryLists[(page << 8) + row], 2);
        MenuDrawItemDescription(gMenuEntryLists[(page << 8) + row], 0);
        break;
    }
}

/* draws the texts of the skill screen that is open (0x1000 to 0x1120) */
void MenuSkillSetupText(void) {
    s32 index = gMenuState.skill.index;
    s32 member = gMenuMembers[gMenuState.skill.member];
    SaveMember *m = gMembers;
    MemberSkillSet *row = gMemberSkillTable;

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
            MenuDrawSlotColumn(m->equip[5], index / 6 - 1, 3, member);
            MenuDrawSlotSkillHelp(m->equip[5], index - 6);
        } else {
            MenuDrawSkills(member, 3);
            MenuDrawSkillName(row->skill[index].skill, row->skill[index].unlock);
        }
        TextDrawSjisProportional(gMenuSkillBookTexts[0], gMenuTextTexList, 1, 0x100);
        MenuDrawItemName(m->equip[5], 2);
        break;
    case 0x1110:
        TextDrawSjisProportional(gMenuSkillBookTitleText, gMenuTextTexList, 1, 0x100);
        MenuDrawSlotEntry(m->equip[5], index - 6, 2, member);
        MenuDrawSlotSkillHelp(m->equip[5], index - 6);
        break;
    case 0x1120:
        TextDrawSjisProportional(gMenuSkillBookTitleText, gMenuTextTexList, 1, 0x100);
        MenuDrawSlotEntry(m->equip[5], index - 6, 2, member);
        MenuDrawSlotSkillHelp(m->equip[5], index - 6);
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
    s32 command = gMenuState.equip.command;
    s32 member = gMenuMembers[who];
    SaveMember *m = gMembers;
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
            MenuDrawItemDescription(m->equip[0], 0);
            break;
        case 1:
            MenuDrawItemDescription(m->equip[1], 0);
            break;
        case 2:
            MenuDrawItemDescription(m->equip[2], 0);
            break;
        case 3:
            MenuDrawItemDescription(m->equip[3], 0);
            break;
        case 4:
            MenuDrawItemDescription(m->equip[4], 0);
            break;
        case 5:
            MenuDrawItemDescription(m->equip[5], 0);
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
            item = m->equip[0];
            break;
        case 1:
            item = m->equip[1];
            break;
        case 2:
            item = m->equip[2];
            break;
        case 3:
            item = m->equip[3];
            break;
        case 4:
            item = m->equip[4];
            break;
        case 5:
            item = m->equip[5];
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
    gMenuState.equip.command = command;
}

/* draws the texts of the status screen that is open */
void MenuStatusSetupText(void) {
    s32 id = gMenuMembers[gMenuState.status.member];
    s32 tab = gMenuState.status.tab;
    SaveMember *member = gMembers;
    s32 i;

    member += id;

    TextDrawSjisProportional(gMenuStatusScreenNameText, gMenuTextTexList, 0, 0x80);
    if (gMenuPage == 0x3000) {
        TextDrawSjisProportional(gMenuStatusTitleText, gMenuTextTexList, 0xB, 0x100);
        return;
    }
    TextDrawSjis(gMenuStatusElementText, gMenuTextTexList, 0xD, 0x100);
    for (i = 0; i < 10; i++) {
        TextDrawSjisProportional(gMenuStatTexts[i], gMenuTextTexList, i + 1, 0x40);
    }
    if (tab == 0) {
        MenuDrawEquipment(id, 0xE);
    } else {
        MenuDrawMemberSets(id, 0xE, member->skillMax);
    }
    TextDrawSjisProportional(gMenuEmptySkillTexts[1], gMenuHeadingTexList, 0, 0x200);
    TextDrawSjisProportional(gMenuStatusTexts[0], gMenuTextTexList, 0xB, 0x100);
    TextDrawSjisProportional(gMenuStatusTexts[1], gMenuTextTexList, 0xC, 0x100);
}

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

/* draws the texts of the set skill screen that is open */
void MenuSetSkillSetupText(void) {
    s32 row = gMenuState.setSkill.row;
    s32 index = gMenuState.setSkill.index;
    s32 slot = gMenuState.setSkill.slot;
    s32 member = gMenuMembers[gMenuState.setSkill.member];
    SaveMember *m = gMembers;
    s32 i;

    m += member;
    switch (gMenuPage) {
    case 0x5000:
        TextDrawSjisProportional(gMenuSetSkillScreenNameText, gMenuTextTexList, 0, 0x100);
        TextDrawSjisProportional(gMenuSetSkillTitleText, gMenuTextTexList, 1, 0x100);
        MenuDrawMemberSets(member, 4, m->skillMax);
        MenuDrawHelp();
        break;
    case 0x5100:
        for (i = 0; i < 6; i++) {
            TextDrawSjisProportional(gMenuStatTexts[i], gMenuTextTexList, i + 0xC, 0x40);
        }
        TextDrawSjis(gMenuEquipTexts[1], gMenuTextTexList, 1, 0x100);
        for (i = 0; i < 3; i++) {
            TextDrawSjisProportional(gMenuStatusTexts[i + 2], gMenuTextTexList, i + 0x12, 0x80);
        }
        MenuDrawMemberSets(member, 4, m->skillMax);
        if (m->skillItem[slot] != 0) {
            MenuDrawSetSkillName(m->skillItem[slot], m->skillNo[slot]);
        } else {
            TextDrawSjisProportional(gMenuNoHelpText, gMenuHeadingTexList, 0, 0x200);
        }
        break;
    case 0x5200:
        MenuDrawSetSkill(m->skillItem[slot], m->skillNo[slot], 2);
        MenuDrawItemName(gOwnedSetSkillIds[row], 3);
        MenuDrawSetSkillColumn(gOwnedSetSkillIds[row], 0, 4);
        MenuDrawSetSkillName(gOwnedSetSkillIds[row], index);
        break;
    }
}

/* draws the texts of the tactics screen that is open */
void MenuTacticsSetupText(void) {
    s32 who = gMenuState.tactics.who;
    SaveMember *m = gMembers;
    u16 mode = gMenuPage;
    SaveStatus *save = gSaveData;
    s32 element = gMenuState.tactics.row;

    m += gMenuMembers[who - 1];
    switch (mode) {
    case 0x6000:
        TextDrawSjisProportional(gMenuTacticsScreenNameText, &gMenuTextTexList, 0, 0x80);
        if (who == 0) {
            MenuDrawTacticHelp(9);
        } else {
            MenuDrawTacticHelp(8);
        }
        break;
    case 0x6100:
        MenuDrawTacticHelp(m->ai);
        break;
    case 0x6110:
        element = m->ai & 0xF;
        MenuDrawTacticHelp(element);
        break;
    case 0x6200:
        element = save->ai & 0xF;
        MenuDrawTacticHelp(element);
        break;
    }
    gMenuState.tactics.row = element;
}

/* draws the options page's texts and takes up the saved choices */
void MenuOptionsSetupText(void) {
    s32 who = gMenuOptionsCursor;
    s32 i;
    s32 line;

    TextDrawSjisProportional(gMenuOptionsScreenNameText, &gMenuTextTexList, 0, 0x100);
    for (i = 0, line = 1; i < 4; i++, line += 3) {
        TextDrawSjisProportional(gMenuOptionTexts[i * 3], &gMenuTextTexList, line, 0x100);
        TextDrawSjisProportional(gMenuOptionTexts[i * 3 + 1], &gMenuTextTexList, line + 1, 0x100);
        TextDrawSjis(gMenuOptionTexts[i * 3 + 2], &gMenuTextTexList, line + 2, 0x100);
    }
    MenuDrawOptionHelp(who);
    for (i = 0; i < 4; i++) {
        if (i != 2 /* the sound mode, read from the console */) {
            gMenuOptionValues[i] = (gSaveData->options & (1 << i)) >> i;
        }
    }
    for (i = 0; i < 4; i++) {
        gMenuOptionOldValues[i] = gMenuOptionValues[i];
        if (i == who) {
            gMenuState.options.value = gMenuOptionValues[i];
        }
    }
}

/* Names the memory card slot the page is for. */
void MenuDrawCardMessage(s32 slot) {
    TextDrawSjisProportional(gMenuCardSlotTexts[slot], gMenuTextTexList, 10, 0x80);
}

/* The texts of the memory card pages, 0xE000 to 0xE810. */
void MenuCardSetupText(void) {
    s32 slot = gMenuState.card.port;
    s32 row = gMenuState.card.row;
    CardSpace *card = (CardSpace *)(McGetWork(slot) + 0x14);

    switch (gMenuPage) {
    case 0xE000:
        TextDrawSjisProportional(gMenuCardText[3], gMenuTextTexList, 8, 0x80);
        TextDrawSjisProportional(gMenuCardText[2], gMenuTextTexList, 12, 0x40);
        TextDrawSjisProportional(gMenuCardText[1], gMenuTextTexList, 9, 0x80);
        TextDrawSjisProportional(gMenuCardText[19], gMenuTextTexList, 13, 0x40);
        TextDrawSjisProportional(gMenuCardText[0], gMenuTextTexList, 14, 0x100);
        TextDrawSjis(gMenuCardText[7], gMenuTextTexList, 15, 0x100);
        MenuDrawHelp();
        MenuDrawCardMessage(slot);
    case 0xE001:
        TextDrawSjisProportional(gMenuCardText[4], gMenuTextTexList, 6, 0x200);
        if (gMenuPage == 0xE000) {
            TextDrawSjisProportional(gMenuCardText[12], gMenuTextTexList, 11, 0x80);
        } else {
            TextDrawSjisProportional(gMenuCardText[13], gMenuTextTexList, 11, 0x80);
        }
        break;
    case 0xE010:
    case 0xE011:
        if (gMenuSaveList[row].state == 0) {
            TextDrawSjisProportional(gMenuCardText[6], gMenuTextTexList, 6, 0x200);
            gMenuCardSaveEmpty = 1;
        } else if (card->free < 0x82) {
            TextDrawSjisProportional(gMenuCardText[14], gMenuTextTexList, 6, 0x200);
            gMenuPage = (gMenuPage | 2) & 0xF00F;
        } else {
            TextDrawSjisProportional(gMenuCardText[5], gMenuTextTexList, 6, 0x200);
            gMenuCardSaveEmpty = 0;
        }
        break;
    case 0xE800:
        MenuDrawEntryName(&gMenuSaveList[row], card);
        TextDrawSjisProportional(gMenuCardText[8], gMenuTextTexList, 8, 0x80);
        TextDrawSjisProportional(gMenuCardText[2], gMenuTextTexList, 12, 0x40);
        TextDrawSjisProportional(gMenuCardText[1], gMenuTextTexList, 9, 0x80);
        TextDrawSjisProportional(gMenuCardText[19], gMenuTextTexList, 13, 0x40);
        TextDrawSjisProportional(gMenuCardText[0], gMenuTextTexList, 14, 0x100);
        TextDrawSjis(gMenuCardText[11], gMenuTextTexList, 15, 0x100);
        TextDrawSjisProportional(gMenuCardText[9], gMenuTextTexList, 6, 0x200);
        TextDrawSjisProportional(gMenuCardText[12], gMenuTextTexList, 11, 0x80);
        MenuDrawCardMessage(slot);
        break;
    case 0xE810:
        TextDrawSjisProportional(gMenuCardText[10], gMenuTextTexList, 6, 0x200);
        break;
    case 0xE002:
    case 0xE003:
        TextDrawSjisProportional(gMenuCardText[14], gMenuTextTexList, 6, 0x200);
        break;
    case 0xE020:
    case 0xE021:
        TextDrawSjisProportional(gMenuCardText[21], gMenuTextTexList, 6, 0x200);
        break;
    }
}

/* Draws the open page of the menu. */
void MenuSetupPageText(void) {
    u8 unused[0x20]; /* the frame has room for this */

    gMenuFrame = 0;
    if (gFieldMenuOpen == 0) {
        return;
    }
    switch (gMenuPage) {
    case 0xFFFF:
        MenuWindowsSetup();
        MenuTopSetupText();
        break;
    case 0x0:
    case 0x100:
    case 0x110:
    case 0x120:
    case 0x130:
        MenuItemSetupText();
        break;
    case 0x1000:
    case 0x1100:
    case 0x1110:
    case 0x1120:
        MenuSkillSetupText();
        break;
    case 0x2000:
    case 0x2100:
    case 0x2200:
        MenuEquipSetupText();
        break;
    case 0x3000:
    case 0x3100:
    case 0x3110:
        MenuStatusSetupText();
        break;
    case 0x4000:
    case 0x4010:
    case 0x4100:
    case 0x4110:
    case 0x4200:
    case 0x4210:
        MenuUpgradeSetupText();
        break;
    case 0x5000:
    case 0x5100:
    case 0x5200:
        MenuSetSkillSetupText();
        break;
    case 0x6000:
    case 0x6100:
    case 0x6110:
    case 0x6200:
        MenuTacticsSetupText();
        break;
    case 0x7000:
        MenuOptionsSetupText();
        break;
    case 0xE000:
    case 0xE001:
    case 0xE002:
    case 0xE003:
    case 0xE010:
    case 0xE011:
    case 0xE020:
    case 0xE800:
    case 0xE810:
        MenuCardSetupText();
        break;
    }
}
