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

extern s32 titleTextWork;
extern s32 D_0018BA90;
extern u8 D_00187C68;

void func_0017F1C0(s32 texture, s32 value, s32 size);
void func_0017E4E8(u16 *glyph, u16 *sjis);
void func_0017F220(u16 glyph, s32 width, s32 x, s32 y);
s32 func_0017E5B8(u16 code);
void func_0017E8A0(Box *box);

/* Draws a line of Shift-JIS text. */
void func_0017E998(u8 *text, s32 x, s32 y, s32 width) {
    s32 column = 0;

    if (text != NULL) {
        u16 glyph;
        u16 code;
        Box box;

        func_0017F1C0(titleTextWork, 0, 0x20000);
        func_0017F1C0(D_0018BA90, 0, 0x2000);
        while (*text != 0) {
            if ((u8)(*text + 0x7F) < 0x1F || (u8)(*text + 0x20) < 0x1D) {
                code = *text++ << 8;
                code += *text++;
            } else {
                code = *text++ << 8;
                code += 0x20;
            }
            func_0017E4E8(&glyph, &code);
            func_0017F220(glyph, width, column * 0xC, 0);
            D_00187C68 = func_0017E5B8(glyph);
            if (D_00187C68 == 0) {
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
        func_0017E8A0(&box);
    }
}
