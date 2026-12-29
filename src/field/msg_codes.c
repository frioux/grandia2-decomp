/*
 * Message codes that write into the text: colors, the cursor, items, numbers,
 * strings and the built-in words.
 */
#include "common.h"
#include "field_msg.h"
#include "slots.h"

#define NAME_SIZE 0x12
#define MSG_SHORT 0x20 /* codes below this are commands */
#define MSG_NEWLINE 0x1F
#define MSG_END 0x17
#define Copy(to, from, size) ((*(void *(**)(void *, void *, s32)) memcpySlot)(to, from, size))
#define Fill(to, value, size) ((*(void *(**)(void *, s32, s32)) memsetSlot)(to, value, size))

typedef struct {
    u8 kind;
    u8 frame;
    u16 x;
    u16 y;
    u16 time;
} MsgCursor;

/* An item record; its name comes first, padded with spaces. */
typedef struct {
    u8 name[0x50];
} Item;

typedef struct {
    u8 b[3];
} ChoiceTail;

typedef struct {
    s8 byte[3];
} Code3;

extern s8 gMsgTextColor;
extern MsgCursor gMsgArrow;
extern Item *gItemTable;
extern ChoiceTail gMsgBuiltTail;
extern u8 *gMsgBuiltBuffer; /* buffer for messages built in memory */
extern u16 gMsgAutoCloseTimer; /* frames until the message closes itself */
extern u8 *gSaveData; /* the game's save data */
extern u8 gMsgWideFont;
extern s16 gMsgBuiltinPending;
extern Code3 gMsgBuiltinStartCode;
extern Code3 gMsgBuiltinMiddleCode;

void MsgReset(void);
s32 MsgPlaySound(s32 sound); /* the definition takes an s16 and returns nothing */
void MsgBufferAlloc(void);
void MsgTextClear(s32 which);
s32 TextMeasure(u8 *text, s32 *width, s32 length); /* the definition returns nothing */
s32 FldIntToDigits(s32 value, u8 *digits, s32 size);
u8 FontIsHalfWidth(u16 code);
void FontGlyphMargins(u16 *code, s32 *left, s32 *right);

void MsgSetColor(s8 color) {
    gMsgTextColor = color;
}

void MsgCursorSet(u8 kind, u16 x, u16 y) {
    gMsgArrow.kind = kind;
    gMsgArrow.x = x;
    gMsgArrow.y = y;
    gMsgArrow.frame = 0;
    gMsgArrow.time = 0;
}

/* Builds and runs a choice of up to three items: each name quoted, without its
 * leading spaces, and the whole box as wide as the widest line. */
void MsgItemChoice(s16 item0, s16 item1, s16 item2) {
    s32 length[3];
    s32 count[3];
    u32 width[4];
    u8 text[3][0x12];
    s16 items[3];
    u8 newline = 0x1F;
    u16 head = 0x8017;
    u16 next = 0x17;
    u8 box = 2;
    ChoiceTail tail = gMsgBuiltTail;
    char label[11] = STR_0023FCE8;
    u16 size;
    s32 i;
    s32 j;
    s32 offset;
    items[0] = item0;
    items[1] = item1;
    items[2] = item2;
    text[2][0] = 0x22;
    text[1][0] = 0x22;
    length[2] = 1;
    length[1] = 1;
    length[0] = 1;
    count[2] = 1;
    count[1] = 1;
    size = 0;
    text[0][0] = 0x22;
    count[0] = 1;
    if ((gMsgState.id & 0xF000) == 0xE000) {
        MsgTextClear(2);
        gMsgState.id = 0xFFFF;
        gMsgWindow.state = 0xFF;
        gMsgAutoCloseTimer = 0;
    }
    for (i = 0; i < 3; i++) {
        if (items[i] != 0) {
            j = 0;
            if (gItemTable[items[i]].name[0] == 0x20) {
                while (((++j) < 0x12) && (gItemTable[items[i]].name[j] == 0x20)) {
                }
            }
            for (; j < 0x12; j++) {
                text[i][length[i]++] = gItemTable[items[i]].name[j];
                count[i]++;
            }
        }
    }
    if (items[0] != 0) {
        size += 0x2000;
    }
    if (items[1] != 0) {
        size += 0x2000;
    }
    if (items[2] != 0) {
        size += 0x2000;
    }
    width[3] = 0;
    width[2] = 0;
    width[1] = 0;
    width[0] = 0;
    TextMeasure(text[0], &width[0], count[0]);
    TextMeasure(text[1], &width[1], count[1]);
    TextMeasure(text[2], &width[2], count[2]);
    width[3] = width[0];
    if (width[3] < width[1]) {
        width[3] = width[1];
    }
    if (width[3] < width[2]) {
        width[3] = width[2];
    }
    TextMeasure(label, &width[3], 11);
    offset = 5;
    size |= width[3];
    MsgBufferAlloc();
    sysMemset(gMsgBuiltBuffer, 0, 0x400);
    sysMemcpy(gMsgBuiltBuffer, &head, 2);
    sysMemcpy(gMsgBuiltBuffer + 2, &size, 2);
    sysMemcpy(gMsgBuiltBuffer + 4, text[0], length[0]);
    sysMemcpy(gMsgBuiltBuffer + (length[0] + 4), label, 11);
    {
        u8 *end = gMsgBuiltBuffer + (length[0] + 15);
        length[0] += 11;
        sysMemcpy(end, &newline, 1);
    }
    if (items[1] != 0) {
        u8 *line = gMsgBuiltBuffer + 5;

        offset = 6;
        sysMemcpy(line + length[0], text[1], length[1]);
        sysMemcpy((gMsgBuiltBuffer + length[1]) + (length[0] + 5), label, 11);
        length[1] += 11;
        sysMemcpy((gMsgBuiltBuffer + length[1]) + (length[0] + 5), &newline, 1);
    }
    if (items[2] != 0) {
        sysMemcpy((gMsgBuiltBuffer + length[1]) + (length[0] + offset), text[2], length[2]);
        sysMemcpy((((gMsgBuiltBuffer + offset) + length[0]) + length[1]) + length[2], label, 11);
        length[2] += 11;
    }
    sysMemcpy((((gMsgBuiltBuffer + offset) + length[0]) + length[1]) + length[2], tail.b, 3);
    offset += 3;
    sysMemcpy((((gMsgBuiltBuffer + offset) + length[0]) + length[1]) + length[2], &next, 2);
    offset += 2;
    sysMemcpy((((gMsgBuiltBuffer + offset) + length[0]) + length[1]) + length[2], &box, 1);
    MsgReset();
    gMsgState.id = 0xC000;
    gMsgState.script = gMsgBuiltBuffer;
    gSaveData[0x22] |= 0x80; /* bit 7 of the page flags */
    gFieldPad->pressed &= ~(PAD_A | PAD_B);
    return MsgPlaySound(9);
}

