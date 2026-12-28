#include "common.h"

typedef struct {
    u8 pad0[0x4C];
    s8 unk4C;
    s8 unk4D[6];
    s8 unk53[0x15];
    s8 element;
    u8 pad69[3];
} Member;

extern s32 D_002372C0[];
extern s32 D_002373A0[];
extern s32 D_0023878C;
extern s32 D_002387A0[];
extern s32 D_002387D8;
extern s32 D_00238818[];
extern s32 D_00238840[];
extern s32 D_002388E4;
extern u8 D_002397D8[];
extern u8 D_002397E0[];
extern u16 D_002397EC;
extern Member *D_0023A360;
extern u8 *D_0023A358;
extern s32 D_00238790;
extern s32 D_00246908[];

void TextDrawSjisProportional(s32 text, u8 *window, s32 line, s32 flags);
void TextDrawSjis(s32 text, u8 *window, s32 line, s32 flags);
void MenuDrawHelp(void);
void MenuDrawItemName(s32 member, s32 row);
void MenuDrawSetSkill(s8 arg0, s8 arg1, s32 arg2);
void MenuDrawSetSkillName(s32 member, s32 index);
void MenuDrawMemberSets(s32 id, s32 line, s32 kind);
void func_001A5818(s32 member, s32 arg1, s32 arg2);
void func_001A5888(s32 kind);

void func_001AC5C0(void) {
    s32 row = D_002372C0[0x80 / 4];
    s32 index = D_002372C0[0x84 / 4];
    s32 slot = D_002372C0[0x7C / 4];
    s32 member = D_002373A0[D_002372C0[0x78 / 4]];
    Member *m = D_0023A360;
    s32 i;

    m += member;
    switch (D_002397EC) {
    case 0x5000:
        TextDrawSjisProportional(D_0023878C, D_002397D8, 0, 0x100);
        TextDrawSjisProportional(D_002387D8, D_002397D8, 1, 0x100);
        MenuDrawMemberSets(member, 4, m->unk4C);
        MenuDrawHelp();
        break;
    case 0x5100:
        for (i = 0; i < 6; i++) {
            TextDrawSjisProportional(D_002387A0[i], D_002397D8, i + 0xC, 0x40);
        }
        TextDrawSjis(D_00238818[1], D_002397D8, 1, 0x100);
        for (i = 0; i < 3; i++) {
            TextDrawSjisProportional(D_00238840[i + 2], D_002397D8, i + 0x12, 0x80);
        }
        MenuDrawMemberSets(member, 4, m->unk4C);
        if (m->unk4D[slot] != 0) {
            MenuDrawSetSkillName(m->unk4D[slot], m->unk53[slot]);
        } else {
            TextDrawSjisProportional(D_002388E4, D_002397E0, 0, 0x200);
        }
        break;
    case 0x5200:
        MenuDrawSetSkill(m->unk4D[slot], m->unk53[slot], 2);
        MenuDrawItemName(D_00246908[row], 3);
        func_001A5818(D_00246908[row], 0, 4);
        MenuDrawSetSkillName(D_00246908[row], index);
        break;
    }
}

void func_001AC880(void) {
    s32 who = D_002372C0[36];
    Member *m = D_0023A360;
    u16 mode = D_002397EC;
    u8 *save = D_0023A358;
    s32 element = D_002372C0[38];

    m += D_002373A0[who - 1];
    switch (mode) {
    case 0x6000:
        TextDrawSjisProportional(D_00238790, &D_002397D8, 0, 0x80);
        if (who == 0) {
            func_001A5888(9);
        } else {
            func_001A5888(8);
        }
        break;
    case 0x6100:
        func_001A5888(m->element);
        break;
    case 0x6110:
        element = m->element & 0xF;
        func_001A5888(element);
        break;
    case 0x6200:
        element = save[0x23] & 0xF;
        func_001A5888(element);
        break;
    }
    D_002372C0[38] = element;
}
