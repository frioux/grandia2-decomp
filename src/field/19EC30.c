#include "common.h"

extern u8 gMsgWideFont;

u8 func_0019EBB8(u16);
void func_0019EBC8(u16 *, s32 *, s32 *);

void func_0019EC30(u8 *p, s32 *x, u32 count) {
    u16 code;
    s32 left;
    s32 width;
    u32 i;
    u8 *s;

    if (count != 0) {
        s = p;
        for (i = 0; i < count; i++) {
            code = *s++;
            if (*s >= 0xF0) {
                code += *s++ << 8;
            }
            func_0019EBC8(&code, &left, &width);
            gMsgWideFont = func_0019EBB8(code);
            if (*x != 0) {
                *x -= left;
            }
            if (gMsgWideFont == 0) {
                if ((u32)(left + width + 3) >= 0x18) {
                    *x += 0x18;
                } else {
                    *x += 3 + (left + width);
                }
            } else {
                if ((u32)(left + width + 3) >= 0xE) {
                    *x += 0xE;
                } else {
                    *x += 3 + (left + width);
                }
            }
        }
    }
}
