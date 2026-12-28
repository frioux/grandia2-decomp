/* PARKED: score 1576 (880 bytes, the disc's size). The disc keeps the line
 * count and the memcpy addresses on the stack and reloads the upper half of
 * D_00236DF8 and the 0x17 in the loop; here gcc hoists both, so the saved
 * registers differ. A version with `c` unset on the first pass scores lower
 * (1260) but is wrong. Written with `goto` for the loop it matches the loop
 * body but not the code around it. */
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
    s16 size;
    u16 next = 0x17;
    u8 box = 2;
    s16 width;
    s16 width2;
    s32 lines;
    s32 right;
    u32 step;
    s32 i;
    u8 *p;
    u8 c;
    s16 top;
    width = 0;
    p = text;
    i = 0;
    width2 = 0;
    lines = 1;
    do {
    } while (0);
    do {
        c = *p;
    }
    while (0);
    if (length > 0) {
        do {
            if (c < 0x20) {
                if (!(width & 0xF)) {
                    width += 4;
                }
                break;
            } else {
                s32 left;
                code = p[0];
                if (p[1] >= 0xF0) {
                    p++;
                    code += (*p) << 8;
                }
                D_00236DF8 = func_0019EBB8(code);
                p++;
                func_0019EBC8(&code, &left, &right);
                if (D_00236DF8 == 0) {
                    s32 left;
                    step = (left + right) + 3;
                    if (step >= 0x1A) {
                        step = 0x18;
                    }
                } else {
                    s32 left;
                    step = (left + right) + 3;
                    if (step >= 0xE) {
                        step = 0xE;
                    }
                }
                if (lines == 1) {
                    width += step;
                    c = *p;
                    if (c == 0x1F) {
                        if (!(width & 0xF)) {
                            width += 4;
                        }
                        lines = 2;
                        p++;
                        c = *p;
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
            }
            i++;
        }
        while (i < length);
    }
    top = lines << 13;
    do {
    }
    while (0);
    size = top | ((((width < width2) ? (width2) : (width)) - 1) & 0x1FFF);
    func_00191D90(size);
    (*((void *(**)(void *, s32, s32)) 0x10199C))(D_00236E20, 0, 0x400);
    (*((void *(**)(void *, void *, s32)) 0x1019A0))(D_00236E20, &head, 2);
    (*((void *(**)(void *, void *, s32)) 0x1019A0))(D_00236E20 + 2, &size, 2);
    (*((void *(**)(void *, void *, s32)) 0x1019A0))(D_00236E20 + 4, text, length);
    (*((void *(**)(void *, void *, s32)) 0x1019A0))(D_00236E20 + (length + 4), &next, 2);
    (*((void *(**)(void *, void *, s32)) 0x1019A0))(D_00236E20 + (length + 6), &box, 1);
    if ((D_00236CC0.id == 0xFFFF) || ((D_00236CC0.id & 0xF000) == 0xE000)) {
        MsgReset();
        D_00236CC0.script = D_00236E20;
        D_00236CC0.id = 0xEF00;
        D_0023A358[0x22] |= 0x80;
        D_00236EA4 = 0x3C;
    }
}
