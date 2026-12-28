#include "common.h"

typedef struct {
    u8 pad0[8];
    s32 width; /* in half-width characters */
    u8 padC[0x10];
    u8 *text;
} Line;

typedef struct {
    u16 unk0;
    u16 flags;
} TextState;

extern TextState D_00236CE8;
extern u8 gMsgWideFont; /* wide font */
extern s32 gTextWork;
extern s32 D_00236E7C;

s32 func_0019EBB8(s32 code);
void func_0019EEA0(Line *line);
void func_001A08A8(s32, s32, s32);
void func_001A0908(u16 glyph, s32 width, s32 x, s32 y);

/* Draws one line of `line->text` and returns the number of characters in it. */
s32 func_0019F040(Line *line) {
    u8 count = 0;
    s32 row = 0;
    s32 column = 0;
    u8 *text = line->text;
    u16 code;

    func_001A08A8(gTextWork, 0, line->width * 0x30);
    func_001A08A8(D_00236E7C, 0, 0x600);
    do {

        if (text[1] >= 0xF0) {
            code = text[1];
            code = text[0] | (code << 8);
            text += 2;
        } else {
            code = *text++;
        }
        func_001A0908(code, line->width, column * 0xC, row * 0x18);
        count++;
        gMsgWideFont = func_0019EBB8(code);
        if (!gMsgWideFont) {
            column += 2;
        } else {
            column++;
        }
        if (*text == 0x1F) {
            text++;
            column = 0;
            row++;
        }
        switch (*text) {
        case 0x1A:
            text++;
            D_00236CE8.flags |= 8;
            break;
        case 0x17:
            D_00236CE8.flags |= 8;
            if (text[1] == 0) {
                D_00236CE8.flags |= 4;
            }
            break;
        case 0:
            D_00236CE8.flags |= 0xC;
            break;
        }
    } while (*text >= 0x20 && !(D_00236CE8.flags & 8));
    func_0019EEA0(line);
    return count;
}
