#include "common.h"

typedef struct {
    u8 pad0[0x4C];
    s8 unk4C;
    u8 pad4D[0x1F];
} Skill;

extern s32 gMenuState[];
extern s32 gMenuMembers[];
extern Skill *gMembers;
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

void MenuStatusSetupText(void) {
    s32 id = gMenuMembers[gMenuState[0x12]];
    s32 other = gMenuState[0x13];
    Skill *skill = gMembers;
    s32 i;

    skill += id;

    TextDrawSjisProportional(gMenuStatusScreenNameText, gMenuTextTexList, 0, 0x80);
    if (gMenuPage == 0x3000) {
        TextDrawSjisProportional(gMenuStatusTitleText, gMenuTextTexList, 0xB, 0x100);
        return;
    }
    TextDrawSjis(gMenuStatusElementText, gMenuTextTexList, 0xD, 0x100);
    for (i = 0; i < 10; i++) {
        TextDrawSjisProportional(gMenuStatTexts[i], gMenuTextTexList, i + 1, 0x40);
    }
    if (other == 0) {
        MenuDrawEquipment(id, 0xE);
    } else {
        MenuDrawMemberSets(id, 0xE, skill->unk4C);
    }
    TextDrawSjisProportional(gMenuEmptySkillTexts[1], gMenuHeadingTexList, 0, 0x200);
    TextDrawSjisProportional(gMenuStatusTexts[0], gMenuTextTexList, 0xB, 0x100);
    TextDrawSjisProportional(gMenuStatusTexts[1], gMenuTextTexList, 0xC, 0x100);
}
