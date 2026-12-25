#include "common.h"
#include "field_msg.h"

extern u8 *D_00236E20;   /* buffer for messages built in memory */
extern u16 D_00236EA4;   /* frames until the message closes itself */
extern u8 *D_0023A358;   /* the game's save data */
extern FieldPad *D_00239834;

typedef struct {
    u8 c[3];
} Tail;

extern Tail D_0023FCE0; /* shared with func_00195828 */

void MsgReset(void);
void MsgPlaySound(s32 sound);
void func_00191D90(void);
void func_001956E8(s32);
void func_0019EC30(u8 *text, s32 *width, s32 length);
s32 func_001B7058(s32 value, u8 *digits, s32 size);

/*
 * Shows a number with a fixed text after it, as message 0xC000.
 *
 * PARKED at 91.7% (same size, 820 bytes). Differs only in registers: the three
 * spilled addresses (&tail, &next, &box) sit in another order at 0x4C..0x54,
 * size is built in v0 instead of v1, and v0/v1/a0 are swapped around the final
 * gMsg stores; the 0xE000 block uses a1/v1 the other way round.
 */
void func_00195E58(s32 value) {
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
        D_00236EA4 = 0;
    }
    length = func_001B7058(value, digits, 9);
    for (i = 0; i < length; i++) {
        text[i] = digits[i] + 0x30;
    }
    width = 0;
    func_0019EC30(text, &width, length);
    func_0019EC30(name, &width, 11);
    size = width | 0x2000;
    func_00191D90();
    sysMemset(D_00236E20, 0, 0x400);
    sysMemcpy(D_00236E20, &head, 2);
    sysMemcpy(D_00236E20 + 2, &size, 2);
    sysMemcpy(D_00236E20 + 4, text, length);
    sysMemcpy(D_00236E20 + (length + 4), name, 12);
    length += 12;
    sysMemcpy(D_00236E20 + (length + 4), &tail, 3);
    sysMemcpy(D_00236E20 + (length + 7), &next, 2);
    sysMemcpy(D_00236E20 + (length + 9), &box, 1);
    MsgReset();
    gMsg.script = D_00236E20;
    gMsg.id = 0xC000;
    D_0023A358[0x22] |= 0x80;
    D_00239834->pressed &= 0xFFFFFFF9;
    MsgPlaySound(9);
}
