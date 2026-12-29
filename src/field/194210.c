#include "common.h"
#include "field_msg.h"

extern u8 gMsgTextColor; /* text color */

/* Highlights the line being laid out if it is the selected choice. */
void MsgChoiceColor(void) {
    if (gWin.line >> 1 == gWin.choice) {
        gMsgTextColor = 0xEF;
    } else {
        gMsgTextColor = 0xF;
    }
}

/* What the font functions take. */
typedef struct {
    u8 *surface;
    s32 layer;
    s32 unk8[5];
    u8 *text;
} TextDraw;

extern u8 gMsgBoxKind;    /* kind of the open box */
extern u8 *gMsgCursor;   /* the byte being read */
extern u8 gMsgTextPage;
extern u8 gMsgFastForward;
extern u16 gMsgCharDelay;   /* text speed, frames a step */
extern u16 gTextFlags;
extern u8 gTextTexList[];

/* MsgReadChar only uses the first; the call here passes both. */
s32 MsgReadChar(u16 *c, u16 *next);
void MsgBoxTextClear();
void MsgPageCode(u8 code, u16 next);
u8 *TextDrawBoxLine(TextDraw *draw);
u8 *TextDrawPage(TextDraw *draw, s32 small);

/*
 * Lays out page text from gMsgCursor until the step is over: one character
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
    if (gMsgBoxKind == 1) {
        layer = 0;
    }
    layer += gMsgTextPage;
    do {
        length = MsgReadChar(pc, pn);
        if (c < 0x20) {
            if (c != 0x17 && c != 0x1F && c != 0x1A) {
                if (gTextFlags & 1) {
                    MsgBoxTextClear();
                }
            }
            MsgPageCode(c, next);
            gTextFlags &= ~1;
        } else {
            u8 color = gMsgTextColor;

            gTextFlags |= 1;
            draw.surface = gTextTexList;
            draw.layer = layer;
            if (gMsgFastForward || (gWin.flags & 0x3000)) {
                gMsgCursor -= length;
                draw.text = gMsgCursor;
                gMsgCursor = TextDrawPage(&draw, 0);
            } else if ((gWin.flags & WIN_CHOICE) || (gWin.flags & WIN_EVENT)) {
                if (gWin.flags & WIN_EVENT) {
                    if (gMsgTextPage) {
                        draw.layer = 2;
                    } else {
                        draw.layer = 3;
                    }
                }
                gWin.flags &= ~WIN_PAGE_DONE;
                gMsgCursor -= length;
                draw.text = gMsgCursor;
                gMsgCursor = TextDrawPage(&draw, 1);
            } else {
                gMsgCursor -= length;
                draw.text = gMsgCursor;
                gMsgCursor = TextDrawBoxLine(&draw);
            }
            gMsgTextColor = color;
            if (!gMsgFastForward && !(gWin.flags & 0x3060)) {
                if (!(gWin.flags & WIN_TIMER)) {
                    gWin.flags |= WIN_TIMER;
                    gWin.timer = gMsgCharDelay;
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
        gMsgTextPage ^= 1;
    }
}
