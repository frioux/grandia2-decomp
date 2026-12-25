#include "common.h"

typedef struct {
    u8 pad0[0x68];
    s8 unk68; /* set on the 0x6110 screen */
    u8 pad69[3];
} Member;

typedef struct {
    u8 pad0[0x23];
    s8 unk23; /* set on the 0x6200 screen */
} Save;

typedef struct {
    u8 pad0[0x10];
    s32 pressed;
} Pad;

extern s32 D_002372C0[];
extern s32 D_002373A0[];
extern s32 D_0023739C;
extern u16 D_002397EC;
extern Pad *D_00239834;
extern Member *D_0023A360;
extern Save *D_0023A358;

void MsgPlaySound(s32 sound);
void func_001A5888(s32 index);
void func_001BFDD0(void);
void func_001C0000(s32 a, s32 b, s32 c);

/* Cursor handling of the 0x6000 screens: picking a member, then one of the
 * party places (0x6100) or one of eight entries (0x6110, 0x6200) and storing
 * it. */
void func_001A8930(void) {
    s32 who = D_002372C0[0x90 / 4];
    s32 slot = D_002372C0[0x94 / 4];
    s32 row = D_002372C0[0x98 / 4];
    Member *m = D_0023A360;
    Save *save = D_0023A358;
    m += D_002373A0[who - 1];
    switch (D_002397EC) {
    case 0x6000:
        if (D_00239834->pressed & 0x20) {
            who++;
        }
        if (D_00239834->pressed & 0x10) {
            who--;
        }
        if (who < 0) {
            who = D_0023739C;
        }
        if (who >= D_0023739C + 1) {
            who = 0;
        }
        if (D_00239834->pressed & 0x30) {
            MsgPlaySound(1);
            if (who == 0) {
                func_001A5888(9);
            } else {
                func_001A5888(8);
            }
        }
        if (D_00239834->pressed & 4) {
            MsgPlaySound(2);
            if (who != 0) {
                D_002397EC += 0x110;
            } else {
                D_002397EC += 0x200;
            }
            func_001C0000(1, 3, 1);
        }
        if (D_00239834->pressed & 2) {
            MsgPlaySound(3);
            D_002397EC = 0xFFFF;
            func_001BFDD0();
        }
        break;
    case 0x6100:
        if (D_00239834->pressed & 4) {
            MsgPlaySound(2);
            
D_002397EC += 0x10;

        } else if (!(D_00239834->pressed & 2)) {
            if (D_00239834->pressed & 0x20) {
                slot ^= 2;
            }
            if (D_00239834->pressed & 0x10) {
                slot ^= 2;
            }
            if (D_00239834->pressed & 0x80) {
                slot ^= 1;
            }
            if (D_00239834->pressed & 0x40) {
                slot ^= 1;
            }
            if (D_00239834->pressed & 0xF0) {
                MsgPlaySound(1);
                if (slot > D_0023739C - 1) {
                    if (slot > 4) {
                        slot &= 3;
                    } else {
                        slot = D_0023739C - 1;
                    }
                }
                m = D_0023A360;
                func_001A5888(m->unk68);
            }
        } else {
            goto back;
        }
        break;
    case 0x6110:
    case 0x6200:
        if (D_00239834->pressed & 4) {
            MsgPlaySound(2);
            if (D_002397EC == 0x6110) {
                m->unk68 = row & 0xF;
                if (save->unk23 == 0) {
                    save->unk23 = 0x10;
                }
            }
            if (D_002397EC == 0x6200) {
                save->unk23 = (row & 0xF) + 0x10;
                if (row == 0) {
                    save->unk23 &= 0x2F;
                }
            }
            goto done;
        } else if (D_00239834->pressed & 2) {
        back:
            MsgPlaySound(3);
        done:
            D_002397EC &= 0xF000;
            func_001C0000(1, 2, 2);
        } else {
            if (D_00239834->pressed & 0x20) {
                row++;
            }
            if (D_00239834->pressed & 0x10) {
                row--;
            }
            if (D_00239834->pressed & 0x80) {
                row += 4;
            }
            if (D_00239834->pressed & 0x40) {
                row -= 4;
            }
            row &= 7;
            if (D_00239834->pressed & 0xF0) {
                MsgPlaySound(1);
                func_001A5888(row);
            }
        }
        break;
    }
    D_002372C0[0x90 / 4] = who;
    D_002372C0[0x94 / 4] = slot;
    D_002372C0[0x98 / 4] = row;
}
