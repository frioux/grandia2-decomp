#include "common.h"
#include "field_item.h"
#include "field_member.h"
#include "field_menu_state.h"
#include "field_pad.h"
#include "field_skill.h"

typedef struct {
    u8 pad0[0x16];
    s8 type;
    s8 target;
    u8 pad18[0x54];
} Skill;

#define SKILL_HEAL 1
#define SKILL_CURE 8
#define TARGET_ALL 3
#define STATUS_OUT 0xA0 /* cannot act */
#define REDRAW_CURSOR 0x80

extern s32 gMenuMembers[];
extern s32 gMenuMemberCount;
extern s32 gMenuRedrawFlags;
extern u16 gMenuPage;
extern ItemRecord *gItemTable;
extern Skill *gSkillTable;

void MsgPlaySound(s32 sound);
s32 ScriptVarCompare(u8 width, u16 offset, u32 value, u8 op);
void MenuDrawItemName(s16 item, s32 page);
void MenuDrawSlotSkillHelp(s32 item, s32 row);
void MenuDrawSlotColumn(s32 item, s32 page, s32 line, s32 id);
void MenuDrawSkillName(s8 skill, u16 unlock);
void MenuDrawSkills(s32 id, s32 line);
void MenuMovingWindowsClear(void);
s32 MenuWindowSlide(s32 a, s32 b, s32 c);
void MenuWindowPlaceOffside(s32 a, s32 b, s32 c);
s32 MemberUseSkill(s16 id, u8 book, s16 index, s32 target);

