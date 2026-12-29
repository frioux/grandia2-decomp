#include "common.h"
#include "field_pad.h"

extern s32 gMenuOptionValues;

void MenuOptionSet(s32 arg0, s32 arg1) {
    *((s32 *) ((arg0 * 4) + ((u8 *) (&gMenuOptionValues)))) = arg1;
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
extern s32 gMenuRedrawFlags;
extern u16 gMenuPage;
extern u8 *gItemTable;
extern s32 gMenuListTop;
extern s32 gMenuEntryListCounts[];

void MsgPlaySound(s32 sound);
void MenuDrawItemList(s32 top, s32 count, s32 page, s32 flag);
void MenuDrawListedItemDescription(s32 page, s32 row);
void MenuDrawLabel(s32 page, s32 row);
void MenuWindowSlide(s32 a, s32 b, s32 c);
void MenuWindowPlaceOffside(s32 a, s32 b, s32 c);
s32 ItemUse();

void MenuItemPageInput(void) {
    s32 page = gMenuState.page;
    s32 row = gMenuState.row;
    s32 who = gMenuState.who;
    ItemEntry *entry = (ItemEntry *) gItemTable;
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
            if (row != gMenuState.row) {
                MsgPlaySound(1);
                gMenuRedrawFlags |= 0x80;
                break;
            }
            MsgPlaySound(4);
        }
            if (gFieldPad->pressed & PAD_A) {
            if ((entry->unk48 != 0xFFFFFFFF) && (((entry->kind == 1) || (entry->kind == 3)) || (entry->kind == 0xD))) {
                ItemData *data;
                MsgPlaySound(2);
                data = (ItemData *) (gItemTable + entry->unk48);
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
    gMenuState.page = page;
    gMenuState.row = row;
    gMenuState.who = who;
}
