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
extern s32 D_00238788;
extern s32 D_00238800[];
extern s32 D_00238808;
extern s32 D_00238858[];
extern u8 gMenuTextTexList[];
extern u8 gMenuHeadingTexList[];
extern u16 gMenuPage;
extern Row *D_0023A380;
extern s32 D_002468C0[];
extern s32 gOwnedSetSkillIds[];
extern s32 D_00246900; /* entries in D_002468C0 */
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
    Row *row = D_0023A380;
    s32 i;

    row += member + 1;
    switch (gMenuPage) {
    case 0x4000:
        TextDrawSjisProportional(D_00238788, gMenuTextTexList, 0, 0x100);
        TextDrawSjisProportional(D_00238858[0], gMenuTextTexList, 1, 0x100);
        TextDrawSjisProportional(D_00238858[3], gMenuHeadingTexList, 0, 0x200);
        break;
    case 0x4010:
        TextDrawSjisProportional(D_00238858[0], gMenuTextTexList, 1, 0x100);
        TextDrawSjisProportional(D_00238800[0], gMenuTextTexList, 0xF, 0x80);
        MenuDrawSkills(member, 4);
        MenuDrawSkillName(row->slots[slot].unk0, row->slots[slot].unk2);
        break;
    case 0x4100:
        TextDrawSjisProportional(D_00238788, gMenuTextTexList, 0, 0x100);
        TextDrawSjisProportional(D_00238858[1], gMenuTextTexList, 1, 0x100);
        TextDrawSjisProportional(D_00238858[4], gMenuHeadingTexList, 0, 0x200);
        for (i = 0; i < gOwnedSetSkillCount; i++) {
            if (gOwnedSetSkillIds[i] != 0) {
                MenuDrawItemName(gOwnedSetSkillIds[i], i + 4);
            }
        }
        break;
    case 0x4110:
        TextDrawSjisProportional(D_00238858[1], gMenuTextTexList, 1, 0x100);
        TextDrawSjisProportional(D_00238858[6], gMenuTextTexList, 3, 0x100);
        TextDrawSjisProportional(D_00238808, gMenuTextTexList, 0xF, 0x80);
        MenuDrawItemName(gOwnedSetSkillIds[first], 2);
        MenuDrawItemHelp(gOwnedSetSkillIds[first], 0xE);
        MenuDrawSetSkillColumn(gOwnedSetSkillIds[first], 0, 4);
        MenuDrawSetSkillName(gOwnedSetSkillIds[first], index);
        break;
    case 0x4200:
        TextDrawSjisProportional(D_00238788, gMenuTextTexList, 0, 0x100);
        TextDrawSjisProportional(D_00238858[2], gMenuTextTexList, 1, 0x100);
        TextDrawSjisProportional(D_00238858[5], gMenuHeadingTexList, 0, 0x200);
        for (i = 0; i < D_00246900; i++) {
            if (D_002468C0[i] != 0) {
                MenuDrawItemName(D_002468C0[i], i + 4);
            }
        }
        break;
    case 0x4210:
        TextDrawSjisProportional(D_00238858[2], gMenuTextTexList, 1, 0x100);
        TextDrawSjisProportional(D_00238858[6], gMenuTextTexList, 3, 0x100);
        TextDrawSjis(D_00238800[3], gMenuTextTexList, 0xF, 0x80);
        TextDrawSjis(D_00238800[4], gMenuTextTexList, 0x10, 0x80);
        TextDrawSjis(D_00238800[5], gMenuTextTexList, 0x11, 0x80);
        MenuDrawItemName(D_002468C0[second], 2);
        MenuDrawItemHelp(D_002468C0[second], 0xE);
        MenuDrawSlotColumn(D_002468C0[second], offset / 6, 4, -1);
        MenuDrawSlotSkillHelp(D_002468C0[second], offset);
        break;
    }
}
