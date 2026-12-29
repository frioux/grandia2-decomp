#include "common.h"
#include "field_pad.h"

typedef struct {
    u8 pad0[0x68];
    s8 unk68; /* set on the 0x6110 screen */
    u8 pad69[3];
} Member;

typedef struct {
    u8 pad0[0x23];
    s8 unk23; /* set on the 0x6200 screen */
} Save;

extern s32 gMenuState[];
extern s32 gMenuMembers[];
extern s32 gMenuMemberCount;
extern u16 gMenuPage;
extern Member *gMembers;
extern Save *gSaveData;

void MsgPlaySound(s32 sound);
void MenuDrawTacticHelp(s32 index);
void MenuMovingWindowsClear(void);
void MenuWindowSlide(s32 a, s32 b, s32 c);

/* Cursor handling of the 0x6000 screens: picking a member, then one of the
 * party places (0x6100) or one of eight entries (0x6110, 0x6200) and storing
 * it. */
void MenuTacticsPageInput(void) {
    s32 who = gMenuState[0x90 / 4];
    s32 slot = gMenuState[0x94 / 4];
    s32 row = gMenuState[0x98 / 4];
    Member *m = gMembers;
    Save *save = gSaveData;
    m += gMenuMembers[who - 1];
    switch (gMenuPage) {
    case 0x6000:
        if (gFieldPad->pressed & 0x20) {
            who++;
        }
        if (gFieldPad->pressed & 0x10) {
            who--;
        }
        if (who < 0) {
            who = gMenuMemberCount;
        }
        if (who >= gMenuMemberCount + 1) {
            who = 0;
        }
        if (gFieldPad->pressed & 0x30) {
            MsgPlaySound(1);
            if (who == 0) {
                MenuDrawTacticHelp(9);
            } else {
                MenuDrawTacticHelp(8);
            }
        }
        if (gFieldPad->pressed & 4) {
            MsgPlaySound(2);
            if (who != 0) {
                gMenuPage += 0x110;
            } else {
                gMenuPage += 0x200;
            }
            MenuWindowSlide(1, 3, 1);
        }
        if (gFieldPad->pressed & 2) {
            MsgPlaySound(3);
            gMenuPage = 0xFFFF;
            MenuMovingWindowsClear();
        }
        break;
    case 0x6100:
        if (gFieldPad->pressed & 4) {
            MsgPlaySound(2);
            
gMenuPage += 0x10;

        } else if (!(gFieldPad->pressed & 2)) {
            if (gFieldPad->pressed & 0x20) {
                slot ^= 2;
            }
            if (gFieldPad->pressed & 0x10) {
                slot ^= 2;
            }
            if (gFieldPad->pressed & 0x80) {
                slot ^= 1;
            }
            if (gFieldPad->pressed & 0x40) {
                slot ^= 1;
            }
            if (gFieldPad->pressed & 0xF0) {
                MsgPlaySound(1);
                if (slot > gMenuMemberCount - 1) {
                    if (slot > 4) {
                        slot &= 3;
                    } else {
                        slot = gMenuMemberCount - 1;
                    }
                }
                m = gMembers;
                MenuDrawTacticHelp(m->unk68);
            }
        } else {
            goto back;
        }
        break;
    case 0x6110:
    case 0x6200:
        if (gFieldPad->pressed & 4) {
            MsgPlaySound(2);
            if (gMenuPage == 0x6110) {
                m->unk68 = row & 0xF;
                if (save->unk23 == 0) {
                    save->unk23 = 0x10;
                }
            }
            if (gMenuPage == 0x6200) {
                save->unk23 = (row & 0xF) + 0x10;
                if (row == 0) {
                    save->unk23 &= 0x2F;
                }
            }
            goto done;
        } else if (gFieldPad->pressed & 2) {
        back:
            MsgPlaySound(3);
        done:
            gMenuPage &= 0xF000;
            MenuWindowSlide(1, 2, 2);
        } else {
            if (gFieldPad->pressed & 0x20) {
                row++;
            }
            if (gFieldPad->pressed & 0x10) {
                row--;
            }
            if (gFieldPad->pressed & 0x80) {
                row += 4;
            }
            if (gFieldPad->pressed & 0x40) {
                row -= 4;
            }
            row &= 7;
            if (gFieldPad->pressed & 0xF0) {
                MsgPlaySound(1);
                MenuDrawTacticHelp(row);
            }
        }
        break;
    }
    gMenuState[0x90 / 4] = who;
    gMenuState[0x94 / 4] = slot;
    gMenuState[0x98 / 4] = row;
}
