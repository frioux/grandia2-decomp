#include "common.h"

typedef struct {
    u8 pad0[0x4A];
    s16 unk4A;
    u8 pad4C[0x20];
} Member;

typedef struct {
    s8 unk0;
    u8 pad1;
    u16 unk2;
} Slot;

typedef struct {
    Slot slots[6];
} Row;

extern s32 D_002372C0[];
extern s32 D_002373A0[];
extern s32 D_0023877C;
extern s32 D_002387CC;
extern s32 D_002387D0;
extern s32 D_00238800;
extern u8 D_002397D8[];
extern u16 D_002397EC;
extern Member *D_0023A360;
extern Row *D_0023A380;

void func_0019FA00(s32 text, u8 *window, s32 line, s32 flags);
void func_001A3EB8(void);
void func_001A3FE0(s16 id, s32 arg);
void func_001A4BB0(s16 id, s32 index, s32 arg, s32 member);
void func_001A4E50(s16 id, s32 index);
void func_001A4FC8(s16 id, s32 page, s32 count, s32 member);
void func_001A50D0(s8 arg0, u16 arg1);
void func_001A5180(s32 member, s32 row);

void func_001AB920(void) {
    s32 index = D_002372C0[0x1C / 4];
    s32 member = D_002373A0[D_002372C0[0x18 / 4]];
    Member *m = D_0023A360;
    Row *row = D_0023A380;

    m += member;
    row += member + 1;
    switch (D_002397EC) {
    case 0x1000:
        func_0019FA00(D_0023877C, D_002397D8, 0, 0x100);
        func_0019FA00(D_002387CC, D_002397D8, 1, 0x100);
        func_001A3EB8();
        break;
    case 0x1100:
        if (index >= 6) {
            func_001A4FC8(m->unk4A, index / 6 - 1, 3, member);
            func_001A4E50(m->unk4A, index - 6);
        } else {
            func_001A5180(member, 3);
            do {
                func_001A50D0(row->slots[index].unk0, row->slots[index].unk2);
            } while (0);
        }
        func_0019FA00(D_00238800, D_002397D8, 1, 0x100);
        func_001A3FE0(m->unk4A, 2);
        break;
    case 0x1110:
        func_0019FA00(D_002387D0, D_002397D8, 1, 0x100);
        func_001A4BB0(m->unk4A, index - 6, 2, member);
        func_001A4E50(m->unk4A, index - 6);
        break;
    case 0x1120:
        func_0019FA00(D_002387D0, D_002397D8, 1, 0x100);
        func_001A4BB0(m->unk4A, index - 6, 2, member);
        func_001A4E50(m->unk4A, index - 6);
        break;
    }
}
