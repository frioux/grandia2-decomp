#include "common.h"
#include "field_member.h"
#include "field_menu_state.h"
#include "field_save.h"

extern s32 gMenuMembers[];
extern s32 gMenuSetSkillScreenNameText;
extern s32 gMenuStatTexts[];
extern s32 gMenuSetSkillTitleText;
extern s32 gMenuEquipTexts[];
extern s32 gMenuStatusTexts[];
extern s32 gMenuNoHelpText;
extern u8 gMenuTextTexList[];
extern u8 gMenuHeadingTexList[];
extern u16 gMenuPage;
extern s32 gMenuTacticsScreenNameText;
extern s32 gOwnedSetSkillIds[];

void TextDrawSjisProportional(s32 text, u8 *window, s32 line, s32 flags);
void TextDrawSjis(s32 text, u8 *window, s32 line, s32 flags);
void MenuDrawHelp(void);
void MenuDrawItemName(s32 member, s32 row);
void MenuDrawSetSkill(s8 item, s8 index, s32 line);
void MenuDrawSetSkillName(s32 member, s32 index);
void MenuDrawMemberSets(s32 id, s32 line, s32 kind);
void MenuDrawSetSkillColumn(s32 item, s32 group, s32 first);
void MenuDrawTacticHelp(s32 kind);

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
