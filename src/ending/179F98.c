#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 w;
    s32 h;
    s32 x;
    s32 y;
    s32 unk18;
} Rect179D18;

extern u8 D_0017FC48;
extern s32 D_00182870;
extern s32 D_00182874;
void func_00179960(u16 *, u16 *);
u8 func_00179A30(u16);
void func_00179A40(u16 *, s32 *, s32 *);
void func_00179D18(Rect179D18 *);
void func_0017A5D8(s32, s32, s32);
void func_0017A638(u16, s32, s32, s32);

void func_00179F98(u8 *p, s32 arg1, s32 arg2, s32 arg3) {
    Rect179D18 r;
    u16 code;
    u16 glyph;
    s32 left;
    s32 width;
    s32 x = 0;

    if (p != 0) {
        func_0017A5D8(D_00182870, 0, 0x20000);
        func_0017A5D8(D_00182874, 0, 0x2000);
        while (*p != 0) {
            if ((u8)(*p + 0x7F) < 0x1F || (u8)(*p + 0x20) < 0x1D) {
                glyph = *p++ << 8;
                glyph += *p++;
            } else {
                glyph = *p++ << 8;
                glyph += 0x20;
            }
            func_00179960(&code, &glyph);
            func_00179A40(&code, &left, &width);
            if (x != 0) {
                x -= left;
            }
            func_0017A638(code, arg3, x, 0);
            D_0017FC48 = func_00179A30(code);
            if (D_0017FC48 == 0) {
                if ((u32)(left + width + 3) >= 0x1A) {
                    x += 0x18;
                } else {
                    x += 3 + (left + width);
                }
            } else {
                if ((u32)(left + width + 3) >= 0xE) {
                    x += 0xE;
                } else {
                    x += 3 + (left + width);
                }
            }
        }
        r.unk0 = arg1;
        r.unk4 = arg2;
        r.h = 0x18;
        r.w = arg3;
        r.unk18 = arg3;
        r.x = 0;
        r.y = 0;
        func_00179D18(&r);
    }
}