/* cursor handling of the skill screens: a member, one of their skills, then who it is used on */
void MenuSkillPageInput(void) {
    s32 who;
    s32 row;
    s32 other;
    s32 id;
    s32 target;
    SaveMember *member;
    MemberSkillSet *skills;
    ItemRecord *item;
    u8 *items;
    Skill *skill;
    ItemEquipData *equip;
    SkillBook *book;
    s32 oldRow;
    s32 next;
    s32 count;
    s32 i;

    other = gMenuState.skill.other;
    skills = gMemberSkillTable;
    item = gItemTable;
    book = gSkillBookTable;
    row = gMenuState.skill.index;
    oldRow = row;
    skill = gSkillTable;
    who = gMenuState.skill.member;
    target = gMenuMembers[other];
    id = gMenuMembers[who];
    skills += id + 1;
    member = gMembers;
    member += id;
    if (member->equip[5] != 0 && row >= 6) {
        item += member->equip[5];
        if (item->equip != ITEM_NONE) {
            equip = (ItemEquipData *) ((u8 *) gItemTable + item->equip);
            book += equip->effect;
            skill += book->skill[row - 6].skill;
        }
    }
    switch (gMenuPage) {
    case 0x1000:
        if (gFieldPad->pressed & PAD_A) {
            if (member->status & STATUS_OUT) {
                MsgPlaySound(4);
            } else {
                MsgPlaySound(2);
                row = 6;
                gMenuPage += 0x100;
                MenuWindowPlaceOffside(0, 3, 2);
                MenuWindowSlide(1, 2, 1);
                MenuWindowSlide(2, 3, 1);
                if (member->equip[5] == 0) {
                    row = 0;
                }
            }
        } else if (gFieldPad->pressed & PAD_B) {
            MsgPlaySound(3);
            gMenuPage = 0xFFFF;
            MenuMovingWindowsClear();
        } else {
            if (gFieldPad->pressed & PAD_RIGHT) {
                who++;
            }
            if (gFieldPad->pressed & PAD_LEFT) {
                who--;
            }
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                if (gMenuMemberCount >= 2) {
                    MsgPlaySound(1);
                    MenuWindowPlaceOffside(0, 3, 2);
                    MenuWindowSlide(0, 2, 1);
                } else {
                    MsgPlaySound(4);
                }
            }
        }
        if (who < 0) {
            who = gMenuMemberCount - 1;
        }
        if (who >= gMenuMemberCount) {
            who = 0;
        }
        break;
    case 0x1100:
        count = 0;
        next = who + 1;
        for (i = 0; i < 6; i++) {
            if (skills->skill[i].skill != 0) {
                if (ScriptVarCompare(1, 8, skills->skill[i].unlock, 4) == 0) {
                    count++;
                }
            }
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            row++;
            if ((row % 6) == 0) {
                row -= 6;
            }
        } else if (gFieldPad->pressed & PAD_UP) {
            if (row < 6) {
                row--;
                if (row < 0) {
                    row = count - 1;
                }
            } else {
                if ((row % 6) == 0) {
                    row += 6;
                }
                row--;
            }
        } else if (gFieldPad->pressed & PAD_LEFT) {
            if (member->equip[5] != 0) {
                if (row >= 6) {
                    row -= 6;
                    if (row < 6) {
                        MenuDrawSkills(id, 3);
                    } else {
                        MenuDrawSlotColumn(member->equip[5], (row / 6) - 1, 3, id);
                    }
                }
            }
        } else if (gFieldPad->pressed & PAD_RIGHT) {
            if (member->equip[5] != 0) {
                if ((row / 6) < 3) {
                    row += 6;
                    MenuDrawSlotColumn(member->equip[5], (row / 6) - 1, 3, id);
                }
            }
        }
        if (row < 6) {
            if (row >= count) {
                row = 0;
            }
        } else if (row >= 24) {
            row = (row / 6) * 6;
        }
        if (gFieldPad->pressed & (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT)) {
            if (oldRow != row) {
                if (gFieldPad->pressed & (PAD_UP | PAD_DOWN)) {
                    MsgPlaySound(1);
                } else if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                    MsgPlaySound(5);
                    MenuWindowPlaceOffside(2, 2, 2);
                    MenuWindowSlide(2, 3, 1);
                }
                gMenuRedrawFlags |= REDRAW_CURSOR;
            } else {
                MsgPlaySound(4);
            }
            if (member->equip[5] != 0) {
                skill = gSkillTable;
                skill += book->skill[row - 6].skill;
            }
        }
        if (gFieldPad->pressed & PAD_TRIGGER_R) {
            who = next;
        }
        if (gFieldPad->pressed & PAD_TRIGGER_L) {
            who--;
        }
        if (who < 0) {
            who = gMenuMemberCount - 1;
        }
        if (who >= gMenuMemberCount) {
            who = 0;
        }
        if (gFieldPad->pressed & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {

            for (;;) {
                id = gMenuMembers[who];
                member = &gMembers[id];
                if (member->status & STATUS_OUT) {
                    if (gFieldPad->pressed & PAD_TRIGGER_R) {
                        who++;
                    }
                    if (gFieldPad->pressed & PAD_TRIGGER_L) {
                        who--;
                    }
                    if (who < 0) {
                        who = gMenuMemberCount - 1;
                    }
                    if (who >= gMenuMemberCount) {
                        who = 0;
                    }
                } else {
                    break;
                }
            }
            if (who != gMenuState.skill.member) {
                MsgPlaySound(1);
                row = 0;
                MenuWindowPlaceOffside(1, 3, 2);
                MenuWindowPlaceOffside(2, 2, 2);
                MenuWindowSlide(1, 2, 1);
                MenuWindowSlide(2, 3, 1);

                skills = gMemberSkillTable;
                skills += id + 1;
                if (member->equip[5] != 0) {

                    item = gItemTable;
                    item += member->equip[5];
                    row = 6;
                    if (item->equip != ITEM_NONE) {
                        equip = (ItemEquipData *) ((u8 *) gItemTable + item->equip);
                        skill = gSkillTable;
                        book = gSkillBookTable;
                        book += equip->effect;
                        skill += book->skill[0].skill;
                    }
                }
                MenuDrawItemName(member->equip[5], 2);
                if (row >= 6) {
                    MenuDrawSlotColumn(member->equip[5], (row / 6) - 1, 3, gMenuMembers[who]);
                    MenuDrawSlotSkillHelp(member->equip[5], row - 6);
                } else {
                    MenuDrawSkills(id, 3);
                    MenuDrawSkillName(skills->skill[row].skill, skills->skill[row].unlock);
                }
            } else {
                MsgPlaySound(4);
            }
        }
        if (gFieldPad->pressed & PAD_A) {
            if (((row >= 6) && ((skill->type == SKILL_HEAL) || (skill->type == SKILL_CURE))) &&
                (MemberUseSkill(id, equip->effect, row - 6, -1) == 0)) {
                MsgPlaySound(2);
                MenuWindowPlaceOffside(1, 3, 2);
                MenuWindowPlaceOffside(2, 2, 2);
                if (skill->target == TARGET_ALL) {
                    gMenuPage += 0x20;
                    MenuWindowSlide(0, 2, 1);
                } else {
                    gMenuPage += 0x10;
                    MenuWindowSlide(0, 2, 1);
                }
            } else {
                MsgPlaySound(4);
            }
        } else if (gFieldPad->pressed & PAD_B) {
            MsgPlaySound(3);
            gMenuPage -= 0x100;
            MenuWindowSlide(0, 2, 1);
            MenuWindowPlaceOffside(1, 3, 2);
            MenuWindowPlaceOffside(2, 2, 2);
        }
        break;
    case 0x1110:
        if (gFieldPad->pressed & PAD_A) {
            if (MemberUseSkill(id, equip->effect, row - 6, target) == 0) {
                MsgPlaySound(0xA);
            } else {
                MsgPlaySound(4);
            }
        } else if (gFieldPad->pressed & PAD_B) {
            MsgPlaySound(3);
            gMenuPage -= 0x10;
            MenuWindowPlaceOffside(0, 3, 2);
            MenuWindowSlide(1, 2, 1);
            MenuWindowSlide(2, 3, 1);
        } else {
            if (gFieldPad->pressed & PAD_LEFT) {
                other--;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                other++;
            }
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                MsgPlaySound(1);
                MenuWindowPlaceOffside(0, 3, 2);
                MenuWindowSlide(0, 2, 1);
            }
        }
        if (other < 0) {
            other = gMenuMemberCount - 1;
        }
        if (other >= gMenuMemberCount) {
            other = 0;
        }
        break;
    case 0x1120:
        if (gFieldPad->pressed & PAD_A) {
            if (MemberUseSkill(id, equip->effect, row - 6, target) == 0) {
                MsgPlaySound(0xA);
            } else {
                MsgPlaySound(4);
            }
        }
        if (gFieldPad->pressed & PAD_B) {
            MsgPlaySound(3);
            gMenuPage -= 0x20;
            MenuWindowPlaceOffside(0, 3, 2);
            MenuWindowSlide(1, 2, 1);
            MenuWindowSlide(2, 3, 1);
        } else {
            if (gFieldPad->pressed & PAD_LEFT) {
                other--;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                other++;
            }
            if (other < 0) {
                other = gMenuMemberCount - 1;
            }
            if (other >= gMenuMemberCount) {
                other = 0;
            }
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                MsgPlaySound(1);
                MenuWindowPlaceOffside(0, 3, 2);
                MenuWindowSlide(0, 2, 1);
            }
        }
        break;
    }
    gMenuState.skill.member = who;
    gMenuState.skill.index = row;
    gMenuState.skill.other = other;
}
