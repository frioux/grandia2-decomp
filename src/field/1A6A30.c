#include "common.h"
#include "field_debug.h"

typedef struct {
    u8 pad0[0x30];
    s32 who;
    s32 slot;
    s32 row;
    s32 answer;
} EquipPage;

typedef struct {
    u8 pad0[0x40];
    s16 equip[6];
    u8 pad4C[0x6C - 0x4C];
} Member;

extern EquipPage gMenuState;
extern s32 *gMenuEntryLists;
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern s32 gMenuRedrawFlags;
extern u16 gMenuPage;
extern Member *gMembers;
extern s32 gMenuItemListTop;
extern s32 gMenuEntryListCounts[];

void MsgPlaySound(s32 sound);
void MenuDrawItemList(s32 top, s32 count, s32 page, s32 flag);
void MenuDrawItemDescription(s32 a, s32 b);
void MenuBuildItemLists(s32 who);
void MenuBuildOwnedSetSkills(void);
void MenuDrawEquipment(s32 member, s32 value);
s32 MenuWindowSlide(s32 a, s32 b, s32 c);
void MenuWindowPlaceOffside(s32 a, s32 b, s32 c);
s32 MemberEquip(Member *member, s8 slot, s16 item, s32 flag);

void MenuEquipPageInput(void) {
    s32 who = gMenuState.who;
    s32 slot = gMenuState.slot;
    s32 row = gMenuState.row;
    s32 index = gMenuMembers[who];
    s32 item = gMenuEntryLists[(slot << 8) + row];
    s32 answer = gMenuState.answer;
    Member *member = gMembers;
    s16 worn;

    member += index;

    switch (gMenuPage) {
    case 0x2000:
        if (gFieldPad->pressed & 4) {
            MsgPlaySound(2);
            gMenuPage += 0x100;
            MenuWindowPlaceOffside(0, 3, 2);
            MenuWindowSlide(1, 2, 1);
            MenuWindowSlide(2, 3, 1);
        } else if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            gMenuPage = 0xFFFF;
        } else {
            if (gFieldPad->pressed & 0x80) {
                who++;
            }
            if (gFieldPad->pressed & 0x40) {
                who--;
            }
            if (who < 0) {
                who = gMenuMemberCount - 1;
            }
            if (who >= gMenuMemberCount) {
                who = 0;
            }
            if (gFieldPad->pressed & 0xC0) {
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
        if (gFieldPad->pressed & 4) {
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
        } else if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            gMenuPage -= 0x100;
            MenuWindowSlide(0, 2, 1);
            MenuWindowPlaceOffside(1, 3, 2);
            MenuWindowPlaceOffside(2, 2, 2);
        } else {
            if (gFieldPad->pressed & 0xC0) {
                if (gFieldPad->pressed & 0x40) {
                    answer = 0;
                }
                if (gFieldPad->pressed & 0x80) {
                    answer = 1;
                }
                MsgPlaySound(1);
            } else if (gFieldPad->pressed & 0x30) {
                if (gFieldPad->pressed & 0x20) {
                    slot++;
                }
                if (gFieldPad->pressed & 0x10) {
                    slot--;
                }
                if (slot < 0) {
                    slot = 5;
                }
                if (slot >= 6) {
                    slot = 0;
                }
            } else {
                if (gFieldPad->pressed & 0x20000) {
                    who--;
                }
                if (gFieldPad->pressed & 0x10000) {
                    who++;
                }
                if (who < 0) {
                    who = gMenuMemberCount - 1;
                }
                if (who >= gMenuMemberCount) {
                    who = 0;
                }
                if (gFieldPad->pressed & 0x30000) {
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
            if (who != gMenuState.who || slot != gMenuState.slot) {
                MsgPlaySound(1);
                gMenuRedrawFlags |= 0x80;
            }
        }
        break;
    case 0x2200:
        if (gFieldPad->pressed & 4) {
            MsgPlaySound(2);
            MemberEquip(member, slot, item, 1);
            gMenuPage -= 0x100;
            MenuWindowPlaceOffside(4, 2, 2);
            MenuWindowPlaceOffside(3, 3, 2);
            MenuWindowSlide(2, 3, 1);
            MenuBuildOwnedSetSkills();
        } else if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            gMenuPage -= 0x100;
            MenuWindowPlaceOffside(4, 2, 2);
            MenuWindowPlaceOffside(3, 3, 2);
            MenuWindowSlide(2, 3, 1);
        } else {
            if (gFieldPad->pressed & 0x20) {
                row++;
            }
            if (gFieldPad->pressed & 0x10) {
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
            if (gFieldPad->pressed & 0x80) {
                row += 8;
                if (gMenuEntryListCounts[slot] <= 8) {
                    row = 0;
                } else if (row >= gMenuEntryListCounts[slot] - 8) {
                    row = gMenuEntryListCounts[slot] - 8;
                }
                gMenuItemListTop = row;
                MenuDrawItemList(row, 8, slot, 0xE);
            }
            if (gFieldPad->pressed & 0x40) {
                row -= 8;
                if (row < 0) {
                    row = 0;
                }
                gMenuItemListTop = row;
                MenuDrawItemList(row, 8, slot, 0xE);
            }
            if (gFieldPad->pressed & 0xF0) {
                if (row != gMenuState.row) {
                    MsgPlaySound(1);
                    gMenuRedrawFlags |= 0x80;
                } else {
                    MsgPlaySound(4);
                }
            }
        }
        break;
    }
    gMenuState.who = who;
    gMenuState.slot = slot;
    gMenuState.row = row;
    gMenuState.answer = answer;
}
