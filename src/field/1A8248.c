#include "common.h"
#include "field_item.h"
#include "field_member.h"
#include "field_menu_state.h"
#include "field_pad.h"
#include "field_skill.h"

typedef struct {
    u8 member; /* who has the skill on; MARK_FREE: nobody */
    u8 pad1[3];
} Mark;

#define MARK_FREE 0xFF
#define REDRAW_MEMBER 0x20
#define REDRAW_CURSOR 0x80

extern ItemRecord *gItemTable;
extern s32 gMenuMembers[];
extern s32 gMenuMemberCount;
extern s32 gMenuRedrawFlags;
extern u16 gMenuPage;
extern s32 gMenuHeadingTexList;
extern s32 gMenuNoHelpText;
extern s32 gOwnedSetSkillCount;
extern s32 gOwnedSetSkillIds[];
extern Mark gMenuSetSkillMarks[][8]; /* by set skill and its slot */

void MsgPlaySound(s32 sound);
void TextDrawSjisProportional(s32 text, void *texList, s32 line, s32 mode);
SaveMember *MemberRecalcStats(SaveMember *member, s16 slot, s16 item, s16 index, s32 mode);
void MenuBuildOwnedSetSkills(void);
void MenuDrawItemName(s32 item, s32 page);
void MenuDrawSetSkillName(s32 item, s32 index);
void MenuDrawMemberSets(s32 id, s32 line, s32 kind);
void MenuDrawSetSkillColumn(s32 item, s32 group, s32 first);
void MenuMovingWindowsClear(void);
s32 MenuWindowSlide(s32 a, s32 b, s32 c);
void MenuWindowPlaceOffside(s32 a, s32 b, s32 c);

