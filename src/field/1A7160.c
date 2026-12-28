#include "common.h"

typedef struct {
    u8 pad0[0x4C];
    s8 unk4C;
    u8 pad4D[0x1F];
} Member;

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

void MsgPlaySound(s32 sound);
void MenuDrawEquipment(s32 id, s32 line);
void MenuDrawMemberSets(s32 id, s32 line, s32 kind);
void func_001BFDD0(void);
void func_001C0000(s32 a, s32 b, s32 c);
void func_001C00E0(s32 a, s32 b, s32 c);

void func_001A7160(void) {
    s32 cursor = D_002372C0[0x48 / 4];
    s32 tab = D_002372C0[0x4C / 4];
    s32 id = D_002373A0[cursor];
    Member *m = D_0023A360;


    m += id;
    if (D_002397EC == 0x3000) {
        if (D_00239834->pressed & 4) {
            MsgPlaySound(2);
            D_002397EC = 0x3100;
            func_001C00E0(0, 3, 2);
            func_001C0000(1, 2, 1);
        } else if (D_00239834->pressed & 2) {
            MsgPlaySound(3);
            D_002397EC = 0xFFFF;
            func_001BFDD0();
        } else {
            if (D_00239834->pressed & 0x80) {
                cursor++;
            }
            if (D_00239834->pressed & 0x40) {
                cursor--;
            }
            if (cursor < 0) {
                cursor = D_0023739C - 1;
            }
            if (cursor >= D_0023739C) {
                cursor = 0;
            }
            if (D_00239834->pressed & 0xC0) {
                if (D_0023739C >= 2) {
                    MsgPlaySound(1);
                    func_001C00E0(0, 3, 2);
                    func_001C0000(0, 2, 1);
                } else {
                    MsgPlaySound(4);
                }
            }
        }
    } else {
        if (D_00239834->pressed & 2) {
            MsgPlaySound(3);
            D_002397EC = 0x3000;
            func_001C00E0(1, 3, 2);
            func_001C0000(0, 2, 1);
        } else {
            if (D_00239834->pressed & 0x20000) {
                cursor--;
            }
            if (D_00239834->pressed & 0x10000) {
                cursor++;
            }
            if (cursor < 0) {
                cursor = D_0023739C - 1;
            }
            if (cursor >= D_0023739C) {
                cursor = 0;
            }
            if (D_00239834->pressed & 0x30000) {
                if (D_0023739C >= 2) {
                    MsgPlaySound(1);
                    id = D_002373A0[cursor];
                    m = D_0023A360;
                    m += id;
                    if (tab == 0) {
                        MenuDrawEquipment(id, 0xE);
                    }
                    if (tab == 1) {
                        MenuDrawMemberSets(id, 0xE, m->unk4C);
                    }
                    func_001C00E0(1, 3, 2);
                    func_001C0000(1, 2, 1);
                } else {
                    MsgPlaySound(4);
                }
            }
            if (D_00239834->pressed & 0x40) {
                tab = 0;
            }
            if (D_00239834->pressed & 0x80) {
                tab = 1;
            }
            if (D_00239834->pressed & 0xC0) {
                MsgPlaySound(1);
                if (tab == 0) {
                    MenuDrawEquipment(id, 0xE);
                }
                if (tab == 1) {
                    MenuDrawMemberSets(id, 0xE, m->unk4C);
                }
            }
        }
    }
    D_002372C0[0x48 / 4] = cursor;
    D_002372C0[0x4C / 4] = tab;
}
