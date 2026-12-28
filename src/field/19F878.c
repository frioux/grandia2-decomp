#include "common.h"

typedef struct {
    s32 x;
    s32 y;
    s32 width;
    s32 height;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} Box;

extern s32 gTextWork;
extern s32 D_00236E7C;
extern u8 gMsgWideFont;

void func_001A08A8(s32 texture, s32 value, s32 size);
void func_0019EA08(u16 *glyph, u16 *sjis);
void func_001A0908(u16 glyph, s32 width, s32 x, s32 y);
s32 func_0019EBB8(u16 code);
void func_0019EEA0(Box *box);

/* Draws a line of Shift-JIS text. */
void func_0019F878(u8 *text, s32 x, s32 y, s32 width) {
    s32 column = 0;

    if (text != NULL) {
        u16 glyph;
        u16 code;
        Box box;

        func_001A08A8(gTextWork, 0, 0x20000);
        func_001A08A8(D_00236E7C, 0, 0x2000);
        while (*text != 0) {
            if ((u8)(*text + 0x7F) < 0x1F || (u8)(*text + 0x20) < 0x1D) {
                code = *text++ << 8;
                code += *text++;
            } else {
                code = *text++ << 8;
                code += 0x20;
            }
            func_0019EA08(&glyph, &code);
            func_001A0908(glyph, width, column * 0xC, 0);
            gMsgWideFont = func_0019EBB8(glyph);
            if (gMsgWideFont == 0) {
                column += 2;
            } else {
                column += 1;
            }
        }
        box.x = x;
        box.y = y;
        box.height = 0x18;
        box.width = width;
        box.unk18 = width;
        box.unk10 = 0;
        box.unk14 = 0;
        func_0019EEA0(&box);
    }
}
