/* PARKED at score 1457: 1830: the item menu screen; same length; which saved registers hold the slot pointer and the 0x4100 constant, and the order of the loads at entry, differ */
#include "common.h"

typedef struct {
    u8 pad0[0x10];
    s32 pressed;
} Pad;

typedef struct {
    s8 used;
    u8 unk1;
    u16 flag;
} ItemSlot;

extern s32 D_002372C0[];
extern s32 D_002373A0[];
extern s32 D_0023739C;
extern u32 D_002373E4;
extern u16 D_002397EC;
extern Pad *gFieldPad;
extern u8 *D_0023A380;
extern s32 D_002467FC;
extern s32 D_00246900;
extern s32 D_00246A70;
extern s32 D_002468C0[];
extern s32 D_00246908[];

void MsgPlaySound(s32 sound);
s32 ScriptVarCompare(s32 width, s32 op, s32 var, s32 value);
void func_001A4E50(s32 id, s32 line);
void MenuDrawSlotColumn(s32 id, s32 page, s32 a, s32 b);
void MenuDrawSkills(s32 id, s32 a);
void func_001A5818(s32 id, s32 a, s32 b);
void func_001C0000(s32 a, s32 b, s32 c);
void func_001C00E0(s32 a, s32 b, s32 c);
s32 func_001C9C00(s16 id, s16 line);
s32 func_001C9D80(s16 id, s16 line);
s32 func_001C9F40(s16 id, s16 line);

