#include "common.h"
#include "field_member.h"
#include "field_menu_state.h"
#include "field_pad.h"
#include "field_skill.h"

#define REDRAW_LEARNT 2
#define REDRAW_PAGE 8
#define REDRAW_CURSOR 0x80

extern s32 gMenuMembers[];
extern s32 gMenuMemberCount;
extern u32 gMenuRedrawFlags;
extern u16 gMenuPage;
extern s32 gMenuLearnFrames; /* frames since the last skill was learnt */
extern s32 gMenuListedItemCount;
extern s32 gMenuListedItemIds[];
extern s32 gOwnedSetSkillCount;
extern s32 gOwnedSetSkillIds[];

void MsgPlaySound(s32 sound);
s32 ScriptVarCompare(u8 width, u16 offset, u32 value, u8 op);
void MenuDrawSlotSkillHelp(s32 id, s32 line);
void MenuDrawSlotColumn(s32 id, s32 page, s32 a, s32 b);
void MenuDrawSkills(s32 id, s32 a);
void MenuDrawSetSkillColumn(s32 item, s32 group, s32 first);
s32 MenuWindowSlide(s32 a, s32 b, s32 c);
void MenuWindowPlaceOffside(s32 a, s32 b, s32 c);
s32 SkillBookLevelUp(s16 id, s16 line);
s32 SkillBookLearnMagic(s16 id, s16 line);
s32 MemberSkillLevelUp(s16 id, s16 line);

