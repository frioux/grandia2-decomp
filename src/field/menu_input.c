/*
 * Input for the menu's pages: items, skills, equipment, status, upgrades, set
 * skills, tactics and options.
 */
#include "common.h"
#include "field_pad.h"
#include "field_item.h"
#include "field_menu_state.h"
#include "field_member.h"
#include "field_skill.h"
#include "field_debug.h"
#include "field_save.h"
#include "slots.h"

#define SKILL_HEAL 1
#define SKILL_CURE 8
#define TARGET_ALL 3
#define STATUS_OUT 0xA0 /* cannot act */
#define REDRAW_CURSOR 0x80
#define REDRAW_LEARNT 2
#define REDRAW_PAGE 8
#define MARK_FREE 0xFF
#define REDRAW_MEMBER 0x20
/* the options, by the row of the page */
#define OPTION_SOUND 2 /* 0 stereo, 1 mono */
#define OPTION_SCREEN 3
#define OPTION_COUNT 4

typedef struct {
    u8 pad0[0x16];
    s8 type;
    s8 target;
    u8 pad18[0x54];
} Skill;

typedef struct {
    u8 member; /* who has the skill on; MARK_FREE: nobody */
    u8 pad1[3];
} Mark;

typedef struct {
    u8 pad0[0x78];
    s32 screenX, screenY;
} ArgData;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u32 colour;
} Corner;

extern s32 gMenuOptionValues[8];
extern s32 *gMenuEntryLists;
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern u32 gMenuRedrawFlags;
extern u16 gMenuPage;
extern ItemRecord *gItemTable;
extern s32 gMenuListTop;
extern s32 gMenuEntryListCounts[];
extern Skill *gSkillTable;
extern s32 gMenuItemListTop;
extern s32 gMenuLearnFrames; /* frames since the last skill was learnt */
extern s32 gMenuListedItemCount;
extern s32 gMenuListedItemIds[];
extern s32 gOwnedSetSkillCount;
extern s32 gOwnedSetSkillIds[];
extern s32 gMenuHeadingTexList;
extern s32 gMenuNoHelpText;
extern Mark gMenuSetSkillMarks[][8]; /* by set skill and its slot */
extern ArgData *gFieldArgData;
extern s32 gFieldProgramArg;
extern u8 *gFieldWorkBuffer;
extern s32 gMenuScreenAdjusting;
extern s32 gMenuOptionOldSoundMode;

void MsgPlaySound(s32 sound);
void MenuDrawItemList(s32 top, s32 count, s32 page, s32 flag);
void MenuDrawListedItemDescription(s32 page, s32 row);
void MenuDrawLabel(s32 page, s32 row);
s32 MenuWindowSlide(s32 index, s32 side, s32 style);
void MenuWindowPlaceOffside(s32 a, s32 b, s32 c);
s32 ItemUse();
s32 ScriptVarCompare(u8 width, u16 offset, u32 value, u8 op);
void MenuDrawItemName(s32 item, s32 page);
void MenuDrawSlotSkillHelp(s32 item, s32 row);
void MenuDrawSlotColumn(s32 id, s32 member, s32 line, s32 other);
void MenuDrawSkillName(s8 skill, u16 unlock);
void MenuDrawSkills(s32 member, s32 line);
void MenuMovingWindowsClear(void);
s32 MemberUseSkill(s16 id, u8 book, s16 index, s32 target);
void MenuDrawItemDescription(s32 a, s32 b);
void MenuBuildItemLists(s32 who);
void MenuBuildOwnedSetSkills(void);
void MenuDrawEquipment(s32 member, s32 row);
s32 MemberEquip(SaveMember *member, s8 slot, s16 item, s32 flag);
void MenuDrawMemberSets(s32 id, s32 line, s32 kind);
void MenuDrawSetSkillColumn(s32 item, s32 group, s32 first);
s32 SkillBookLevelUp(s16 id, s16 line);
s32 SkillBookLearnMagic(s16 id, s16 line);
s32 MemberSkillLevelUp(s16 id, s16 line);
void MenuDrawItemHelp(s32 item, s32 page);
void MenuDrawSetSkillName(s32 id, s32 index);
void TextDrawSjisProportional(s32 text, void *texList, s32 line, s32 mode);
SaveMember *MemberRecalcStats(SaveMember *member, s16 slot, s16 item, s16 index, s32 mode);
void MenuDrawTacticHelp(s32 index);
s32 FieldGetState(void);
void MenuDrawOptionHelp(s32 row);

