/* PARKED at score 3935: register allocation and instruction order differ. */
#include "common.h"
#include "field_debug.h"

typedef struct {
    u8 pad0[0x18];
    s32 who;
    s32 row;
    s32 other;
} ItemPage;

typedef struct {
    u8 pad0[0x4A];
    s16 item;
    u8 pad4C[0x67 - 0x4C];
    u8 flags;
    u8 pad68[0x6C - 0x68];
} Member;

typedef struct {
    u8 pad0[0x44];
    u32 offset;
    u8 pad48[0x50 - 0x48];
} Item;

typedef struct {
    u8 pad0[0x1A];
    u8 kind;
} ItemExtra;

typedef struct {
    u8 pad0[0x16];
    s8 type;
    s8 target;
    u8 pad18[0x6C - 0x18];
} Skill;

typedef struct {
    s8 flag;
    u8 pad1;
    u16 var;
} Entry;

typedef struct {
    Entry entry[6];
} EntryList;

extern ItemPage gMenuState;
extern s32 gMenuMembers[];
extern s32 gMenuMemberCount;
extern s32 gMenuRedrawFlags;
extern u16 gMenuPage;
extern Member *gMembers;
extern u8 *gItemTable;
extern u8 *gSkillBookTable;
extern Skill *gSkillTable;
extern EntryList *gMemberSkillTable;

void MsgPlaySound(s32 sound);
s32 ScriptVarCompare(s32 a, s32 b, u16 var, s32 op);
void MenuDrawItemName(s16 item, s32 flag);
void MenuDrawSlotSkillHelp(s32 item, s32 row);
void MenuDrawSlotColumn(s32 item, s32 line, s32 count, s32 who);
void MenuDrawSkillName(s8 flag, u16 var);
void MenuDrawSkills(s32 who, s32 count);
void MenuMovingWindowsClear(void);
void MenuWindowSlide(s32 a, s32 b, s32 c);
void MenuWindowPlaceOffside(s32 a, s32 b, s32 c);
s32 MemberUseSkill(s16 who, u8 kind, s16 row, s32 target);

