#include "common.h"
#include "field_msg.h"

extern u8 D_00236DF9; /* text color */

/* Highlights the line being laid out if it is the selected choice. */
void MsgChoiceColor(void) {
    if (gWin.line >> 1 == gWin.choice) {
        D_00236DF9 = 0xEF;
    } else {
        D_00236DF9 = 0xF;
    }
}

/* What the font functions take. */
typedef struct {
    u8 *surface;
    s32 layer;
    s32 unk8[5];
    u8 *text;
} TextDraw;

extern u8 D_00236E09;    /* kind of the open box */
extern u8 *D_00236E24;   /* the byte being read */
extern u8 D_00236E8C;
extern u8 D_00236E8E;
extern u16 D_00236E96;   /* text speed, frames a step */
extern u16 D_00237292;
extern u8 D_002397C8[];

/* MsgReadChar only uses the first; the call here passes both. */
s32 MsgReadChar(u16 *c, u16 *next);
void MsgBoxTextClear();
void MsgPageCode(u8 code, u16 next);
u8 *TextDrawNextTwo(TextDraw *draw);
u8 *TextDrawPage(TextDraw *draw, s32 small);

/*
 * Lays out page text from D_00236E24 until the step is over: one character
 * and then the text timer, or all of it when fast-forwarding and in choice and
 * event boxes. Codes below 0x20 go to MsgPageCode.
 */
void MsgLayout(void) {
    TextDraw draw;
    u16 c;
    u16 next;
    s32 layer;
    s32 length;
    u16 *pc = &c;
    u16 *pn = &next;

    gWin.prevX = gWin.x;
    gWin.prevLine = gWin.line;
    gWin.hasHighlight = 0;
    layer = 2;
    if (D_00236E09 == 1) {
        layer = 0;
    }
    layer += D_00236E8C;
    do {
        length = MsgReadChar(pc, pn);
        if (c < 0x20) {
            if (c != 0x17 && c != 0x1F && c != 0x1A) {
                if (D_00237292 & 1) {
                    MsgBoxTextClear();
                }
            }
            MsgPageCode(c, next);
            D_00237292 &= ~1;
        } else {
            u8 color = D_00236DF9;

            D_00237292 |= 1;
            draw.surface = D_002397C8;
            draw.layer = layer;
            if (D_00236E8E || (gWin.flags & 0x3000)) {
                D_00236E24 -= length;
                draw.text = D_00236E24;
                D_00236E24 = TextDrawPage(&draw, 0);
            } else if ((gWin.flags & WIN_CHOICE) || (gWin.flags & WIN_EVENT)) {
                if (gWin.flags & WIN_EVENT) {
                    if (D_00236E8C) {
                        draw.layer = 2;
                    } else {
                        draw.layer = 3;
                    }
                }
                gWin.flags &= ~WIN_PAGE_DONE;
                D_00236E24 -= length;
                draw.text = D_00236E24;
                D_00236E24 = TextDrawPage(&draw, 1);
            } else {
                D_00236E24 -= length;
                draw.text = D_00236E24;
                D_00236E24 = TextDrawNextTwo(&draw);
            }
            D_00236DF9 = color;
            if (!D_00236E8E && !(gWin.flags & 0x3060)) {
                if (!(gWin.flags & WIN_TIMER)) {
                    gWin.flags |= WIN_TIMER;
                    gWin.timer = D_00236E96;
                    break;
                }
            }
        }
        if (gWin.flags & WIN_PAUSE) {
            gWin.flags &= ~WIN_PAUSE;
            break;
        }
    } while (!(gWin.flags & WIN_CLOSING));
    if (gWin.hasHighlight) {
        gWin.flags |= WIN_HIGHLIGHT;
    }
    if (c != 5 && !(gWin.flags & WIN_EVENT)) {
        D_00236E8C ^= 1;
    }
}
