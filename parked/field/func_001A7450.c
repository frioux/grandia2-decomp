/* PARKED at score 1457: 1830: the item menu screen; same length; which saved registers hold the slot pointer and the 0x4100 constant, and the order of the loads at entry, differ */
#include "common.h"
#include "field_pad.h"

typedef struct {
    s8 used;
    u8 unk1;
    u16 flag;
} ItemSlot;

extern s32 gMenuState[];
extern s32 gMenuMembers[];
extern s32 gMenuMemberCount;
extern u32 gMenuRedrawFlags;
extern u16 gMenuPage;
extern u8 *gMemberSkillTable;
extern s32 gMenuLearnFrames;
extern s32 gMenuListedItemCount;
extern s32 gOwnedSetSkillCount;
extern s32 gMenuListedItemIds[];
extern s32 gOwnedSetSkillIds[];

void MsgPlaySound(s32 sound);
s32 ScriptVarCompare(s32 width, s32 op, s32 var, s32 value);
void MenuDrawSlotSkillHelp(s32 id, s32 line);
void MenuDrawSlotColumn(s32 id, s32 page, s32 a, s32 b);
void MenuDrawSkills(s32 id, s32 a);
void MenuDrawSetSkillColumn(s32 id, s32 a, s32 b);
void MenuWindowSlide(s32 a, s32 b, s32 c);
void MenuWindowPlaceOffside(s32 a, s32 b, s32 c);
s32 SkillBookLevelUp(s16 id, s16 line);
s32 SkillBookLearnMagic(s16 id, s16 line);
s32 MemberSkillLevelUp(s16 id, s16 line);