void MenuOptionSet(s32 row, s32 value);
void MenuDrawScreenAdjustGrid(void);

void MenuOptionSet(s32 option, s32 value) {
    *(s32 *) (option * 4 + (u8 *) gMenuOptionValues) = value; /* matching quirk */
}

/* cursor handling of the item screens: the list, then (0x100 up) who to use one on */
void MenuItemPageInput(void) {
    s32 page = gMenuState.item.page;
    s32 row = gMenuState.item.row;
    s32 who = gMenuState.item.who;
    ItemRecord *entry = gItemTable;
    s32 result;
    u16 mode;
    entry += gMenuEntryLists[(page << 8) + row];
    mode = gMenuPage;
    switch (gMenuPage) {
        case 0:
            if (gFieldPad->pressed & PAD_TRIGGER_L) {
            page--;
        }
            if (gFieldPad->pressed & PAD_TRIGGER_R) {
            page++;
        }
            if (page < 0) {
            page = 5;
        }
            if (page >= 6) {
            page = 0;
        }
            if (gFieldPad->pressed & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
            MsgPlaySound(1);
            row = 0;
            gMenuListTop = 0;
            MenuDrawItemList(0, 0x10, page, 3);
            MenuDrawListedItemDescription(page, 0);
            MenuDrawLabel(page, 1);
            break;
        }
            if (gMenuEntryListCounts[page] != 0) {
            if (gFieldPad->pressed & PAD_X) {
                gMenuListTop += 0x10;
                if (gMenuEntryListCounts[page] >= 0x10) {
                    if (gMenuListTop >= (gMenuEntryListCounts[page] - 0x10)) {
                        if (gMenuEntryListCounts[page] & 1) {
                            gMenuListTop = (gMenuEntryListCounts[page] - 0xF) & 0xFFFE;
                        } else {
                            gMenuListTop = (gMenuEntryListCounts[page] - 0x10) & 0xFFFE;
                        }
                    } else
                        if (gMenuListTop < 0) {
                        gMenuListTop = 0;
                    }
                } else {
                    gMenuListTop = 0;
                }
                row = gMenuListTop;
                MenuDrawItemList(row, 0x10, page, 3);
            }
            if (gFieldPad->pressed & PAD_Y) {
                if (gMenuListTop >= 0x10) {
                    gMenuListTop = (gMenuListTop - 0x10) & 0xFFFE;
                    if (gMenuListTop < 0) {
                        gMenuListTop = 0;
                    }
                } else {
                    gMenuListTop = 0;
                }
                row = gMenuListTop;
                MenuDrawItemList(row, 0x10, page, 3);
            }
            if (row < 0) {
                row = 0;
            }
            if (row >= gMenuEntryListCounts[page]) {
                row = (gMenuEntryListCounts[page] - 1) + (row & 1);
            }
            if (gFieldPad->pressed & PAD_DOWN) {
                row += 2;
            }
            if (gFieldPad->pressed & PAD_UP) {
                row -= 2;
            }
            if (row < 0) {
                row += 2;
            }
            if (row >= gMenuEntryListCounts[page]) {
                row = gMenuEntryListCounts[page] - 1;
            }
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                row ^= 1;
                if (row >= gMenuEntryListCounts[page]) {
                    row = gMenuEntryListCounts[page] - 1;
                }
            }
        }
            if (row >= (gMenuListTop + 0x10)) {
            gMenuListTop = (row - 0xE) & 0xFFFE;
            MenuDrawItemList(gMenuListTop, 0x10, page, 3);
        }
            if (row < gMenuListTop) {
            gMenuListTop = row & 0xFFFE;
            MenuDrawItemList(gMenuListTop, 0x10, page, 3);
        }
            if (gFieldPad->pressed & (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT | PAD_Y | PAD_X)) {
            if (row != gMenuState.item.row) {
                MsgPlaySound(1);
                gMenuRedrawFlags |= 0x80;
                break;
            }
            MsgPlaySound(4);
        }
            if (gFieldPad->pressed & PAD_A) {
            if ((entry->use != ITEM_NONE) && (((entry->type == 1) || (entry->type == 3)) || (entry->type == 0xD))) {
                ItemUseData *data;
                MsgPlaySound(2);
                data = (ItemUseData *) ((u8 *) gItemTable + entry->use);
                if (data->target == 3) {
                    gMenuPage = 0x110;
                } else
                    if (entry->type == 3) {
                    if (((data->useEffect >= 0x3F) && (data->useEffect <= 0x41)) || (data->useEffect == 0x48)) {
                        gMenuPage = 0x100;
                    } else {
                        gMenuPage = 0x120;
                    }
                } else
                    if (entry->type == 0xD) {
                    gMenuPage = 0x130;
                } else {
                    gMenuPage = 0x100;
                }
            } else {
                MsgPlaySound(4);
            }
        } else
            if (gFieldPad->pressed & PAD_B) {
            MsgPlaySound(3);
            gMenuListTop = 0;
            gMenuPage = 0xFFFF;
        }
            break;
        case 0x100:
        case 0x110:
        case 0x120:
        case 0x130:
            if (gFieldPad->pressed & PAD_A) {
            result = ItemUse((s16) gMenuEntryLists[(page << 8) + row], gMenuMembers[who]);
            if (result == (-1)) {
                MsgPlaySound(4);
            } else {
                MsgPlaySound(0xA);
                if (result == 0) {
                    if (gMenuPage != 0x130) {
                        MenuWindowPlaceOffside(0, 3, 2);
                    }
                    gMenuPage = 0;
                    row--;
                }
            }
        } else
            if (gFieldPad->pressed & PAD_B) {
            MsgPlaySound(3);
            if (gMenuPage != 0x130) {
                MenuWindowPlaceOffside(0, 3, 2);
            }
            gMenuPage = 0;
        } else {
            if (gFieldPad->pressed & PAD_RIGHT) {
                who++;
            }
            if (gFieldPad->pressed & PAD_LEFT) {
                who--;
            }
            if (who < 0) {
                who = gMenuMemberCount - 1;
            }
            if (who >= gMenuMemberCount) {
                who = 0;
            }
            if ((gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) && (gMenuPage != 0x130)) {
                if (gMenuMemberCount >= 2) {
                    MsgPlaySound(1);
                    MenuWindowPlaceOffside(0, 3, 2);
                    MenuWindowSlide(0, 2, 1);
                } else {
                    MsgPlaySound(4);
                }
            }
        }
            break;
    }
    gMenuState.item.page = page;
    gMenuState.item.row = row;
    gMenuState.item.who = who;
}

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

