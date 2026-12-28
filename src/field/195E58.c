#include "common.h"
#include "field_msg.h"
#include "field_pad.h"

extern u8 *gMsgBuiltBuffer;   /* buffer for messages built in memory */
extern u16 gMsgAutoCloseTimer;   /* frames until the message closes itself */
extern u8 *gSaveData;   /* the game's save data */

typedef struct {
    u8 c[3];
} Tail;

extern Tail D_0023FCE0; /* shared with func_00195828 */

void MsgReset(void);
s32 MsgPlaySound(s32 sound);
void func_00191D90(void);
void func_001956E8(s32);
/* Declared as returning a value here: the call was compiled that way. */
s32 func_0019EC30(u8 *text, s32 *width, s32 length);
s32 FldIntToDigits(s32 value, u8 *digits, s32 size);

/* Shows a number with a fixed text after it, as message 0xC000. */
s32 MsgShowNumber(s32 value) {
    u8 digits[16];
    u8 text[16];
    u16 head = 0x8017;
    u16 next = 0x17;
    u8 box = 2;
    Tail tail = D_0023FCE0;
    u8 name[12] = STR_0023FCF8;
    u16 size;
    s32 width;
    s32 length;
    s32 i;

    if ((gMsg.id & 0xF000) == 0xE000) {
        func_001956E8(2);
        gMsg.id = MSG_NONE;
        gWin.state = WIN_CLOSED;
        gMsgAutoCloseTimer = 0;
    }
    length = FldIntToDigits(value, digits, 9);
    for (i = 0; i < length; i++) {
        text[i] = digits[i] + 0x30;
    }
    width = 0;
    func_0019EC30(text, &width, length);
    func_0019EC30(name, &width, 11);
    size = width | 0x2000;
    func_00191D90();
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
    gSaveData[0x22] |= 0x80;
    gFieldPad->pressed &= 0xFFFFFFF9;
    return MsgPlaySound(9);
}
