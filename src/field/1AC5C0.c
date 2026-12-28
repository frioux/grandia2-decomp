#include "common.h"

typedef struct {
    u8 pad0[0x4C];
    s8 unk4C;
    s8 unk4D[6];
    s8 unk53[0x15];
    s8 element;
    u8 pad69[3];
} Member;

extern s32 gMenuState[];
extern s32 D_002373A0[];
extern s32 D_0023878C;
extern s32 D_002387A0[];
extern s32 D_002387D8;
extern s32 D_00238818[];
extern s32 D_00238840[];
extern s32 D_002388E4;
extern u8 gMenuTextTexList[];
extern u8 gMenuHeadingTexList[];
extern u16 gMenuPage;
extern Member *gMembers;
extern u8 *gSaveData;
extern s32 D_00238790;
extern s32 D_00246908[];

void func_0019FA00(s32 text, u8 *window, s32 line, s32 flags);
void func_0019F878(s32 text, u8 *window, s32 line, s32 flags);
void func_001A3EB8(void);
void func_001A3FE0(s32 member, s32 row);
void func_001A5318(s8 arg0, s8 arg1, s32 arg2);
void func_001A5618(s32 member, s32 index);
void func_001A5780(s32 id, s32 line, s32 kind);
void func_001A5818(s32 member, s32 arg1, s32 arg2);
void func_001A5888(s32 kind);

void func_001AC5C0(void) {
    s32 row = gMenuState[0x80 / 4];
    s32 index = gMenuState[0x84 / 4];
    s32 slot = gMenuState[0x7C / 4];
    s32 member = D_002373A0[gMenuState[0x78 / 4]];
    Member *m = gMembers;
    s32 i;

    m += member;
    switch (gMenuPage) {
    case 0x5000:
        func_0019FA00(D_0023878C, gMenuTextTexList, 0, 0x100);
        func_0019FA00(D_002387D8, gMenuTextTexList, 1, 0x100);
        func_001A5780(member, 4, m->unk4C);
        func_001A3EB8();
        break;
    case 0x5100:
        for (i = 0; i < 6; i++) {
            func_0019FA00(D_002387A0[i], gMenuTextTexList, i + 0xC, 0x40);
        }
        func_0019F878(D_00238818[1], gMenuTextTexList, 1, 0x100);
        for (i = 0; i < 3; i++) {
            func_0019FA00(D_00238840[i + 2], gMenuTextTexList, i + 0x12, 0x80);
        }
        func_001A5780(member, 4, m->unk4C);
        if (m->unk4D[slot] != 0) {
            func_001A5618(m->unk4D[slot], m->unk53[slot]);
        } else {
            func_0019FA00(D_002388E4, gMenuHeadingTexList, 0, 0x200);
        }
        break;
    case 0x5200:
        func_001A5318(m->unk4D[slot], m->unk53[slot], 2);
        func_001A3FE0(D_00246908[row], 3);
        func_001A5818(D_00246908[row], 0, 4);
        func_001A5618(D_00246908[row], index);
        break;
    }
}

void func_001AC880(void) {
    s32 who = gMenuState[36];
    Member *m = gMembers;
    u16 mode = gMenuPage;
    u8 *save = gSaveData;
    s32 element = gMenuState[38];

    m += D_002373A0[who - 1];
    switch (mode) {
    case 0x6000:
        func_0019FA00(D_00238790, &gMenuTextTexList, 0, 0x80);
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
    gMenuState[38] = element;
}
