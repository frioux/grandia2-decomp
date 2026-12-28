#include "common.h"


typedef struct {
    void *image;
    s32 line;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    s32 pitch;
    u8 *text;
} TextDraw;

extern u16 D_0017FAD2;
extern u8 D_0017FC48;
extern u8 *D_00182870;
extern u8 *D_00182878;

extern u8 func_00179A30(u16);
extern void func_00179A40(u16 *, s32 *, s32 *);
extern void func_00179D18(TextDraw *);
extern void func_0017A5D8(u8 *, u16, s32);
extern void func_0017A638(u16, s32, s32, s32);

void func_0017A390(TextDraw *draw, s32 count) {
    s32 n = 0;
    s32 x = 0;
    s32 line = 0;
    u8 *text = draw->text;
    u16 code;
    s32 left;
    s32 width;
    s32 total;

    if (D_0017FAD2 & 2) {
        func_0017A5D8(D_00182878, 0, draw->pitch * 0x30);
    } else {
        func_0017A5D8(D_00182870, 0, draw->pitch * 0x30);
    }
    if (text == NULL) {
        func_00179D18(draw);
        return;
    }
    if (count > 0) do {
        if (text[1] >= 0xF0) {
            code = text[1];
            code = text[0] + (code << 8);
            text += 2;
        } else {
            if (text[0] < 0x20) {
                break;
            }
            if (text[1] == 0) {
                code = text[0];
                text += 2;
            } else {
                code = text[0];
                text++;
            }
        }
        func_00179A40(&code, &left, &width);
        if (x != 0) {
            x -= left;
        }
        if (D_0017FAD2 & 2) {
            func_0017A638(code, draw->pitch, x * 0xC + draw->x, 0);
        } else {
            func_0017A638(code, draw->pitch, x + line * 0xC, 0);
        }
        D_0017FC48 = func_00179A30(code);
        if (D_0017FC48 == 0) {
            total = left + width;
            n += 2;
            if ((u32)(total + 3) >= 0x1A) {
                x += 0x18;
                goto wrapped;
            }
        } else {
            total = left + width;
            n++;
            if ((u32)(total + 3) >= 0xE) {
                x += 0xE;
                goto wrapped;
            }
        }
        {
            s32 next = x + 3;

            x = next + total;
        }
    wrapped:
        if (text[0] == 0xD && text[1] == 7) {
            text += 2;
            line++;
        }
    } while (n < count);
    if (D_0017FAD2 & 2) {
        draw->x = 0;
    }
    func_00179D18(draw);
}