void MenuUpgradePageInput(void) {
    s32 member;
    s32 line;
    s32 other;
    s32 line2;
    s32 third;
    s32 line3;
    s32 oldLine3;
    s32 oldThird;
    u16 oldOther;
    s32 id;
    ItemSlot *slots;

    line = gMenuState[0x19];
    other = gMenuState[0x1A];
    third = gMenuState[0x1C];
    line3 = gMenuState[0x1D];
    line2 = gMenuState[0x1B];
    oldLine3 = line3;
    oldOther = other;
    oldThird = third;
    member = gMenuState[0x18];
    id = gMenuMembers[member];
    slots = (ItemSlot *)(gMemberSkillTable + (id * 0x18 + 0x18));

    switch (gMenuPage) {
    case 0x4000:
        if (gFieldPad->pressed & 4) {
            do {
            } while (0);
            line = 0;
            MsgPlaySound(2);
            do {
            } while (0);
            gMenuPage += 0x10;
            MenuWindowSlide(0, 2, 1);
            MenuWindowSlide(1, 3, 1);
        } else if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            gMenuPage = 0xFFFF;
        } else {
            if (gFieldPad->pressed & 0x40) {
                member--;
            }
            if (gFieldPad->pressed & 0x80) {
                member++;
            }
            if (gFieldPad->pressed & 0x10000) {
                gMenuPage = 0x4200;
            }
            if (gFieldPad->pressed & 0x20000) {
                gMenuPage = 0x4100;
            }
            if (gFieldPad->pressed & 0x300C0) {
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
        if (gFieldPad->pressed & 4) {
            if (MemberSkillLevelUp(id, line) == 1) {
                MsgPlaySound(0xD);
                MenuDrawSkills(id, 4);
                gMenuLearnFrames = 0;
                gMenuRedrawFlags |= 2;
            } else {
                MsgPlaySound(4);
            }
        } else if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            gMenuPage -= 0x10;
            MenuWindowPlaceOffside(0, 3, 2);
            MenuWindowPlaceOffside(1, 2, 2);
            gMenuRedrawFlags &= ~2;
        } else {
            s32 count;
            s32 i;

            if (gFieldPad->pressed & 0x30000) {
                gMenuRedrawFlags &= ~2;
            }
            if (gFieldPad->pressed & 0x10000) {
                member++;
            }
            if (gFieldPad->pressed & 0x20000) {
                member--;
            }
            if (member < 0) {
                member = gMenuMemberCount - 1;
            }
            if (member >= gMenuMemberCount) {
                member = 0;
            }
            if (gFieldPad->pressed & 0x30000) {
                if (gMenuMemberCount >= 2) {
                    MsgPlaySound(1);
                    id = gMenuMembers[member];
                    slots = (ItemSlot *)(gMemberSkillTable + (id * 0x18 + 0x18));
                    do {
                    } while (0);
                    MenuWindowPlaceOffside(0, 3, 2);
                    MenuWindowPlaceOffside(1, 2, 2);
                    MenuWindowSlide(0, 2, 1);
                    MenuWindowSlide(1, 3, 1);
                } else {
                    MsgPlaySound(4);
                }
            }
            count = 0;
            for (i = 0; i < 6; i++) {
                if (slots[i].used != 0 && ScriptVarCompare(1, 8, slots[i].flag, 4) == 0) {
                    count++;
                }
            }
            if (count == 0) {
                count = 1;
            }
            if (gFieldPad->pressed & 0x10) {
                line--;
            }
            if (gFieldPad->pressed & 0x20) {
                line++;
            }
            if (line <= -1) {
                line = count - 1;
            }
            if (line >= count) {
                line = 0;
            }
            if (gFieldPad->pressed & 0x30) {
                MsgPlaySound(1);
                gMenuRedrawFlags |= 0x80;
            } else if (gFieldPad->pressed & 0x30000) {
                if (gMenuMemberCount >= 2) {
                    gMenuRedrawFlags |= 8;
                }
            }
        }
        gMenuLearnFrames++;
        if ((gMenuRedrawFlags & 2) && gMenuLearnFrames >= 0x10) {
            gMenuRedrawFlags &= ~2;
        }
        break;
    case 0x4100:
        if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            gMenuPage = 0xFFFF;
        } else if (gFieldPad->pressed & 0x30000) {
            MsgPlaySound(1);
            if (gFieldPad->pressed & 0x10000) {
                gMenuPage = 0x4000;
            }
            if (gFieldPad->pressed & 0x20000) {
                gMenuPage = 0x4200;
            }
        } else if (gOwnedSetSkillCount != 0) {
            if (gFieldPad->pressed & 4) {
                MsgPlaySound(2);
                gMenuPage += 0x10;
                MenuWindowSlide(1, 3, 1);
                MenuWindowSlide(2, 2, 1);
            } else {
                if (gFieldPad->pressed & 0xC0) {
                    other ^= 1;
                }
                if (gFieldPad->pressed & 0x10) {
                    other -= 2;
                }
                if (gFieldPad->pressed & 0x20) {
                    other += 2;
                }
                if (other <= -1) {
                    other = gOwnedSetSkillCount - 1;
                }
                if (other >= gOwnedSetSkillCount) {
                    other = 0;
                }
                if (gFieldPad->pressed & 0xF0) {
                    MsgPlaySound(1);
                }
            }
        }
        break;
    case 0x4110:
        if (gFieldPad->pressed & 4) {
            if (SkillBookLearnMagic(gOwnedSetSkillIds[other], line2) == 1) {
                MsgPlaySound(0xD);
                MenuDrawSetSkillColumn(gOwnedSetSkillIds[other], 0, 4);
            } else {
                MsgPlaySound(4);
            }
        } else if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            gMenuPage -= 0x10;
            MenuWindowPlaceOffside(1, 2, 2);
            MenuWindowPlaceOffside(2, 3, 2);
        } else {
            if (gFieldPad->pressed & 0x20) {
                line2++;
                if (line2 % 6 == 0) {
                    line2 -= 6;
                }
            }
            if (gFieldPad->pressed & 0x10) {
                if (line2 % 6 == 0) {
                    line2 += 6;
                }
                line2--;
            }
            if (gFieldPad->pressed & 0x30) {
                MsgPlaySound(1);
                gMenuRedrawFlags |= 0x80;
            }
            if (gFieldPad->pressed & 0x10000) {
                other++;
            }
            if (gFieldPad->pressed & 0x20000) {
                other--;
            }
            if (other < 0) {
                other = gOwnedSetSkillCount - 1;
            }
            if (other >= gOwnedSetSkillCount) {
                other = 0;
            }
            if (gFieldPad->pressed & 0x30000) {
                if (oldOther != other) {
                    MsgPlaySound(1);
                    gMenuRedrawFlags |= 8;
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
        if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            gMenuPage = 0xFFFF;
        } else if (gFieldPad->pressed & 0x30000) {
            MsgPlaySound(1);
            if (gFieldPad->pressed & 0x10000) {
                gMenuPage = 0x4100;
            }
            if (gFieldPad->pressed & 0x20000) {
                gMenuPage = 0x4000;
            }
        } else if (gMenuListedItemCount != 0) {
            if (gFieldPad->pressed & 4) {
                MsgPlaySound(2);
                gMenuPage += 0x10;
                MenuWindowSlide(1, 3, 1);
                MenuWindowSlide(2, 2, 1);
            } else {
                if (gFieldPad->pressed & 0xC0) {
                    third ^= 1;
                }
                if (gFieldPad->pressed & 0x10) {
                    third -= 2;
                }
                if (gFieldPad->pressed & 0x20) {
                    third += 2;
                }
                if (gFieldPad->pressed & 0xF0) {
                    MsgPlaySound(1);
                }
            }
            if (third < 0) {
                third = gMenuListedItemCount - 1;
            }
            if (third >= gMenuListedItemCount) {
                third = 0;
            }
        }
        break;
    case 0x4210:
        if (gFieldPad->pressed & 4) {
            if (SkillBookLevelUp(gMenuListedItemIds[third], line3) == 1) {
                MsgPlaySound(0xD);
                MenuDrawSlotColumn(gMenuListedItemIds[third], line3 / 6, 4, -1);
            } else {
                MsgPlaySound(4);
            }
        } else if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            gMenuPage -= 0x10;
            MenuWindowPlaceOffside(1, 2, 2);
            MenuWindowPlaceOffside(2, 3, 2);
        } else {
            if (gFieldPad->pressed & 0x20) {
                line3++;
                if (line3 % 6 == 0) {
                    line3 -= 6;
                }
            }
            if (gFieldPad->pressed & 0x10) {
                if (line3 % 6 == 0) {
                    line3 += 6;
                }
                line3--;
            }
            if (line3 >= 0x12) {
                line3 = (line3 / 6) * 6;
            }
            if (gFieldPad->pressed & 0x40) {
                if (line3 >= 6) {
                    line3 -= 6;
                    MenuDrawSlotColumn(gMenuListedItemIds[third], line3 / 6, 4, -1);
                    MenuDrawSlotSkillHelp(gMenuListedItemIds[third], line3);
                }
            } else if (gFieldPad->pressed & 0x80) {
                if ((line3 / 6) * 6 + 6 < 0x12) {
                    line3 += 6;
                    MenuDrawSlotColumn(gMenuListedItemIds[third], line3 / 6, 4, -1);
                    MenuDrawSlotSkillHelp(gMenuListedItemIds[third], line3);
                }
            }
            if (gFieldPad->pressed & 0xC0) {
                if (oldLine3 != line3) {
                    MsgPlaySound(5);
                } else {
                    MsgPlaySound(4);
                }
            }
            if (gFieldPad->pressed & 0x30) {
                MsgPlaySound(1);
                gMenuRedrawFlags |= 0x80;
            }
            if (gFieldPad->pressed & 0x10000) {
                third++;
            }
            if (gFieldPad->pressed & 0x20000) {
                third--;
            }
            if (third < 0) {
                third = gMenuListedItemCount - 1;
            }
            if (third >= gMenuListedItemCount) {
                third = 0;
            }
            if (gFieldPad->pressed & 0x30000) {
                if (oldThird != third) {
                    MsgPlaySound(1);
                    gMenuRedrawFlags |= 8;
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
    if ((gMenuPage == 0x4000 || gMenuPage == 0x4100 || gMenuPage == 0x4200) && (gFieldPad->pressed & 0x30000)) {
        third = 0;
        other = 0;
        member = 0;
    }
    gMenuState[0x18] = member;
    gMenuState[0x19] = line;
    gMenuState[0x1A] = other;
    gMenuState[0x1B] = line2;
    gMenuState[0x1C] = third;
    gMenuState[0x1D] = line3;
}