void MenuEquipPageInput(void) {
    s32 who = gMenuState.equip.who;
    s32 slot = gMenuState.equip.slot;
    s32 row = gMenuState.equip.row;
    s32 index = gMenuMembers[who];
    s32 item = gMenuEntryLists[(slot << 8) + row];
    s32 answer = gMenuState.equip.command;
    SaveMember *member = gMembers;
    s16 worn;

    member += index;

    switch (gMenuPage) {
    case 0x2000:
        if (gFieldPad->pressed & PAD_A) {
            MsgPlaySound(2);
            gMenuPage += 0x100;
            MenuWindowPlaceOffside(0, 3, 2);
            MenuWindowSlide(1, 2, 1);
            MenuWindowSlide(2, 3, 1);
        } else if (gFieldPad->pressed & PAD_B) {
            MsgPlaySound(3);
            gMenuPage = 0xFFFF;
        } else {
            if (gFieldPad->pressed & PAD_RIGHT) {
                who++;
            }
            if (gFieldPad->pressed & PAD_LEFT) {
                who--;
            }
            if (who < 0) {
                who = gMenuMemberCount - 1;
            }
            if (who >= gMenuMemberCount) {
                who = 0;
            }
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                if (gMenuMemberCount >= 2) {
                    MsgPlaySound(1);
                    gMenuRedrawFlags |= 0x20;
                    MenuWindowPlaceOffside(0, 3, 2);
                    MenuWindowSlide(0, 2, 1);
                } else {
                    MsgPlaySound(4);
                }
            }
        }
        break;
    case 0x2100:
        if (gFieldPad->pressed & PAD_A) {
            if (answer == 0) {
                if (gMenuEntryListCounts[slot] != 0) {
                    MsgPlaySound(2);
                    row = 0;
                    gMenuPage += 0x100;
                    MenuWindowPlaceOffside(2, 2, 2);
                    MenuWindowPlaceOffside(3, 2, 1);
                    MenuWindowSlide(4, 3, 1);
                    gMenuItemListTop = 0;
                } else {
                    MsgPlaySound(4);
                }
            } else if (slot != 0) {
                switch (slot) {
                case 0:
                    worn = member->equip[0];
                    break;
                case 1:
                    worn = member->equip[1];
                    break;
                case 2:
                    worn = member->equip[2];
                    break;
                case 3:
                    worn = member->equip[3];
                    break;
                case 4:
                    worn = member->equip[4];
                    break;
                case 5:
                    worn = member->equip[5];
                    break;
                }
                if (worn != 0) {
                    MsgPlaySound(3);
                    MemberEquip(member, slot, 0, 1);
                    MenuDrawEquipment(index, 0xE);
                    MenuDrawItemDescription(0, 0);
                    MenuBuildItemLists(index + 1);
                    MenuBuildOwnedSetSkills();
                } else {
                    MsgPlaySound(4);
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
        } else {
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                if (gFieldPad->pressed & PAD_LEFT) {
                    answer = 0;
                }
                if (gFieldPad->pressed & PAD_RIGHT) {
                    answer = 1;
                }
                MsgPlaySound(1);
            } else if (gFieldPad->pressed & (PAD_UP | PAD_DOWN)) {
                if (gFieldPad->pressed & PAD_DOWN) {
                    slot++;
                }
                if (gFieldPad->pressed & PAD_UP) {
                    slot--;
                }
                if (slot < 0) {
                    slot = 5;
                }
                if (slot >= 6) {
                    slot = 0;
                }
            } else {
                if (gFieldPad->pressed & PAD_TRIGGER_L) {
                    who--;
                }
                if (gFieldPad->pressed & PAD_TRIGGER_R) {
                    who++;
                }
                if (who < 0) {
                    who = gMenuMemberCount - 1;
                }
                if (who >= gMenuMemberCount) {
                    who = 0;
                }
                if (gFieldPad->pressed & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
                    if (gMenuMemberCount >= 2) {
                        gMenuRedrawFlags |= 0x20;
                        index = gMenuMembers[who];
                        MenuBuildItemLists(index + 1);
                        MenuWindowPlaceOffside(1, 3, 2);
                        MenuWindowPlaceOffside(2, 2, 2);
                        MenuWindowSlide(1, 2, 1);
                        MenuWindowSlide(2, 3, 1);
                    } else {
                        MsgPlaySound(4);
                    }
                }
            }
            if (who != gMenuState.equip.who || slot != gMenuState.equip.slot) {
                MsgPlaySound(1);
                gMenuRedrawFlags |= 0x80;
            }
        }
        break;
    case 0x2200:
        if (gFieldPad->pressed & PAD_A) {
            MsgPlaySound(2);
            MemberEquip(member, slot, item, 1);
            gMenuPage -= 0x100;
            MenuWindowPlaceOffside(4, 2, 2);
            MenuWindowPlaceOffside(3, 3, 2);
            MenuWindowSlide(2, 3, 1);
            MenuBuildOwnedSetSkills();
        } else if (gFieldPad->pressed & PAD_B) {
            MsgPlaySound(3);
            gMenuPage -= 0x100;
            MenuWindowPlaceOffside(4, 2, 2);
            MenuWindowPlaceOffside(3, 3, 2);
            MenuWindowSlide(2, 3, 1);
        } else {
            if (gFieldPad->pressed & PAD_DOWN) {
                row++;
            }
            if (gFieldPad->pressed & PAD_UP) {
                row--;
            }
            if (row < 0) {
                row = 0;
            }
            if (row >= gMenuEntryListCounts[slot]) {
                row = gMenuEntryListCounts[slot] - 1;
            }
            if (row >= gMenuItemListTop + 8) {
                gMenuItemListTop++;
                MenuDrawItemList(gMenuItemListTop, 8, slot, 0xE);
            }
            if (row < gMenuItemListTop) {
                gMenuItemListTop--;
                MenuDrawItemList(gMenuItemListTop, 8, slot, 0xE);
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                row += 8;
                if (gMenuEntryListCounts[slot] <= 8) {
                    row = 0;
                } else if (row >= gMenuEntryListCounts[slot] - 8) {
                    row = gMenuEntryListCounts[slot] - 8;
                }
                gMenuItemListTop = row;
                MenuDrawItemList(row, 8, slot, 0xE);
            }
            if (gFieldPad->pressed & PAD_LEFT) {
                row -= 8;
                if (row < 0) {
                    row = 0;
                }
                gMenuItemListTop = row;
                MenuDrawItemList(row, 8, slot, 0xE);
            }
            if (gFieldPad->pressed & (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT)) {
                if (row != gMenuState.equip.row) {
                    MsgPlaySound(1);
                    gMenuRedrawFlags |= 0x80;
                } else {
                    MsgPlaySound(4);
                }
            }
        }
        break;
    }
    gMenuState.equip.who = who;
    gMenuState.equip.slot = slot;
    gMenuState.equip.row = row;
    gMenuState.equip.command = answer;
}

