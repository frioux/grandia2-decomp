/* PARKED: close; registers in the measuring loop and the order the final
 * size is put together differ. */
#include "field_msg.h"

extern u8 D_00236DF8;  /* the text is single byte */
extern u8 *D_00236E20; /* buffer for messages built in memory */
extern u16 D_00236EA4; /* frames until the message closes itself */
extern u8 *D_0023A358; /* the game's save data */

void MsgReset(void);
void func_00191D90(s32 size);
s32 func_0019EBB8(u16 code);
void func_0019EBC8(u16 *code, s32 *left, s32 *right);

void func_00196190(u8 *text, s32 length) {
    u16 code;
    u16 head = 0x8017;
    u16 size;
    u16 next = 0x17;
    u8 box = 2;
    s16 width;
    s16 width2;
    s32 lines;
    s32 left;
    s32 right;
    u32 step;
    s32 i;
    u8 *p;
    u8 c;
    s16 top;
    width = 0;
    width2 = 0;
    p = text;
    lines = 1;
    i = 0;
    if (length > 0) {
        do {
            if (c >= 0x20) {
                code = p[0];
                if (p[1] >= 0xF0) {
                    p++;
                    code += (*p) << 8;
                }
                D_00236DF8 = func_0019EBB8(code);
                p++;
                func_0019EBC8(&code, &left, &right);
                if (D_00236DF8 == 0) {
                    step = (left + right) + 3;
                    if (step >= 0x1A) {
                        step = 0x18;
                    }
                } else {
                    step = (left + right) + 3;
                    if (step >= 0xE) {
                        step = 0xE;
                    }
                }
                if (lines == 1) {
                    width += step;
                    c = *p;
                    do {
                    }
                    while (0);
                    if (c == 0x1F) {
                        if (!(width & 0xF)) {
                            width += 4;
                        }
                        lines = 2;
                        c = *p;
                        p++;
                    }
                    if (c == 0x17) {
                        if (!(width & 0xF)) {
                            width += 4;
                        }
                        break;
                    }
                } else {
                    c = *p;
                    width2 += step;
                    if (c == 0x17) {
                        break;
                    }
                }
            } else {
                if (!(width & 0xF)) {
                    width += 4;
                }
                break;
            }
            i++;
        }
        while (i < length);
        c = *p; /* stands for the first read of c, above the loop */
    }
    top = lines << 13;
    do {
    }
    while (0);
    size = top | ((((width < width2) ? (width2) : (width)) - 1) & 0x1FFF);
    func_00191D90(size);
    sysMemset(D_00236E20, 0, 0x400);
    sysMemcpy(D_00236E20, &head, 2);
    sysMemcpy(D_00236E20 + 2, &size, 2);
    sysMemcpy(D_00236E20 + 4, text, length);
    sysMemcpy(D_00236E20 + (length + 4), &next, 2);
    sysMemcpy(D_00236E20 + (length + 6), &box, 1);
    if ((gMsg.id == 0xFFFF) || ((gMsg.id & 0xF000) == 0xE000)) {
        MsgReset();
        gMsg.script = D_00236E20;
        gMsg.id = 0xEF00;
        D_0023A358[0x22] |= 0x80;
        D_00236EA4 = 0x3C;
    }
}
