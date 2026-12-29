#include "common.h"

typedef struct {
    u8 pad0[0x10];
    u32 pressed;
} Pad;

typedef struct {
    u16 buttons;     /* buttons a script has turned off */
    u16 directions;
    u16 screen;
    s8 slot[4];      /* the rows a script allows */
    s8 row[4];
} Allowed;

extern Pad *gFieldPad;
extern u8 D_00236CD1;
extern u8 gMsgWindow;
extern Allowed D_00236DB8;
extern s32 gMenuState[][6]; /* the cursor rows of each screen */
extern s32 D_00237944;
extern u16 gMenuPage;
extern s8 D_002425C8[];

s32 EvtScnrFlagGet(s32 flag);
void EvtScnrFlagSet(s32 flag, s32 value);

/* Removes from this frame's buttons those that the running script does not
 * allow, and forgets the script's marks once the allowed one is used. */
void MenuTutorialFilterInput(void) {
    u32 buttons = gFieldPad->pressed;
    s32 i;

    if (buttons & 0x606) {
        gFieldPad->pressed = buttons & 0x606;
        if (buttons & 4) {
            gFieldPad->pressed = buttons & 4;
        } else if (buttons & 2) {
            gFieldPad->pressed = buttons & 2;
        } else if (buttons & 0x200) {
            gFieldPad->pressed = buttons & 0x200;
        } else if (buttons & 0x400) {
            gFieldPad->pressed = buttons & 0x400;
        }
    } else if (buttons & 0x30000) {
        if (buttons & 0x20000) {
            gFieldPad->pressed = buttons & 0x20000;
        } else if (buttons & 0x400) {
            gFieldPad->pressed = buttons & 0x400;
        }
    } else {
        gFieldPad->pressed = buttons & 0xF0;
    }
    if (EvtScnrFlagGet(0x8DF) != 0 && gFieldPad->pressed != 0) {
        gFieldPad->pressed &= ~2;
        EvtScnrFlagSet(0x8DB, 0);
        EvtScnrFlagSet(0x8DA, 0);
        if (gMsgWindow == 1 || (D_00236CD1 & 4)) {
            gFieldPad->pressed = 0;
            return;
        }
        if (EvtScnrFlagGet(0x8DE) != 0) {
            s32 mask;

            EvtScnrFlagSet(0x8DB, 0);
            mask = D_00236DB8.buttons | ((D_00236DB8.directions & 0xF) << 8) | ((D_00236DB8.directions & 0xF0) << 0xC);
            if (gFieldPad->pressed & mask) {
                gFieldPad->pressed &= ~mask;
                EvtScnrFlagSet(0x8DB, 1);
            }
        }
        if (EvtScnrFlagGet(0x8DD) != 0 && (gFieldPad->pressed & 4)) {
            if (D_00236DB8.screen == gMenuPage) {
                if (D_00236DB8.screen == 0xFFFF) {
                    if (D_00236DB8.row[0] == D_002425C8[D_00237944]) {
                        EvtScnrFlagSet(0x8DA, 1);
                        gFieldPad->pressed &= 4;
                    } else {
                        EvtScnrFlagSet(0x8DB, 1);
                        EvtScnrFlagSet(0x8DA, 0);
                    }
                } else {
                    for (i = 0; i < 4; i++) {
                        if (D_00236DB8.slot[i] != -1) {
                            if (gMenuState[D_00236DB8.screen >> 12][D_00236DB8.slot[i]] == D_00236DB8.row[i]) {
                                EvtScnrFlagSet(0x8DA, 1);
                            } else {
                                EvtScnrFlagSet(0x8DB, 1);
                                EvtScnrFlagSet(0x8DA, 0);
                                break;
                            }
                        }
                    }
                }
            } else {
                EvtScnrFlagSet(0x8DB, 1);
                EvtScnrFlagSet(0x8DA, 0);
            }
        }
        if (EvtScnrFlagGet(0x8DB) != 0) {
            gFieldPad->pressed &= ~4;
        }
        if (EvtScnrFlagGet(0x8DA) != 0) {
            for (i = 0; i < 4; i++) {
                D_00236DB8.slot[i] = -1;
                D_00236DB8.row[i] = -1;
            }
            EvtScnrFlagSet(0x8DD, 0);
        }
    }
}
