#include "common.h"

extern void func_00208BF0(s32);
extern s32 D_00236E6C;
extern u16 *D_00236E70; /* character codes by number */
extern s32 D_00236E74;
extern s32 gTextWork;

void func_0019E918(s32 arg0) {
    if (arg0 != 0) {
        func_00208BF0(D_00236E6C);
        func_00208BF0((s32)D_00236E70);
        func_00208BF0(D_00236E74);
    }
    func_00208BF0(gTextWork);
}

extern u8 gMsgWideFont;   /* the text is single byte */

/* The font code of the character at `text`; returns which font it is in. */
s32 func_0019E960(u16 *out, u16 *text) {
    u16 code;
    s32 font;
    if ((*text) >= 0x100) {
        u16 wide = 0xD0;
        code = ((((*text) & 0xF00) >> 8) + 1) * wide;
        font = (u16) (code + 0xFFE0);
        code = ((*text) & 0xFF) + font;
        do {
        }
        while (0);
    } else {
        code = *text;
    }
    if (gMsgWideFont == 0) {
        *out = D_00236E70[code];
        if ((*out) <= 0x889E) {
            font = 2;
        } else {
            font = ((*out) <= 0x989E) ? 3 : 4;
        }
    } else {
        *out = code;
        font = 1;
    }
    return font;
}
