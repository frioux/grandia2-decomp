#include "common.h"
#include "field_pad.h"

extern s32 D_246868;

void func_001A58D8(s32 arg0, s32 arg1) {
    *((s32 *) ((arg0 * 4) + ((u8 *) (&D_246868)))) = arg1;
}

extern s32 gDebugPage;

inline static u64 DebugFlagBit(u64 v, s32 n) {
    return (v >> n) & 1;
}
typedef struct  {
    s32 page;
    s32 row;
    s32 who;
} ItemPage;
typedef struct  {
    u8 pad0[0x3A];
    s8 kind;
    u8 pad3B[0x48 - 0x3B];
    u32 unk48;
    u8 pad4C[4];
} ItemEntry;
typedef struct  {
    u8 unk0;
    s8 unk1;
    u8 pad2[0x1D - 2];
    u8 unk1D;
} ItemData;
extern ItemPage gMenuState;
extern s32 *gMenuEntryLists;
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern s32 D_002373E4;
extern u16 gMenuPage;
extern u8 *mapModelTable;
extern s32 D_00246834;
extern s32 gMenuEntryListCounts[];

void MsgPlaySound(s32 sound);
void MenuDrawItemList(s32 top, s32 count, s32 page, s32 flag);
void MenuDrawListedItemDescription(s32 page, s32 row);
void MenuDrawLabel(s32 page, s32 row);
void func_001C0000(s32 a, s32 b, s32 c);
void func_001C00E0(s32 a, s32 b, s32 c);
s32 func_001C8360();

void func_001A58F0(void) {
    s32 page = gMenuState.page;
    s32 row = gMenuState.row;
    s32 who = gMenuState.who;
    ItemEntry *entry = (ItemEntry *) mapModelTable;
    s32 result;
    u16 mode;
    entry += gMenuEntryLists[(page << 8) + row];
    mode = gMenuPage;
    switch (gMenuPage) {
        case 0:
            if (gFieldPad->pressed & 0x20000) {
            page--;
        }
            if (gFieldPad->pressed & 0x10000) {
            page++;
        }
            if (page < 0) {
            page = 5;
        }
            if (page >= 6) {
            page = 0;
        }
            if (gFieldPad->pressed & 0x30000) {
            MsgPlaySound(1);
            row = 0;
            D_00246834 = 0;
            MenuDrawItemList(0, 0x10, page, 3);
            MenuDrawListedItemDescription(page, 0);
            MenuDrawLabel(page, 1);
            break;
        }
            if (gMenuEntryListCounts[page] != 0) {
            if (gFieldPad->pressed & 0x400) {
                D_00246834 += 0x10;
                if (gMenuEntryListCounts[page] >= 0x10) {
                    if (D_00246834 >= (gMenuEntryListCounts[page] - 0x10)) {
                        if (gMenuEntryListCounts[page] & 1) {
                            D_00246834 = (gMenuEntryListCounts[page] - 0xF) & 0xFFFE;
                        } else {
                            D_00246834 = (gMenuEntryListCounts[page] - 0x10) & 0xFFFE;
                        }
                    } else
                        if (D_00246834 < 0) {
                        D_00246834 = 0;
                    }
                } else {
                    D_00246834 = 0;
                }
                row = D_00246834;
                MenuDrawItemList(row, 0x10, page, 3);
            }
            if (gFieldPad->pressed & 0x200) {
                if (D_00246834 >= 0x10) {
                    D_00246834 = (D_00246834 - 0x10) & 0xFFFE;
                    if (D_00246834 < 0) {
                        D_00246834 = 0;
                    }
                } else {
                    D_00246834 = 0;
                }
                row = D_00246834;
                MenuDrawItemList(row, 0x10, page, 3);
            }
            if (row < 0) {
                row = 0;
            }
            if (row >= gMenuEntryListCounts[page]) {
                row = (gMenuEntryListCounts[page] - 1) + (row & 1);
            }
            if (gFieldPad->pressed & 0x20) {
                row += 2;
            }
            if (gFieldPad->pressed & 0x10) {
                row -= 2;
            }
            if (row < 0) {
                row += 2;
            }
            if (row >= gMenuEntryListCounts[page]) {
                row = gMenuEntryListCounts[page] - 1;
            }
            if (gFieldPad->pressed & 0xC0) {
                row ^= 1;
                if (row >= gMenuEntryListCounts[page]) {
                    row = gMenuEntryListCounts[page] - 1;
                }
            }
        }
            if (row >= (D_00246834 + 0x10)) {
            D_00246834 = (row - 0xE) & 0xFFFE;
            MenuDrawItemList(D_00246834, 0x10, page, 3);
        }
            if (row < D_00246834) {
            D_00246834 = row & 0xFFFE;
            MenuDrawItemList(D_00246834, 0x10, page, 3);
        }
            if (gFieldPad->pressed & 0x6F0) {
            if (row != gMenuState.row) {
                MsgPlaySound(1);
                D_002373E4 |= 0x80;
                break;
            }
            MsgPlaySound(4);
        }
            if (gFieldPad->pressed & 4) {
            if ((entry->unk48 != 0xFFFFFFFF) && (((entry->kind == 1) || (entry->kind == 3)) || (entry->kind == 0xD))) {
                ItemData *data;
                MsgPlaySound(2);
                data = (ItemData *) (mapModelTable + entry->unk48);
                if (data->unk1 == 3) {
                    gMenuPage = 0x110;
                } else
                    if (entry->kind == 3) {
                    if (((data->unk1D >= 0x3F) && (data->unk1D <= 0x41)) || (data->unk1D == 0x48)) {
                        gMenuPage = 0x100;
                    } else {
                        gMenuPage = 0x120;
                    }
                } else
                    if (entry->kind == 0xD) {
                    gMenuPage = 0x130;
                } else {
                    gMenuPage = 0x100;
                }
            } else {
                MsgPlaySound(4);
            }
        } else
            if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            D_00246834 = 0;
            gMenuPage = 0xFFFF;
        }
            break;
        case 0x100:
        case 0x110:
        case 0x120:
        case 0x130:
            if (gFieldPad->pressed & 4) {
            result = func_001C8360((s16) gMenuEntryLists[(page << 8) + row], gMenuMembers[who]);
            if (result == (-1)) {
                MsgPlaySound(4);
            } else {
                MsgPlaySound(0xA);
                if (result == 0) {
                    if (gMenuPage != 0x130) {
                        func_001C00E0(0, 3, 2);
                    }
                    gMenuPage = 0;
                    row--;
                }
            }
        } else
            if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            if (gMenuPage != 0x130) {
                func_001C00E0(0, 3, 2);
            }
            gMenuPage = 0;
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
            if ((gFieldPad->pressed & 0xC0) && (gMenuPage != 0x130)) {
                if (gMenuMemberCount >= 2) {
                    MsgPlaySound(1);
                    func_001C00E0(0, 3, 2);
                    func_001C0000(0, 2, 1);
                } else {
                    MsgPlaySound(4);
                }
            }
        }
            break;
    }
    gMenuState.page = page;
    gMenuState.row = row;
    gMenuState.who = who;
}