/* cursor handling of the status screens: picking a member, then the two tabs */
void MenuStatusPageInput(void) {
    s32 cursor = gMenuState.status.member;
    s32 tab = gMenuState.status.tab;
    s32 id = gMenuMembers[cursor];
    SaveMember *m = gMembers;

    m += id;
    if (gMenuPage == 0x3000) {
        if (gFieldPad->pressed & PAD_A) {
            MsgPlaySound(2);
            gMenuPage = 0x3100;
            MenuWindowPlaceOffside(0, 3, 2);
            MenuWindowSlide(1, 2, 1);
        } else if (gFieldPad->pressed & PAD_B) {
            MsgPlaySound(3);
            gMenuPage = 0xFFFF;
            MenuMovingWindowsClear();
        } else {
            if (gFieldPad->pressed & PAD_RIGHT) {
                cursor++;
            }
            if (gFieldPad->pressed & PAD_LEFT) {
                cursor--;
            }
            if (cursor < 0) {
                cursor = gMenuMemberCount - 1;
            }
            if (cursor >= gMenuMemberCount) {
                cursor = 0;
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
    } else {
        if (gFieldPad->pressed & PAD_B) {
            MsgPlaySound(3);
            gMenuPage = 0x3000;
            MenuWindowPlaceOffside(1, 3, 2);
            MenuWindowSlide(0, 2, 1);
        } else {
            if (gFieldPad->pressed & PAD_TRIGGER_L) {
                cursor--;
            }
            if (gFieldPad->pressed & PAD_TRIGGER_R) {
                cursor++;
            }
            if (cursor < 0) {
                cursor = gMenuMemberCount - 1;
            }
            if (cursor >= gMenuMemberCount) {
                cursor = 0;
            }
            if (gFieldPad->pressed & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
                if (gMenuMemberCount >= 2) {
                    MsgPlaySound(1);
                    id = gMenuMembers[cursor];
                    m = gMembers;
                    m += id;
                    if (tab == 0) {
                        MenuDrawEquipment(id, 0xE);
                    }
                    if (tab == 1) {
                        MenuDrawMemberSets(id, 0xE, m->skillMax);
                    }
                    MenuWindowPlaceOffside(1, 3, 2);
                    MenuWindowSlide(1, 2, 1);
                } else {
                    MsgPlaySound(4);
                }
            }
            if (gFieldPad->pressed & PAD_LEFT) {
                tab = 0;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                tab = 1;
            }
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                MsgPlaySound(1);
                if (tab == 0) {
                    MenuDrawEquipment(id, 0xE);
                }
                if (tab == 1) {
                    MenuDrawMemberSets(id, 0xE, m->skillMax);
                }
            }
        }
    }
    gMenuState.status.member = cursor;
    gMenuState.status.tab = tab;
}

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

/* Draws the texts of whatever the cursor is on: a member's skill, a skill set
 * or an item. */
void MenuSetSkillSetupHelp(void) {
    s32 part = gMenuState.upgrade.part;
    s32 set = gMenuState.upgrade.set;
    s32 skill = gMenuState.upgrade.skill;
    s32 member = gMenuMembers[gMenuState.upgrade.member];
    s32 item = gMenuState.upgrade.item;
    MemberSkillSet *row = gMemberSkillTable;
    s32 slot = gMenuState.upgrade.slot;
    s32 page;

    row += member + 1;
    switch (gMenuPage) {
    case 0x4010:
        MenuDrawSkills(member, 4);
        MenuDrawSkillName(row->skill[slot].skill, row->skill[slot].unlock);
        break;
    case 0x4110:
        MenuDrawItemName(gOwnedSetSkillIds[set], 2);
        MenuDrawSetSkillColumn(gOwnedSetSkillIds[set], 0, 4);
        /* matching quirk: a test of set after the calls, both ways alike */
        if (set == 0) {
            page = 0xE;
        } else {
            page = 0xE;
        }
        MenuDrawItemHelp(gOwnedSetSkillIds[set], page);
        MenuDrawSetSkillName(gOwnedSetSkillIds[set], skill);
        break;
    case 0x4210:
        MenuDrawItemName(gMenuListedItemIds[item], 2);
        MenuDrawSlotColumn(gMenuListedItemIds[item], part / 6, 4, -1);
        MenuDrawItemHelp(gMenuListedItemIds[item], 0xE);
        MenuDrawSlotSkillHelp(gMenuListedItemIds[item], part);
        break;
    }
}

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

/* Cursor handling of the 0x6000 screens: picking a member, then one of the
 * party places (0x6100) or one of eight entries (0x6110, 0x6200) and storing
 * it. */
void MenuTacticsPageInput(void) {
    s32 who = gMenuState.tactics.who;
    s32 slot = gMenuState.tactics.slot;
    s32 row = gMenuState.tactics.row;
    SaveMember *m = gMembers;
    SaveStatus *save = gSaveData;
    m += gMenuMembers[who - 1];
    switch (gMenuPage) {
    case 0x6000:
        if (gFieldPad->pressed & PAD_DOWN) {
            who++;
        }
        if (gFieldPad->pressed & PAD_UP) {
            who--;
        }
        if (who < 0) {
            who = gMenuMemberCount;
        }
        if (who >= gMenuMemberCount + 1) {
            who = 0;
        }
        if (gFieldPad->pressed & (PAD_UP | PAD_DOWN)) {
            MsgPlaySound(1);
            if (who == 0) {
                MenuDrawTacticHelp(9);
            } else {
                MenuDrawTacticHelp(8);
            }
        }
        if (gFieldPad->pressed & PAD_A) {
            MsgPlaySound(2);
            if (who != 0) {
                gMenuPage += 0x110;
            } else {
                gMenuPage += 0x200;
            }
            MenuWindowSlide(1, 3, 1);
        }
        if (gFieldPad->pressed & PAD_B) {
            MsgPlaySound(3);
            gMenuPage = 0xFFFF;
            MenuMovingWindowsClear();
        }
        break;
    case 0x6100:
        if (gFieldPad->pressed & PAD_A) {
            MsgPlaySound(2);
            gMenuPage += 0x10;
        } else if (!(gFieldPad->pressed & PAD_B)) {
            if (gFieldPad->pressed & PAD_DOWN) {
                slot ^= 2;
            }
            if (gFieldPad->pressed & PAD_UP) {
                slot ^= 2;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                slot ^= 1;
            }
            if (gFieldPad->pressed & PAD_LEFT) {
                slot ^= 1;
            }
            if (gFieldPad->pressed & (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT)) {
                MsgPlaySound(1);
                if (slot > gMenuMemberCount - 1) {
                    if (slot > 4) {
                        slot &= 3;
                    } else {
                        slot = gMenuMemberCount - 1;
                    }
                }
                m = gMembers;
                MenuDrawTacticHelp(m->ai);
            }
        } else {
            goto back;
        }
        break;
    case 0x6110:
    case 0x6200:
        if (gFieldPad->pressed & PAD_A) {
            MsgPlaySound(2);
            if (gMenuPage == 0x6110) {
                m->ai = row & 0xF;
                if (save->ai == 0) {
                    save->ai = 0x10;
                }
            }
            if (gMenuPage == 0x6200) {
                save->ai = (row & 0xF) + 0x10;
                if (row == 0) {
                    save->ai &= 0x2F;
                }
            }
            goto done;
        } else if (gFieldPad->pressed & PAD_B) {
        back:
            MsgPlaySound(3);
        done:
            gMenuPage &= 0xF000;
            MenuWindowSlide(1, 2, 2);
        } else {
            if (gFieldPad->pressed & PAD_DOWN) {
                row++;
            }
            if (gFieldPad->pressed & PAD_UP) {
                row--;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                row += 4;
            }
            if (gFieldPad->pressed & PAD_LEFT) {
                row -= 4;
            }
            row &= 7;
            if (gFieldPad->pressed & (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT)) {
                MsgPlaySound(1);
                MenuDrawTacticHelp(row);
            }
        }
        break;
    }
    gMenuState.tactics.who = who;
    gMenuState.tactics.slot = slot;
    gMenuState.tactics.row = row;
}

/* moves the picture by the offset set on the options page */
void MenuApplyScreenOffset(void) {
    if (FieldGetState() != 0) {
        njAdjustDisplay(gSaveData->screenX, gSaveData->screenY);
    } else if (gFieldProgramArg & 1) {
        njAdjustDisplay(gFieldArgData->screenX, gFieldArgData->screenY);
    } else {
        njAdjustDisplay(0, 0);
    }
}

/* Draws the grid. The colour passes through `x` in the second loop: nothing
 * reads it, and the disc's code needs it. */
void MenuDrawScreenAdjustGrid(void) {
    Corner v[4];
    s32 i;
    f32 x;
    v[0].z = (v[1].z = (v[2].z = (v[3].z = 1.0f)));
    v[0].colour = (v[1].colour = (v[2].colour = (v[3].colour = 0xFF006000)));
    v[0].y = (v[1].y = 0.0f);
    v[2].y = (v[3].y = 480.0f);
    for (i = 1; i < 0x14; i++) {
        x = (i * 32.0f) - 1.0f;
        v[0].x = x;
        v[2].x = x;
        if (!(i & 1)) {
            x += 2.0f;
        } else {
            x += 1.0f;
        }
        v[1].x = (v[3].x = x);
        if (((i == 5) || (i == 10)) || (i == 15)) {
            v[0].colour = (v[1].colour = (v[2].colour = (v[3].colour = 0xFFC0C0C0)));
            v[1].x = (v[3].x = v[0].x + 2.0f);
            ((void (*)(Corner *, s32, s32)) (*((s32 *) njDrawPolygonSlot)))(v, 4, 0);
            v[0].colour = (v[1].colour = (v[2].colour = (v[3].colour = 0xFF006000)));
        } else {
            ((void (*)(Corner *, s32, s32)) (*((s32 *) njDrawPolygonSlot)))(v, 4, 0);
        }
    }
    v[0].x = (v[1].x = 0.0f);
    v[2].x = (v[3].x = 640.0f);
    for (i = 1; i < 0xF; i++) {
        x = (i * 32.0f) - 1.0f;
        v[0].y = x;
        v[2].y = x;
        if (i & 1) {
            x += 2.0f;
        } else {
            x += 1.0f;
        }
        v[1].y = (v[3].y = x);
        if ((i == 5) || (i == 10)) {
            v[0].colour = (v[1].colour = (v[2].colour = (v[3].colour = 0xFFC0C0C0)));
            v[1].y = (v[3].y = v[0].y + 2.0f);
            ((void (*)(Corner *, s32, s32)) (*((s32 *) njDrawPolygonSlot)))(v, 4, 0);
            x = (v[1].colour = (v[2].colour = (v[3].colour = 0xFF006000)));
            v[0].colour = x;
        } else {
            ((void (*)(Corner *, s32, s32)) (*((s32 *) njDrawPolygonSlot)))(v, 4, 0);
        }
    }
}

/* cursor handling of the options page; leaving it applies and saves the options */
void MenuOptionsPageInput(void) {
    s32 cursor = gMenuState.options.cursor;
    s32 value = gMenuState.options.value;
    s32 i;

    if (gMenuScreenAdjusting) {
        if (gFieldPad->pressed & PAD_RIGHT) {
            gSaveData->screenX++;
        }
        if (gFieldPad->pressed & PAD_LEFT) {
            gSaveData->screenX--;
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            gSaveData->screenY++;
        }
        if (gFieldPad->pressed & PAD_UP) {
            gSaveData->screenY--;
        }
        if (gSaveData->screenX < -0xF) {
            gSaveData->screenX = -0xF;
        }
        if (gSaveData->screenX > 0xF) {
            gSaveData->screenX = 0xF;
        }
        if (gSaveData->screenY < -0xF) {
            gSaveData->screenY = -0xF;
        }
        if (gSaveData->screenY > 0xF) {
            gSaveData->screenY = 0xF;
        }
        if (gFieldPad->pressed & PAD_A) {
            gMenuScreenAdjusting = 0;
        }
        if (gFieldPad->pressed & PAD_B) {
            gMenuScreenAdjusting = 0;
        }
        MenuDrawScreenAdjustGrid();
        return;
    }
    if (gFieldPad->pressed & PAD_DOWN) {
        cursor++;
    } else if (gFieldPad->pressed & PAD_UP) {
        cursor--;
    } else if (gFieldPad->pressed & PAD_RIGHT) {
        value = 1;
    } else if (gFieldPad->pressed & PAD_LEFT) {
        value = 0;
    }
    if (cursor < 0) {
        cursor = OPTION_COUNT - 1;
    }
    if (cursor >= OPTION_COUNT) {
        cursor = 0;
    }
    if (gFieldPad->pressed & (PAD_UP | PAD_DOWN)) {
        MsgPlaySound(1);
        MenuDrawOptionHelp(cursor);
        value = gMenuOptionValues[cursor];
    }
    if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
        MsgPlaySound(1);
        MenuOptionSet(cursor, value);
    }
    if ((gFieldPad->pressed & PAD_A) && cursor == OPTION_SCREEN) {
        if (value == 1) {
            gMenuScreenAdjusting = value;
        }
        if (value == 0) {
            gSaveData->screenX = 0;
            gSaveData->screenY = 0;
        }
    }
    if (gFieldPad->pressed & PAD_B) {
        MsgPlaySound(3);
        gMenuPage = 0xFFFF;
        if (gMenuOptionOldSoundMode != gMenuOptionValues[OPTION_SOUND]) {
            (*(void (**)(u8 *, s32, s32))memsetSlot)(gFieldWorkBuffer, 0, 0x4000);
            syCfgInit(gFieldWorkBuffer);
            if (gMenuOptionValues[OPTION_SOUND] == 0) {
                syCfgSetSoundMode(0);
                sdSetOutputMode(0x4F525453);
            } else {
                syCfgSetSoundMode(1);
                sdSetOutputMode(0x4F4E4F4D);
            }
            syCfgExit();
        }
        **(s32 **)0x10400C &= ~1;
        **(s32 **)0x10400C |= gMenuOptionValues[1];
        for (i = 0; i < 8; i++) {
            if (gMenuOptionValues[i] != 0) {
                gSaveData->options |= 1 << i;
            } else {
                gSaveData->options &= ~(1 << i);
            }
        }
    }
    gMenuState.options.cursor = cursor;
    gMenuState.options.value = value;
}
