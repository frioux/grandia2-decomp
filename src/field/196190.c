#include "common.h"
#include "slots.h"
#include "field_msg.h"

#define MSG_SHORT 0x20 /* codes below this are commands */
#define MSG_NEWLINE 0x1F
#define MSG_END 0x17

extern u8 gMsgWideFont;
extern u8 *gMsgBuiltBuffer;
extern u16 gMsgAutoCloseTimer;
extern u8 *gSaveData;

void MsgReset(void);
void MsgBufferAlloc(void);
s32 FontIsHalfWidth(u16 code);
void FontGlyphMargins(u16 *code, s32 *left, s32 *right);

#define Copy(to, from, size) ((*(void *(**)(void *, void *, s32)) memcpySlot)(to, from, size))
#define Fill(to, value, size) ((*(void *(**)(void *, s32, s32)) memsetSlot)(to, value, size))

/* makes a message of one or two lines out of text, and shows it */
void MsgBuildFromString(u8 *text, s32 length) {
    u16 code;
    u16 head = 0x8017;
    s16 size;
    u16 next = MSG_END;
    u8 box = 2;
    s32 left;
    s32 right;
    u8 c;
    u8 *p = text;
    s16 width = 0;
    s16 width2 = 0;
    s32 lines = 1;
    s32 widest = 0;
    s32 i;
    u32 step;

    i = 0;
    if (length > 0) {
        do {
            if (*p < 0x20) {
                if (!(width & 0xF)) {
                    width += 4;
                }
                break;
            }
            code = *p;
            if (p[1] >= 0xF0) {
                p++;
                code += *p << 8;
            }
            gMsgWideFont = FontIsHalfWidth(code);
            p++;
            FontGlyphMargins(&code, &left, &right);
            if (gMsgWideFont == 0) {
                step = left + right + 3;
                if (step >= 0x1A) {
                    step = 0x18;
                }
            } else {
                step = left + right + 3;
                if (step >= 0xE) {
                    step = 0xE;
                }
            }
            if (lines == 1) {
                width += step;
                if (*p == MSG_NEWLINE) {
                    if (!(width & 0xF)) {
                        width += 4;
                    }
                    lines = 2;
                    p++;
                }
                if (*p == MSG_END) {
                    if (!(width & 0xF)) {
                        width += 4;
                    }
                    break;
                }
            } else {
                width2 += step;
                if (*p == MSG_END) {
                    break;
                }
            }
            i++;
        } while (i < length);
    }
    widest = width;
    if (widest < width2) {
        widest = width2;
    }
    size = (lines << 13) | ((widest - 1) & 0x1FFF);
    MsgBufferAlloc();
    Fill(gMsgBuiltBuffer, 0, 0x400);
    Copy(gMsgBuiltBuffer, &head, 2);
    Copy(gMsgBuiltBuffer + 2, &size, 2);
    Copy(gMsgBuiltBuffer + 4, text, length);
    Copy(gMsgBuiltBuffer + (length + 4), &next, 2);
    Copy(gMsgBuiltBuffer + (length + 6), &box, 1);
    if (gMsgState.id == 0xFFFF || (gMsgState.id & 0xF000) == 0xE000) {
        MsgReset();
        gMsgState.script = gMsgBuiltBuffer;
        gMsgState.id = 0xEF00;
        gSaveData[0x22] |= 0x80;
        gMsgAutoCloseTimer = 60;
    }
}
