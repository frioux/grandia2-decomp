/* PARKED at score 345: register allocation and instruction order differ. */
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

extern EquipPage D_002372C0;
extern s32 *D_00237398;
extern s32 D_0023739C;
extern s32 D_002373A0[];
extern s32 D_002373E4;
extern u16 D_002397EC;
extern Member *D_0023A360;
extern s32 D_00246838;
extern s32 D_002468A8[];

void MsgPlaySound(s32 sound);
void func_001A40E0(s32 top, s32 count, s32 page, s32 flag);
void func_001A4190(s32 a, s32 b);
void func_001A4300(s32 who);
void func_001A47E8(void);
void func_001A5040(s32 member, s32 value);
void func_001C0000(s32 a, s32 b, s32 c);
void func_001C00E0(s32 a, s32 b, s32 c);
void func_001C8998(Member *member, s8 slot, s16 item, s32 flag);

void func_001A6A30(void) {
    s32 who = D_002372C0.who;
    s32 slot = D_002372C0.slot;
    s32 row = D_002372C0.row;
    s32 index = D_002373A0[who];
    s32 item = D_00237398[(slot << 8) + row];
    s32 answer = D_002372C0.answer;
    Member *member = &D_0023A360[index];
    s16 worn;

    switch (D_002397EC) {
    case 0x2000:
        if (gFieldPad->pressed & 4) {
            MsgPlaySound(2);
            D_002397EC += 0x100;
            func_001C00E0(0, 3, 2);
            func_001C0000(1, 2, 1);
            func_001C0000(2, 3, 1);
        } else if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            D_002397EC = 0xFFFF;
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
            if (gFieldPad->pressed & 0xC0) {
                if (D_0023739C >= 2) {
                    MsgPlaySound(1);
                    D_002373E4 |= 0x20;
                    func_001C00E0(0, 3, 2);
                    func_001C0000(0, 2, 1);
                } else {
                    MsgPlaySound(4);
                }
            }
        }
        break;
    case 0x2100:
        if (gFieldPad->pressed & 4) {
            if (answer == 0) {
                if (D_002468A8[slot] != 0) {
                    MsgPlaySound(2);
                    row = 0;
                    D_002397EC += 0x100;
                    func_001C00E0(2, 2, 2);
                    func_001C00E0(3, 2, 1);
                    func_001C0000(4, 3, 1);
                    D_00246838 = 0;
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
                    func_001C8998(member, slot, 0, 1);
                    func_001A5040(index, 0xE);
                    func_001A4190(0, 0);
                    func_001A4300(index + 1);
                    func_001A47E8();
                } else {
                    MsgPlaySound(4);
                }
            } else {
                MsgPlaySound(4);
            }
        } else if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            D_002397EC -= 0x100;
            func_001C0000(0, 2, 1);
            func_001C00E0(1, 3, 2);
            func_001C00E0(2, 2, 2);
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
                    who = D_0023739C - 1;
                }
                if (who >= D_0023739C) {
                    who = 0;
                }
                if (gFieldPad->pressed & 0x30000) {
                    if (D_0023739C >= 2) {
                        D_002373E4 |= 0x20;
                        index = D_002373A0[who];
                        func_001A4300(index + 1);
                        func_001C00E0(1, 3, 2);
                        func_001C00E0(2, 2, 2);
                        func_001C0000(1, 2, 1);
                        func_001C0000(2, 3, 1);
                    } else {
                        MsgPlaySound(4);
                    }
                }
            }
            if (who != D_002372C0.who || slot != D_002372C0.slot) {
                MsgPlaySound(1);
                D_002373E4 |= 0x80;
            }
        }
        break;
    case 0x2200:
        if (gFieldPad->pressed & 4) {
            MsgPlaySound(2);
            func_001C8998(member, slot, item, 1);
            D_002397EC -= 0x100;
            func_001C00E0(4, 2, 2);
            func_001C00E0(3, 3, 2);
            func_001C0000(2, 3, 1);
            func_001A47E8();
        } else if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            D_002397EC -= 0x100;
            func_001C00E0(4, 2, 2);
            func_001C00E0(3, 3, 2);
            func_001C0000(2, 3, 1);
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
            if (row >= D_002468A8[slot]) {
                row = D_002468A8[slot] - 1;
            }
            if (row >= D_00246838 + 8) {
                D_00246838++;
                func_001A40E0(D_00246838, 8, slot, 0xE);
            }
            if (row < D_00246838) {
                D_00246838--;
                func_001A40E0(D_00246838, 8, slot, 0xE);
            }
            if (gFieldPad->pressed & 0x80) {
                row += 8;
                if (D_002468A8[slot] <= 8) {
                    row = 0;
                } else if (row >= D_002468A8[slot] - 8) {
                    row = D_002468A8[slot] - 8;
                }
                D_00246838 = row;
                func_001A40E0(row, 8, slot, 0xE);
            }
            if (gFieldPad->pressed & 0x40) {
                row -= 8;
                if (row < 0) {
                    row = 0;
                }
                D_00246838 = row;
                func_001A40E0(row, 8, slot, 0xE);
            }
            if (gFieldPad->pressed & 0xF0) {
                if (row != D_002372C0.row) {
                    MsgPlaySound(1);
                    D_002373E4 |= 0x80;
                } else {
                    MsgPlaySound(4);
                }
            }
        }
        break;
    }
    D_002372C0.who = who;
    D_002372C0.slot = slot;
    D_002372C0.row = row;
    D_002372C0.answer = answer;
}