void MenuSkillPageInput(void) {
    s32 who = gMenuState.who;
    s32 row = gMenuState.row;
    s32 other = gMenuState.other;
    s32 index = gMenuMembers[who];
    s32 target = gMenuMembers[other];
    Member *member = &gMembers[index];
    EntryList *list = &gMemberSkillTable[index + 1];
    Skill *skill = (*(volatile __typeof__(gSkillTable) *) &(gSkillTable));
    Entry *table = (Entry *) (*(volatile __typeof__(gSkillBookTable) *) &(gSkillBookTable));
    ItemExtra *extra;
    s32 oldRow = row;
    s32 next;
    s32 count;
    s32 i;
    do {
    } while (0);
    if ((member->item != 0) && (row >= 6)) {
        do {
            if (((Item *) gItemTable)[member->item].offset != 0xFFFFFFFF) {
                extra = (ItemExtra *) (gItemTable + ((Item *) gItemTable)[member->item].offset);
                table += extra->kind * 18;
                skill += table[row - 6].flag;
            }
        }
        while (0);
    }
    do {
    } while (0);
    switch (gMenuPage) {
        case 0x1000:
            if (gFieldPad->pressed & 4) {
            if (member->flags & 0xA0) {
                MsgPlaySound(4);
            } else {
                MsgPlaySound(2);
                row = 6;
                gMenuPage += 0x100;
                MenuWindowPlaceOffside(0, 3, 2);
                MenuWindowSlide(1, 2, 1);
                MenuWindowSlide(2, 3, 1);
                if (member->item == 0) {
                    row = 0;
                }
            }
        } else
            if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            gMenuPage = 0xFFFF;
            MenuMovingWindowsClear();
        } else {
            if (gFieldPad->pressed & 0x80) {
                who++;
            }
            if (gFieldPad->pressed & 0x40) {
                who--;
            }
            if (gFieldPad->pressed & 0xC0) {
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
            if (list->entry[i].flag != 0) {
                if (ScriptVarCompare(1, 8, list->entry[i].var, 4) == 0) {
                    count++;
                }
            }
        }
            if (gFieldPad->pressed & 0x20) {
            row++;
            if ((row % 6) == 0) {
                row -= 6;
            }
        } else
            if (gFieldPad->pressed & 0x10) {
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
        } else
            if (gFieldPad->pressed & 0x40) {
            if (member->item != 0) {
                if (row >= 6) {
                    row -= 6;
                    if (row < 6) {
                        MenuDrawSkills(index, 3);
                    } else {
                        MenuDrawSlotColumn(member->item, (row / 6) - 1, 3, index);
                    }
                }
            }
        } else
            if (gFieldPad->pressed & 0x80) {
            if (member->item != 0) {
                if ((row / 6) < 3) {
                    row += 6;
                    MenuDrawSlotColumn(member->item, (row / 6) - 1, 3, index);
                }
            }
        }
            if (row < 6) {
            if (row >= count) {
                row = 0;
            }
        } else
            if (row >= 24) {
            row = (row / 6) * 6;
        }
            if (gFieldPad->pressed & 0xF0) {
            if (oldRow != row) {
                if (gFieldPad->pressed & 0x30) {
                    MsgPlaySound(1);
                } else
                    if (gFieldPad->pressed & 0xC0) {
                    MsgPlaySound(5);
                    MenuWindowPlaceOffside(2, 2, 2);
                    MenuWindowSlide(2, 3, 1);
                }
                gMenuRedrawFlags |= 0x80;
            } else {
                MsgPlaySound(4);
            }
            if (member->item != 0) {
                skill = gSkillTable;
                skill += table[row - 6].flag;
            }
        }
            if (gFieldPad->pressed & 0x10000) {
            who = next;
        }
            if (gFieldPad->pressed & 0x20000) {
            who--;
        }
            if (who < 0) {
            who = gMenuMemberCount - 1;
        }
            if (who >= gMenuMemberCount) {
            who = 0;
        }
            if (gFieldPad->pressed & 0x30000) {
            for (;;) {
                index = gMenuMembers[who];
                do {
                }
                while (0);
                member = &gMembers[index];
                if (!(member->flags & 0xA0)) {
                    break;
                }
                if (gFieldPad->pressed & 0x10000) {
                    who++;
                }
                if (gFieldPad->pressed & 0x20000) {
                    who--;
                }
                if (who < 0) {
                    who = gMenuMemberCount - 1;
                }
                if (who >= gMenuMemberCount) {
                    who = 0;
                }
            }
            if (who != gMenuState.who) {
                MsgPlaySound(1);
                row = 0;
                MenuWindowPlaceOffside(1, 3, 2);
                MenuWindowPlaceOffside(2, 2, 2);
                MenuWindowSlide(1, 2, 1);
                MenuWindowSlide(2, 3, 1);
                list = &gMemberSkillTable[index + 1];
                if (member->item != 0) {
                    if (((Item *) gItemTable)[member->item].offset != 0xFFFFFFFF) {
                        row = 6;
                        do {
                        } while (0);
                        extra = (ItemExtra *) (gItemTable + ((Item *) gItemTable)[member->item].offset);
                        do {
                        } while (0);
                        skill = gSkillTable;
                        table = ((Entry *) gSkillBookTable) + (extra->kind * 18);
                        skill += table[0].flag;
                    }
                }
                MenuDrawItemName(member->item, 2);
                if (row >= 6) {
                    MenuDrawSlotColumn(member->item, (row / 6) - 1, 3, gMenuMembers[who]);
                    MenuDrawSlotSkillHelp(member->item, row - 6);
                } else {
                    MenuDrawSkills(index, 3);
                    MenuDrawSkillName(list->entry[row].flag, list->entry[row].var);
                }
            } else {
                MsgPlaySound(4);
            }
        }
            if (gFieldPad->pressed & 4) {
            if (((row >= 6) && ((skill->type == 1) || (skill->type == 8))) && (MemberUseSkill(index, extra->kind, row - 6, -1) == 0)) {
                MsgPlaySound(2);
                MenuWindowPlaceOffside(1, 3, 2);
                MenuWindowPlaceOffside(2, 2, 2);
                if (skill->target == 3) {
                    gMenuPage += 0x20;
                    MenuWindowSlide(0, 2, 1);
                } else {
                    gMenuPage += 0x10;
                    MenuWindowSlide(0, 2, 1);
                }
            } else {
                MsgPlaySound(4);
            }
        } else
            if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            gMenuPage -= 0x100;
            MenuWindowSlide(0, 2, 1);
            MenuWindowPlaceOffside(1, 3, 2);
            MenuWindowPlaceOffside(2, 2, 2);
        }
            break;
        case 0x1110:
            if (gFieldPad->pressed & 4) {
            if (MemberUseSkill(index, extra->kind, row - 6, target) == 0) {
                MsgPlaySound(0xA);
            } else {
                MsgPlaySound(4);
            }
        } else
            if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            gMenuPage -= 0x10;
            MenuWindowPlaceOffside(0, 3, 2);
            MenuWindowSlide(1, 2, 1);
            MenuWindowSlide(2, 3, 1);
        } else {
            if (gFieldPad->pressed & 0x40) {
                other--;
            }
            if (gFieldPad->pressed & 0x80) {
                other++;
            }
            if (gFieldPad->pressed & 0xC0) {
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
            if (gFieldPad->pressed & 4) {
            if (MemberUseSkill(index, extra->kind, row - 6, target) == 0) {
                MsgPlaySound(0xA);
            } else {
                MsgPlaySound(4);
            }
        }
            if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            gMenuPage -= 0x20;
            MenuWindowPlaceOffside(0, 3, 2);
            MenuWindowSlide(1, 2, 1);
            MenuWindowSlide(2, 3, 1);
        } else {
            if (gFieldPad->pressed & 0x40) {
                other--;
            }
            if (gFieldPad->pressed & 0x80) {
                other++;
            }
            if (other < 0) {
                other = gMenuMemberCount - 1;
            }
            if (other >= gMenuMemberCount) {
                other = 0;
            }
            if (gFieldPad->pressed & 0xC0) {
                MsgPlaySound(1);
                MenuWindowPlaceOffside(0, 3, 2);
                MenuWindowSlide(0, 2, 1);
            }
        }
            break;
    }
    gMenuState.who = who;
    gMenuState.row = row;
    gMenuState.other = other;
}
