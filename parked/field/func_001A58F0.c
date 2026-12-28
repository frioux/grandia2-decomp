/* PARKED at score 350: register allocation and instruction order differ. */
#include "common.h"

typedef struct  {
    u8 pad0[8];
    u32 held;
    u32 unkC;
    u32 pressed;
} DebugPad;
extern DebugPad *gFieldPad;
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
extern ItemPage D_002372C0;
extern s32 *D_00237398;
extern s32 D_0023739C;
extern s32 D_002373A0[];
extern s32 D_002373E4;
extern u16 D_002397EC;
extern u8 *D_0023A368;
extern s32 D_00246834;
extern s32 D_002468A8[];

void MsgPlaySound(s32 sound);
void func_001A40E0(s32 top, s32 count, s32 page, s32 flag);
void func_001A4220(s32 page, s32 row);
void func_001A42D8(s32 page, s32 row);
void func_001C0000(s32 a, s32 b, s32 c);
void func_001C00E0(s32 a, s32 b, s32 c);
s32 func_001C8360(s32 item, s32 who, s32 mode);

void func_001A58F0(void) {
    s32 page = D_002372C0.page;
    s32 row = D_002372C0.row;
    s32 who = D_002372C0.who;
    ItemEntry *entry = (ItemEntry *)(D_00237398[(page << 8) + row] * sizeof(ItemEntry) + (u32)D_0023A368);
    s32 result;
    u16 mode;
    mode = D_002397EC;
    switch (D_002397EC) {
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
            func_001A40E0(0, 0x10, page, 3);
            func_001A4220(page, 0);
            func_001A42D8(page, 1);
            break;
        }
            if (D_002468A8[page] != 0) {
            if (gFieldPad->pressed & 0x400) {
                D_00246834 += 0x10;
                if (D_002468A8[page] >= 0x10) {
                    if (D_00246834 >= (D_002468A8[page] - 0x10)) {
                        if (D_002468A8[page] & 1) {
                            D_00246834 = (D_002468A8[page] - 0xF) & 0xFFFE;
                        } else {
                            D_00246834 = (D_002468A8[page] - 0x10) & 0xFFFE;
                        }
                    } else
                        if (D_00246834 < 0) {
                        D_00246834 = 0;
                    }
                } else {
                    D_00246834 = 0;
                }
                row = D_00246834;
                func_001A40E0(row, 0x10, page, 3);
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
                func_001A40E0(row, 0x10, page, 3);
            }
            if (row < 0) {
                row = 0;
            }
            if (row >= D_002468A8[page]) {
                row = (D_002468A8[page] - 1) + (row & 1);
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
            if (row >= D_002468A8[page]) {
                row = D_002468A8[page] - 1;
            }
            if (gFieldPad->pressed & 0xC0) {
                row ^= 1;
                if (row >= D_002468A8[page]) {
                    row = D_002468A8[page] - 1;
                }
            }
        }
            if (row >= (D_00246834 + 0x10)) {
            D_00246834 = (row - 0xE) & 0xFFFE;
            func_001A40E0(D_00246834, 0x10, page, 3);
        }
            if (row < D_00246834) {
            D_00246834 = row & 0xFFFE;
            func_001A40E0(D_00246834, 0x10, page, 3);
        }
            if (gFieldPad->pressed & 0x6F0) {
            if (row != D_002372C0.row) {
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
                data = (ItemData *) (D_0023A368 + entry->unk48);
                if (data->unk1 == 3) {
                    D_002397EC = 0x110;
                } else
                    if (entry->kind == 3) {
                    if (((data->unk1D >= 0x3F) && (data->unk1D <= 0x41)) || (data->unk1D == 0x48)) {
                        D_002397EC = 0x100;
                    } else {
                        D_002397EC = 0x120;
                    }
                } else
                    if (entry->kind == 0xD) {
                    D_002397EC = 0x130;
                } else {
                    D_002397EC = 0x100;
                }
            } else {
                MsgPlaySound(4);
            }
        } else
            if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            D_00246834 = 0;
            D_002397EC = 0xFFFF;
        }
            break;
        case 0x100:
        case 0x110:
        case 0x120:
        case 0x130:
            if (gFieldPad->pressed & 4) {
            result = func_001C8360((s16)D_00237398[(page << 8) + row], D_002373A0[who], D_002397EC);
            if (result == (-1)) {
                MsgPlaySound(4);
            } else {
                do {
                } while (0);
                MsgPlaySound(0xA);
                if (result == 0) {
                    if (D_002397EC != 0x130) {
                        func_001C00E0(0, 3, 2);
                    }
                    D_002397EC = 0;
                    row--;
                }
            }
        } else
            if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            if (D_002397EC != 0x130) {
                func_001C00E0(0, 3, 2);
            }
            D_002397EC = 0;
        } else {
            if (gFieldPad->pressed & 0x80) {
                who++;
            }
            if (gFieldPad->pressed & 0x40) {
                who--;
            }
            if (who < 0) {
                who = D_0023739C - 1;
            }
            if (who >= D_0023739C) {
                who = 0;
            }
            if ((gFieldPad->pressed & 0xC0) && (D_002397EC != 0x130)) {
                if (D_0023739C >= 2) {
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
    D_002372C0.page = page;
    D_002372C0.row = row;
    D_002372C0.who = who;
}
