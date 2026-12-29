#include "common.h"
#include "field_member.h"
#include "field_menu_state.h"

extern s32 gMenuMembers[];
extern s32 gMenuStatusScreenNameText;
extern s32 gMenuStatTexts[];
extern s32 gMenuStatusTitleText;
extern s32 gMenuStatusElementText;
extern s32 gMenuStatusTexts[];
extern s32 gMenuEmptySkillTexts[];
extern u8 gMenuTextTexList[];
extern u8 gMenuHeadingTexList[];
extern u16 gMenuPage;

void TextDrawSjisProportional(s32 text, u8 *window, s32 line, s32 flags);
void TextDrawSjis(s32 text, u8 *window, s32 line, s32 flags);
void MenuDrawEquipment(s32 id, s32 line);
void MenuDrawMemberSets(s32 id, s32 line, s32 kind);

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