/* Shows a number with a fixed text after it, as message 0xC000. */
s32 MsgShowNumber(s32 value) {
    u8 digits[16];
    u8 text[16];
    u16 head = 0x8017;
    u16 next = 0x17;
    u8 box = 2;
    ChoiceTail tail = gMsgBuiltTail;
    u8 name[12] = STR_0023FCF8;
    u16 size;
    s32 width;
    s32 length;
    s32 i;

    if ((gMsg.id & 0xF000) == 0xE000) {
        MsgTextClear(2);
        gMsg.id = MSG_NONE;
        gWin.state = WIN_CLOSED;
        gMsgAutoCloseTimer = 0;
    }
    length = FldIntToDigits(value, digits, 9);
    for (i = 0; i < length; i++) {
        text[i] = digits[i] + 0x30;
    }
    width = 0;
    TextMeasure(text, &width, length);
    TextMeasure(name, &width, 11);
    size = width | 0x2000;
    MsgBufferAlloc();
    sysMemset(gMsgBuiltBuffer, 0, 0x400);
    sysMemcpy(gMsgBuiltBuffer, &head, 2);
    sysMemcpy(gMsgBuiltBuffer + 2, &size, 2);
    sysMemcpy(gMsgBuiltBuffer + 4, text, length);
    sysMemcpy(gMsgBuiltBuffer + (length + 4), name, 12);
    length += 12;
    sysMemcpy(gMsgBuiltBuffer + (length + 4), &tail, 3);
    sysMemcpy(gMsgBuiltBuffer + (length + 7), &next, 2);
    sysMemcpy(gMsgBuiltBuffer + (length + 9), &box, 1);
    MsgReset();
    gMsg.id = 0xC000;
    gMsg.script = gMsgBuiltBuffer;
    gSaveData[0x22] |= 0x80; /* bit 7 of the page flags */
    gFieldPad->pressed &= ~(PAD_A | PAD_B);
    return MsgPlaySound(9);
}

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

/* Runs a built-in message (id 0x1FFF) with gMsgBuiltinPending (likely a sound) in it,
 * once no message sound is playing. */
void MsgRunBuiltin(void) {
    Code3 start = gMsgBuiltinStartCode;
    Code3 middle = gMsgBuiltinMiddleCode;
    u8 end;
    u8 last;
    s32 handle;

    (void)&last; /* puts `last` below `end` on the stack */
    *(s8 *)&end = -1; /* the disc loads -1, not 255 */
    last = 2;
    handle = gChannels[0].handle;
    if (handle != -1) {
        gMsgBuiltinPending = -1;
        return;
    }
    if (gMsgBuiltinPending != handle) {
        MsgBufferAlloc();
        sysMemset(gMsgBuiltBuffer, 0, 0x400);
        sysMemcpy(gMsgBuiltBuffer, &start, 3);
        sysMemcpy(gMsgBuiltBuffer + 3, &gMsgBuiltinPending, 2);
        sysMemcpy(gMsgBuiltBuffer + 5, &end, 1);
        sysMemcpy(gMsgBuiltBuffer + 6, &middle, 3);
        sysMemcpy(gMsgBuiltBuffer + 9, &gMsgBuiltinPending, 2);
        sysMemcpy(gMsgBuiltBuffer + 0xB, &end, 1);
        sysMemcpy(gMsgBuiltBuffer + 0xC, &last, 1);
        MsgReset();
        gMsg.id = 0x1FFF;
        gMsg.script = gMsgBuiltBuffer;
        gSaveData[0x22] |= 0x80; /* bit 7 of the page flags */
        gMsgBuiltinPending = handle;
    }
}
