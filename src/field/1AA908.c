#include "common.h"
#include "field_menu.h"
#include "field_pad.h"

#define PAD_BUTTONS (PAD_A | PAD_B | PAD_X | PAD_Y)
#define PAD_DIRECTIONS (PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT)

typedef struct {
    u16 buttons;     /* buttons a script has turned off */
    u16 directions;
    u16 screen;
    s8 slot[4];      /* the rows a script allows */
    s8 row[4];
} Allowed;

extern u8 gMsgBoxFlags;
extern u8 gMsgWindow;
extern Allowed gMenuTutorialAllowed;
extern s32 gMenuState[][6]; /* the cursor rows of each screen */
extern u16 gMenuPage;

s32 EvtScnrFlagGet(s32 flag);
void EvtScnrFlagSet(s32 flag, s32 value);

/* Removes from this frame's buttons those that the running script does not
 * allow, and forgets the script's marks once the allowed one is used. */
void MenuTutorialFilterInput(void) {
    u32 buttons = gFieldPad->pressed;
    s32 i;

    if (buttons & PAD_BUTTONS) {
        gFieldPad->pressed = buttons & PAD_BUTTONS;
        if (buttons & PAD_A) {
            gFieldPad->pressed = buttons & PAD_A;
        } else if (buttons & PAD_B) {
            gFieldPad->pressed = buttons & PAD_B;
        } else if (buttons & PAD_Y) {
            gFieldPad->pressed = buttons & PAD_Y;
        } else if (buttons & PAD_X) {
            gFieldPad->pressed = buttons & PAD_X;
        }
    } else if (buttons & (PAD_TRIGGER_R | PAD_TRIGGER_L)) {
        if (buttons & PAD_TRIGGER_L) {
            gFieldPad->pressed = buttons & PAD_TRIGGER_L;
        } else if (buttons & PAD_X) {
            gFieldPad->pressed = buttons & PAD_X;
        }
    } else {
        gFieldPad->pressed = buttons & PAD_DIRECTIONS;
    }
    if (EvtScnrFlagGet(0x8DF) != 0 && gFieldPad->pressed != 0) {
        gFieldPad->pressed &= ~PAD_B;
        EvtScnrFlagSet(0x8DB, 0);
        EvtScnrFlagSet(0x8DA, 0);
        if (gMsgWindow == 1 || (gMsgBoxFlags & 4)) {
            gFieldPad->pressed = 0;
            return;
        }
        if (EvtScnrFlagGet(0x8DE) != 0) {
            s32 mask;

            EvtScnrFlagSet(0x8DB, 0);
            mask = gMenuTutorialAllowed.buttons | ((gMenuTutorialAllowed.directions & 0xF) << 8) | ((gMenuTutorialAllowed.directions & 0xF0) << 0xC);
            if (gFieldPad->pressed & mask) {
                gFieldPad->pressed &= ~mask;
                EvtScnrFlagSet(0x8DB, 1);
            }
        }
        if (EvtScnrFlagGet(0x8DD) != 0 && (gFieldPad->pressed & PAD_A)) {
            if (gMenuTutorialAllowed.screen == gMenuPage) {
                if (gMenuTutorialAllowed.screen == 0xFFFF) {
                    if (gMenuTutorialAllowed.row[0] == gMenuWheelPages[gMenuWheel.choice]) {
                        EvtScnrFlagSet(0x8DA, 1);
                        gFieldPad->pressed &= PAD_A;
                    } else {
                        EvtScnrFlagSet(0x8DB, 1);
                        EvtScnrFlagSet(0x8DA, 0);
                    }
                } else {
                    for (i = 0; i < 4; i++) {
                        if (gMenuTutorialAllowed.slot[i] != -1) {
                            if (gMenuState[gMenuTutorialAllowed.screen >> 12][gMenuTutorialAllowed.slot[i]] == gMenuTutorialAllowed.row[i]) {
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
            gFieldPad->pressed &= ~PAD_A;
        }
        if (EvtScnrFlagGet(0x8DA) != 0) {
            for (i = 0; i < 4; i++) {
                gMenuTutorialAllowed.slot[i] = -1;
                gMenuTutorialAllowed.row[i] = -1;
            }
            EvtScnrFlagSet(0x8DD, 0);
        }
    }
}
