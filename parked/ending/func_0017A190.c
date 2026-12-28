// Parked: score 405.
#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 w;
    s32 h;
    s32 x;
    s32 y;
    s32 stride;
    u8 *text;
} Window17A190;

extern u16 D_0017FAD2;
extern u8 D_0017FC48;
extern s32 D_00182870;
extern s32 D_00182878;
u8 func_00179A30(u16);
void func_00179D18(Window17A190 *);
void func_0017A5D8(s32, s32, s32);
void func_0017A638(u16, s32, s32, s32);

static inline s32 cell(s32 index, s32 size) {
    return index * size;
}

void func_0017A190(Window17A190 *r, s32 count) {
    s32 lines = 0;
    s32 i = 0;
    u8 *p = r->text;
    s32 code;

    if (D_0017FAD2 & 2) {
        func_0017A5D8(D_00182878, 0, cell(r->stride, 0x30));
    } else {
        func_0017A5D8(D_00182870, 0, cell(r->stride, 0x30));
    }
    if (p == 0) {
        func_00179D18(r);
        return;
    }
    if (count > 0) {
        do {
            u8 high;

            if ((high = p[1]) >= 0xF0) {
                code = high;
                code = p[0] | (code << 8);
                p += 2;
            } else {
                if (p[0] < 0x20) {
                    break;
                }
                code = *p++;
            }
            if (D_0017FAD2 & 2) {
                func_0017A638(code, r->stride, cell(i, 12) + r->x, 0);
            } else {
                func_0017A638(code, r->stride, cell(i + lines, 12), 0);
            }
            D_0017FC48 = func_00179A30(code);
            if (D_0017FC48 == 0) {
                i += 2;
            } else {
                i += 1;
            }
            if (p[0] == 0xD && p[1] == 7) {
                p += 2;
                lines++;
            }
        } while (i < count);
    }
    if (D_0017FAD2 & 2) {
        r->x = 0;
    }
    func_00179D18(r);
}