/* cursor handling of the set skill screens: a member, one of their slots, then what goes in it */
void MenuSetSkillPageInput(void) {
    s32 who;
    s32 slot;
    s32 row;
    s32 column;
    s32 mode;
    s32 id;
    SaveMember *member;
    ItemRecord *item;
    u8 *items;
    BookSkillSet *sets;
    who = gMenuState.setSkill.member;
    slot = gMenuState.setSkill.slot;
    row = gMenuState.setSkill.row;
    column = gMenuState.setSkill.index;
    mode = gMenuState.setSkill.command;
    item = gItemTable;
    member = gMembers;
    id = gMenuMembers[who];
    member += id;
    items = (u8 *) item;
    sets = gSetSkillBookTable;
    switch (gMenuPage) {
    case 0x5000: {
        u32 pressed = gFieldPad->pressed;
        if (pressed & PAD_A) {
            if (member->skillMax == 0) {
                MsgPlaySound(4);
            } else {
                MsgPlaySound(2);
                slot = 0;
                gMenuPage += 0x100;
                MenuWindowPlaceOffside(0, 3, 2);
                MenuWindowSlide(1, 2, 1);
                MenuWindowSlide(2, 3, 1);
            }
        } else if (pressed & PAD_B) {
            MsgPlaySound(3);
            gMenuPage = 0xFFFF;
            MenuMovingWindowsClear();
        } else {
            if (pressed & PAD_RIGHT) {
                who++;
            }
            if (pressed & PAD_LEFT) {
                who--;
            }
            if (who < 0) {
                who = gMenuMemberCount - 1;
            }
            if (who >= gMenuMemberCount) {
                who = 0;
            }
            if (pressed & (PAD_LEFT | PAD_RIGHT)) {
                if (gMenuMemberCount < 2) {
                    MsgPlaySound(4);
                } else {
                    MsgPlaySound(1);
                    gMenuRedrawFlags |= REDRAW_MEMBER;
                    MenuWindowPlaceOffside(0, 3, 2);
                    MenuWindowSlide(0, 2, 1);
                }
            }
        }
        break;
    }
    case 0x5100: {
        u32 pressed = gFieldPad->pressed;
        if (pressed & PAD_A) {
            if (mode == 0) {
                if (gOwnedSetSkillCount == 0) {
                    MsgPlaySound(4);
                } else {
                    MsgPlaySound(2);
                    gMenuPage += 0x100;
                    MenuWindowPlaceOffside(1, 4, 2);
                    MenuWindowPlaceOffside(2, 2, 2);
                    MenuWindowSlide(2, 3, 1);
                }
            } else if (member->skillItem[slot] == 0) {
                MsgPlaySound(4);
            } else {
                SaveMember *result;
                MsgPlaySound(3);
                result = MemberRecalcStats(member, slot, 0, 0, 1);
                MenuBuildOwnedSetSkills();
                MenuDrawMemberSets(id, 4, result->skillMax);
                TextDrawSjisProportional(gMenuNoHelpText, &gMenuHeadingTexList, 0, 0x200);
            }
        } else if (pressed & PAD_B) {
            MsgPlaySound(3);
            gMenuPage -= 0x100;
            MenuWindowPlaceOffside(1, 3, 2);
            MenuWindowPlaceOffside(2, 2, 2);
            MenuWindowSlide(0, 2, 1);
        } else if (pressed & (PAD_LEFT | PAD_RIGHT)) {
            MsgPlaySound(1);
            if (gFieldPad->pressed & PAD_LEFT) {
                mode = 0;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                mode = 1;
            }
        } else if (pressed & (PAD_UP | PAD_DOWN)) {
            if (pressed & PAD_UP) {
                slot--;
            }
            if (pressed & PAD_DOWN) {
                slot++;
            }
            if (slot < 0) {
                slot = member->skillMax - 1;
            }
            if (slot >= member->skillMax) {
                slot = 0;
            }
            MsgPlaySound(1);
            gMenuRedrawFlags |= REDRAW_CURSOR;
        } else {
            if (pressed & PAD_TRIGGER_R) {
                who++;
            }
            if (pressed & PAD_TRIGGER_L) {
                who--;
            }
            if (who < 0) {
                who = gMenuMemberCount - 1;
            }
            if (who >= gMenuMemberCount) {
                who = 0;
            }
            if (pressed & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
                if (gMenuMemberCount < 2) {
                    MsgPlaySound(4);
                } else {
                    MsgPlaySound(1);
                    MenuWindowPlaceOffside(1, 3, 2);
                    MenuWindowPlaceOffside(2, 2, 2);
                    MenuWindowSlide(1, 2, 1);
                    MenuWindowSlide(2, 3, 1);
                    member = gMembers;
                    id = gMenuMembers[who];
                    member += id;
                    if (slot < 0) {
                        slot = member->skillMax - 1;
                    }
                    if (slot >= member->skillMax) {
                        slot = 0;
                    }
                    gMenuRedrawFlags |= REDRAW_MEMBER;
                    if (member->skillItem[slot] != 0) {
                        MenuDrawSetSkillName(member->skillItem[slot], member->skillNo[slot]);
                    } else {
                        TextDrawSjisProportional(gMenuNoHelpText, &gMenuHeadingTexList, 0, 0x200);
                    }
                }
            }
        }
        break;
    }
    case 0x5200: {
        u32 pressed = gFieldPad->pressed;
        if (pressed & PAD_A) {
            if (gMenuSetSkillMarks[row][column].member == MARK_FREE) {
                item += gOwnedSetSkillIds[row];
                sets += ((ItemEquipData *) (items + item->equip))->effect;
                if (sets->skill[column].rank == 0) {
                    MsgPlaySound(4);
                } else {
                    MemberRecalcStats(member, slot, gOwnedSetSkillIds[row], column, 1);
                    MenuBuildOwnedSetSkills();
                    gMenuPage = 0x5100;
                    MsgPlaySound(2);
                    MenuWindowPlaceOffside(1, 4, 1);
                }
            } else {
                MsgPlaySound(4);
            }
        } else if (pressed & PAD_B) {
            MsgPlaySound(3);
            gMenuPage -= 0x100;
            MenuWindowPlaceOffside(1, 4, 1);
        } else {
            s32 old;
            if (pressed & PAD_DOWN) {
                column++;
            }
            if (pressed & PAD_UP) {
                column--;
            }
            if (column >= 6) {
                column = 0;
            }
            if (column < 0) {
                column = 5;
            }
            if (pressed & (PAD_UP | PAD_DOWN)) {
                MsgPlaySound(1);
                gMenuRedrawFlags |= REDRAW_CURSOR;
            }
            pressed = gFieldPad->pressed;
            old = row;
            if (pressed & PAD_RIGHT) {
                row++;
            }
            if (pressed & PAD_LEFT) {
                row--;
            }
            if (row < 0) {
                row = gOwnedSetSkillCount - 1;
            }
            if (row >= gOwnedSetSkillCount) {
                row = 0;
            }
            if (pressed & (PAD_LEFT | PAD_RIGHT)) {
                if (old != row) {
                    MsgPlaySound(1);
                    MenuDrawItemName(gOwnedSetSkillIds[row], 3);
                    MenuDrawSetSkillColumn(gOwnedSetSkillIds[row], 0, 4);
                    MenuDrawSetSkillName(gOwnedSetSkillIds[row], column);
                    MenuWindowPlaceOffside(2, 2, 2);
                    MenuWindowSlide(2, 3, 1);
                } else {
                    MsgPlaySound(4);
                }
            }
        }
        break;
    }
    }
    gMenuState.setSkill.member = who;
    gMenuState.setSkill.slot = slot;
    gMenuState.setSkill.row = row;
    gMenuState.setSkill.index = column;
    gMenuState.setSkill.command = mode;
}