/* cursor handling of the upgrade screens: a member's skills, the set skills, the skill books */
void MenuUpgradePageInput(void) {
    s32 member;
    s32 line;
    s32 set;
    s32 setPart;
    s32 item;
    s32 part;
    s32 oldPart;
    s32 oldSet;
    s32 oldItem;
    s32 id;
    MemberSkillSet *skills;

    skills = gMemberSkillTable;
    member = gMenuState.upgrade.member;
    line = gMenuState.upgrade.slot;
    set = gMenuState.upgrade.set;
    setPart = gMenuState.upgrade.skill;
    item = gMenuState.upgrade.item;
    part = gMenuState.upgrade.part;
    id = gMenuMembers[member];
    skills += id + 1;
    oldPart = part;
    oldSet = set;
    oldItem = item;
    switch (gMenuPage) {
    case 0x4000:
        if (gFieldPad->pressed & PAD_A) {
            line = 0;
            MsgPlaySound(2);
            gMenuPage += 0x10;
            MenuWindowSlide(0, 2, 1);
            MenuWindowSlide(1, 3, 1);
        } else if (gFieldPad->pressed & PAD_B) {
            MsgPlaySound(3);
            gMenuPage = 0xFFFF;
        } else {
            if (gFieldPad->pressed & PAD_LEFT) {
                member--;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                member++;
            }
            if (gFieldPad->pressed & PAD_TRIGGER_R) {
                gMenuPage = 0x4200;
            }
            if (gFieldPad->pressed & PAD_TRIGGER_L) {
                gMenuPage = 0x4100;
            }
            if (gFieldPad->pressed & (PAD_TRIGGER_R | PAD_TRIGGER_L | PAD_LEFT | PAD_RIGHT)) {
                MsgPlaySound(1);
            }
            if (member < 0) {
                member = gMenuMemberCount - 1;
            }
            if (member >= gMenuMemberCount) {
                member = 0;
            }
        }
        break;
    case 0x4010:
        if (gFieldPad->pressed & PAD_A) {
            if (MemberSkillLevelUp(id, line) == 1) {
                MsgPlaySound(0xD);
                MenuDrawSkills(id, 4);
                gMenuLearnFrames = 0;
                gMenuRedrawFlags |= REDRAW_LEARNT;
            } else {
                MsgPlaySound(4);
            }
        } else if (gFieldPad->pressed & PAD_B) {
            MsgPlaySound(3);
            gMenuPage -= 0x10;
            MenuWindowPlaceOffside(0, 3, 2);
            MenuWindowPlaceOffside(1, 2, 2);
            gMenuRedrawFlags &= ~REDRAW_LEARNT;
        } else {
            s32 count;
            s32 i;

            if (gFieldPad->pressed & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
                gMenuRedrawFlags &= ~REDRAW_LEARNT;
            }
            if (gFieldPad->pressed & PAD_TRIGGER_R) {
                member++;
            }
            if (gFieldPad->pressed & PAD_TRIGGER_L) {
                member--;
            }
            if (member < 0) {
                member = gMenuMemberCount - 1;
            }
            if (member >= gMenuMemberCount) {
                member = 0;
            }
            if (gFieldPad->pressed & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
                if (gMenuMemberCount >= 2) {
                    MsgPlaySound(1);
                    skills = gMemberSkillTable;
                    id = gMenuMembers[member];
                    skills += id + 1;
                    MenuWindowPlaceOffside(0, 3, 2);
                    MenuWindowPlaceOffside(1, 2, 2);
                    MenuWindowSlide(0, 2, 1);
                    MenuWindowSlide(1, 3, 1);
                } else {
                    MsgPlaySound(4);
                }
            }
            count = 0;
            for (i = 0; i < SKILL_SET_COUNT; i++) {
                if (skills->skill[i].skill != 0 && ScriptVarCompare(1, 8, skills->skill[i].unlock, 4) == 0) {
                    count++;
                }
            }
            if (count == 0) {
                count = 1;
            }
            if (gFieldPad->pressed & PAD_UP) {
                line--;
            }
            if (gFieldPad->pressed & PAD_DOWN) {
                line++;
            }
            if (line < 0) {
                line = count - 1;
            }
            if (line >= count) {
                line = 0;
            }
            if (gFieldPad->pressed & (PAD_UP | PAD_DOWN)) {
                MsgPlaySound(1);
                gMenuRedrawFlags |= REDRAW_CURSOR;
            } else if (gFieldPad->pressed & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
                if (gMenuMemberCount >= 2) {
                    gMenuRedrawFlags |= REDRAW_PAGE;
                }
            }
        }
        gMenuLearnFrames++;
        if ((gMenuRedrawFlags & REDRAW_LEARNT) && gMenuLearnFrames >= 0x10) {
            gMenuRedrawFlags &= ~REDRAW_LEARNT;
        }
        break;
    case 0x4100:
        if (gFieldPad->pressed & PAD_B) {
            MsgPlaySound(3);
            gMenuPage = 0xFFFF;
        } else if (gFieldPad->pressed & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
            MsgPlaySound(1);
            if (gFieldPad->pressed & PAD_TRIGGER_R) {
                gMenuPage = 0x4000;
            }
            if (gFieldPad->pressed & PAD_TRIGGER_L) {
                gMenuPage = 0x4200;
            }
        } else if (gOwnedSetSkillCount != 0) {
            if (gFieldPad->pressed & PAD_A) {
                MsgPlaySound(2);
                gMenuPage += 0x10;
                MenuWindowSlide(1, 3, 1);
                MenuWindowSlide(2, 2, 1);
            } else {
                if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                    set ^= 1;
                }
                if (gFieldPad->pressed & PAD_UP) {
                    set -= 2;
                }
                if (gFieldPad->pressed & PAD_DOWN) {
                    set += 2;
                }
                if (set < 0) {
                    set = gOwnedSetSkillCount - 1;
                }
                if (set >= gOwnedSetSkillCount) {
                    set = 0;
                }
                if (gFieldPad->pressed & (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT)) {
                    MsgPlaySound(1);
                }
            }
        }
        break;
    case 0x4110:
        if (gFieldPad->pressed & PAD_A) {
            if (SkillBookLearnMagic(gOwnedSetSkillIds[set], setPart) == 1) {
                MsgPlaySound(0xD);
                MenuDrawSetSkillColumn(gOwnedSetSkillIds[set], 0, 4);
            } else {
                MsgPlaySound(4);
            }
        } else if (gFieldPad->pressed & PAD_B) {
            MsgPlaySound(3);
            gMenuPage -= 0x10;
            MenuWindowPlaceOffside(1, 2, 2);
            MenuWindowPlaceOffside(2, 3, 2);
        } else {
            if (gFieldPad->pressed & PAD_DOWN) {
                setPart++;
                if (setPart % SKILL_SET_COUNT == 0) {
                    setPart -= SKILL_SET_COUNT;
                }
            }
            if (gFieldPad->pressed & PAD_UP) {
                if (setPart % SKILL_SET_COUNT == 0) {
                    setPart += SKILL_SET_COUNT;
                }
                setPart--;
            }
            if (gFieldPad->pressed & (PAD_UP | PAD_DOWN)) {
                MsgPlaySound(1);
                gMenuRedrawFlags |= REDRAW_CURSOR;
            }
            if (gFieldPad->pressed & PAD_TRIGGER_R) {
                set++;
            }
            if (gFieldPad->pressed & PAD_TRIGGER_L) {
                set--;
            }
            if (set < 0) {
                set = gOwnedSetSkillCount - 1;
            }
            if (set >= gOwnedSetSkillCount) {
                set = 0;
            }
            if (gFieldPad->pressed & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
                if (oldSet != set) {
                    MsgPlaySound(1);
                    gMenuRedrawFlags |= REDRAW_PAGE;
                    MenuWindowPlaceOffside(1, 2, 2);
                    MenuWindowPlaceOffside(2, 3, 2);
                    MenuWindowSlide(1, 3, 1);
                    MenuWindowSlide(2, 2, 1);
                } else {
                    MsgPlaySound(4);
                }
            }
        }
        break;
    case 0x4200:
        if (gFieldPad->pressed & PAD_B) {
            MsgPlaySound(3);
            gMenuPage = 0xFFFF;
        } else if (gFieldPad->pressed & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
            MsgPlaySound(1);
            if (gFieldPad->pressed & PAD_TRIGGER_R) {
                gMenuPage = 0x4100;
            }
            if (gFieldPad->pressed & PAD_TRIGGER_L) {
                gMenuPage = 0x4000;
            }
        } else if (gMenuListedItemCount != 0) {
            if (gFieldPad->pressed & PAD_A) {
                MsgPlaySound(2);
                gMenuPage += 0x10;
                MenuWindowSlide(1, 3, 1);
                MenuWindowSlide(2, 2, 1);
            } else {
                if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                    item ^= 1;
                }
                if (gFieldPad->pressed & PAD_UP) {
                    item -= 2;
                }
                if (gFieldPad->pressed & PAD_DOWN) {
                    item += 2;
                }
                if (gFieldPad->pressed & (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT)) {
                    MsgPlaySound(1);
                }
            }
            if (item < 0) {
                item = gMenuListedItemCount - 1;
            }
            if (item >= gMenuListedItemCount) {
                item = 0;
            }
        }
        break;
    case 0x4210:
        if (gFieldPad->pressed & PAD_A) {
            if (SkillBookLevelUp(gMenuListedItemIds[item], part) == 1) {
                MsgPlaySound(0xD);
                MenuDrawSlotColumn(gMenuListedItemIds[item], part / SKILL_SET_COUNT, 4, -1);
            } else {
                MsgPlaySound(4);
            }
        } else if (gFieldPad->pressed & PAD_B) {
            MsgPlaySound(3);
            gMenuPage -= 0x10;
            MenuWindowPlaceOffside(1, 2, 2);
            MenuWindowPlaceOffside(2, 3, 2);
        } else {
            if (gFieldPad->pressed & PAD_DOWN) {
                part++;
                if (part % SKILL_SET_COUNT == 0) {
                    part -= SKILL_SET_COUNT;
                }
            }
            if (gFieldPad->pressed & PAD_UP) {
                if (part % SKILL_SET_COUNT == 0) {
                    part += SKILL_SET_COUNT;
                }
                part--;
            }
            if (part >= SKILL_BOOK_COUNT) {
                part = (part / SKILL_SET_COUNT) * SKILL_SET_COUNT;
            }
            if (gFieldPad->pressed & PAD_LEFT) {
                if (part >= SKILL_SET_COUNT) {
                    part -= SKILL_SET_COUNT;
                    MenuDrawSlotColumn(gMenuListedItemIds[item], part / SKILL_SET_COUNT, 4, -1);
                    MenuDrawSlotSkillHelp(gMenuListedItemIds[item], part);
                }
            } else if (gFieldPad->pressed & PAD_RIGHT) {

                if (SKILL_SET_COUNT * (part / SKILL_SET_COUNT + 1) < SKILL_BOOK_COUNT) {

                    part += SKILL_SET_COUNT;
                    MenuDrawSlotColumn(gMenuListedItemIds[item], part / SKILL_SET_COUNT, 4, -1);
                    MenuDrawSlotSkillHelp(gMenuListedItemIds[item], part);
                }
            }
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                if (oldPart != part) {
                    MsgPlaySound(5);
                } else {
                    MsgPlaySound(4);
                }
            }
            if (gFieldPad->pressed & (PAD_UP | PAD_DOWN)) {
                MsgPlaySound(1);
                gMenuRedrawFlags |= REDRAW_CURSOR;
            }
            if (gFieldPad->pressed & PAD_TRIGGER_R) {
                item++;
            }
            if (gFieldPad->pressed & PAD_TRIGGER_L) {
                item--;
            }
            if (item < 0) {
                item = gMenuListedItemCount - 1;
            }
            if (item >= gMenuListedItemCount) {
                item = 0;
            }
            if (gFieldPad->pressed & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
                if (oldItem != item) {
                    MsgPlaySound(1);
                    gMenuRedrawFlags |= REDRAW_PAGE;
                    MenuWindowPlaceOffside(1, 2, 2);
                    MenuWindowPlaceOffside(2, 3, 2);
                    MenuWindowSlide(1, 3, 1);
                    MenuWindowSlide(2, 2, 1);
                } else {
                    MsgPlaySound(4);
                }
            }
        }
        break;
    }
    if ((gMenuPage == 0x4000 || gMenuPage == 0x4100 || gMenuPage == 0x4200) &&
        (gFieldPad->pressed & (PAD_TRIGGER_R | PAD_TRIGGER_L))) {
        item = 0;
        set = 0;
        member = 0;
    }
    gMenuState.upgrade.member = member;
    gMenuState.upgrade.slot = line;
    gMenuState.upgrade.set = set;
    gMenuState.upgrade.skill = setPart;
    gMenuState.upgrade.item = item;
    gMenuState.upgrade.part = part;
}
