#include "common.h"
#include "field_pad.h"

typedef struct {
    u8 pad0[0x4C];
    s8 unk4C;
    u8 pad4D[0x1F];
} Member;

extern s32 gMenuState[];
extern s32 gMenuMembers[];
extern s32 gMenuMemberCount;
extern u16 gMenuPage;
extern Member *gMembers;

void MsgPlaySound(s32 sound);
void MenuDrawEquipment(s32 id, s32 line);
void MenuDrawMemberSets(s32 id, s32 line, s32 kind);
void func_001BFDD0(void);
void func_001C0000(s32 a, s32 b, s32 c);
void func_001C00E0(s32 a, s32 b, s32 c);

void func_001A7160(void) {
    s32 cursor = gMenuState[0x48 / 4];
    s32 tab = gMenuState[0x4C / 4];
    s32 id = gMenuMembers[cursor];
    Member *m = gMembers;

    m += id;
    if (gMenuPage == 0x3000) {
        if (gFieldPad->pressed & 4) {
            MsgPlaySound(2);
            gMenuPage = 0x3100;
            func_001C00E0(0, 3, 2);
            func_001C0000(1, 2, 1);
        } else if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            gMenuPage = 0xFFFF;
            func_001BFDD0();
        } else {
            if (gFieldPad->pressed & 0x80) {
                cursor++;
            }
            if (gFieldPad->pressed & 0x40) {
                cursor--;
            }
            if (cursor < 0) {
                cursor = gMenuMemberCount - 1;
            }
            if (cursor >= gMenuMemberCount) {
                cursor = 0;
            }
            if (gFieldPad->pressed & 0xC0) {
                if (gMenuMemberCount >= 2) {
                    MsgPlaySound(1);
                    func_001C00E0(0, 3, 2);
                    func_001C0000(0, 2, 1);
                } else {
                    MsgPlaySound(4);
                }
            }
        }
    } else {
        if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            gMenuPage = 0x3000;
            func_001C00E0(1, 3, 2);
            func_001C0000(0, 2, 1);
        } else {
            if (gFieldPad->pressed & 0x20000) {
                cursor--;
            }
            if (gFieldPad->pressed & 0x10000) {
                cursor++;
            }
            if (cursor < 0) {
                cursor = gMenuMemberCount - 1;
            }
            if (cursor >= gMenuMemberCount) {
                cursor = 0;
            }
            if (gFieldPad->pressed & 0x30000) {
                if (gMenuMemberCount >= 2) {
                    MsgPlaySound(1);
                    id = gMenuMembers[cursor];
                    m = gMembers;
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
            if (gFieldPad->pressed & 0x40) {
                tab = 0;
            }
            if (gFieldPad->pressed & 0x80) {
                tab = 1;
            }
            if (gFieldPad->pressed & 0xC0) {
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
    gMenuState[0x48 / 4] = cursor;
    gMenuState[0x4C / 4] = tab;
}