void func_001A7450(void) {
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

    line = D_002372C0[0x19];
    other = D_002372C0[0x1A];
    third = D_002372C0[0x1C];
    line3 = D_002372C0[0x1D];
    line2 = D_002372C0[0x1B];
    oldLine3 = line3;
    oldOther = other;
    oldThird = third;
    member = D_002372C0[0x18];
    id = D_002373A0[member];
    slots = (ItemSlot *)(D_0023A380 + (id * 0x18 + 0x18));

    switch (D_002397EC) {
    case 0x4000:
        if (gFieldPad->pressed & 4) {
            do {
            } while (0);
            line = 0;
            MsgPlaySound(2);
            do {
            } while (0);
            D_002397EC += 0x10;
            func_001C0000(0, 2, 1);
            func_001C0000(1, 3, 1);
        } else if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            D_002397EC = 0xFFFF;
        } else {
            if (gFieldPad->pressed & 0x40) {
                member--;
            }
            if (gFieldPad->pressed & 0x80) {
                member++;
            }
            if (gFieldPad->pressed & 0x10000) {
                D_002397EC = 0x4200;
            }
            if (gFieldPad->pressed & 0x20000) {
                D_002397EC = 0x4100;
            }
            if (gFieldPad->pressed & 0x300C0) {
                MsgPlaySound(1);
            }
            if (member < 0) {
                member = D_0023739C - 1;
            }
            if (member >= D_0023739C) {
                member = 0;
            }
        }
        break;
    case 0x4010:
        if (gFieldPad->pressed & 4) {
            if (func_001C9F40(id, line) == 1) {
                MsgPlaySound(0xD);
                MenuDrawSkills(id, 4);
                D_002467FC = 0;
                D_002373E4 |= 2;
            } else {
                MsgPlaySound(4);
            }
        } else if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            D_002397EC -= 0x10;
            func_001C00E0(0, 3, 2);
            func_001C00E0(1, 2, 2);
            D_002373E4 &= ~2;
        } else {
            s32 count;
            s32 i;

            if (gFieldPad->pressed & 0x30000) {
                D_002373E4 &= ~2;
            }
            if (gFieldPad->pressed & 0x10000) {
                member++;
            }
            if (gFieldPad->pressed & 0x20000) {
                member--;
            }
            if (member < 0) {
                member = D_0023739C - 1;
            }
            if (member >= D_0023739C) {
                member = 0;
            }
            if (gFieldPad->pressed & 0x30000) {
                if (D_0023739C >= 2) {
                    MsgPlaySound(1);
                    id = D_002373A0[member];
                    slots = (ItemSlot *)(D_0023A380 + (id * 0x18 + 0x18));
                    do {
                    } while (0);
                    func_001C00E0(0, 3, 2);
                    func_001C00E0(1, 2, 2);
                    func_001C0000(0, 2, 1);
                    func_001C0000(1, 3, 1);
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
                D_002373E4 |= 0x80;
            } else if (gFieldPad->pressed & 0x30000) {
                if (D_0023739C >= 2) {
                    D_002373E4 |= 8;
                }
            }
        }
        D_002467FC++;
        if ((D_002373E4 & 2) && D_002467FC >= 0x10) {
            D_002373E4 &= ~2;
        }
        break;
    case 0x4100:
        if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            D_002397EC = 0xFFFF;
        } else if (gFieldPad->pressed & 0x30000) {
            MsgPlaySound(1);
            if (gFieldPad->pressed & 0x10000) {
                D_002397EC = 0x4000;
            }
            if (gFieldPad->pressed & 0x20000) {
                D_002397EC = 0x4200;
            }
        } else if (D_00246A70 != 0) {
            if (gFieldPad->pressed & 4) {
                MsgPlaySound(2);
                D_002397EC += 0x10;
                func_001C0000(1, 3, 1);
                func_001C0000(2, 2, 1);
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
                    other = D_00246A70 - 1;
                }
                if (other >= D_00246A70) {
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
            if (func_001C9D80(D_00246908[other], line2) == 1) {
                MsgPlaySound(0xD);
                func_001A5818(D_00246908[other], 0, 4);
            } else {
                MsgPlaySound(4);
            }
        } else if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            D_002397EC -= 0x10;
            func_001C00E0(1, 2, 2);
            func_001C00E0(2, 3, 2);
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
                D_002373E4 |= 0x80;
            }
            if (gFieldPad->pressed & 0x10000) {
                other++;
            }
            if (gFieldPad->pressed & 0x20000) {
                other--;
            }
            if (other < 0) {
                other = D_00246A70 - 1;
            }
            if (other >= D_00246A70) {
                other = 0;
            }
            if (gFieldPad->pressed & 0x30000) {
                if (oldOther != other) {
                    MsgPlaySound(1);
                    D_002373E4 |= 8;
                    func_001C00E0(1, 2, 2);
                    func_001C00E0(2, 3, 2);
                    func_001C0000(1, 3, 1);
                    func_001C0000(2, 2, 1);
                } else {
                    MsgPlaySound(4);
                }
            }
        }
        break;
    case 0x4200:
        if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            D_002397EC = 0xFFFF;
        } else if (gFieldPad->pressed & 0x30000) {
            MsgPlaySound(1);
            if (gFieldPad->pressed & 0x10000) {
                D_002397EC = 0x4100;
            }
            if (gFieldPad->pressed & 0x20000) {
                D_002397EC = 0x4000;
            }
        } else if (D_00246900 != 0) {
            if (gFieldPad->pressed & 4) {
                MsgPlaySound(2);
                D_002397EC += 0x10;
                func_001C0000(1, 3, 1);
                func_001C0000(2, 2, 1);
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
                third = D_00246900 - 1;
            }
            if (third >= D_00246900) {
                third = 0;
            }
        }
        break;
    case 0x4210:
        if (gFieldPad->pressed & 4) {
            if (func_001C9C00(D_002468C0[third], line3) == 1) {
                MsgPlaySound(0xD);
                MenuDrawSlotColumn(D_002468C0[third], line3 / 6, 4, -1);
            } else {
                MsgPlaySound(4);
            }
        } else if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            D_002397EC -= 0x10;
            func_001C00E0(1, 2, 2);
            func_001C00E0(2, 3, 2);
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
                    MenuDrawSlotColumn(D_002468C0[third], line3 / 6, 4, -1);
                    func_001A4E50(D_002468C0[third], line3);
                }
            } else if (gFieldPad->pressed & 0x80) {
                if ((line3 / 6) * 6 + 6 < 0x12) {
                    line3 += 6;
                    MenuDrawSlotColumn(D_002468C0[third], line3 / 6, 4, -1);
                    func_001A4E50(D_002468C0[third], line3);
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
                D_002373E4 |= 0x80;
            }
            if (gFieldPad->pressed & 0x10000) {
                third++;
            }
            if (gFieldPad->pressed & 0x20000) {
                third--;
            }
            if (third < 0) {
                third = D_00246900 - 1;
            }
            if (third >= D_00246900) {
                third = 0;
            }
            if (gFieldPad->pressed & 0x30000) {
                if (oldThird != third) {
                    MsgPlaySound(1);
                    D_002373E4 |= 8;
                    func_001C00E0(1, 2, 2);
                    func_001C00E0(2, 3, 2);
                    func_001C0000(1, 3, 1);
                    func_001C0000(2, 2, 1);
                } else {
                    MsgPlaySound(4);
                }
            }
        }
        break;
    }
    if ((D_002397EC == 0x4000 || D_002397EC == 0x4100 || D_002397EC == 0x4200) && (gFieldPad->pressed & 0x30000)) {
        third = 0;
        other = 0;
        member = 0;
    }
    D_002372C0[0x18] = member;
    D_002372C0[0x19] = line;
    D_002372C0[0x1A] = other;
    D_002372C0[0x1B] = line2;
    D_002372C0[0x1C] = third;
    D_002372C0[0x1D] = line3;
}
