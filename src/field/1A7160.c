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
void MenuMovingWindowsClear(void);
void MenuWindowSlide(s32 a, s32 b, s32 c);
void MenuWindowPlaceOffside(s32 a, s32 b, s32 c);

void MenuStatusPageInput(void) {
    s32 cursor = gMenuState[0x48 / 4];
    s32 tab = gMenuState[0x4C / 4];
    s32 id = gMenuMembers[cursor];
    Member *m = gMembers;

    m += id;
    if (gMenuPage == 0x3000) {
        if (gFieldPad->pressed & PAD_A) {
            MsgPlaySound(2);
            gMenuPage = 0x3100;
            MenuWindowPlaceOffside(0, 3, 2);
            MenuWindowSlide(1, 2, 1);
        } else if (gFieldPad->pressed & PAD_B) {
            MsgPlaySound(3);
            gMenuPage = 0xFFFF;
            MenuMovingWindowsClear();
        } else {
            if (gFieldPad->pressed & PAD_RIGHT) {
                cursor++;
            }
            if (gFieldPad->pressed & PAD_LEFT) {
                cursor--;
            }
            if (cursor < 0) {
                cursor = gMenuMemberCount - 1;
            }
            if (cursor >= gMenuMemberCount) {
                cursor = 0;
            }
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                if (gMenuMemberCount >= 2) {
                    MsgPlaySound(1);
                    MenuWindowPlaceOffside(0, 3, 2);
                    MenuWindowSlide(0, 2, 1);
                } else {
                    MsgPlaySound(4);
                }
            }
        }
    } else {
        if (gFieldPad->pressed & PAD_B) {
            MsgPlaySound(3);
            gMenuPage = 0x3000;
            MenuWindowPlaceOffside(1, 3, 2);
            MenuWindowSlide(0, 2, 1);
        } else {
            if (gFieldPad->pressed & PAD_TRIGGER_L) {
                cursor--;
            }
            if (gFieldPad->pressed & PAD_TRIGGER_R) {
                cursor++;
            }
            if (cursor < 0) {
                cursor = gMenuMemberCount - 1;
            }
            if (cursor >= gMenuMemberCount) {
                cursor = 0;
            }
            if (gFieldPad->pressed & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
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
                    MenuWindowPlaceOffside(1, 3, 2);
                    MenuWindowSlide(1, 2, 1);
                } else {
                    MsgPlaySound(4);
                }
            }
            if (gFieldPad->pressed & PAD_LEFT) {
                tab = 0;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                tab = 1;
            }
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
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
